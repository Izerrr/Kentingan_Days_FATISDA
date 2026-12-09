#include "kentingan.h"

/* =========================================================================
 * HELPER ALOKASI LINKED LIST (malloc)
 * ========================================================================= */
void tambahBukuNode(BukuNode **head, int id, const char *judul, const char *penulis, int stok, int statBonus) {
    BukuNode *baru = (BukuNode *)malloc(sizeof(BukuNode));
    if (baru == NULL) return;
    baru->id = id;
    strncpy(baru->judul, judul, MAX_TITLE - 1);
    baru->judul[MAX_TITLE - 1] = '\0';
    strncpy(baru->penulis, penulis, MAX_STR - 1);
    baru->penulis[MAX_STR - 1] = '\0';
    baru->stok = stok;
    baru->statBonus = statBonus;
    baru->next = NULL;

    if (*head == NULL) {
        *head = baru;
    } else {
        BukuNode *curr = *head;
        while (curr->next != NULL) {
            curr = curr->next;
        }
        curr->next = baru;
    }
}

void tambahRiwayatNode(GameState *gs, int idBuku, const char *judul, int hariPinjam, int hariKembali, int denda) {
    RiwayatNode *baru = (RiwayatNode *)malloc(sizeof(RiwayatNode));
    if (baru == NULL) return;
    baru->idBuku = idBuku;
    strncpy(baru->judul, judul, MAX_TITLE - 1);
    baru->judul[MAX_TITLE - 1] = '\0';
    baru->hariPinjam = hariPinjam;
    baru->hariKembali = hariKembali;
    baru->denda = denda;
    baru->prev = gs->riwayatTail;
    baru->next = NULL;

    if (gs->riwayatTail != NULL) {
        gs->riwayatTail->next = baru;
    } else {
        gs->riwayatHead = baru;
    }
    gs->riwayatTail = baru;
}

void tambahItemTas(InvNode **head, int idProd, const char *nama, int qty, int hp, int sp, int isGift) {
    InvNode *curr = *head;
    while (curr != NULL) {
        if (curr->idProduk == idProd) {
            curr->qty += qty;
            return;
        }
        curr = curr->next;
    }
    InvNode *baru = (InvNode *)malloc(sizeof(InvNode));
    if (baru == NULL) return;
    baru->idProduk = idProd;
    strncpy(baru->nama, nama, MAX_STR - 1);
    baru->nama[MAX_STR - 1] = '\0';
    baru->qty = qty;
    baru->pulihHp = hp;
    baru->pulihSp = sp;
    baru->isGift = isGift;
    baru->next = *head;
    *head = baru;
}

void tambahAntreanNode(PasienNode **head, int no, const char *nama, const char *keluhan, int prioritas) {
    PasienNode *baru = (PasienNode *)malloc(sizeof(PasienNode));
    if (baru == NULL) return;
    baru->noAntrean = no;
    strncpy(baru->nama, nama, MAX_STR - 1);
    baru->nama[MAX_STR - 1] = '\0';
    strncpy(baru->keluhan, keluhan, MAX_STR - 1);
    baru->keluhan[MAX_STR - 1] = '\0';
    baru->prioritas = prioritas;
    baru->next = NULL;

    if (*head == NULL || (prioritas == 1 && (*head)->prioritas == 0)) {
        baru->next = *head;
        *head = baru;
        return;
    }

    PasienNode *curr = *head;
    while (curr->next != NULL) {
        if (prioritas == 1 && curr->next->prioritas == 0) {
            break;
        }
        curr = curr->next;
    }
    baru->next = curr->next;
    curr->next = baru;
}

/* Circular Singly Linked List untuk Rotasi Jadwal Dokter Klinik Pratama UNS */
void tambahDokterCircular(DokterNode **head, const char *nama, const char *poli) {
    DokterNode *baru = (DokterNode *)malloc(sizeof(DokterNode));
    if (baru == NULL) return;
    strncpy(baru->nama, nama, MAX_STR - 1);
    baru->nama[MAX_STR - 1] = '\0';
    strncpy(baru->poli, poli, MAX_STR - 1);
    baru->poli[MAX_STR - 1] = '\0';

    if (*head == NULL) {
        baru->next = baru;
        *head = baru;
    } else {
        DokterNode *tail = *head;
        while (tail->next != *head) {
            tail = tail->next;
        }
        tail->next = baru;
        baru->next = *head;
    }
}

