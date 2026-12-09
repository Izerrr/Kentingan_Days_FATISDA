#include "kentingan.h"

/* =========================================================================
 * FUNGSI REKURSIF: Total Stok Buku & Quick Sort Ranking IPK
 * ========================================================================= */
int hitungTotalStokBukuRekursif(const BukuNode *node) {
    if (node == NULL) {
        return 0;
    }
    return node->stok + hitungTotalStokBukuRekursif(node->next);
}

static int partisiRanking(double ipk[], int idx[], int low, int high) {
    double pivot = ipk[high];
    int i = low - 1;
    int j;
    for (j = low; j < high; j++) {
        if (ipk[j] >= pivot) {
            i++;
            double tmpIpk = ipk[i]; ipk[i] = ipk[j]; ipk[j] = tmpIpk;
            int tmpIdx = idx[i]; idx[i] = idx[j]; idx[j] = tmpIdx;
        }
    }
    double tmpIpk = ipk[i + 1]; ipk[i + 1] = ipk[high]; ipk[high] = tmpIpk;
    int tmpIdx = idx[i + 1]; idx[i + 1] = idx[high]; idx[high] = tmpIdx;
    return i + 1;
}

void quickSortRankingRekursif(double ipk[], int idx[], int low, int high) {
    if (low < high) {
        int pi = partisiRanking(ipk, idx, low, high);
        quickSortRankingRekursif(ipk, idx, low, pi - 1);
        quickSortRankingRekursif(ipk, idx, pi + 1, high);
    }
}

/* =========================================================================
 * TEMA 3: PERKULIAHAN FATISDA UNS (3 GEDUNG, 4 MATKUL, KHS 2D & RANKING)
 * ========================================================================= */
static void tampilkanKHSdanRanking(const GameState *gs) {
    static const char *namaMatkul[MAX_MATKUL] = {
        "Konsep Pemrograman", "Sistem Digital", "Statistika Probabilitas", "Kalkulus"
    };
    static const int sksMatkul[MAX_MATKUL] = {4, 3, 3, 3};
    double ipk[MAX_MHS_CAP];
    int idx[MAX_MHS_CAP];
    int m, k;

    printf("\n=== KARTU HASIL STUDI (KHS) S1 INFORMATIKA FATISDA UNS ===\n");
    for (m = 0; m < gs->jumlahMhs; m++) {
        double totalBobotSks = 0.0;
        int totalSks = 0;
        printf("\nMahasiswa #%d: %s\n", m + 1, gs->namaMhs[m]);
        printf("  %-25s | %-3s | %-6s | %-5s | %-5s\n", "Mata Kuliah", "SKS", "Angka", "Huruf", "Bobot");
        cetakGaris('-', 58);
        for (k = 0; k < MAX_MATKUL; k++) {
            double nilai = gs->nilaiMhs[m][k];
            const char *huruf = konversiHurufNilai(nilai);
            double b = bobotNilai(huruf);
            totalBobotSks += b * sksMatkul[k];
            totalSks += sksMatkul[k];
            printf("  %-25s | %-3d | %6.2f | %-5s | %5.2f\n",
                   namaMatkul[k], sksMatkul[k], nilai, huruf, b);
        }
        ipk[m] = totalBobotSks / totalSks;
        idx[m] = m;
        printf("  >> IPK Semester (13 SKS): %.2f\n", ipk[m]);
    }

    quickSortRankingRekursif(ipk, idx, 0, gs->jumlahMhs - 1);

    printf("\n=== RANKING MAHASISWA (Quick Sort Rekursif) ===\n");
    for (m = 0; m < gs->jumlahMhs; m++) {
        printf("  Peringkat #%d: %-26s (IPK: %.2f)\n", m + 1, gs->namaMhs[idx[m]], ipk[m]);
    }
}

