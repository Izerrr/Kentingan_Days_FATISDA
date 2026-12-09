#include "kentingan.h"

/* Satu flag internal modul UI untuk toggle warna ANSI (mendukung --plain) */
static int g_ansiColorEnabled = 1;

void setColorEnabled(int enabled) {
    g_ansiColorEnabled = enabled ? 1 : 0;
}

int isColorEnabled(void) {
    return g_ansiColorEnabled;
}

const char *clr(const char *ansiCode) {
    return g_ansiColorEnabled ? ansiCode : "";
}

/* =========================================================================
 * INPUT VALIDATION HELPERS (fgets + sscanf Anti-Crash & Anti-Infinite Loop)
 * ========================================================================= */
void bacaString(const char *prompt, char *dest, int maxLen) {
    char buffer[256];
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            dest[0] = '\0';
            return;
        }
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (strlen(buffer) == 0) {
            printf("  %s[!] Input tidak boleh kosong. Silakan coba lagi.%s\n",
                   clr(ANSI_RED), clr(ANSI_RESET));
            continue;
        }
        strncpy(dest, buffer, (size_t)(maxLen - 1));
        dest[maxLen - 1] = '\0';
        return;
    }
}

int bacaInt(const char *prompt, int minVal, int maxVal) {
    char buffer[128];
    int val;
    char extra;
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return minVal;
        }
        if (sscanf(buffer, " %d %c", &val, &extra) == 1) {
            if (val >= minVal && val <= maxVal) {
                return val;
            }
            printf("  %s[!] Masukkan angka antara %d hingga %d.%s\n",
                   clr(ANSI_YELLOW), minVal, maxVal, clr(ANSI_RESET));
        } else {
            printf("  %s[!] Input tidak valid. Harap masukkan bilangan bulat.%s\n",
                   clr(ANSI_RED), clr(ANSI_RESET));
        }
    }
}

double bacaDouble(const char *prompt, double minVal, double maxVal) {
    char buffer[128];
    double val;
    char extra;
    while (1) {
        printf("%s", prompt);
        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            return minVal;
        }
        if (sscanf(buffer, " %lf %c", &val, &extra) == 1) {
            if (val >= minVal && val <= maxVal) {
                return val;
            }
            printf("  %s[!] Masukkan nilai antara %.2f hingga %.2f.%s\n",
                   clr(ANSI_YELLOW), minVal, maxVal, clr(ANSI_RESET));
        } else {
            printf("  %s[!] Input tidak valid. Harap masukkan angka desimal/bulat.%s\n",
                   clr(ANSI_RED), clr(ANSI_RESET));
        }
    }
}

/* =========================================================================
 * UI THEME VELVET BLUE-GOLD & VISUAL NOVEL DIALOG
 * ========================================================================= */
void cetakGaris(char ch, int len) {
    int i;
    printf("%s", clr(ANSI_BBLUE));
    for (i = 0; i < len; i++) {
        putchar(ch);
    }
    printf("%s\n", clr(ANSI_RESET));
}

void cetakJudulPersona(const char *subjudul) {
    printf("\n");
    cetakGaris('=', 74);
    printf("%s  [V] KENTINGAN DAYS: THE FATISDA CHRONICLES  |  %s%s\n",
           clr(ANSI_BCYAN), subjudul, clr(ANSI_RESET));
    cetakGaris('=', 74);
}

void cetakDialogVN(const char *pembicara, const char *arcana, const char *teks) {
    printf("\n");
    cetakGaris('-', 74);
    printf("  %s[%s]%s  %s<< %s >>%s\n",
           clr(ANSI_YELLOW), pembicara, clr(ANSI_RESET),
           clr(ANSI_BCYAN), arcana, clr(ANSI_RESET));
    printf("  %s\"%s\"%s\n", clr(ANSI_WHITE), teks, clr(ANSI_RESET));
    cetakGaris('-', 74);
}

/* =========================================================================
 * KALENDER, CUACA & KONVERSI NILAI (NESTED IF)
 * ========================================================================= */
