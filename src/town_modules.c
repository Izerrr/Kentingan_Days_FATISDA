#include "kentingan.h"

/* =========================================================================
 * FUNGSI REKURSIF PADA TOWN MODULES
 * ========================================================================= */
int hitungTotalKeranjangRekursif(const CartNode *node) {
    if (node == NULL) return 0;
    return (node->harga * node->qty) + hitungTotalKeranjangRekursif(node->next);
}

int cariKursiBerdampinganRekursif(char denah[STUDIO_ROWS][STUDIO_COLS], int r, int c, int butuh, int *outRow, int *outCol) {
    int i, ok;
    if (r >= STUDIO_ROWS) return 0;
    if (c + butuh > STUDIO_COLS) {
        return cariKursiBerdampinganRekursif(denah, r + 1, 0, butuh, outRow, outCol);
    }
    ok = 1;
    for (i = 0; i < butuh; i++) {
        if (denah[r][c + i] != 'O') {
            ok = 0;
            break;
        }
    }
    if (ok) {
        *outRow = r;
        *outCol = c;
        return 1;
    }
    return cariKursiBerdampinganRekursif(denah, r, c + 1, butuh, outRow, outCol);
}

int hitungTotalDurasiRekursif(const LaguNode *node, const LaguNode *head, int isFirst) {
    if (node == NULL) return 0;
    if (!isFirst && node == head) return 0;
    return node->durasiDetik + hitungTotalDurasiRekursif(node->next, head, 0);
}

void floodFillArcade(GameState *gs, int r, int c, int *selTerbuka) {
    int dr, dc;
    if (r < 0 || r >= GRID_SIZE || c < 0 || c >= GRID_SIZE) return;
    if (gs->terbuka[r][c] || gs->papanBom[r][c] == -1) return;
    gs->terbuka[r][c] = 1;
    (*selTerbuka)++;

    if (gs->papanBom[r][c] == 0) {
        for (dr = -1; dr <= 1; dr++) {
            for (dc = -1; dc <= 1; dc++) {
                if (dr != 0 || dc != 0) {
                    floodFillArcade(gs, r + dr, c + dc, selTerbuka);
                }
            }
        }
    }
}

/* =========================================================================
 * TEMA 2: MINIMARKET NGORESAN (Kasir SLL + Rekursi + Rekap 2D + Tas)
 * ========================================================================= */
static void tambahKeKeranjang(CartNode **cartHead, const Produk *p, int qty) {
    CartNode *baru = (CartNode *)malloc(sizeof(CartNode));
    if (baru == NULL) return;
    baru->idProduk = p->id;
    strcpy(baru->nama, p->nama);
    baru->harga = p->harga;
    baru->qty = qty;
    baru->next = *cartHead;
    *cartHead = baru;
}

static void bebaskanKeranjang(CartNode *head) {
    while (head != NULL) {
        CartNode *nx = head->next;
        free(head);
        head = nx;
    }
}