static int ikutiKuliahGedung(GameState *gs) {
    static const char *gedungNama[3] = {
        "Gedung B FMIPA Lt. 4 (Ruang Kuliah FATISDA)",
        "Sekolah Pascasarjana UNS (Kuliah Teori)",
        "UPT TIK UNS (Lab Praktikum Informatika)"
    };
    int lok, jawab;

    if (!isKampusBuka(gs)) {
        printf("\n  %s[KAMPUS TUTUP]%s Gedung B FMIPA Lt.4, Pascasarjana, dan UPT TIK sedang TUTUP\n",
               clr(ANSI_YELLOW), clr(ANSI_RESET));
        printf("  (Jadwal Kuliah: Senin-Jumat Pagi & Sore; Akhir Pekan & Malam Tutup).\n");
        if (gs->mode == MODE_CAMPAIGN) {
            printf("  Tips: Gunakan Aksi Cepat atau Kost Jebres untuk Belajar Mandiri / Belajar Kelompok!\n");
            return 0;
        }
        if (bacaInt("  [Mode Asisten] Tetap simulasikan kuliah? (1=Ya, 0=Batal): ", 0, 1) == 0) {
            return 0;
        }
    }

    if (gs->mode == MODE_CAMPAIGN && gs->player.sp < 10) {
        printf("  [!] SP tidak cukup (butuh 10 SP). Minum kopi di Tas atau istirahat di Kost!\n");
        return 0;
    }

    printf("\nPilih Lokasi Perkuliahan FATISDA:\n");
    printf("  1. %s\n", gedungNama[0]);
    printf("  2. %s\n", gedungNama[1]);
    printf("  3. %s\n", gedungNama[2]);
    lok = bacaInt("Pilih lokasi (1-3): ", 1, 3) - 1;

    if (lok == LOK_FMIPA_B4) {
        cetakDialogVN("Dosen Konsep Pemrograman", gedungNama[lok],
                      "Kuis cepat: Fungsi mana di C yang wajib dipanggil untuk membebaskan memori hasil malloc()?");
        printf("  1. clear()   2. free()   3. delete()\n");
        jawab = bacaInt("Jawaban Anda (1-3): ", 1, 3);
        if (jawab == 2) {
            printf("  %s[BENAR!] Nilai Konsep Pemrograman +4, Knowledge +4!%s\n", clr(ANSI_GREEN), clr(ANSI_RESET));
            gs->nilaiMhs[0][0] = (gs->nilaiMhs[0][0] + 4.0 > 100.0) ? 100.0 : gs->nilaiMhs[0][0] + 4.0;
            gs->player.stats[STAT_KNOWLEDGE] += 4;
        } else {
            printf("  [KURANG TEPAT] Jawaban yang benar adalah free(). Knowledge +2.\n");
            gs->player.stats[STAT_KNOWLEDGE] += 2;
        }
    } else if (lok == LOK_PASCASARJANA) {
        cetakDialogVN("Dosen Kalkulus & Statistika", gedungNama[lok],
                      "Kuis cepat: Jika probabilitas dua kejadian saling bebas P(A)=0.5 dan P(B)=0.4, berapa P(A n B)?");
        printf("  1. 0.20   2. 0.90   3. 0.10\n");
        jawab = bacaInt("Jawaban Anda (1-3): ", 1, 3);
        if (jawab == 1) {
            printf("  %s[BENAR!] Nilai Statistika +4 & Kalkulus +3, Knowledge +4!%s\n", clr(ANSI_GREEN), clr(ANSI_RESET));
            gs->nilaiMhs[0][2] = (gs->nilaiMhs[0][2] + 4.0 > 100.0) ? 100.0 : gs->nilaiMhs[0][2] + 4.0;
            gs->nilaiMhs[0][3] = (gs->nilaiMhs[0][3] + 3.0 > 100.0) ? 100.0 : gs->nilaiMhs[0][3] + 3.0;
            gs->player.stats[STAT_KNOWLEDGE] += 4;
        } else {
            printf("  [KURANG TEPAT] P(A)*P(B) = 0.20. Knowledge +2.\n");
            gs->player.stats[STAT_KNOWLEDGE] += 2;
        }
    } else {
        cetakDialogVN("Asisten Lab (Raka)", gedungNama[lok],
                      "Praktikum Sistem Digital & C di UPT TIK: Gerbang logika mana yang bernilai 1 hanya jika semua input 1?");
        printf("  1. OR   2. XOR   3. AND\n");
        jawab = bacaInt("Jawaban Anda (1-3): ", 1, 3);
        if (jawab == 3) {
            printf("  %s[BENAR!] Nilai Sistem Digital +4, Proficiency +4!%s\n", clr(ANSI_GREEN), clr(ANSI_RESET));
            gs->nilaiMhs[0][1] = (gs->nilaiMhs[0][1] + 4.0 > 100.0) ? 100.0 : gs->nilaiMhs[0][1] + 4.0;
            gs->player.stats[STAT_PROFICIENCY] += 4;
        } else {
            printf("  [KURANG TEPAT] Jawabannya gerbang AND. Proficiency +2.\n");
            gs->player.stats[STAT_PROFICIENCY] += 2;
        }
        gs->player.confidantRank[0]++;
    }

    if (gs->mode == MODE_CAMPAIGN) {
        gs->player.sp -= 10;
    }
    majuWaktu(&gs->player);
    printf("  [WAKTU] Aktivitas kuliah selesai. Slot waktu bergeser ke: %s (%s).\n",
           namaHari(gs->player.hari), namaSlot(gs->player.slot));
    return 1;
}