void tambahRiwayatPasien(GameState *gs, int no, const char *nama, const char *keluhan, const char *dokter) {
    RiwayatPasienNode *baru = (RiwayatPasienNode *)malloc(sizeof(RiwayatPasienNode));
    if (baru == NULL) return;
    baru->noAntrean = no;
    strncpy(baru->nama, nama, MAX_STR - 1);
    baru->nama[MAX_STR - 1] = '\0';
    strncpy(baru->keluhan, keluhan, MAX_STR - 1);
    baru->keluhan[MAX_STR - 1] = '\0';
    strncpy(baru->dokter, dokter, MAX_STR - 1);
    baru->dokter[MAX_STR - 1] = '\0';
    baru->prev = gs->riwayatPasienTail;
    baru->next = NULL;

    if (gs->riwayatPasienTail != NULL) {
        gs->riwayatPasienTail->next = baru;
    } else {
        gs->riwayatPasienHead = baru;
    }
    gs->riwayatPasienTail = baru;
}

void tambahLaguNode(GameState *gs, int id, const char *judul, const char *artis, int durasi) {
    LaguNode *baru = (LaguNode *)malloc(sizeof(LaguNode));
    if (baru == NULL) return;
    baru->id = id;
    strncpy(baru->judul, judul, MAX_TITLE - 1);
    baru->judul[MAX_TITLE - 1] = '\0';
    strncpy(baru->artis, artis, MAX_STR - 1);
    baru->artis[MAX_STR - 1] = '\0';
    baru->durasiDetik = durasi;

    if (gs->playlistHead == NULL) {
        baru->next = baru;
        baru->prev = baru;
        gs->playlistHead = baru;
        gs->laguAktif = baru;
    } else {
        LaguNode *tail = gs->playlistHead->prev;
        baru->next = gs->playlistHead;
        baru->prev = tail;
        tail->next = baru;
        gs->playlistHead->prev = baru;
    }
}

void tambahSkorNode(SkorNode **head, const char *nama, const char *game, int skor, int hari) {
    SkorNode *baru = (SkorNode *)malloc(sizeof(SkorNode));
    if (baru == NULL) return;
    strncpy(baru->nama, nama, MAX_STR - 1);
    baru->nama[MAX_STR - 1] = '\0';
    strncpy(baru->game, game, MAX_STR - 1);
    baru->game[MAX_STR - 1] = '\0';
    baru->skor = skor;
    baru->hari = hari;

    if (*head == NULL || skor > (*head)->skor) {
        baru->next = *head;
        *head = baru;
    } else {
        SkorNode *curr = *head;
        while (curr->next != NULL && curr->next->skor >= skor) {
            curr = curr->next;
        }
        baru->next = curr->next;
        curr->next = baru;
    }
}

/* =========================================================================
 * AUTO-SEED DATA AWAL
 * ========================================================================= */