void menuMinimarket(GameState *gs) {
    int pilihan;
    cetakDialogVN("Penjaga Minimarket Ngoresan", "Temperance - Part-Time",
                  "Selamat datang di Minimarket Ngoresan! Barang yang kamu beli akan masuk ke Tas Pemain.");

    do {
        printf("\n--- [LOKASI: MINIMARKET NGORESAN] ---\n");
        printf("1. Lihat Katalog Produk & Stok\n");
        printf("2. Belanja & Checkout ke Tas (Keranjang SLL + Rekursi Total + Struk)\n");
        printf("3. Kerja Paruh Waktu Kasir (+Rp30000, +Proficiency, maju 1 slot)\n");
        printf("4. Rekap Penjualan Harian x Produk (Array 2D)\n");
        printf("0. Kembali ke Peta Kentingan\n");
        pilihan = bacaInt("Pilih aksi (0-4): ", 0, 4);

        switch (pilihan) {
            case 1: {
                int i;
                printf("\n%-3s | %-28s | %-10s | %-4s | %-14s\n", "ID", "Nama Produk", "Harga", "Stok", "Efek");
                cetakGaris('-', 68);
                for (i = 0; i < MAX_PRODUK; i++) {
                    printf("%-3d | %-28s | Rp%-8d | %-4d | %s\n",
                           gs->katalog[i].id, gs->katalog[i].nama, gs->katalog[i].harga,
                           gs->katalog[i].stok,
                           gs->katalog[i].isGift ? "Hadiah" : "Pulih HP/SP");
                }
                break;
            }
            case 2: {
                CartNode *cart = NULL;
                int idProd, qty, subtotal, diskon = 0, totalAkhir;
                while (1) {
                    idProd = bacaInt("Masukkan ID Produk (1-6, 0=Checkout): ", 0, MAX_PRODUK);
                    if (idProd == 0) break;
                    Produk *p = &gs->katalog[idProd - 1];
                    if (p->stok <= 0) {
                        printf("  [!] Stok %s habis!\n", p->nama);
                        continue;
                    }
                    qty = bacaInt("Jumlah beli: ", 1, p->stok);
                    p->stok -= qty;
                    tambahKeKeranjang(&cart, p, qty);
                    printf("  [+] %s x%d masuk keranjang.\n", p->nama, qty);
                }
                if (cart != NULL) {
                    int hariIdx = (gs->player.hari - 1) % MAX_HARI_REKAP;
                    subtotal = hitungTotalKeranjangRekursif(cart);
                    if (subtotal >= 50000) diskon = subtotal / 10;
                    totalAkhir = subtotal - diskon;

                    printf("\n=== STRUK BELANJA MINIMARKET NGORESAN ===\n");
                    const CartNode *c = cart;
                    while (c != NULL) {
                        printf("  %-26s x%-2d = Rp%d\n", c->nama, c->qty, c->harga * c->qty);
                        c = c->next;
                    }
                    cetakGaris('-', 46);
                    printf("  Subtotal  : Rp%d\n", subtotal);
                    printf("  Diskon 10%%: Rp%d\n", diskon);
                    printf("  Total     : Rp%d\n", totalAkhir);

                    if (gs->player.yen >= totalAkhir) {
                        int bayar = bacaInt("Masukkan uang tunai (atau masukkan pas): ", totalAkhir, 10000000);
                        int kembalian = bayar - totalAkhir;
                        gs->player.yen -= totalAkhir;
                        const CartNode *it = cart;
                        while (it != NULL) {
                            const Produk *ref = &gs->katalog[it->idProduk - 1];
                            tambahItemTas(&gs->tasHead, it->idProduk, it->nama, it->qty,
                                          ref->pulihHp, ref->pulihSp, ref->isGift);
                            gs->rekapPenjualan[hariIdx][it->idProduk - 1] += it->qty;
                            it = it->next;
                        }
                        printf("  [OK] Kembalian: Rp%d | Sisa Saldo: Rp%d. Item masuk ke Tas!\n",
                               kembalian, gs->player.yen);
                        majuWaktu(&gs->player);
                    } else {
                        /* Kembalikan stok jika saldo kurang */
                        const CartNode *it = cart;
                        while (it != NULL) {
                            gs->katalog[it->idProduk - 1].stok += it->qty;
                            it = it->next;
                        }
                        printf("  [!] Saldo Anda (Rp%d) tidak mencukupi. Transaksi dibatalkan.\n", gs->player.yen);
                    }
                    bebaskanKeranjang(cart);
                }
                break;
            }
            case 3:
                gs->player.yen += 30000;
                gs->player.stats[STAT_PROFICIENCY] += 3;
                majuWaktu(&gs->player);
                printf("  [OK] Shift kasir selesai! +Rp30000, Proficiency +3. Waktu maju 1 slot.\n");
                if (gs->mode == MODE_CAMPAIGN) return;
                break;
            case 4: {
                int h = (gs->player.hari - 1) % MAX_HARI_REKAP;
                int p;
                printf("\n=== REKAP PENJUALAN HARI KE-%d (Array 2D) ===\n", gs->player.hari);
                for (p = 0; p < MAX_PRODUK; p++) {
                    printf("  %-28s : %d terjual\n", gs->katalog[p].nama, gs->rekapPenjualan[h][p]);
                }
                break;
            }
            case 0: break;
        }
    } while (pilihan != 0);
}

/* =========================================================================
 * TEMA 7: TAS PEMAIN & GUDANG LOGISTIK (Nested Struct + Stok Menipis)
 * ========================================================================= */
