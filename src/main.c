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
    printf("   %sTHE FATISDA CHRONICLES  —  S1 Informatika UNS (SOURCE 26)%s\n",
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

int main(int argc, char *argv[]) {
    GameState gs;
    char namaInput[MAX_STR];
    char nimInput[MAX_STR];
    int pilihan, modePil;
    FILE *cekSave;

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
            printf("  1. Campaign Mode (Alur Story & Canon Events SOURCE 26 - Terpandu)\n");
            printf("  2. Freeplay Mode (Mode Penilaian Asisten - Semua 8 Lokasi Terbuka)\n");
            modePil = bacaInt("  Pilih Mode (1-2): ", 1, 2);
            bacaString("  Masukkan Nama Mahasiswa: ", namaInput, MAX_STR);
            bacaString("  Masukkan NIM (contoh 21114012610126): ", nimInput, MAX_STR);
            initGameState(&gs, namaInput, nimInput, (GameMode)modePil);
        }
    } else {
        printf("  Pilih Mode Permainan:\n");
        printf("  1. Campaign Mode (Alur Story & Canon Events SOURCE 26 - Terpandu)\n");
        printf("  2. Freeplay Mode (Mode Penilaian Asisten - Semua 8 Lokasi Terbuka)\n");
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
        printf("  [PETA KENTINGAN & MENU UTAMA]\n");
        printf("   1. Perkuliahan FATISDA (FMIPA B Lt.4 / Pascasarjana / UPT TIK) [Tema 3]\n");
        printf("   2. Perpustakaan Pusat UNS (Katalog SLL & Riwayat DLL)           [Tema 1]\n");
        printf("   3. Minimarket Ngoresan (Kasir SLL, Rekap 2D & Part-Time)        [Tema 2]\n");
        printf("   4. Klinik Pratama UNS (Antrean Prioritas & Rotasi Dokter CLL)   [Tema 4]\n");
        printf("   5. Velvet Cinema Solo Paragon (Denah Kursi 2D & Rekursi)        [Tema 5]\n");
        printf("   6. Kost Jebres & Musik (Playlist Circular DLL & Tidur)          [Tema 6]\n");
        printf("   7. Tas Pemain & Gudang Logistik (Nested Struct & Hadiah)        [Tema 7]\n");
        printf("   8. Cognitive Palace / Arcade (Minesweeper Undo DLL & TicTacToe) [Tema 8]\n");
        printf("   9. Jalankan Canon Event Berikutnya (Story Arc SOURCE 26)\n");
        printf("  10. Panduan Cepat & Peta 11 Materi Praktikum (Inspeksi Asisten)\n");
        printf("  11. Simpan Progress (Save Game Atomik)\n");
        printf("  12. Pengaturan (Toggle Warna ANSI / Ganti Mode Campaign-Freeplay)\n");
        printf("   0. Keluar Program\n");
        pilihan = bacaInt("  Pilih menu (0-12): ", 0, 12);

        switch (pilihan) {
            case 1: menuUniversitas(&gs); break;
            case 2: menuPerpustakaan(&gs); break;
            case 3: menuMinimarket(&gs); break;
            case 4: menuKlinik(&gs); break;
            case 5: menuBioskop(&gs); break;
            case 6: menuKamarKost(&gs); break;
            case 7: menuTasDanGudang(&gs); break;
            case 8: menuArcade(&gs); break;
            case 9: jalankanCanonEventBerikutnya(&gs); break;
            case 10: tampilkanPanduanDanPetaMateri(&gs); break;
            case 11:
                if (simpanData(&gs, SAVE_FILE)) {
                    printf("  %s[OK] Progress tersimpan secara atomik ke '%s'.%s\n",
                           clr(ANSI_GREEN), SAVE_FILE, clr(ANSI_RESET));
                } else {
                    printf("  %s[!] Gagal menyimpan data.%s\n", clr(ANSI_RED), clr(ANSI_RESET));
                }
                break;
            case 12: {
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
                cetakDialogVN("Narator", "CODE, COMPILE, CONQUER",
                              "Terima kasih telah bermain Kentingan Days: The FATISDA Chronicles!");
                break;
        }
    } while (pilihan != 0);

    bebaskanSemuaMemori(&gs);
    printf("  [INFO] Seluruh memori dinamis telah dibebaskan dengan aman.\n");
    return 0;
}