void seedDataAwal(GameState *gs) {
    int f, r, c;

    /* 1. Perpustakaan Pusat UNS */
    tambahBukuNode(&gs->daftarBuku, 101, "Dasar Pemrograman Bahasa C", "Rinaldi Munir", 4, STAT_KNOWLEDGE);
    tambahBukuNode(&gs->daftarBuku, 102, "Logika & Sistem Digital", "Morris Mano", 3, STAT_PROFICIENCY);
    tambahBukuNode(&gs->daftarBuku, 103, "Statistika Probabilitas Terapan", "Walpole", 3, STAT_KNOWLEDGE);
    tambahBukuNode(&gs->daftarBuku, 104, "Kalkulus Diferensial & Integral", "Purcell", 2, STAT_GUTS);
    tambahBukuNode(&gs->daftarBuku, 105, "Seni Retorika & Advokasi Mahasiswa", "Dale Carnegie", 2, STAT_CHARM);

    tambahRiwayatNode(gs, 101, "Dasar Pemrograman Bahasa C", 1, 2, 0);

    /* 2. Minimarket Ngoresan */
    gs->katalog[0] = (Produk){1, "Onigiri Salmon", 12000, 15, 25, 5, 0};
    gs->katalog[1] = (Produk){2, "Es Kopi Kentingan", 10000, 20, 10, 20, 0};
    gs->katalog[2] = (Produk){3, "Nasi Ayam Geprek Ngoresan", 18000, 12, 45, 10, 0};
    gs->katalog[3] = (Produk){4, "SP Recovery Drink", 30000, 8, 20, 35, 0};
    gs->katalog[4] = (Produk){5, "Keychain FATISDA UNS (Hadiah)", 25000, 10, 0, 0, 1};
    gs->katalog[5] = (Produk){6, "Buket Bunga Solo (Hadiah)", 35000, 6, 0, 0, 1};

    /* 3. Gudang & Tas Awal (Nested Struct) */
    gs->gudang[0] = (BarangInv){1, "Kertas & Modul Praktikum", "ATK", 2, 5, {"CV Solo Media", "0812-3344-5566"}};
    gs->gudang[1] = (BarangInv){2, "Stok Minuman Koperasi", "Konsumsi", 12, 4, {"Koperasi Mahasiswa UNS", "0856-7788-9900"}};
    gs->gudang[2] = (BarangInv){3, "Kotak P3K & Vitamin", "Medis", 3, 5, {"Apotek Jebres Sehat", "0813-9090-1212"}};
    tambahItemTas(&gs->tasHead, 2, "Es Kopi Kentingan", 1, 10, 20, 0);

    /* 4. Klinik Pratama UNS */
    tambahAntreanNode(&gs->antreanHead, gs->nextNoAntrean++, "Bagas Pratama", "Kelelahan tugas koding", 0);
    tambahAntreanNode(&gs->antreanHead, gs->nextNoAntrean++, "Bu Sri (Lansia)", "Pusing & cek tensi", 1);

    tambahDokterCircular(&gs->dokterAktif, "dr. Sari Wulandari", "Poli Umum");
    tambahDokterCircular(&gs->dokterAktif, "dr. Ardi Kusuma", "Poli Mahasiswa");
    tambahDokterCircular(&gs->dokterAktif, "dr. Maya Lestari", "Poli Gawat Darurat");

    tambahRiwayatPasien(gs, 0, "Dian Anggraini", "Demam ringan", "dr. Sari Wulandari");

    /* 5. Playlist Musik Kost Jebres (Circular Doubly Linked List) */
    tambahLaguNode(gs, 1, "Color Your Night", "Azumi Takahashi", 227);
    tambahLaguNode(gs, 2, "Full Moon Full Life", "Lotus Juice", 274);
    tambahLaguNode(gs, 3, "Beneath the Mask", "Lyn Inaizumi", 282);
    tambahLaguNode(gs, 4, "Life Will Change", "Lyn Inaizumi", 263);

    /* 6. Denah Kursi Bioskop 3 Film (Array 3D / Multi 2D) */
    for (f = 0; f < MAX_FILM; f++) {
        for (r = 0; r < STUDIO_ROWS; r++) {
            for (c = 0; c < STUDIO_COLS; c++) {
                gs->denahKursi[f][r][c] = 'O';
            }
        }
        gs->denahKursi[f][1][2] = 'X';
        gs->denahKursi[f][1][3] = 'X';
        gs->denahKursi[f][4][0] = 'X';
    }

    /* 7. Mahasiswa & Nilai 4 Matkul Nyata FATISDA UNS */
    gs->jumlahMhs = 3;
    strncpy(gs->namaMhs[0], gs->player.nama, MAX_STR - 1);
    gs->namaMhs[0][MAX_STR - 1] = '\0';
    strcpy(gs->namaMhs[1], "Nadia Putri (Informatika)");
    strcpy(gs->namaMhs[2], "Raka Mahendra (Aslab)");

    /* Matkul: 0=Konsep Pemrograman, 1=Sistem Digital, 2=Statistika Probabilitas, 3=Kalkulus */
    gs->nilaiMhs[0][0] = 84.0; gs->nilaiMhs[0][1] = 82.0; gs->nilaiMhs[0][2] = 79.0; gs->nilaiMhs[0][3] = 81.0;
    gs->nilaiMhs[1][0] = 91.0; gs->nilaiMhs[1][1] = 88.0; gs->nilaiMhs[1][2] = 86.0; gs->nilaiMhs[1][3] = 89.0;
    gs->nilaiMhs[2][0] = 94.0; gs->nilaiMhs[2][1] = 90.0; gs->nilaiMhs[2][2] = 85.0; gs->nilaiMhs[2][3] = 92.0;

    /* 8. Leaderboard Arcade */
    tambahSkorNode(&gs->leaderboardHead, "Vio", "Shadow Sweep", 260, 4);
    tambahSkorNode(&gs->leaderboardHead, "Nadia", "Tic-Tac-Toe AI", 150, 3);
}