void menuTasDanGudang(GameState *gs) {
    int pilihan;
    do {
        printf("\n--- [LOKASI: TAS PEMAIN & GUDANG LOGISTIK KOPERASI] ---\n");
        printf("1. Lihat Isi Tas Pemain & Gunakan Item / Berikan Hadiah Confidant\n");
        printf("2. Laporan Gudang Koperasi (Nested Struct Barang + Supplier)\n");
        printf("3. Catat Barang Masuk / Keluar Gudang (Pointer Update)\n");
        printf("0. Kembali ke Peta Kentingan\n");
        pilihan = bacaInt("Pilih aksi (0-3): ", 0, 3);

        switch (pilihan) {
            case 1: {
                InvNode *curr = gs->tasHead;
                int no = 1;
                printf("\n=== ISI TAS PEMAIN (Single Linked List) ===\n");
                if (curr == NULL) {
                    printf("  (Tas kosong. Belanja dulu di Minimarket Ngoresan!)\n");
                    break;
                }
                while (curr != NULL) {
                    printf("  [%d] %-28s x%d  (%s)\n", no++, curr->nama, curr->qty,
                           curr->isGift ? "Hadiah Confidant" : "Item Konsumsi");
                    curr = curr->next;
                }
                int pilihIdx = bacaInt("Pilih nomor item untuk dipakai/diberikan (0=Batal): ", 0, no - 1);
                if (pilihIdx > 0) {
                    InvNode *target = gs->tasHead, *prev = NULL;
                    int idx = 1;
                    while (target != NULL && idx < pilihIdx) {
                        prev = target;
                        target = target->next;
                        idx++;
                    }
                    if (target != NULL) {
                        if (target->isGift) {
                            int c = bacaInt("Berikan ke siapa? (1=Raka, 2=Nadia, 3=Vio, 4=dr. Sari): ", 1, 4) - 1;
                            gs->player.confidantRank[c]++;
                            gs->player.stats[STAT_KINDNESS] += 3;
                            printf("  [HADIAH] Kamu memberikan %s! Confidant Rank -> Lv.%d (Kindness +3)\n",
                                   target->nama, gs->player.confidantRank[c]);
                        } else {
                            gs->player.hp = (gs->player.hp + target->pulihHp > gs->player.maxHp)
                                            ? gs->player.maxHp : gs->player.hp + target->pulihHp;
                            gs->player.sp = (gs->player.sp + target->pulihSp > gs->player.maxSp)
                                            ? gs->player.maxSp : gs->player.sp + target->pulihSp;
                            printf("  [PAKAI] %s digunakan! HP +%d, SP +%d.\n",
                                   target->nama, target->pulihHp, target->pulihSp);
                        }
                        target->qty--;
                        if (target->qty <= 0) {
                            if (prev == NULL) gs->tasHead = target->next;
                            else prev->next = target->next;
                            free(target);
                        }
                    }
                }
                break;
            }
            case 2: {
                int i;
                printf("\n=== LAPORAN GUDANG LOGISTIK (Nested Struct) ===\n");
                for (i = 0; i < MAX_KATEGORI_INV; i++) {
                    const BarangInv *b = &gs->gudang[i];
                    printf("  [%d] %-24s | Kat: %-8s | Stok: %2d | Supplier: %s (%s) %s\n",
                           b->id, b->nama, b->kategori, b->stokGudang,
                           b->pemasok.namaSupplier, b->pemasok.kontak,
                           (b->stokGudang <= b->minStok) ? "[PERINGATAN: STOK MENIPIS!]" : "");
                }
                break;
            }
            case 3: {
                int id = bacaInt("Pilih ID Barang Gudang (1-3): ", 1, MAX_KATEGORI_INV) - 1;
                int jenis = bacaInt("1=Barang Masuk (+), 2=Barang Keluar (-): ", 1, 2);
                int jml = bacaInt("Jumlah unit: ", 1, 100);
                BarangInv *ptr = &gs->gudang[id]; /* Pointer ke struct */
                if (jenis == 1) {
                    ptr->stokGudang += jml;
                    printf("  [OK] Stok %s sekarang: %d\n", ptr->nama, ptr->stokGudang);
                } else {
                    if (ptr->stokGudang < jml) {
                        printf("  [!] Stok tidak mencukupi.\n");
                    } else {
                        ptr->stokGudang -= jml;
                        printf("  [OK] Stok %s sekarang: %d\n", ptr->nama, ptr->stokGudang);
                    }
                }
                break;
            }
            case 0: break;
        }
    } while (pilihan != 0);
}

/* =========================================================================
 * TEMA 5: VELVET CINEMA (Multi-Film, Denah Kursi 2D, Rekursi, Confidant)
 * ========================================================================= */
static void tampilkanDenahKursi(char denah[STUDIO_ROWS][STUDIO_COLS], const char *judulFilm) {
    int r, c;
    printf("\n   Film: %s\n", judulFilm);
    printf("          [ LAYAR VELVET CINEMA ]\n");
    printf("     ");
    for (c = 0; c < STUDIO_COLS; c++) printf(" %d  ", c + 1);
    printf("\n");
    for (r = 0; r < STUDIO_ROWS; r++) {
        printf("  %c  ", 'A' + r);
        for (c = 0; c < STUDIO_COLS; c++) {
            printf("[%c] ", denah[r][c]);
        }
        printf("\n");
    }
    printf("  Keterangan: [O] Kosong, [X] Terisi\n");
}

