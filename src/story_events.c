#include "kentingan.h"

void updateCanonPhase(GameState *gs) {
    if (gs->mode == MODE_FREEPLAY) {
        gs->phase = PHASE_TAMAT;
        return;
    }
    if (gs->player.hari <= 3) {
        gs->phase = PHASE_PKKMB;
    } else if (gs->player.hari <= 5) {
        gs->phase = PHASE_LEARNING_LABS;
    } else if (gs->player.hari <= 7) {
        gs->phase = PHASE_SPECTRA;
    } else if (gs->player.hari <= 9) {
        gs->phase = PHASE_CONSTELLA;
    } else if (gs->player.hari <= 11) {
        gs->phase = PHASE_MAGANG_BEM;
    } else if (gs->player.hari <= TARGET_HARI_CAMPAIGN) {
        gs->phase = PHASE_UAS_SPRINT;
    } else {
        gs->phase = PHASE_TAMAT;
    }
}

const char *deskripsiObjektifSaatIni(const GameState *gs) {
    if (gs->mode == MODE_FREEPLAY) {
        return "Mode Freeplay/Asisten aktif: Seluruh 8 lokasi & 11 materi siap diuji bebas!";
    }
    switch (gs->phase) {
        case PHASE_PKKMB:
            if (!gs->canonDone[1]) return "Ikuti Canon Event [9]: PKKMB UNS & FATISDA (Hari 1-3) lalu kunjungi Perpustakaan/Kuliah.";
            return "PKKMB selesai! Tingkatkan stat di Perpus/Kuliah atau tidur di Kost menuju Hari ke-4.";
        case PHASE_LEARNING_LABS:
            if (!gs->canonDone[2]) return "Ikuti Canon Event [9]: Learning Labs BEM di UPT TIK & coba Part-Time Minimarket.";
            return "Learning Labs beres! Cek Tas/Gudang atau lanjut ke Hari ke-6 (SPECTRA 2026).";
        case PHASE_SPECTRA:
            if (!gs->canonDone[3]) return "Ikuti Canon Event [9]: SPECTRA 2026 (Dinamika SOURCE 26 & Codepedia)!";
            return "SPECTRA tuntas! Jaga kesehatan di Klinik Pratama atau lanjut ke Hari ke-8.";
        case PHASE_CONSTELLA:
            if (!gs->canonDone[4]) return "Ikuti Canon Event [9]: Kepanitiaan CONSTELLA 2026 di Aula FMIPA Lt. 5!";
            return "CONSTELLA sukses! Relaksasi di Velvet Cinema / Kost Musik menuju Hari ke-10.";
        case PHASE_MAGANG_BEM:
            if (!gs->canonDone[5]) return "Ikuti Canon Event [9]: Magang BEM FATISDA & latih fokus di Arcade!";
            return "Persiapkan diri menuju Pekan UAS di Hari ke-12!";
        case PHASE_UAS_SPRINT:
            if (!gs->canonDone[6]) return "Ikuti Canon Event [9]: Final Sprint Proyek C & Pekan UAS Perdana!";
            return "Semua Canon Event selesai! Evaluasi akhir terbuka saat Hari > 14 atau cek Perkuliahan.";
        default:
            return "Semester 1 tuntas! Nikmati Free Roam di seluruh lokasi Kentingan.";
    }
}

