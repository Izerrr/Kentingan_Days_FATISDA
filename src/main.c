#include "kentingan.h"

static void tampilkanSplashScreen(void) {
    printf("\n");
    cetakGaris('*', 74);
    printf("%s", clr(ANSI_BCYAN));
    printf("   _  __ _____ _   _ _____ ___ _   _  ____    _    _   _   ____  ____  \n");
    printf("  | |/ /| ____| \\ | |_   _|_ _| \\ | |/ ___|  / \\  | \\ | | |  _ \\/ ___| \n");
    printf("  | ' / |  _| |  \\| | | |  | ||  \\| | |  _  / _ \\ |  \\| | | | | \\___ \\ \n");
    printf("  | . \\ | |___| |\\  | | |  | || |\\  | |_| |/ ___ \\| |\\  | | |_| |___) |\n");
    printf("  |_|\\_\\|_____|_| \\_| |_| |___|_| \\_|\\____/_/   \\_\\_| \\_| |____/|____/ \n");
    printf("%s", clr(ANSI_RESET));
    printf("   %sTHE FATISDA CHRONICLES  -  S1 Informatika UNS%s\n",
           clr(ANSI_YELLOW), clr(ANSI_RESET));
    cetakGaris('*', 74);
}

static void tampilkanHUD(const GameState *gs) {
    const Player *p = &gs->player;
    printf("\n");
    cetakGaris('=', 74);
    printf("  %sKENTINGAN DAYS%s | Hari %d (%s) | %s | Cuaca: %s\n",
           clr(ANSI_BCYAN), clr(ANSI_RESET),
           p->hari, namaHari(p->hari), namaSlot(p->slot), namaCuaca(p->cuaca));
    printf("  Mode: %s%s%s | %s\n",
           clr(ANSI_YELLOW),
           (gs->mode == MODE_CAMPAIGN) ? "CAMPAIGN" : "FREEPLAY/ASISTEN",
           clr(ANSI_RESET),
           namaFaseCanon(gs->phase));
    cetakGaris('-', 74);
    printf("  Mahasiswa : %-18s (%s) | HP:%3d/%-3d | SP:%3d/%-3d | Rp%d\n",
           p->nama, p->nim, p->hp, p->maxHp, p->sp, p->maxSp, p->yen);
    printf("  Stats     : KNW:%-2d | CHM:%-2d | GUT:%-2d | PRF:%-2d | KND:%-2d\n",
           p->stats[STAT_KNOWLEDGE], p->stats[STAT_CHARM], p->stats[STAT_GUTS],
           p->stats[STAT_PROFICIENCY], p->stats[STAT_KINDNESS]);
    printf("  Confidant : Raka(Lv.%d) | Nadia(Lv.%d) | Vio(Lv.%d) | dr.Sari(Lv.%d)\n",
           p->confidantRank[0], p->confidantRank[1], p->confidantRank[2], p->confidantRank[3]);
    cetakGaris('-', 74);
    printf("  %s[OBJECTIVE]%s %s\n", clr(ANSI_GREEN), clr(ANSI_RESET), deskripsiObjektifSaatIni(gs));
    cetakGaris('=', 74);
}

static void menuPetaKentingan(GameState *gs) {
    int pil;
    do {
        const char *stKampus = isKampusBuka(gs) ? "[BUKA]" : "[KULIAH TUTUP / SIAKAD BUKA]";
        const char *stPerpus;
        if (!isPerpusBuka(gs)) {
            stPerpus = "[TUTUP]";
        } else if (gs->player.hari % 7 == 6) {
            stPerpus = "[BUKA TERBATAS - SABTU PAGI]";
        } else {
            stPerpus = "[BUKA]";
        }

        printf("\n");
        cetakGaris('-', 74);
        printf("  %sPETA KENTINGAN & KOTA SOLO%s (%s - %s)\n",
               clr(ANSI_BCYAN), clr(ANSI_RESET),
               namaHari(gs->player.hari), namaSlot(gs->player.slot));
        cetakGaris('-', 74);
        printf("  -- Zona Kampus UNS --\n");
        printf("   1. Perkuliahan FATISDA (FMIPA B Lt.4 / Pasca / UPT TIK)  %s\n", stKampus);
        printf("   2. Perpustakaan Pusat UNS                                %s\n", stPerpus);
        printf("   3. Klinik Pratama UNS                                    [BUKA 24 JAM]\n");
        printf("\n  -- Zona Kota Solo & Kost --\n");
        printf("   4. Minimarket Ngoresan (Belanja & Part-Time)             [BUKA]\n");
        printf("   5. Velvet Cinema Solo Paragon (Bioskop)                  [BUKA]\n");
        printf("   6. Kost Jebres (Musik, Belajar & Tidur)                  [SELALU BUKA]\n");
        printf("   7. Tas Pemain & Gudang Logistik                          [BUKA]\n");
        printf("   8. Cognitive Palace / Arcade (Mini-Game)                 [BUKA]\n");
        printf("   0. Kembali ke Menu Utama\n");
        pil = bacaInt("  Pilih lokasi (0-8): ", 0, 8);

        switch (pil) {
            case 1: menuUniversitas(gs); break;
            case 2: menuPerpustakaan(gs); break;
            case 3: menuKlinik(gs); break;
            case 4: menuMinimarket(gs); break;
            case 5: menuBioskop(gs); break;
            case 6: menuKamarKost(gs); break;
            case 7: menuTasDanGudang(gs); break;
            case 8: menuArcade(gs); break;
            case 0: break;
        }
        if (pil != 0 && gs->mode == MODE_CAMPAIGN) {
            /* Kembalikan ke Menu Utama setelah beraktivitas di Campaign agar HUD waktu terlihat */
            break;
        }
    } while (pil != 0);
}