const char *namaSlot(TimeSlot slot) {
    switch (slot) {
        case SLOT_PAGI:  return "Pagi (Kuliah / Kampus)";
        case SLOT_SORE:  return "Sore (Kegiatan / Kota)";
        case SLOT_MALAM: return "Malam (Kost / Belajar)";
        default:         return "Tidak Diketahui";
    }
}

const char *namaHari(int hari) {
    static const char *daftarHari[7] = {
        "Senin", "Selasa", "Rabu", "Kamis", "Jumat", "Sabtu", "Minggu"
    };
    int idx = (hari - 1) % 7;
    if (idx < 0) idx = 0;
    return daftarHari[idx];
}

const char *namaCuaca(Cuaca c) {
    switch (c) {
        case CUACA_CERAH:   return "Cerah (Kentingan)";
        case CUACA_MENDUNG: return "Mendung";
        case CUACA_HUJAN:   return "Hujan Solo";
        default:            return "Cerah";
    }
}

const char *namaFaseCanon(CanonPhase ph) {
    switch (ph) {
        case PHASE_PKKMB:         return "Arc 1: PKKMB UNS & FATISDA";
        case PHASE_LEARNING_LABS: return "Arc 2: Learning Labs BEM";
        case PHASE_SPECTRA:       return "Arc 3: SPECTRA 2026";
        case PHASE_CONSTELLA:     return "Arc 4: CONSTELLA 2026";
        case PHASE_MAGANG_BEM:    return "Arc 5: Magang BEM FATISDA";
        case PHASE_UAS_SPRINT:    return "Arc 6: Proyek Akhir & Pekan UAS";
        case PHASE_TAMAT:         return "Semester 1 Selesai (Free Roam)";
        default:                  return "Eksplorasi Bebas";
    }
}

/* Penerapan Conditional: Nested If berjenjang sesuai standar nilai UNS */
const char *konversiHurufNilai(double nilai) {
    if (nilai >= 80.0) {
        if (nilai >= 85.0) {
            return "A";
        } else {
            return "A-";
        }
    } else if (nilai >= 70.0) {
        if (nilai >= 75.0) {
            return "B+";
        } else {
            return "B";
        }
    } else if (nilai >= 60.0) {
        if (nilai >= 65.0) {
            return "C+";
        } else {
            return "C";
        }
    } else {
        if (nilai >= 55.0) {
            return "D";
        } else {
            return "E";
        }
    }
}

double bobotNilai(const char *huruf) {
    if (strcmp(huruf, "A") == 0)  return 4.00;
    if (strcmp(huruf, "A-") == 0) return 3.70;
    if (strcmp(huruf, "B+") == 0) return 3.30;
    if (strcmp(huruf, "B") == 0)  return 3.00;
    if (strcmp(huruf, "C+") == 0) return 2.70;
    if (strcmp(huruf, "C") == 0)  return 2.00;
    if (strcmp(huruf, "D") == 0)  return 1.00;
    return 0.00;
}

void majuWaktu(Player *p) {
    if (p->slot == SLOT_PAGI) {
        p->slot = SLOT_SORE;
    } else if (p->slot == SLOT_SORE) {
        p->slot = SLOT_MALAM;
    } else {
        p->slot = SLOT_PAGI;
        p->hari++;
        p->cuaca = (Cuaca)((p->hari * 3 + 1) % 3);
    }
}

int isAkhirPekan(int hari) {
    int mod = hari % 7;
    return (mod == 6 || mod == 0); /* 6 = Sabtu, 0 = Minggu */
}

int isKampusBuka(const GameState *gs) {
    if (isAkhirPekan(gs->player.hari)) {
        return 0; /* Sabtu & Minggu gedung perkuliahan tutup */
    }
    if (gs->player.slot == SLOT_MALAM) {
        return 0; /* Kuliah reguler tutup malam hari */
    }
    return 1;
}

int isPerpusBuka(const GameState *gs) {
    int mod = gs->player.hari % 7;
    if (mod == 0) {
        return 0; /* Minggu tutup */
    }
    if (mod == 6) {
        return (gs->player.slot == SLOT_PAGI); /* Sabtu jam terbatas: Pagi saja */
    }
    return (gs->player.slot != SLOT_MALAM); /* Senin-Jumat: Pagi & Sore */
}