void menuUniversitas(GameState *gs) {
    int pilihan;
    cetakDialogVN("Nadia Putri", "Priestess - Informatika 2026",
                  "Portal SIAKAD buka 24 jam, namun kuliah tatap muka hanya Senin-Jumat (Pagi/Sore).");

    do {
        printf("\n--- [LOKASI: PERKULIAHAN S1 INFORMATIKA FATISDA UNS] ---\n");
        printf("1. Tampilkan KHS (4 Matkul) & Ranking Mahasiswa (Quick Sort Rekursif)\n");
        printf("2. Input / Edit Nilai Mata Kuliah Mahasiswa\n");
        printf("3. Tambah Mahasiswa Baru\n");
        printf("4. Hapus Mahasiswa\n");
        printf("5. Ikuti Kuliah & Kuis di Gedung B FMIPA / Pascasarjana / UPT TIK\n");
        printf("6. Cari Mahasiswa Berdasarkan Nama\n");
        printf("0. Kembali ke Peta Kentingan\n");
        pilihan = bacaInt("Pilih aksi (0-6): ", 0, 6);

        switch (pilihan) {
            case 1:
                tampilkanKHSdanRanking(gs);
                break;
            case 2: {
                int m = bacaInt("Pilih nomor mahasiswa (1..jumlah): ", 1, gs->jumlahMhs) - 1;
                int mk = bacaInt("Matkul (1=Konsep Pemrograman, 2=SisDig, 3=StatProb, 4=Kalkulus): ", 1, MAX_MATKUL) - 1;
                double nb = bacaDouble("Masukkan nilai baru (0.0 - 100.0): ", 0.0, 100.0);
                gs->nilaiMhs[m][mk] = nb;
                printf("  [OK] Nilai %s diperbarui -> %.2f (%s)\n", gs->namaMhs[m], nb, konversiHurufNilai(nb));
                break;
            }
            case 3:
                if (gs->jumlahMhs >= MAX_MHS_CAP) {
                    printf("  [!] Kapasitas mahasiswa penuh (%d).\n", MAX_MHS_CAP);
                } else {
                    int idx = gs->jumlahMhs;
                    int k;
                    bacaString("Nama Mahasiswa Baru: ", gs->namaMhs[idx], MAX_STR);
                    for (k = 0; k < MAX_MATKUL; k++) {
                        gs->nilaiMhs[idx][k] = 75.0;
                    }
                    gs->jumlahMhs++;
                    printf("  [OK] Mahasiswa '%s' berhasil ditambahkan dengan nilai awal 75.00.\n", gs->namaMhs[idx]);
                }
                break;
            case 4:
                if (gs->jumlahMhs <= 1) {
                    printf("  [!] Minimal harus tersisa 1 mahasiswa (protagonis).\n");
                } else {
                    int del = bacaInt("Nomor mahasiswa yang dihapus (2..jumlah): ", 2, gs->jumlahMhs) - 1;
                    int i, k;
                    printf("  [OK] Mahasiswa '%s' dihapus.\n", gs->namaMhs[del]);
                    for (i = del; i < gs->jumlahMhs - 1; i++) {
                        strcpy(gs->namaMhs[i], gs->namaMhs[i + 1]);
                        for (k = 0; k < MAX_MATKUL; k++) {
                            gs->nilaiMhs[i][k] = gs->nilaiMhs[i + 1][k];
                        }
                    }
                    gs->jumlahMhs--;
                }
                break;
            case 5:
                if (ikutiKuliahGedung(gs) && gs->mode == MODE_CAMPAIGN) {
                    return; /* 1 slot = 1 kegiatan utama */
                }
                break;
            case 6: {
                char key[MAX_STR];
                int m, ketemu = 0;
                bacaString("Kata kunci nama mahasiswa: ", key, MAX_STR);
                for (m = 0; m < gs->jumlahMhs; m++) {
                    if (strstr(gs->namaMhs[m], key) != NULL) {
                        printf("  #%d %-24s | KP:%.1f | SisDig:%.1f | Stat:%.1f | Kalk:%.1f\n",
                               m + 1, gs->namaMhs[m], gs->nilaiMhs[m][0], gs->nilaiMhs[m][1],
                               gs->nilaiMhs[m][2], gs->nilaiMhs[m][3]);
                        ketemu = 1;
                    }
                }
                if (!ketemu) printf("  [!] Mahasiswa tidak ditemukan.\n");
                break;
            }
            case 0:
                break;
        }
    } while (pilihan != 0);
}

