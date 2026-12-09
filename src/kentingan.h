#ifndef KENTINGAN_H
#define KENTINGAN_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <math.h>
#include <time.h>

/* =========================================================================
 * KONSTANTA GLOBAL (#define)
 * ========================================================================= */
#define MAX_STR             64
#define MAX_TITLE           80
#define MAX_STATS           5
#define MAX_CONFIDANT       4
#define MAX_MHS_CAP         10
#define MAX_MATKUL          4
#define MAX_PRODUK          6
#define MAX_KATEGORI_INV    3
#define MAX_HARI_REKAP      14
#define MAX_FILM            3
#define STUDIO_ROWS         5
#define STUDIO_COLS         6
#define GRID_SIZE           6
#define MINES_COUNT         5
#define TARGET_HARI_CAMPAIGN 14
#define DENDA_PER_HARI      2000
#define HARGA_REGULER       35000
#define HARGA_WEEKEND       45000
#define HARGA_VIP           65000
#define SAVE_FILE           "kentingan_save.dat"

/* ANSI Colors (Persona 3 Reload / Velvet Blue-Gold Theme) */
#define ANSI_RESET   "\033[0m"
#define ANSI_BOLD    "\033[1m"
#define ANSI_CYAN    "\033[36m"
#define ANSI_BLUE    "\033[34m"
#define ANSI_BBLUE   "\033[94m"
#define ANSI_BCYAN   "\033[96m"
#define ANSI_YELLOW  "\033[93m"
#define ANSI_GREEN   "\033[92m"
#define ANSI_RED     "\033[91m"
#define ANSI_MAGENTA "\033[95m"
#define ANSI_WHITE   "\033[97m"
#define ANSI_DIM     "\033[90m"

/* =========================================================================
 * ENUMERASI
 * ========================================================================= */
typedef enum {
    MODE_CAMPAIGN = 1,
    MODE_FREEPLAY = 2
} GameMode;

typedef enum {
    SLOT_PAGI = 0,
    SLOT_SORE = 1,
    SLOT_MALAM = 2
} TimeSlot;

typedef enum {
    CUACA_CERAH = 0,
    CUACA_MENDUNG = 1,
    CUACA_HUJAN = 2
} Cuaca;

typedef enum {
    STAT_KNOWLEDGE = 0,
    STAT_CHARM = 1,
    STAT_GUTS = 2,
    STAT_PROFICIENCY = 3,
    STAT_KINDNESS = 4
} StatType;

typedef enum {
    LOK_FMIPA_B4 = 0,
    LOK_PASCASARJANA = 1,
    LOK_UPT_TIK = 2
} KuliahLokasi;

typedef enum {
    PHASE_PKKMB = 1,
    PHASE_LEARNING_LABS = 2,
    PHASE_SPECTRA = 3,
    PHASE_CONSTELLA = 4,
    PHASE_MAGANG_BEM = 5,
    PHASE_UAS_SPRINT = 6,
    PHASE_TAMAT = 7
} CanonPhase;

/* =========================================================================
 * STRUKTUR DATA (STRUCT & LINKED LIST NODES)
 * ========================================================================= */
typedef struct {
    char nama[MAX_STR];
    char nim[MAX_STR];
    int hari;
    TimeSlot slot;
    Cuaca cuaca;
    int hp;
    int maxHp;
    int sp;
    int maxSp;
    int yen; /* Rupiah / Saldo mahasiswa */
    int stats[MAX_STATS];
    int confidantRank[MAX_CONFIDANT]; /* 0: Raka, 1: Nadia, 2: Vio, 3: dr. Sari */
} Player;

/* Tema 1: Single Linked List Katalog Buku */
typedef struct BukuNode {
    int id;
    char judul[MAX_TITLE];
    char penulis[MAX_STR];
    int stok;
    int statBonus; /* StatType yang bertambah saat dibaca */
    struct BukuNode *next;
} BukuNode;

/* Tema 1: Doubly Linked List Riwayat Peminjaman Buku */
typedef struct RiwayatNode {
    int idBuku;
    char judul[MAX_TITLE];
    int hariPinjam;
    int hariKembali;
    int denda;
    struct RiwayatNode *prev;
    struct RiwayatNode *next;
} RiwayatNode;