void tampilkanPanduanDanPetaMateri(const GameState *gs) {
    printf("\n");
    cetakGaris('=', 74);
    printf("  %sPANDUAN CEPAT & PETA 11 MATERI PRAKTIKUM (ASSESSMENT GUIDE)%s\n",
           clr(ANSI_BCYAN), clr(ANSI_RESET));
    cetakGaris('=', 74);
    printf("  Mode Saat Ini : %s\n",
           (gs->mode == MODE_CAMPAIGN) ? "Campaign Mode (Story & Canon Events)" : "Freeplay / Mode Asisten");
    printf("  Objektif      : %s\n\n", deskripsiObjektifSaatIni(gs));

    printf("  %-3s | %-28s | %-36s\n", "No", "Materi Praktikum", "Lokasi Uji di Program");
    cetakGaris('-', 74);
    printf("  %-3d | %-28s | %-36s\n", 1, "Data Type & Variable", "Semua modul (HUD, Tarif, Nilai IPK)");
    printf("  %-3d | %-28s | %-36s\n", 2, "Operators & Expression", "Minimarket (Diskon/Struk) & Perpus");
    printf("  %-3d | %-28s | %-36s\n", 3, "Conditional (if/nested/switch)", "Kuliah (Konversi Nilai) & Menu Utama");
    printf("  %-3d | %-28s | %-36s\n", 4, "Loop (for/while/do-while/nested)", "Bioskop (Grid Kursi 2D) & Arcade 2D");
    printf("  %-3d | %-28s | %-36s\n", 5, "Array & Multidimensional Array", "Kuliah (Nilai 2D) & Minimarket Rekap 2D");
    printf("  %-3d | %-28s | %-36s\n", 6, "Function & Procedure", "utils.c, campus_modules.c, town_modules.c");
    printf("  %-3d | %-28s | %-36s\n", 7, "Pointers & malloc/free", "storage.c (Pass-by-ref & cleanup)");
    printf("  %-3d | %-28s | %-36s\n", 8, "String (fgets & string.h)", "Perpustakaan (Cari Buku) & Validasi");
    printf("  %-3d | %-28s | %-36s\n", 9, "Struct & Nested Struct", "Tas/Gudang (BarangInv + Supplier)");
    printf("  %-3d | %-28s | %-36s\n", 10, "Single/Doubly/Circular LL", "Perpus (SLL/DLL), Klinik (CLL), Musik (CDLL)");
    printf("  %-3d | %-28s | %-36s\n", 11, "Recursion", "Kuliah (QuickSort), Bioskop, Musik, Arcade");
    cetakGaris('=', 74);
}

static void jalankanPKKMB(GameState *gs) {
    int p;
    cetakDialogVN("Nadia Putri", "Priestess - SOURCE 26",
                  "Selamat datang di PKKMB UNS & FATISDA ('Nawala Kuswa, Murwa Bawana')! "
                  "Kita tergabung di Gugus 7 Ruby (Fatisdairies). Mau fokus ke penugasan apa dulu?");
    printf("  1. Buat Co-Card 3D & Video Prakasha Diri (+Proficiency +4, +Charm +3)\n");
    printf("  2. Proyek Lingkungan 'Nawara Puspa' & CTF Relasi (+Kindness +4, +Guts +3)\n");
    p = bacaInt("  Pilihan Anda (1-2): ", 1, 2);
    if (p == 1) {
        gs->player.stats[STAT_PROFICIENCY] += 4;
        gs->player.stats[STAT_CHARM] += 3;
    } else {
        gs->player.stats[STAT_KINDNESS] += 4;
        gs->player.stats[STAT_GUTS] += 3;
    }
    gs->player.confidantRank[1]++;
    gs->canonDone[1] = 1;
    if (gs->player.hari < 3) {
        gs->player.hari = 3;
    }
    majuWaktu(&gs->player);
    printf("  %s[EVENT SELESAI] PKKMB & Expo Ormawa tuntas! Nadia Confidant -> Lv.%d%s\n",
           clr(ANSI_GREEN), gs->player.confidantRank[1], clr(ANSI_RESET));
}