/* =========================================================================
 * TEMA 1: PERPUSTAKAAN PUSAT UNS (SLL Buku + DLL Riwayat)
 * ========================================================================= */
static void tampilkanDaftarBuku(const BukuNode *head) {
    const BukuNode *curr = head;
    printf("\n%-5s | %-34s | %-18s | %-4s\n", "ID", "Judul Buku", "Penulis", "Stok");
    cetakGaris('-', 70);
    if (curr == NULL) {
        printf("  (Katalog kosong)\n");
        return;
    }
    while (curr != NULL) {
        printf("%-5d | %-34s | %-18s | %-4d\n", curr->id, curr->judul, curr->penulis, curr->stok);
        curr = curr->next;
    }
    printf("Total eksemplar buku di katalog (Rekursif): %d\n", hitungTotalStokBukuRekursif(head));
}

static void cariBuku(const BukuNode *head) {
    char keyword[MAX_STR];
    const BukuNode *curr = head;
    int ketemu = 0;
    bacaString("Masukkan kata kunci judul/penulis: ", keyword, MAX_STR);
    while (curr != NULL) {
        if (strstr(curr->judul, keyword) != NULL || strstr(curr->penulis, keyword) != NULL) {
            printf("  [%d] %s - %s (Stok: %d)\n", curr->id, curr->judul, curr->penulis, curr->stok);
            ketemu = 1;
        }
        curr = curr->next;
    }
    if (!ketemu) printf("  [!] Buku tidak ditemukan.\n");
}

static void editBuku(BukuNode *head) {
    int id = bacaInt("ID Buku yang ingin diedit: ", 1, 9999);
    BukuNode *curr = head;
    while (curr != NULL && curr->id != id) curr = curr->next;
    if (curr == NULL) {
        printf("  [!] Buku ID %d tidak ditemukan.\n", id);
        return;
    }
    bacaString("Judul baru: ", curr->judul, MAX_TITLE);
    bacaString("Penulis baru: ", curr->penulis, MAX_STR);
    curr->stok = bacaInt("Stok baru: ", 0, 200);
    printf("  [OK] Data buku ID %d diperbarui.\n", id);
}

static void hapusBuku(BukuNode **head, int id) {
    BukuNode *curr = *head, *prev = NULL;
    while (curr != NULL && curr->id != id) {
        prev = curr;
        curr = curr->next;
    }
    if (curr == NULL) {
        printf("  [!] Buku ID %d tidak ditemukan.\n", id);
        return;
    }
    if (prev == NULL) *head = curr->next;
    else prev->next = curr->next;
    free(curr);
    printf("  [OK] Buku ID %d dihapus.\n", id);
}