static void menuAksiCepat(GameState *gs) {
    int pil;
    printf("\n--- [AKSI CEPAT] ---\n");
    printf("  1. Belajar Mandiri di Kost (+Knowledge, -10 SP, +1 Slot)\n");
    printf("  2. Belajar Kelompok Bersama Teman (+Knowledge, +Confidant, -10 SP, +1 Slot)\n");
    printf("  3. Buka Tas Pemain & Gudang Logistik\n");
    printf("  4. Tidur / Istirahat di Kost (+HP/SP Penuh, Lanjut Hari Berikutnya)\n");
    printf("  0. Kembali ke Menu Utama\n");
    pil = bacaInt("  Pilih aksi cepat (0-4): ", 0, 4);

    switch (pil) {
        case 1: belajarMandiriDiKost(gs); break;
        case 2: belajarKelompokTeman(gs); break;
        case 3: menuTasDanGudang(gs); break;
        case 4:
            gs->player.hp = gs->player.maxHp;
            gs->player.sp = gs->player.maxSp;
            gs->player.hari++;
            gs->player.slot = SLOT_PAGI;
            gs->player.cuaca = (Cuaca)((gs->player.hari * 3 + 1) % 3);
            updateCanonPhase(gs);
            cetakDialogVN("Narator", "Kost Jebres",
                          "Kamu beristirahat dengan nyenyak. Pagi baru di Kentingan dimulai!");
            cekEndingCampaign(gs);
            break;
        case 0: break;
    }
}