static void jalankanLearningLabs(GameState *gs) {
    int p;
    cetakDialogVN("Raka Mahendra", "Hierophant - Senior Aslab",
                  "Di Learning Labs BEM FATISDA (UPT TIK), kita belajar arsitektur Backend, Git, dan fondasi C. "
                  "Bagaimana strategimu hari ini?");
    printf("  1. Praktik coding & Git workflow intensif (+Knowledge +5, +Proficiency +4)\n");
    printf("  2. Diskusi kelompok & bangun jejaring antar angkatan (+Charm +5, +Kindness +3)\n");
    p = bacaInt("  Pilihan Anda (1-2): ", 1, 2);
    if (p == 1) {
        gs->player.stats[STAT_KNOWLEDGE] += 5;
        gs->player.stats[STAT_PROFICIENCY] += 4;
        gs->nilaiMhs[0][0] = (gs->nilaiMhs[0][0] + 4.0 > 100.0) ? 100.0 : gs->nilaiMhs[0][0] + 4.0;
    } else {
        gs->player.stats[STAT_CHARM] += 5;
        gs->player.stats[STAT_KINDNESS] += 3;
    }
    gs->player.confidantRank[0]++;
    gs->canonDone[2] = 1;
    majuWaktu(&gs->player);
    printf("  %s[EVENT SELESAI] Learning Labs BEM tuntas! Raka Confidant -> Lv.%d%s\n",
           clr(ANSI_GREEN), gs->player.confidantRank[0], clr(ANSI_RESET));
}

static void jalankanSpectra(GameState *gs) {
    int p;
    cetakDialogVN("Nadia Putri", "Priestess - SOURCE 26",
                  "Angkatan kita resmi dinamai SOURCE 26 ('CODE, COMPILE, CONQUER')! "
                  "Namun di SPECTRA 2026 muncul polemik: rundown tidak transparan & aturan tanpa SK resmi. Sikapmu?");
    printf("  1. [Knowledge >= 12] Susun Kajian Kritis berbasis AD/ART & fakta (+Knowledge +5, +Guts +4)\n");
    printf("  2. Bawa aspirasi melalui forum diplomasi terbuka (+Charm +4, +Kindness +4)\n");
    printf("  3. Fokus tuntaskan tantangan Codepedia dengan tenang (+Proficiency +4, +Guts +3)\n");
    p = bacaInt("  Pilihan Anda (1-3): ", 1, 3);

    if (p == 1 && gs->player.stats[STAT_KNOWLEDGE] < 12) {
        printf("  %s[!] Knowledge belum cukup (butuh 12, saat ini %d). Beralih ke jalur diplomasi.%s\n",
               clr(ANSI_YELLOW), gs->player.stats[STAT_KNOWLEDGE], clr(ANSI_RESET));
        p = 2;
    }

    if (p == 1) {
        cetakDialogVN("Raka Mahendra", "Hierophant - Senior Aslab",
                      "Kajian kritis kalian rapi dan berdasar aturan organisasi! Transparansi rundown akhirnya disetujui.");
        gs->player.stats[STAT_KNOWLEDGE] += 5;
        gs->player.stats[STAT_GUTS] += 4;
        gs->player.confidantRank[1]++;
    } else if (p == 2) {
        gs->player.stats[STAT_CHARM] += 4;
        gs->player.stats[STAT_KINDNESS] += 4;
    } else {
        gs->player.stats[STAT_PROFICIENCY] += 4;
        gs->player.stats[STAT_GUTS] += 3;
    }
    gs->canonDone[3] = 1;
    majuWaktu(&gs->player);
    printf("  %s[EVENT SELESAI] SPECTRA 2026 & deklarasi SOURCE 26 tuntas!%s\n",
           clr(ANSI_GREEN), clr(ANSI_RESET));
}

static void jalankanConstella(GameState *gs) {
    int p;
    cetakDialogVN("Vio Aditya", "Hermit - Tech Ops CONSTELLA",
                  "Malam puncak CONSTELLA 2026 di Aula FMIPA Lt. 5 ('Come together, connect forever')! "
                  "182 mahasiswa baru hadir. Bantu koordinasi bagian apa?");
    printf("  1. Pantau portal crowd-flow & plotting panitia real-time (+Proficiency +5, +Knowledge +3)\n");
    printf("  2. Sambut peserta di registrasi & musyawarah angkatan (+Charm +5, +Kindness +4)\n");
    p = bacaInt("  Pilihan Anda (1-2): ", 1, 2);
    if (p == 1) {
        gs->player.stats[STAT_PROFICIENCY] += 5;
        gs->player.stats[STAT_KNOWLEDGE] += 3;
    } else {
        gs->player.stats[STAT_CHARM] += 5;
        gs->player.stats[STAT_KINDNESS] += 4;
    }
    gs->player.yen += 30000;
    gs->player.confidantRank[2]++;
    gs->canonDone[4] = 1;
    majuWaktu(&gs->player);
    printf("  %s[EVENT SELESAI] CONSTELLA 2026 sukses tanpa hambatan! (+Rp30000, Vio -> Lv.%d)%s\n",
           clr(ANSI_GREEN), gs->player.confidantRank[2], clr(ANSI_RESET));
}