void menuBioskop(GameState *gs) {
    static const char *filmList[MAX_FILM] = {
        "Persona: Awakening in Solo (13:00)",
        "The Imitation Game: Alan Turing (16:30)",
        "Code, Compile, Conquer! Documentary (19:30)"
    };
    int pilihan, filmIdx = 0;
    int isWeekend = (gs->player.hari % 7 == 6 || gs->player.hari % 7 == 0);

    cetakDialogVN("Petugas Velvet Cinema", "Solo Paragon XXI",
                  isWeekend ? "Akhir pekan tiba! Tarif Reguler Rp45000, VIP Rp65000."
                            : "Hari kerja! Tarif Reguler Rp35000, VIP Rp65000.");

    do {
        printf("\n--- [LOKASI: VELVET CINEMA - %s] ---\n", filmList[filmIdx]);
        printf("1. Ganti Film & Jadwal Tayang\n");
        printf("2. Tampilkan Denah Kursi Studio (Array 2D + Nested Loop)\n");
        printf("3. Pesan Kursi & Nonton (+Charm, Opsional Ajak Confidant)\n");
        printf("4. Cari Kursi Kosong Berdampingan Otomatis (Rekursi)\n");
        printf("5. Batalkan Reservasi Kursi\n");
        printf("0. Kembali ke Peta Kentingan\n");
        pilihan = bacaInt("Pilih aksi (0-5): ", 0, 5);

        switch (pilihan) {
            case 1:
                printf("  1. %s\n  2. %s\n  3. %s\n", filmList[0], filmList[1], filmList[2]);
                filmIdx = bacaInt("Pilih film (1-3): ", 1, MAX_FILM) - 1;
                break;
            case 2:
                tampilkanDenahKursi(gs->denahKursi[filmIdx], filmList[filmIdx]);
                break;
            case 3: {
                int r, c, tipe, harga, ajak;
                tampilkanDenahKursi(gs->denahKursi[filmIdx], filmList[filmIdx]);
                r = bacaInt("Baris (1=A .. 5=E): ", 1, STUDIO_ROWS) - 1;
                c = bacaInt("Kolom (1..6): ", 1, STUDIO_COLS) - 1;
                if (gs->denahKursi[filmIdx][r][c] == 'X') {
                    printf("  [!] Kursi %c%d sudah terisi!\n", 'A' + r, c + 1);
                } else {
                    tipe = bacaInt("Kelas (1=Reguler/Weekend, 2=VIP Rp65000): ", 1, 2);
                    harga = (tipe == 2) ? HARGA_VIP : (isWeekend ? HARGA_WEEKEND : HARGA_REGULER);
                    if (gs->player.yen < harga) {
                        printf("  [!] Saldo kurang (butuh Rp%d).\n", harga);
                    } else {
                        gs->player.yen -= harga;
                        gs->denahKursi[filmIdx][r][c] = 'X';
                        gs->player.stats[STAT_CHARM] += 4;
                        ajak = bacaInt("Ajak Confidant nonton? (0=Sendiri, 1=Raka, 2=Nadia, 3=Vio): ", 0, 3);
                        if (ajak > 0) {
                            gs->player.confidantRank[ajak - 1]++;
                            printf("  [BOND] Menonton bersama meningkatkan Confidant Rank!\n");
                        }
                        majuWaktu(&gs->player);
                        printf("  [OK] Kursi %c%d dipesan (Rp%d). Charm +4! Waktu maju 1 slot.\n", 'A' + r, c + 1, harga);
                        if (gs->mode == MODE_CAMPAIGN) return;
                    }
                }
                break;
            }
            case 4: {
                int butuh = bacaInt("Jumlah kursi berdampingan dicari (1-6): ", 1, STUDIO_COLS);
                int outR = 0, outC = 0;
                if (cariKursiBerdampinganRekursif(gs->denahKursi[filmIdx], 0, 0, butuh, &outR, &outC)) {
                    printf("  [KETEMU] %d kursi kosong bersebelahan di Baris %c, Kolom %d-%d!\n",
                           butuh, 'A' + outR, outC + 1, outC + butuh);
                } else {
                    printf("  [!] Tidak ada %d kursi kosong bersebelahan.\n", butuh);
                }
                break;
            }
            case 5: {
                int r = bacaInt("Baris dibatalkan (1-5): ", 1, STUDIO_ROWS) - 1;
                int c = bacaInt("Kolom dibatalkan (1-6): ", 1, STUDIO_COLS) - 1;
                if (gs->denahKursi[filmIdx][r][c] == 'X') {
                    gs->denahKursi[filmIdx][r][c] = 'O';
                    printf("  [OK] Kursi %c%d dibatalkan.\n", 'A' + r, c + 1);
                } else {
                    printf("  [!] Kursi sudah kosong.\n");
                }
                break;
            }
            case 0: break;
        }
    } while (pilihan != 0);
}

/* =========================================================================
 * TEMA 6: KOST JEBRES & PLAYLIST MUSIK (Circular DLL + Sort + Shuffle)
 * ========================================================================= */
static void tampilkanPlaylist(const GameState *gs) {
    const LaguNode *curr = gs->playlistHead;
    printf("\n=== PLAYLIST KOST JEBRES (Repeat All: %s) ===\n", gs->repeatAll ? "ON" : "OFF");
    if (curr == NULL) {
        printf("  (Playlist kosong)\n");
        return;
    }
    do {
        printf("  %s [%d] %-24s - %-18s (%d dtk)\n",
               (curr == gs->laguAktif) ? ">>" : "  ",
               curr->id, curr->judul, curr->artis, curr->durasiDetik);
        curr = curr->next;
    } while (curr != gs->playlistHead);
    printf("  Total durasi playlist (Rekursif): %d detik\n",
           hitungTotalDurasiRekursif(gs->playlistHead, gs->playlistHead, 1));
}