/* Tema 2: Produk Minimarket Ngoresan & Keranjang SLL */
typedef struct {
    int id;
    char nama[MAX_STR];
    int harga;
    int stok;
    int pulihHp;
    int pulihSp;
    int isGift;
} Produk;

typedef struct CartNode {
    int idProduk;
    char nama[MAX_STR];
    int harga;
    int qty;
    struct CartNode *next;
} CartNode;

/* Tema 7: Nested Struct (Supplier di dalam BarangInv) & Tas Pemain (SLL) */
typedef struct {
    char namaSupplier[MAX_STR];
    char kontak[MAX_STR];
} Supplier;

typedef struct {
    int id;
    char nama[MAX_STR];
    char kategori[MAX_STR];
    int stokGudang;
    int minStok;
    Supplier pemasok; /* Nested struct */
} BarangInv;

typedef struct InvNode {
    int idProduk;
    char nama[MAX_STR];
    int qty;
    int pulihHp;
    int pulihSp;
    int isGift;
    struct InvNode *next;
} InvNode;

/* Tema 4: Klinik Pratama UNS (Antrean SLL + Rotasi Dokter CLL + Riwayat DLL) */
typedef struct PasienNode {
    int noAntrean;
    char nama[MAX_STR];
    char keluhan[MAX_STR];
    int prioritas; /* 1 = Darurat/Lansia, 0 = Reguler */
    struct PasienNode *next;
} PasienNode;

typedef struct DokterNode {
    char nama[MAX_STR];
    char poli[MAX_STR];
    struct DokterNode *next;
} DokterNode;

typedef struct RiwayatPasienNode {
    int noAntrean;
    char nama[MAX_STR];
    char keluhan[MAX_STR];
    char dokter[MAX_STR];
    struct RiwayatPasienNode *prev;
    struct RiwayatPasienNode *next;
} RiwayatPasienNode;

/* Tema 6: Playlist Musik Kost (Circular Doubly Linked List) */
typedef struct LaguNode {
    int id;
    char judul[MAX_TITLE];
    char artis[MAX_STR];
    int durasiDetik;
    struct LaguNode *prev;
    struct LaguNode *next;
} LaguNode;

/* Tema 8: Doubly Linked List Undo Langkah Minesweeper */
typedef struct UndoNode {
    int r;
    int c;
    int terbukaSnapshot[GRID_SIZE][GRID_SIZE];
    int selTerbukaBefore;
    struct UndoNode *prev;
    struct UndoNode *next;
} UndoNode;

/* Tema 8: Leaderboard Arcade (Single Linked List) */
typedef struct SkorNode {
    char nama[MAX_STR];
    char game[MAX_STR];
    int skor;
    int hari;
    struct SkorNode *next;
} SkorNode;

/* State Utama Aplikasi */
typedef struct {
    GameMode mode;
    CanonPhase phase;
    int canonDone[8]; /* Menandai canon event 1..6 sudah diselesaikan */
    int useColor;
    int campaignEnded;

    Player player;

    /* Modul Tema 1 (Perpustakaan) */
    BukuNode *daftarBuku;
    RiwayatNode *riwayatHead;
    RiwayatNode *riwayatTail;

    /* Modul Tema 2 (Minimarket) */
    Produk katalog[MAX_PRODUK];
    int rekapPenjualan[MAX_HARI_REKAP][MAX_PRODUK];

    /* Modul Tema 7 (Inventaris & Tas) */
    BarangInv gudang[MAX_KATEGORI_INV];
    InvNode *tasHead;

    /* Modul Tema 3 (Universitas FATISDA) */
    int jumlahMhs;
    char namaMhs[MAX_MHS_CAP][MAX_STR];
    double nilaiMhs[MAX_MHS_CAP][MAX_MATKUL];

    /* Modul Tema 4 (Klinik) */
    PasienNode *antreanHead;
    DokterNode *dokterAktif;
    RiwayatPasienNode *riwayatPasienHead;
    RiwayatPasienNode *riwayatPasienTail;
    int nextNoAntrean;

    /* Modul Tema 5 (Bioskop) */
    char denahKursi[MAX_FILM][STUDIO_ROWS][STUDIO_COLS];

    /* Modul Tema 6 (Playlist Musik) */
    LaguNode *playlistHead;
    LaguNode *laguAktif;
    int repeatAll;

    /* Modul Tema 8 (Arcade) */
    int papanBom[GRID_SIZE][GRID_SIZE];
    int terbuka[GRID_SIZE][GRID_SIZE];
    SkorNode *leaderboardHead;
} GameState;