void initGameState(GameState *gs, const char *namaPlayer, const char *nim, GameMode mode) {
    int i;
    memset(gs, 0, sizeof(GameState));

    gs->mode = mode;
    gs->phase = (mode == MODE_CAMPAIGN) ? PHASE_PKKMB : PHASE_TAMAT;
    gs->useColor = isColorEnabled();

    strncpy(gs->player.nama, namaPlayer, MAX_STR - 1);
    gs->player.nama[MAX_STR - 1] = '\0';
    strncpy(gs->player.nim, nim, MAX_STR - 1);
    gs->player.nim[MAX_STR - 1] = '\0';

    gs->player.hari = 1;
    gs->player.slot = SLOT_PAGI;
    gs->player.cuaca = CUACA_CERAH;
    gs->player.hp = 100;
    gs->player.maxHp = 100;
    gs->player.sp = 60;
    gs->player.maxSp = 60;
    gs->player.yen = (mode == MODE_FREEPLAY) ? 500000 : 120000;

    for (i = 0; i < MAX_STATS; i++) {
        gs->player.stats[i] = (mode == MODE_FREEPLAY) ? 25 : 10;
    }
    for (i = 0; i < MAX_CONFIDANT; i++) {
        gs->player.confidantRank[i] = 1;
    }

    gs->nextNoAntrean = 1;
    gs->repeatAll = 1;

    seedDataAwal(gs);
}

/* =========================================================================
 * SAVE & LOAD ATOMIK (.tmp -> rename)
 * ========================================================================= */
int simpanData(const GameState *gs, const char *filename) {
    char tmpName[128];
    FILE *fp;
    int r, c, f;

    snprintf(tmpName, sizeof(tmpName), "%s.tmp", filename);
    fp = fopen(tmpName, "w");
    if (fp == NULL) return 0;

    fprintf(fp, "META|%d|%d|%d|%d\n",
            (int)gs->mode, (int)gs->phase, gs->repeatAll, gs->campaignEnded);
    fprintf(fp, "CANON|%d|%d|%d|%d|%d|%d|%d\n",
            gs->canonDone[1], gs->canonDone[2], gs->canonDone[3],
            gs->canonDone[4], gs->canonDone[5], gs->canonDone[6], gs->canonDone[7]);
    fprintf(fp, "PLAYER|%s|%s|%d|%d|%d|%d|%d|%d\n",
            gs->player.nama, gs->player.nim, gs->player.hari, (int)gs->player.slot,
            (int)gs->player.cuaca, gs->player.hp, gs->player.sp, gs->player.yen);
    fprintf(fp, "STATS|%d|%d|%d|%d|%d\n",
            gs->player.stats[0], gs->player.stats[1], gs->player.stats[2],
            gs->player.stats[3], gs->player.stats[4]);
    fprintf(fp, "CONF|%d|%d|%d|%d\n",
            gs->player.confidantRank[0], gs->player.confidantRank[1],
            gs->player.confidantRank[2], gs->player.confidantRank[3]);

    for (f = 0; f < MAX_FILM; f++) {
        fprintf(fp, "SEATS|%d|", f);
        for (r = 0; r < STUDIO_ROWS; r++) {
            for (c = 0; c < STUDIO_COLS; c++) {
                fputc(gs->denahKursi[f][r][c], fp);
            }
        }
        fputc('\n', fp);
    }

    fprintf(fp, "MHSCOUNT|%d\n", gs->jumlahMhs);
    for (r = 0; r < gs->jumlahMhs; r++) {
        fprintf(fp, "MHS|%d|%s|%.2f|%.2f|%.2f|%.2f\n",
                r, gs->namaMhs[r],
                gs->nilaiMhs[r][0], gs->nilaiMhs[r][1], gs->nilaiMhs[r][2], gs->nilaiMhs[r][3]);
    }

    const InvNode *inv = gs->tasHead;
    while (inv != NULL) {
        fprintf(fp, "INV|%d|%s|%d|%d|%d|%d\n",
                inv->idProduk, inv->nama, inv->qty, inv->pulihHp, inv->pulihSp, inv->isGift);
        inv = inv->next;
    }

    fclose(fp);
    remove(filename);
    if (rename(tmpName, filename) != 0) return 0;
    return 1;
}