static void urutkanPlaylist(GameState *gs, int byDurasi) {
    LaguNode *i, *j;
    if (gs->playlistHead == NULL || gs->playlistHead->next == gs->playlistHead) return;

    i = gs->playlistHead;
    do {
        j = i->next;
        while (j != gs->playlistHead) {
            int tukar = byDurasi ? (i->durasiDetik > j->durasiDetik)
                                 : (strcmp(i->judul, j->judul) > 0);
            if (tukar) {
                int tid = i->id; i->id = j->id; j->id = tid;
                int tdur = i->durasiDetik; i->durasiDetik = j->durasiDetik; j->durasiDetik = tdur;
                char tj[MAX_TITLE], ta[MAX_STR];
                strcpy(tj, i->judul); strcpy(i->judul, j->judul); strcpy(j->judul, tj);
                strcpy(ta, i->artis); strcpy(i->artis, j->artis); strcpy(j->artis, ta);
            }
            j = j->next;
        }
        i = i->next;
    } while (i->next != gs->playlistHead);
    printf("  [OK] Playlist berhasil diurutkan berdasarkan %s!\n", byDurasi ? "durasi" : "judul");
}

static void hapusLagu(GameState *gs, int id) {
    LaguNode *curr = gs->playlistHead;
    if (curr == NULL) {
        printf("  [!] Playlist kosong.\n");
        return;
    }
    do {
        if (curr->id == id) {
            if (curr->next == curr) {
                gs->playlistHead = NULL;
                gs->laguAktif = NULL;
            } else {
                curr->prev->next = curr->next;
                curr->next->prev = curr->prev;
                if (gs->playlistHead == curr) gs->playlistHead = curr->next;
                if (gs->laguAktif == curr) gs->laguAktif = curr->next;
            }
            free(curr);
            printf("  [OK] Lagu ID %d dihapus dari playlist.\n", id);
            return;
        }
        curr = curr->next;
    } while (curr != gs->playlistHead);
    printf("  [!] Lagu ID %d tidak ditemukan.\n", id);
}

void belajarMandiriDiKost(GameState *gs) {
    if (gs->mode == MODE_CAMPAIGN && gs->player.sp < 10) {
        printf("  [!] SP tidak cukup (butuh 10 SP). Istirahat / Tidur dulu di Kost!\n");
        return;
    }
    if (gs->mode == MODE_CAMPAIGN) gs->player.sp -= 10;
    gs->player.stats[STAT_KNOWLEDGE] += 3;
    gs->player.stats[STAT_PROFICIENCY] += 2;
    gs->nilaiMhs[0][0] = (gs->nilaiMhs[0][0] + 1.5 > 100.0) ? 100.0 : gs->nilaiMhs[0][0] + 1.5;
    majuWaktu(&gs->player);
    cetakDialogVN("Narator", "Belajar Mandiri di Kost Jebres",
                  "Kamu mengulas catatan Konsep Pemrograman & Kalkulus sambil menyeduh kopi.");
    printf("  [OK] Knowledge +3, Proficiency +2! Waktu maju ke: %s (%s).\n",
           namaHari(gs->player.hari), namaSlot(gs->player.slot));
}

void belajarKelompokTeman(GameState *gs) {
    int teman;
    if (gs->mode == MODE_CAMPAIGN && gs->player.sp < 10) {
        printf("  [!] SP tidak cukup (butuh 10 SP). Istirahat dulu di Kost!\n");
        return;
    }
    printf("  Pilih teman belajar kelompok (Tersedia kapan saja termasuk Sabtu/Minggu):\n");
    printf("  1. Nadia Putri (Bahasan: Konsep Pemrograman & Statistika)\n");
    printf("  2. Raka Mahendra (Bahasan: Sistem Digital & Kalkulus)\n");
    teman = bacaInt("  Pilih teman (1-2): ", 1, 2);

    if (gs->mode == MODE_CAMPAIGN) gs->player.sp -= 10;
    gs->player.stats[STAT_KNOWLEDGE] += 4;
    gs->player.stats[STAT_CHARM] += 2;
    if (teman == 1) {
        gs->player.confidantRank[1]++;
        gs->nilaiMhs[0][2] = (gs->nilaiMhs[0][2] + 2.0 > 100.0) ? 100.0 : gs->nilaiMhs[0][2] + 2.0;
        cetakDialogVN("Nadia Putri", "Belajar Kelompok",
                      "Diskusi bareng bikin materi Statistika & C jauh lebih gampang dipahami!");
    } else {
        gs->player.confidantRank[0]++;
        gs->nilaiMhs[0][1] = (gs->nilaiMhs[0][1] + 2.0 > 100.0) ? 100.0 : gs->nilaiMhs[0][1] + 2.0;
        cetakDialogVN("Raka Mahendra", "Belajar Kelompok",
                      "Mantap! Pemahamanmu tentang Sistem Digital dan pointer makin tajam.");
    }
    majuWaktu(&gs->player);
    printf("  [OK] Knowledge +4, Charm +2, Confidant Rank naik! Waktu maju 1 slot.\n");
}