int main(int argc, char *argv[]) {
    GameState gs;
    char namaInput[MAX_STR];
    char nimInput[MAX_STR];
    int pilihan, modePil;
    FILE *cekSave;

    /* Pastikan stdout tidak tertahan buffer saat dijalankan via pipe / WebView bridge */
    setvbuf(stdout, NULL, _IONBF, 0);

    if (argc > 1 && strcmp(argv[1], "--plain") == 0) {
        setColorEnabled(0);
    }

    tampilkanSplashScreen();

    cekSave = fopen(SAVE_FILE, "r");
    if (cekSave != NULL) {
        fclose(cekSave);
        printf("  %sSave data '%s' ditemukan!%s\n", clr(ANSI_GREEN), SAVE_FILE, clr(ANSI_RESET));
        printf("  1. Lanjutkan permainan tersimpan (Load Game)\n");
        printf("  2. Mulai permainan baru (New Game)\n");
        if (bacaInt("  Pilih (1-2): ", 1, 2) == 1) {
            initGameState(&gs, "Rayhan", "21114012610126", MODE_CAMPAIGN);
            if (muatData(&gs, SAVE_FILE)) {
                cetakDialogVN("Igor", "Velvet Room UNS",
                              "Selamat datang kembali di Velvet Room. Takdirmu di FATISDA menanti.");
            }
        } else {
            printf("  Pilih Mode Permainan:\n");
            printf("  1. Campaign Mode (Alur Cerita Terpandu - 14 Hari)\n");
            printf("  2. Freeplay Mode (Mode Penilaian Asisten - Semua Lokasi Terbuka)\n");
            modePil = bacaInt("  Pilih Mode (1-2): ", 1, 2);
            bacaString("  Masukkan Nama Mahasiswa: ", namaInput, MAX_STR);
            bacaString("  Masukkan NIM (contoh 21114012610126): ", nimInput, MAX_STR);
            initGameState(&gs, namaInput, nimInput, (GameMode)modePil);
        }
    } else {
        printf("  Pilih Mode Permainan:\n");
        printf("  1. Campaign Mode (Alur Cerita Terpandu - 14 Hari)\n");
        printf("  2. Freeplay Mode (Mode Penilaian Asisten - Semua Lokasi Terbuka)\n");
        modePil = bacaInt("  Pilih Mode (1-2): ", 1, 2);
        bacaString("  Masukkan Nama Mahasiswa: ", namaInput, MAX_STR);
        bacaString("  Masukkan NIM (contoh 21114012610126): ", nimInput, MAX_STR);
        initGameState(&gs, namaInput, nimInput, (GameMode)modePil);
        cetakDialogVN("Igor", "Velvet Room UNS",
                      (modePil == MODE_CAMPAIGN)
                      ? "Selamat datang di Kentingan! Jalani 14 hari menuju Evaluasi Akhir Semester 1."
                      : "Mode Asisten / Freeplay aktif! Seluruh fitur Tema 1-8 siap dieksplorasi bebas.");
    }

    do {
        cekEndingCampaign(&gs);
        tampilkanHUD(&gs);
        printf("  [MENU UTAMA]\n");
        printf("   1. Peta Kentingan & Kota Solo (Jelajahi 8 Lokasi)\n");
        printf("   2. Aksi Cepat (Belajar Mandiri / Belajar Kelompok / Tas / Tidur)\n");
        printf("   3. Event Cerita & Objektif (Canon Event Berikutnya)\n");
        printf("   4. Panduan Cepat & Peta 11 Materi Praktikum\n");
        printf("   5. Simpan Progress (Save Game Atomik)\n");
        printf("   6. Pengaturan (Toggle Warna ANSI / Ganti Mode)\n");
        printf("   0. Keluar Program\n");
        pilihan = bacaInt("  Pilih menu (0-6): ", 0, 6);

        switch (pilihan) {
            case 1: menuPetaKentingan(&gs); break;
            case 2: menuAksiCepat(&gs); break;
            case 3: jalankanCanonEventBerikutnya(&gs); break;
            case 4: tampilkanPanduanDanPetaMateri(&gs); break;
            case 5:
                if (simpanData(&gs, SAVE_FILE)) {
                    printf("  %s[OK] Progress tersimpan secara atomik ke '%s'.%s\n",
                           clr(ANSI_GREEN), SAVE_FILE, clr(ANSI_RESET));
                } else {
                    printf("  %s[!] Gagal menyimpan data.%s\n", clr(ANSI_RED), clr(ANSI_RESET));
                }
                break;
            case 6: {
                int setPil;
                do {
                    printf("\n--- [PENGATURAN SISTEM] ---\n");
                    printf("  1. Toggle Warna ANSI (Saat ini: %s)\n", isColorEnabled() ? "ON" : "OFF");
                    printf("  2. Ganti Mode (Saat ini: %s)\n",
                           (gs.mode == MODE_CAMPAIGN) ? "Campaign" : "Freeplay/Asisten");
                    printf("  0. Kembali\n");
                    setPil = bacaInt("  Pilih (0-2): ", 0, 2);
                    if (setPil == 1) {
                        setColorEnabled(!isColorEnabled());
                        gs.useColor = isColorEnabled();
                        printf("  [OK] Warna ANSI: %s\n", isColorEnabled() ? "ON" : "OFF");
                    } else if (setPil == 2) {
                        gs.mode = (gs.mode == MODE_CAMPAIGN) ? MODE_FREEPLAY : MODE_CAMPAIGN;
                        updateCanonPhase(&gs);
                        printf("  [OK] Mode diganti menjadi: %s\n",
                               (gs.mode == MODE_CAMPAIGN) ? "Campaign" : "Freeplay/Asisten");
                    }
                } while (setPil != 0);
                break;
            }
            case 0:
                cetakDialogVN("Narator", "Kentingan Days",
                              "Terima kasih telah bermain Kentingan Days: The FATISDA Chronicles!");
                break;
        }
    } while (pilihan != 0);

    bebaskanSemuaMemori(&gs);
    printf("  [INFO] Seluruh memori dinamis telah dibebaskan dengan aman.\n");
    return 0;
}