static void telusuriRiwayatDLL(const GameState *gs) {
    int arah;
    const RiwayatNode *curr;
    if (gs->riwayatHead == NULL) {
        printf("  (Belum ada riwayat peminjaman)\n");
        return;
    }
    arah = bacaInt("Arah telusur DLL (1 = Maju dari terlama, 2 = Mundur dari terbaru): ", 1, 2);
    printf("\n=== RIWAYAT PEMINJAMAN PERPUSTAKAAN PUSAT UNS (Doubly Linked List) ===\n");
    curr = (arah == 1) ? gs->riwayatHead : gs->riwayatTail;
    while (curr != NULL) {
        printf("  [ID:%d] %-32s | Hari %d -> %s | Denda: Rp%d\n",
               curr->idBuku, curr->judul, curr->hariPinjam,
               (curr->hariKembali == 0) ? "Dipinjam" : "Kembali", curr->denda);
        curr = (arah == 1) ? curr->next : curr->prev;
    }
}

void menuPerpustakaan(GameState *gs) {
    int pilihan;
    if (!isPerpusBuka(gs)) {
        printf("\n  %s[PERPUSTAKAAN TUTUP]%s Jam buka: Senin-Jumat (Pagi & Sore), Sabtu (Pagi saja), Minggu Tutup.\n",
               clr(ANSI_YELLOW), clr(ANSI_RESET));
        if (gs->mode == MODE_CAMPAIGN) {
            printf("  Tips: Untuk belajar di luar jam Perpus, pilih Belajar Mandiri/Kelompok di Aksi Cepat atau Kost!\n");
            return;
        }
        if (bacaInt("  [Mode Asisten] Tetap masuk Perpustakaan? (1=Ya, 0=Kembali): ", 0, 1) == 0) {
            return;
        }
    }
    cetakDialogVN("Petugas Perpus Pusat UNS", "Knowledge Sanctuary",
                  (gs->player.hari % 7 == 6)
                  ? "Selamat datang di layanan terbatas Sabtu Pagi Perpus Pusat UNS!"
                  : "Selamat datang di Perpustakaan Pusat Kentingan. Silakan cari referensi atau baca buku.");

    do {
        printf("\n--- [LOKASI: PERPUSTAKAAN PUSAT UNS] ---\n");
        printf("1. Tampilkan Katalog Buku (Single Linked List)\n");
        printf("2. Tambah Buku Baru\n");
        printf("3. Edit Data Buku\n");
        printf("4. Cari Buku (Judul / Penulis)\n");
        printf("5. Hapus Buku\n");
        printf("6. Pinjam Buku\n");
        printf("7. Kembalikan Buku (+Hitung Denda Keterlambatan)\n");
        printf("8. Lihat Riwayat Peminjaman Maju/Mundur (Doubly Linked List)\n");
        printf("9. Baca Buku di Ruang Tenang (+Social Stat sesuai buku, maju 1 slot)\n");
        printf("0. Kembali ke Peta Kentingan\n");
        pilihan = bacaInt("Pilih aksi (0-9): ", 0, 9);

        switch (pilihan) {
            case 1: tampilkanDaftarBuku(gs->daftarBuku); break;
            case 2: {
                int id = bacaInt("ID Buku (100-9999): ", 100, 9999);
                char jdl[MAX_TITLE], pen[MAX_STR];
                int stok;
                bacaString("Judul Buku: ", jdl, MAX_TITLE);
                bacaString("Penulis: ", pen, MAX_STR);
                stok = bacaInt("Stok: ", 1, 100);
                tambahBukuNode(&gs->daftarBuku, id, jdl, pen, stok, STAT_KNOWLEDGE);
                printf("  [OK] Buku ditambahkan ke katalog.\n");
                break;
            }
            case 3: editBuku(gs->daftarBuku); break;
            case 4: cariBuku(gs->daftarBuku); break;
            case 5: {
                int id = bacaInt("ID Buku dihapus: ", 1, 9999);
                hapusBuku(&gs->daftarBuku, id);
                break;
            }
            case 6: {
                int id = bacaInt("ID Buku dipinjam: ", 1, 9999);
                BukuNode *b = gs->daftarBuku;
                while (b != NULL && b->id != id) b = b->next;
                if (b == NULL) printf("  [!] Buku tidak ditemukan.\n");
                else if (b->stok <= 0) printf("  [!] Stok habis.\n");
                else {
                    b->stok--;
                    tambahRiwayatNode(gs, b->id, b->judul, gs->player.hari, 0, 0);
                    gs->player.stats[STAT_KNOWLEDGE] += 2;
                    majuWaktu(&gs->player);
                    printf("  [OK] Meminjam '%s' (Hari ke-%d, batas 3 hari). Waktu maju 1 slot.\n",
                           b->judul, gs->player.hari);
                    if (gs->mode == MODE_CAMPAIGN) return;
                }
                break;
            }
            case 7: {
                int id = bacaInt("ID Buku dikembalikan: ", 1, 9999);
                RiwayatNode *riw = gs->riwayatTail;
                int ketemu = 0;
                while (riw != NULL) {
                    if (riw->idBuku == id && riw->hariKembali == 0) {
                        int lama = gs->player.hari - riw->hariPinjam;
                        int batas = (gs->player.confidantRank[0] >= 2) ? 4 : 3;
                        int telat = (lama > batas) ? (lama - batas) : 0;
                        int denda = telat * DENDA_PER_HARI;
                        riw->hariKembali = gs->player.hari;
                        riw->denda = denda;
                        BukuNode *b = gs->daftarBuku;
                        while (b != NULL) {
                            if (b->id == id) { b->stok++; break; }
                            b = b->next;
                        }
                        if (denda > 0) {
                            gs->player.yen = (gs->player.yen >= denda) ? gs->player.yen - denda : 0;
                            printf("  [!] Telat %d hari. Denda dibayar: Rp%d\n", telat, denda);
                        } else {
                            printf("  [OK] Dikembalikan tepat waktu! Denda: Rp0\n");
                        }
                        ketemu = 1;
                        break;
                    }
                    riw = riw->prev;
                }
                if (!ketemu) printf("  [!] Tidak ada peminjaman aktif untuk ID %d.\n", id);
                break;
            }
            case 8: telusuriRiwayatDLL(gs); break;
            case 9: {
                tampilkanDaftarBuku(gs->daftarBuku);
                int id = bacaInt("Pilih ID buku yang ingin dibaca: ", 1, 9999);
                BukuNode *b = gs->daftarBuku;
                while (b != NULL && b->id != id) b = b->next;
                if (b == NULL) {
                    printf("  [!] Buku tidak ditemukan.\n");
                } else {
                    gs->player.stats[b->statBonus] += 4;
                    majuWaktu(&gs->player);
                    printf("  [OK] Membaca '%s' menaikkan stat terkait (+4)! Slot waktu maju.\n", b->judul);
                    if (gs->mode == MODE_CAMPAIGN) return;
                }
                break;
            }
            case 0: break;
        }
    } while (pilihan != 0);
}