void menuKamarKost(GameState *gs) {
    int pilihan;
    do {
        printf("\n--- [LOKASI: KOST JEBRES & PEMUTAR MUSIK] ---\n");
        if (gs->laguAktif != NULL) {
            printf("  Now Playing: \"%s\" - %s\n", gs->laguAktif->judul, gs->laguAktif->artis);
        }
        printf("  [Musik]   1. Playlist & Durasi (Rekursif) | 2. Next | 3. Prev | 4. Shuffle\n");
        printf("            5. Tambah | 6. Hapus | 7. Cari | 8. Sort | 9. Repeat All\n");
        printf("  [Kost]   10. Tidur (+HP/SP Penuh, Ganti Hari)\n");
        printf("           11. Belajar Mandiri (+Knowledge, +1 Slot)\n");
        printf("           12. Belajar Kelompok Bersama Teman (+Knowledge, +Bond, +1 Slot)\n");
        printf("  0. Kembali ke Peta Kentingan\n");
        pilihan = bacaInt("Pilih aksi (0-12): ", 0, 12);

        switch (pilihan) {
            case 1: tampilkanPlaylist(gs); break;
            case 2:
                if (gs->laguAktif) {
                    gs->laguAktif = gs->laguAktif->next;
                    printf("  [>>] Memutar: %s\n", gs->laguAktif->judul);
                }
                break;
            case 3:
                if (gs->laguAktif) {
                    gs->laguAktif = gs->laguAktif->prev;
                    printf("  [<<] Memutar: %s\n", gs->laguAktif->judul);
                }
                break;
            case 4:
                if (gs->laguAktif) {
                    int steps = (rand() % 5) + 1;
                    while (steps-- > 0) gs->laguAktif = gs->laguAktif->next;
                    printf("  [SHUFFLE] Memutar acak: %s\n", gs->laguAktif->judul);
                }
                break;
            case 5: {
                int id = bacaInt("ID Lagu: ", 1, 999);
                char jdl[MAX_TITLE], art[MAX_STR];
                int dur;
                bacaString("Judul Lagu: ", jdl, MAX_TITLE);
                bacaString("Artis: ", art, MAX_STR);
                dur = bacaInt("Durasi (detik): ", 10, 1200);
                tambahLaguNode(gs, id, jdl, art, dur);
                printf("  [OK] Lagu ditambahkan.\n");
                break;
            }
            case 6: {
                int id = bacaInt("ID Lagu yang dihapus: ", 1, 999);
                hapusLagu(gs, id);
                break;
            }
            case 7: {
                char key[MAX_STR];
                const LaguNode *curr = gs->playlistHead;
                int ketemu = 0;
                bacaString("Kata kunci judul/artis: ", key, MAX_STR);
                if (curr != NULL) {
                    do {
                        if (strstr(curr->judul, key) || strstr(curr->artis, key)) {
                            printf("  [%d] %s - %s (%d dtk)\n", curr->id, curr->judul, curr->artis, curr->durasiDetik);
                            ketemu = 1;
                        }
                        curr = curr->next;
                    } while (curr != gs->playlistHead);
                }
                if (!ketemu) printf("  [!] Lagu tidak ditemukan.\n");
                break;
            }
            case 8: {
                int mode = bacaInt("Urutkan berdasarkan (1=Judul, 2=Durasi): ", 1, 2);
                urutkanPlaylist(gs, mode == 2);
                break;
            }
            case 9:
                gs->repeatAll = !gs->repeatAll;
                printf("  [OK] Repeat All: %s\n", gs->repeatAll ? "ON" : "OFF");
                break;
            case 10:
                gs->player.hp = gs->player.maxHp;
                gs->player.sp = gs->player.maxSp;
                gs->player.hari++;
                gs->player.slot = SLOT_PAGI;
                gs->player.cuaca = (Cuaca)((gs->player.hari * 3 + 1) % 3);
                updateCanonPhase(gs);
                cetakDialogVN("Narator", "Kost Jebres",
                              "Kamu tidur nyenyak ditemani musik. Pagi baru di Kentingan dimulai!");
                cekEndingCampaign(gs);
                break;
            case 11:
                belajarMandiriDiKost(gs);
                if (gs->mode == MODE_CAMPAIGN) return;
                break;
            case 12:
                belajarKelompokTeman(gs);
                if (gs->mode == MODE_CAMPAIGN) return;
                break;
            case 0: break;
        }
    } while (pilihan != 0);
}

/* =========================================================================
 * TEMA 8: COGNITIVE PALACE / ARCADE (Minesweeper + Undo DLL & Tic-Tac-Toe)
 * ========================================================================= */