int muatData(GameState *gs, const char *filename) {
    FILE *fp = fopen(filename, "r");
    char line[256];
    int clearedInv = 0;

    if (fp == NULL) return 0;

    while (fgets(line, sizeof(line), fp) != NULL) {
        line[strcspn(line, "\r\n")] = '\0';
        if (strncmp(line, "META|", 5) == 0) {
            int m = 1, ph = 1;
            if (sscanf(line + 5, "%d|%d|%d|%d", &m, &ph, &gs->repeatAll, &gs->campaignEnded) == 4) {
                gs->mode = (GameMode)m;
                gs->phase = (CanonPhase)ph;
            }
        } else if (strncmp(line, "CANON|", 6) == 0) {
            sscanf(line + 6, "%d|%d|%d|%d|%d|%d|%d",
                   &gs->canonDone[1], &gs->canonDone[2], &gs->canonDone[3],
                   &gs->canonDone[4], &gs->canonDone[5], &gs->canonDone[6], &gs->canonDone[7]);
        } else if (strncmp(line, "PLAYER|", 7) == 0) {
            int sl = 0, cu = 0;
            sscanf(line + 7, "%63[^|]|%63[^|]|%d|%d|%d|%d|%d|%d",
                   gs->player.nama, gs->player.nim, &gs->player.hari, &sl, &cu,
                   &gs->player.hp, &gs->player.sp, &gs->player.yen);
            gs->player.slot = (TimeSlot)sl;
            gs->player.cuaca = (Cuaca)cu;
        } else if (strncmp(line, "STATS|", 6) == 0) {
            sscanf(line + 6, "%d|%d|%d|%d|%d",
                   &gs->player.stats[0], &gs->player.stats[1], &gs->player.stats[2],
                   &gs->player.stats[3], &gs->player.stats[4]);
        } else if (strncmp(line, "CONF|", 5) == 0) {
            sscanf(line + 5, "%d|%d|%d|%d",
                   &gs->player.confidantRank[0], &gs->player.confidantRank[1],
                   &gs->player.confidantRank[2], &gs->player.confidantRank[3]);
        } else if (strncmp(line, "SEATS|", 6) == 0) {
            int f = 0, r, c;
            char seatStr[64] = "";
            if (sscanf(line + 6, "%d|%63s", &f, seatStr) == 2 && f >= 0 && f < MAX_FILM) {
                int idx = 0;
                for (r = 0; r < STUDIO_ROWS; r++) {
                    for (c = 0; c < STUDIO_COLS; c++) {
                        if (seatStr[idx] != '\0') gs->denahKursi[f][r][c] = seatStr[idx++];
                    }
                }
            }
        } else if (strncmp(line, "MHSCOUNT|", 9) == 0) {
            int cnt = 3;
            if (sscanf(line + 9, "%d", &cnt) == 1 && cnt >= 1 && cnt <= MAX_MHS_CAP) {
                gs->jumlahMhs = cnt;
            }
        } else if (strncmp(line, "MHS|", 4) == 0) {
            int idx = 0;
            char nm[MAX_STR];
            double n0, n1, n2, n3;
            if (sscanf(line + 4, "%d|%63[^|]|%lf|%lf|%lf|%lf", &idx, nm, &n0, &n1, &n2, &n3) == 6) {
                if (idx >= 0 && idx < MAX_MHS_CAP) {
                    strcpy(gs->namaMhs[idx], nm);
                    gs->nilaiMhs[idx][0] = n0;
                    gs->nilaiMhs[idx][1] = n1;
                    gs->nilaiMhs[idx][2] = n2;
                    gs->nilaiMhs[idx][3] = n3;
                }
            }
        } else if (strncmp(line, "INV|", 4) == 0) {
            if (!clearedInv) {
                while (gs->tasHead != NULL) {
                    InvNode *nx = gs->tasHead->next;
                    free(gs->tasHead);
                    gs->tasHead = nx;
                }
                clearedInv = 1;
            }
            int idP, q, hp, sp, gft;
            char nm[MAX_STR];
            if (sscanf(line + 4, "%d|%63[^|]|%d|%d|%d|%d", &idP, nm, &q, &hp, &sp, &gft) == 6) {
                tambahItemTas(&gs->tasHead, idP, nm, q, hp, sp, gft);
            }
        }
    }

    fclose(fp);
    return 1;
}