/* =========================================================================
 * TEMA 4: KLINIK PRATAMA UNS (SLL Prioritas + CLL Dokter + DLL Riwayat)
 * ========================================================================= */
void menuKlinik(GameState *gs) {
    int pilihan;
    cetakDialogVN("dr. Sari Wulandari", "Death - Klinik Pratama UNS",
                  "Jangan terlalu memaksakan diri mengejar deadline praktikum. Cek antrean atau berobat?");

    do {
        printf("\n--- [LOKASI: KLINIK PRATAMA UNS] ---\n");
        if (gs->dokterAktif != NULL) {
            printf("  Dokter Jaga Saat Ini (Circular LL): %s (%s)\n",
                   gs->dokterAktif->nama, gs->dokterAktif->poli);
        }
        printf("1. Tampilkan Antrean Pasien (Single Linked List Prioritas)\n");
        printf("2. Daftarkan Pasien Baru (Reguler / Prioritas Darurat)\n");
        printf("3. Panggil & Layani Antrean Berikutnya (Simpan ke Riwayat + Rotasi Dokter)\n");
        printf("4. Putar Jadwal Dokter Jaga (Circular Linked List)\n");
        printf("5. Lihat Riwayat Pasien Dilayani Maju/Mundur (Doubly Linked List)\n");
        printf("6. Berobat untuk Diri Sendiri (Pulihkan HP & SP Penuh)\n");
        printf("0. Kembali ke Peta Kentingan\n");
        pilihan = bacaInt("Pilih aksi (0-6): ", 0, 6);

        switch (pilihan) {
            case 1: {
                const PasienNode *curr = gs->antreanHead;
                printf("\n=== ANTREAN PASIEN KLINIK PRATAMA UNS ===\n");
                if (curr == NULL) printf("  (Antrean kosong)\n");
                while (curr != NULL) {
                    printf("  #%-2d | %-22s | %-24s | [%s]\n",
                           curr->noAntrean, curr->nama, curr->keluhan,
                           curr->prioritas ? "PRIORITAS/DARURAT" : "Reguler");
                    curr = curr->next;
                }
                break;
            }
            case 2: {
                char nm[MAX_STR], kel[MAX_STR];
                int prio;
                bacaString("Nama Pasien: ", nm, MAX_STR);
                bacaString("Keluhan: ", kel, MAX_STR);
                prio = bacaInt("Status Prioritas (1 = Darurat/Lansia, 0 = Reguler): ", 0, 1);
                tambahAntreanNode(&gs->antreanHead, gs->nextNoAntrean++, nm, kel, prio);
                printf("  [OK] Pasien didaftarkan.\n");
                break;
            }
            case 3:
                if (gs->antreanHead == NULL) {
                    printf("  [!] Antrean kosong.\n");
                } else {
                    PasienNode *p = gs->antreanHead;
                    gs->antreanHead = p->next;
                    const char *namaDokter = (gs->dokterAktif != NULL) ? gs->dokterAktif->nama : "Dokter Jaga";
                    printf("  [PANGGIL] #%d %s (%s) ditangani oleh %s.\n",
                           p->noAntrean, p->nama, p->keluhan, namaDokter);
                    tambahRiwayatPasien(gs, p->noAntrean, p->nama, p->keluhan, namaDokter);
                    free(p);
                    if (gs->dokterAktif != NULL) {
                        gs->dokterAktif = gs->dokterAktif->next; /* Rotasi circular dokter */
                    }
                    gs->player.stats[STAT_KINDNESS] += 2;
                    majuWaktu(&gs->player);
                    printf("  [WAKTU] Pelayanan selesai. Slot waktu bergeser.\n");
                    if (gs->mode == MODE_CAMPAIGN) return;
                }
                break;
            case 4:
                if (gs->dokterAktif != NULL) {
                    gs->dokterAktif = gs->dokterAktif->next;
                    printf("  [ROTASI] Shift berganti ke: %s (%s)\n",
                           gs->dokterAktif->nama, gs->dokterAktif->poli);
                }
                break;
            case 5: {
                if (gs->riwayatPasienHead == NULL) {
                    printf("  (Belum ada riwayat pelayanan pasien)\n");
                } else {
                    int arah = bacaInt("Telusur DLL (1 = Maju, 2 = Mundur): ", 1, 2);
                    const RiwayatPasienNode *curr = (arah == 1) ? gs->riwayatPasienHead : gs->riwayatPasienTail;
                    printf("\n=== RIWAYAT PASIEN DILAYANI ===\n");
                    while (curr != NULL) {
                        printf("  #%-2d | %-20s | %-20s | Oleh: %s\n",
                               curr->noAntrean, curr->nama, curr->keluhan, curr->dokter);
                        curr = (arah == 1) ? curr->next : curr->prev;
                    }
                }
                break;
            }
            case 6: {
                int biaya = (gs->player.confidantRank[3] >= 2) ? 10000 : 15000;
                if (gs->player.yen < biaya) {
                    printf("  [!] Saldo tidak cukup (butuh Rp%d).\n", biaya);
                } else {
                    gs->player.yen -= biaya;
                    gs->player.hp = gs->player.maxHp;
                    gs->player.sp = gs->player.maxSp;
                    gs->player.confidantRank[3]++;
                    majuWaktu(&gs->player);
                    printf("  [OK] Biaya Rp%d. HP & SP kembali penuh! (dr. Sari Rank -> %d)\n",
                           biaya, gs->player.confidantRank[3]);
                    if (gs->mode == MODE_CAMPAIGN) return;
                }
                break;
            }
            case 0: break;
        }
    } while (pilihan != 0);
}