static void siapkanPapanArcade(GameState *gs) {
    int r, c, planted = 0, dr, dc;
    memset(gs->papanBom, 0, sizeof(gs->papanBom));
    memset(gs->terbuka, 0, sizeof(gs->terbuka));

    srand((unsigned int)time(NULL));
    while (planted < MINES_COUNT) {
        r = rand() % GRID_SIZE;
        c = rand() % GRID_SIZE;
        if (gs->papanBom[r][c] != -1) {
            gs->papanBom[r][c] = -1;
            planted++;
        }
    }
    for (r = 0; r < GRID_SIZE; r++) {
        for (c = 0; c < GRID_SIZE; c++) {
            int count = 0;
            if (gs->papanBom[r][c] == -1) continue;
            for (dr = -1; dr <= 1; dr++) {
                for (dc = -1; dc <= 1; dc++) {
                    int nr = r + dr, nc = c + dc;
                    if (nr >= 0 && nr < GRID_SIZE && nc >= 0 && nc < GRID_SIZE && gs->papanBom[nr][nc] == -1) {
                        count++;
                    }
                }
            }
            gs->papanBom[r][c] = count;
        }
    }
}

static void cetakPapanArcade(const GameState *gs, int revealAll) {
    int r, c;
    printf("\n    ");
    for (c = 0; c < GRID_SIZE; c++) printf(" %d ", c + 1);
    printf("\n   +");
    for (c = 0; c < GRID_SIZE; c++) printf("---");
    printf("+\n");
    for (r = 0; r < GRID_SIZE; r++) {
        printf(" %d |", r + 1);
        for (c = 0; c < GRID_SIZE; c++) {
            if (revealAll || gs->terbuka[r][c]) {
                printf(" %c ", (gs->papanBom[r][c] == -1) ? '*' : ('0' + gs->papanBom[r][c]));
            } else {
                printf(" # ");
            }
        }
        printf("|\n");
    }
    printf("   +");
    for (c = 0; c < GRID_SIZE; c++) printf("---");
    printf("+\n");
}

static void pushUndoLangkah(UndoNode **tail, const GameState *gs, int r, int c, int selBefore) {
    UndoNode *baru = (UndoNode *)malloc(sizeof(UndoNode));
    if (baru == NULL) return;
    baru->r = r;
    baru->c = c;
    baru->selTerbukaBefore = selBefore;
    memcpy(baru->terbukaSnapshot, gs->terbuka, sizeof(gs->terbuka));
    baru->prev = *tail;
    baru->next = NULL;
    if (*tail != NULL) (*tail)->next = baru;
    *tail = baru;
}

static void bebaskanUndoList(UndoNode *tail) {
    while (tail != NULL) {
        UndoNode *prev = tail->prev;
        free(tail);
        tail = prev;
    }
}

static void mainShadowSweep(GameState *gs) {
    int selTerbuka = 0;
    int targetAman = (GRID_SIZE * GRID_SIZE) - MINES_COUNT;
    int kalah = 0;
    UndoNode *undoTail = NULL;

    siapkanPapanArcade(gs);
    while (!kalah && selTerbuka < targetAman) {
        int r, c;
        cetakPapanArcade(gs, 0);
        printf("Sel terbuka: %d/%d | (0=Keluar, 9=Undo Langkah DLL)\n", selTerbuka, targetAman);
        r = bacaInt("Pilih Baris (1-6, 9=Undo, 0=Keluar): ", 0, 9);
        if (r == 0) break;
        if (r == 9) {
            if (undoTail == NULL) {
                printf("  [!] Tidak ada langkah yang bisa di-undo.\n");
            } else {
                UndoNode *prev = undoTail->prev;
                memcpy(gs->terbuka, undoTail->terbukaSnapshot, sizeof(gs->terbuka));
                selTerbuka = undoTail->selTerbukaBefore;
                free(undoTail);
                undoTail = prev;
                if (undoTail != NULL) undoTail->next = NULL;
                printf("  [UNDO] Langkah berhasil dikembalikan!\n");
            }
            continue;
        }
        if (r < 1 || r > GRID_SIZE) {
            printf("  [!] Baris harus 1-6, 9, atau 0.\n");
            continue;
        }
        c = bacaInt("Pilih Kolom (1-6): ", 1, GRID_SIZE);
        r--; c--;
        if (gs->terbuka[r][c]) {
            printf("  [!] Sel sudah terbuka!\n");
            continue;
        }
        pushUndoLangkah(&undoTail, gs, r, c, selTerbuka);
        if (gs->papanBom[r][c] == -1) {
            cetakPapanArcade(gs, 1);
            printf("  [BOOM!] Mengenai Shadow! Skor: %d\n", selTerbuka * 10);
            kalah = 1;
        } else {
            floodFillArcade(gs, r, c, &selTerbuka);
        }
    }

    if (!kalah && selTerbuka >= targetAman) {
        int skor = selTerbuka * 10 + 100;
        cetakPapanArcade(gs, 1);
        printf("  [MENANG!] Area Cognitive bersih! Skor: %d (Guts +5)\n", skor);
        gs->player.stats[STAT_GUTS] += 5;
        tambahSkorNode(&gs->leaderboardHead, gs->player.nama, "Shadow Sweep", skor, gs->player.hari);
    } else if (selTerbuka > 0) {
        tambahSkorNode(&gs->leaderboardHead, gs->player.nama, "Shadow Sweep", selTerbuka * 10, gs->player.hari);
    }
    bebaskanUndoList(undoTail);
}