static void jalankanMagangBem(GameState *gs) {
    cetakDialogVN("Raka Mahendra", "Hierophant - BEM FATISDA",
                  "Selamat bergabung di Magang BEM FATISDA! Kali ini kamu melihat langsung tata kelola "
                  "program kerja dari dalam agar kesalahan transparansi sebelumnya tidak terulang.");
    gs->player.stats[STAT_KNOWLEDGE] += 4;
    gs->player.stats[STAT_CHARM] += 3;
    gs->player.stats[STAT_KINDNESS] += 3;
    gs->player.confidantRank[0]++;
    gs->canonDone[5] = 1;
    majuWaktu(&gs->player);
    printf("  %s[EVENT SELESAI] Magang BEM FATISDA tuntas! Raka Confidant -> Lv.%d%s\n",
           clr(ANSI_GREEN), gs->player.confidantRank[0], clr(ANSI_RESET));
}

static void jalankanUasSprint(GameState *gs) {
    cetakDialogVN("Drs. Bambang / Tim Aslab", "Evaluasi Semester 1",
                  "Pekan UAS & Pengumpulan Proyek Akhir Responsi 2! Pastikan program C, Sistem Digital, "
                  "Statistika Probabilitas, dan Kalkulusmu siap menghadapi ujian.");
    gs->player.stats[STAT_KNOWLEDGE] += 5;
    gs->player.stats[STAT_GUTS] += 4;
    gs->nilaiMhs[0][0] = (gs->nilaiMhs[0][0] + 4.0 > 100.0) ? 100.0 : gs->nilaiMhs[0][0] + 4.0;
    gs->nilaiMhs[0][1] = (gs->nilaiMhs[0][1] + 3.0 > 100.0) ? 100.0 : gs->nilaiMhs[0][1] + 3.0;
    gs->canonDone[6] = 1;
    majuWaktu(&gs->player);
    printf("  %s[EVENT SELESAI] Proyek Akhir & UAS Sprint selesai!%s\n",
           clr(ANSI_GREEN), clr(ANSI_RESET));
}

void jalankanCanonEventBerikutnya(GameState *gs) {
    if (gs->mode == MODE_FREEPLAY) {
        printf("\n  [INFO] Anda berada di Freeplay Mode. Anda tetap dapat mencoba simulasi Canon Event:\n");
        printf("  1. PKKMB  2. Learning Labs  3. SPECTRA  4. CONSTELLA  5. Magang BEM  6. UAS Sprint  0. Batal\n");
        int pil = bacaInt("  Pilih simulasi event (0-6): ", 0, 6);
        switch (pil) {
            case 1: jalankanPKKMB(gs); break;
            case 2: jalankanLearningLabs(gs); break;
            case 3: jalankanSpectra(gs); break;
            case 4: jalankanConstella(gs); break;
            case 5: jalankanMagangBem(gs); break;
            case 6: jalankanUasSprint(gs); break;
            default: break;
        }
        return;
    }

    updateCanonPhase(gs);
    switch (gs->phase) {
        case PHASE_PKKMB:
            if (!gs->canonDone[1]) jalankanPKKMB(gs);
            else printf("  [INFO] Event PKKMB sudah selesai. Lanjutkan aktivitas atau tidur di Kost menuju Hari ke-4.\n");
            break;
        case PHASE_LEARNING_LABS:
            if (!gs->canonDone[2]) jalankanLearningLabs(gs);
            else printf("  [INFO] Event Learning Labs sudah selesai. Menuju Hari ke-6 (SPECTRA).\n");
            break;
        case PHASE_SPECTRA:
            if (!gs->canonDone[3]) jalankanSpectra(gs);
            else printf("  [INFO] Event SPECTRA 2026 sudah selesai. Menuju Hari ke-8 (CONSTELLA).\n");
            break;
        case PHASE_CONSTELLA:
            if (!gs->canonDone[4]) jalankanConstella(gs);
            else printf("  [INFO] Event CONSTELLA 2026 sudah selesai. Menuju Hari ke-10 (Magang BEM).\n");
            break;
        case PHASE_MAGANG_BEM:
            if (!gs->canonDone[5]) jalankanMagangBem(gs);
            else printf("  [INFO] Event Magang BEM sudah selesai. Menuju Hari ke-12 (UAS Sprint).\n");
            break;
        case PHASE_UAS_SPRINT:
            if (!gs->canonDone[6]) jalankanUasSprint(gs);
            else printf("  [INFO] Final Sprint UAS sudah selesai! Selesaikan hari ke-14 untuk melihat Ending.\n");
            break;
        case PHASE_TAMAT:
            cekEndingCampaign(gs);
            break;
    }
    updateCanonPhase(gs);
}