/* =========================================================================
 * PEMBEBASAN SELURUH MEMORI DINAMIS (free)
 * ========================================================================= */
void bebaskanSemuaMemori(GameState *gs) {
    BukuNode *b = gs->daftarBuku;
    while (b != NULL) {
        BukuNode *nx = b->next;
        free(b);
        b = nx;
    }
    gs->daftarBuku = NULL;

    RiwayatNode *r = gs->riwayatHead;
    while (r != NULL) {
        RiwayatNode *nx = r->next;
        free(r);
        r = nx;
    }
    gs->riwayatHead = NULL;
    gs->riwayatTail = NULL;

    InvNode *inv = gs->tasHead;
    while (inv != NULL) {
        InvNode *nx = inv->next;
        free(inv);
        inv = nx;
    }
    gs->tasHead = NULL;

    PasienNode *pas = gs->antreanHead;
    while (pas != NULL) {
        PasienNode *nx = pas->next;
        free(pas);
        pas = nx;
    }
    gs->antreanHead = NULL;

    /* Putus rantai Circular Linked List Dokter sebelum free */
    if (gs->dokterAktif != NULL) {
        DokterNode *head = gs->dokterAktif;
        DokterNode *curr = head->next;
        head->next = NULL;
        while (curr != NULL) {
            DokterNode *nx = curr->next;
            free(curr);
            curr = nx;
        }
        gs->dokterAktif = NULL;
    }

    RiwayatPasienNode *rp = gs->riwayatPasienHead;
    while (rp != NULL) {
        RiwayatPasienNode *nx = rp->next;
        free(rp);
        rp = nx;
    }
    gs->riwayatPasienHead = NULL;
    gs->riwayatPasienTail = NULL;

    /* Putus rantai Circular Doubly Linked List Playlist sebelum free */
    if (gs->playlistHead != NULL) {
        LaguNode *curr = gs->playlistHead;
        LaguNode *tail = gs->playlistHead->prev;
        tail->next = NULL;
        while (curr != NULL) {
            LaguNode *nx = curr->next;
            free(curr);
            curr = nx;
        }
        gs->playlistHead = NULL;
        gs->laguAktif = NULL;
    }

    SkorNode *sk = gs->leaderboardHead;
    while (sk != NULL) {
        SkorNode *nx = sk->next;
        free(sk);
        sk = nx;
    }
    gs->leaderboardHead = NULL;
}