/* =========================================================================
 * PROTOTIPE FUNGSI: utils.c
 * ========================================================================= */
void setColorEnabled(int enabled);
int isColorEnabled(void);
const char *clr(const char *ansiCode);
void bacaString(const char *prompt, char *dest, int maxLen);
int bacaInt(const char *prompt, int minVal, int maxVal);
double bacaDouble(const char *prompt, double minVal, double maxVal);
void cetakGaris(char ch, int len);
void cetakJudulPersona(const char *subjudul);
void cetakDialogVN(const char *pembicara, const char *arcana, const char *teks);
const char *namaSlot(TimeSlot slot);
const char *namaHari(int hari);
const char *namaCuaca(Cuaca c);
const char *namaFaseCanon(CanonPhase ph);
const char *konversiHurufNilai(double nilai);
double bobotNilai(const char *huruf);
void majuWaktu(Player *p);
int isAkhirPekan(int hari);
int isKampusBuka(const GameState *gs);
int isPerpusBuka(const GameState *gs);

/* =========================================================================
 * PROTOTIPE FUNGSI: storage.c
 * ========================================================================= */
void initGameState(GameState *gs, const char *namaPlayer, const char *nim, GameMode mode);
void seedDataAwal(GameState *gs);
int simpanData(const GameState *gs, const char *filename);
int muatData(GameState *gs, const char *filename);
void bebaskanSemuaMemori(GameState *gs);

void tambahBukuNode(BukuNode **head, int id, const char *judul, const char *penulis, int stok, int statBonus);
void tambahRiwayatNode(GameState *gs, int idBuku, const char *judul, int hariPinjam, int hariKembali, int denda);
void tambahItemTas(InvNode **head, int idProd, const char *nama, int qty, int hp, int sp, int isGift);
void tambahAntreanNode(PasienNode **head, int no, const char *nama, const char *keluhan, int prioritas);
void tambahDokterCircular(DokterNode **head, const char *nama, const char *poli);
void tambahRiwayatPasien(GameState *gs, int no, const char *nama, const char *keluhan, const char *dokter);
void tambahLaguNode(GameState *gs, int id, const char *judul, const char *artis, int durasi);
void tambahSkorNode(SkorNode **head, const char *nama, const char *game, int skor, int hari);

/* =========================================================================
 * PROTOTIPE FUNGSI: story_events.c (Campaign Canon Events & Panduan)
 * ========================================================================= */
void updateCanonPhase(GameState *gs);
const char *deskripsiObjektifSaatIni(const GameState *gs);
void tampilkanPanduanDanPetaMateri(const GameState *gs);
void jalankanCanonEventBerikutnya(GameState *gs);
void cekEndingCampaign(GameState *gs);

/* =========================================================================
 * PROTOTIPE FUNGSI: campus_modules.c (Tema 1, 3, 4)
 * ========================================================================= */
void menuUniversitas(GameState *gs);
void menuPerpustakaan(GameState *gs);
void menuKlinik(GameState *gs);

int hitungTotalStokBukuRekursif(const BukuNode *node);
void quickSortRankingRekursif(double ipk[], int idx[], int low, int high);

/* =========================================================================
 * PROTOTIPE FUNGSI: town_modules.c (Tema 2, 5, 6, 7, 8)
 * ========================================================================= */
void menuMinimarket(GameState *gs);
void menuTasDanGudang(GameState *gs);
void menuBioskop(GameState *gs);
void menuKamarKost(GameState *gs);
void belajarMandiriDiKost(GameState *gs);
void belajarKelompokTeman(GameState *gs);
void menuArcade(GameState *gs);

int hitungTotalKeranjangRekursif(const CartNode *node);
int cariKursiBerdampinganRekursif(char denah[STUDIO_ROWS][STUDIO_COLS], int r, int c, int butuh, int *outRow, int *outCol);
int hitungTotalDurasiRekursif(const LaguNode *node, const LaguNode *head, int isFirst);
void floodFillArcade(GameState *gs, int r, int c, int *selTerbuka);

#endif /* KENTINGAN_H */