void cekEndingCampaign(GameState *gs) {
    double totalBobot = 0.0;
    double ipk;
    int k, doneCount = 0, sumStat = 0;

    if (gs->mode != MODE_CAMPAIGN || gs->campaignEnded) {
        return;
    }
    if (gs->player.hari <= TARGET_HARI_CAMPAIGN && !gs->canonDone[6]) {
        return;
    }

    for (k = 0; k < MAX_MATKUL; k++) {
        totalBobot += bobotNilai(konversiHurufNilai(gs->nilaiMhs[0][k]));
    }
    ipk = totalBobot / MAX_MATKUL;

    for (k = 1; k <= 6; k++) {
        if (gs->canonDone[k]) doneCount++;
    }
    for (k = 0; k < MAX_STATS; k++) {
        sumStat += gs->player.stats[k];
    }

    printf("\n");
    cetakGaris('*', 74);
    printf("  %sEVALUASI AKHIR SEMESTER 1 — ANGKATAN SOURCE 26 FATISDA UNS%s\n",
           clr(ANSI_YELLOW), clr(ANSI_RESET));
    cetakGaris('*', 74);
    printf("  Nama / NIM       : %s (%s)\n", gs->player.nama, gs->player.nim);
    printf("  IPK Akhir        : %.2f\n", ipk);
    printf("  Canon Events     : %d / 6 tuntas\n", doneCount);
    printf("  Total Social Stat: %d\n", sumStat);

    if (ipk >= 3.50 && doneCount >= 5 && sumStat >= 70) {
        printf("  %s>>> TRUE ENDING: 'SOURCE 26 VISIONARY & CUMLAUDE' <<<%s\n",
               clr(ANSI_BCYAN), clr(ANSI_RESET));
        printf("  Kamu menyeimbangkan prestasi akademik FATISDA, advokasi angkatan, dan persahabatan!\n");
    } else if (ipk >= 3.00 && doneCount >= 3) {
        printf("  %s>>> GOOD ENDING: 'SURVIVOR SEMESTER 1 KENTINGAN' <<<%s\n",
               clr(ANSI_GREEN), clr(ANSI_RESET));
        printf("  Semester pertama berhasil dilewati dengan baik bersama teman-teman SOURCE 26!\n");
    } else {
        printf("  %s>>> CRUNCH ENDING: 'PEJUANG DEADLINE LAST-MINUTE' <<<%s\n",
               clr(ANSI_YELLOW), clr(ANSI_RESET));
        printf("  Walaupun sempat keteteran mengejar deadline, kamu tetap bertahan hingga akhir UAS!\n");
    }
    cetakGaris('*', 74);
    gs->campaignEnded = 1;
    gs->mode = MODE_FREEPLAY;
    printf("  [INFO] Campaign selesai! Mode otomatis beralih ke Freeplay agar Anda tetap bebas menjelajah.\n");
}
