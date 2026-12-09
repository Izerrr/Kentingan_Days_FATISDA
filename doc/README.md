# Dokumentasi Teknis — Kentingan Days: The FATISDA Chronicles

## Pemetaan 11 Materi Wajib Praktikum Konsep Pemrograman

| No | Materi | Lokasi Implementasi | Keterangan |
|---:|---|---|---|
| 1 | **Data Type & Variable** | `src/kentingan.h` (`#define`, `enum`, `Player`) | Menggunakan `int`, `double`, `char`, `enum`, dan konstanta `#define`. |
| 2 | **Operators & Expression** | `src/town_modules.c` (`menuMinimarket`, `menuBioskop`) | Perhitungan subtotal, diskon 10%, kembalian, tarif weekday/weekend/VIP, dan denda. |
| 3 | **Conditional (`if-else`, `nested if`, `switch-case`)** | `src/utils.c` (`konversiHurufNilai`), `src/main.c` | `nested if` berjenjang untuk konversi nilai UNS (`A`..`E`) dan `switch-case` pada menu. |
| 4 | **Loop (`for`, `while`, `do-while`, `nested loop`)** | `src/town_modules.c`, `src/main.c` | `do-while` menu berulang, `while` penelusuran list, dan `nested for` untuk grid 2D. |
| 5 | **Array & Multidimensional Array** | `src/campus_modules.c`, `src/town_modules.c` | `nilaiMhs[10][4]`, `rekapPenjualan[14][6]`, `denahKursi[3][5][6]`, `papanBom[6][6]`. |
| 6 | **Function & Procedure** | Seluruh modul `.c` | Pemisahan fungsi pengembali nilai (`bacaInt`, `bobotNilai`) dan prosedur `void`. |
| 7 | **Pointers** | `src/storage.c`, `src/town_modules.c` | *Pass-by-reference* (`BukuNode **head`, `GameState *gs`), pointer ke struct, `malloc`/`free`. |
| 8 | **String** | `src/utils.c`, `src/campus_modules.c` | Input aman `fgets` + `strcspn`, `strcpy`, `strcmp`, `strncmp`, dan pencarian `strstr`. |
| 9 | **Struct** | `src/kentingan.h` (`BarangInv` + `Supplier`, `Player`, dll.) | Struct data utama dan *nested struct* pada Gudang Logistik. |
| 10 | **Single / Doubly / Circular Linked List** | `src/storage.c`, `src/campus_modules.c`, `src/town_modules.c` | SLL (Buku, Keranjang, Tas, Antrean Prioritas, Leaderboard), DLL (Riwayat, Undo), Circular DLL (Playlist Musik), dan Circular LL (Rotasi Dokter). |
| 11 | **Recursion** | `src/campus_modules.c`, `src/town_modules.c` | `quickSortRankingRekursif()`, `hitungTotalStokBukuRekursif()`, `hitungTotalKeranjangRekursif()`, `cariKursiBerdampinganRekursif()`, `hitungTotalDurasiRekursif()`, `floodFillArcade()`. |