static char cekMenangTTT(char b[3][3]) {
    int i;
    for (i = 0; i < 3; i++) {
        if (b[i][0] != ' ' && b[i][0] == b[i][1] && b[i][1] == b[i][2]) return b[i][0];
        if (b[0][i] != ' ' && b[0][i] == b[1][i] && b[1][i] == b[2][i]) return b[0][i];
    }
    if (b[0][0] != ' ' && b[0][0] == b[1][1] && b[1][1] == b[2][2]) return b[0][0];
    if (b[0][2] != ' ' && b[0][2] == b[1][1] && b[1][1] == b[2][0]) return b[0][2];
    return ' ';
}

static void mainTicTacToe(GameState *gs) {
    char board[3][3] = { {' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '} };
    int turn = 0;
    char winner = ' ';

    while (turn < 9 && winner == ' ') {
        int r, c, i, j;
        printf("\n");
        for (i = 0; i < 3; i++) {
            printf("   %c | %c | %c \n", board[i][0], board[i][1], board[i][2]);
            if (i < 2) printf("  ---+---+---\n");
        }
        r = bacaInt("Baris (1-3, 0=Keluar): ", 0, 3);
        if (r == 0) return;
        c = bacaInt("Kolom (1-3): ", 1, 3);
        if (board[r - 1][c - 1] != ' ') {
            printf("  [!] Kotak sudah terisi!\n");
            continue;
        }
        board[r - 1][c - 1] = 'X';
        turn++;
        winner = cekMenangTTT(board);
        if (winner != ' ' || turn >= 9) break;

        /* AI memilih langkah kosong pertama yang strategis (tengah dulu) */
        if (board[1][1] == ' ') {
            board[1][1] = 'O';
        } else {
            int moved = 0;
            for (i = 0; i < 3 && !moved; i++) {
                for (j = 0; j < 3 && !moved; j++) {
                    if (board[i][j] == ' ') {
                        board[i][j] = 'O';
                        moved = 1;
                    }
                }
            }
        }
        turn++;
        winner = cekMenangTTT(board);
    }

    if (winner == 'X') {
        printf("  [MENANG!] Kamu mengalahkan Cognitive AI! Skor: 180 (Knowledge +3)\n");
        gs->player.stats[STAT_KNOWLEDGE] += 3;
        tambahSkorNode(&gs->leaderboardHead, gs->player.nama, "Tic-Tac-Toe AI", 180, gs->player.hari);
    } else if (winner == 'O') {
        printf("  [KALAH] Cognitive AI menang. Skor: 40.\n");
        tambahSkorNode(&gs->leaderboardHead, gs->player.nama, "Tic-Tac-Toe AI", 40, gs->player.hari);
    } else {
        printf("  [SERI!] Pertarungan seimbang! Skor: 100.\n");
        tambahSkorNode(&gs->leaderboardHead, gs->player.nama, "Tic-Tac-Toe AI", 100, gs->player.hari);
    }
}

void menuArcade(GameState *gs) {
    int pilihan;
    cetakDialogVN("Vio Aditya", "Hermit - Cognitive Palace",
                  "Latih logika dan fokus di Arcade! Tersedia Shadow Sweep (dengan Undo DLL) dan Tic-Tac-Toe AI.");

    do {
        printf("\n--- [LOKASI: COGNITIVE PALACE / ARCADE] ---\n");
        printf("1. Main Shadow Sweep (Minesweeper 2D + Flood Fill Rekursif + Undo DLL)\n");
        printf("2. Main Tic-Tac-Toe vs Cognitive AI (Array 2D)\n");
        printf("3. Lihat Leaderboard Skor (Single Linked List)\n");
        printf("0. Kembali ke Peta Kentingan\n");
        pilihan = bacaInt("Pilih aksi (0-3): ", 0, 3);

        switch (pilihan) {
            case 1:
                mainShadowSweep(gs);
                majuWaktu(&gs->player);
                if (gs->mode == MODE_CAMPAIGN) return;
                break;
            case 2:
                mainTicTacToe(gs);
                majuWaktu(&gs->player);
                if (gs->mode == MODE_CAMPAIGN) return;
                break;
            case 3: {
                const SkorNode *curr = gs->leaderboardHead;
                int rank = 1;
                printf("\n=== LEADERBOARD COGNITIVE PALACE ===\n");
                while (curr != NULL) {
                    printf("  #%d %-18s | %-16s | Skor: %-4d | Hari ke-%d\n",
                           rank++, curr->nama, curr->game, curr->skor, curr->hari);
                    curr = curr->next;
                }
                break;
            }
            case 0: break;
        }
    } while (pilihan != 0);
}
