# Kentingan Days: The FATISDA Chronicles

> **Visual Novel Life-Sim RPG berbasis CLI dalam Bahasa C (C99)**  
> Mengadaptasi mekanik seri *Persona* dengan latar kehidupan mahasiswa baru **S1 Informatika**, Fakultas Teknologi Informasi dan Sains Data (FATISDA), Universitas Sebelas Maret (UNS), Surakarta.

---

## Identitas Akademik

| Keterangan | Detail |
|---|---|
| **Nama Mahasiswa** | Rayhan Fahrezi Setiawan |
| **NIM** | `21114012610126` |
| **Program Studi** | S1 Informatika |
| **Fakultas / Universitas** | Fakultas Teknologi Informasi dan Sains Data (FATISDA) — Universitas Sebelas Maret (UNS) |
| **Mata Kuliah** | Praktikum Konsep Pemrograman — Kelas B (Semester Ganjil 2026–2027) |
| **Dosen Pengampu** | Drs. Bambang Harjito, M.App.Sc., Ph.D. |
| **Asisten Praktikum** | Okto Ramadhan & Imam Alfandiyansa |

---

## Fitur Utama & Dual Mode

Agar ramah bagi pemain baru sekaligus praktis untuk keperluan evaluasi praktikum, aplikasi menyediakan **Dual Mode**:

1. **`[1] Campaign Mode` (Story & Canon Events — 14 Hari Padat)**  
   Mengikuti garis besar perjalanan satu semester pertama mahasiswa baru FATISDA UNS dengan **Objective Tracker** di HUD agar alur tetap terarah:
   - **Arc 1 (Hari 1–3) — PKKMB UNS & FATISDA (*Nawala Kuswa, Murwa Bawana*):** Orientasi tingkat universitas, fakultas (Gugus 7 Ruby *Fatisdairies* & penugasan *Pratanda*), hingga *Nawara Puspa* & Expo Ormawa.
   - **Arc 2 (Hari 4–5) — Learning Labs BEM FATISDA:** Akselerasi teknis *Backend, Git, dan Bahasa C* di UPT TIK.
   - **Arc 3 (Hari 6–7) — SPECTRA 2026:** Tantangan *Codepedia* dan pilihan dialog berbasis Social Stats menghadapi dinamika tata kelola serta advokasi transparansi jadwal.
   - **Arc 4 (Hari 8–9) — Kepanitiaan `CONSTELLA 2026`:** Kolaborasi lintas gugus di Aula FMIPA Lt. 5 (*crowd flow* & konsolidasi angkatan).
   - **Arc 5 (Hari 10–11) — Magang BEM FATISDA:** Memahami tata kelola program kerja dan birokrasi kemahasiswaan dari dalam.
   - **Arc 6 (Hari 12–14) — Final Sprint Proyek Akhir & Pekan UAS:** Pengumpulan proyek akhir 4 mata kuliah dan penentuan **Multiple Endings** (*True Ending*, *Good Ending*, *Crunch Ending*).

2. **`[2] Freeplay / Mode Asisten` (Sandbox Penilaian Praktikum)**  
   Seluruh 8 lokasi dan seluruh fitur Tema 1–8 langsung terbuka sejak awal tanpa batasan hari maupun SP, dilengkapi menu `[4] Panduan Cepat & Peta 11 Materi Praktikum` untuk inspeksi instan.

---

## Struktur Navigasi & Simulasi Waktu Realistis

- **Menu Utama Ringkas (6 Opsi):** Memisahkan navigasi utama (`1. Peta Kentingan`, `2. Aksi Cepat`, `3. Event Cerita`, `4. Panduan & Peta Materi`, `5. Save`, `6. Pengaturan`) agar layar CLI tetap lega dan mudah dipahami.
- **Konsumsi Slot Waktu (*Time-Consuming*):** Aktivitas utama (kuliah, baca buku, kerja part-time, layanan klinik, menonton bioskop, bermain arcade, belajar mandiri/kelompok) memajukan `+1` slot waktu (Pagi → Sore → Malam → Hari berikutnya) sehingga tidak dapat di-*spam* di slot yang sama.
- **Jadwal Buka/Tutup Kampus:** Pada hari **Sabtu & Minggu** (serta malam hari), gedung perkuliahan FATISDA (FMIPA B Lt.4, Pascasarjana, UPT TIK) tutup; Perpustakaan Pusat UNS buka terbatas pada **Sabtu Pagi** dan tutup hari Minggu. Sebagai gantinya, tersedia opsi **Belajar Mandiri** dan **Belajar Kelompok Bersama Teman** di Kost Jebres maupun lewat menu **Aksi Cepat**.

---

## Peta Lokasi & Integrasi 8 Tema Praktikum

| Menu | Lokasi di Kentingan / Solo | Tema Terkait | Implementasi Struktur Data & Algoritma |
|---:|---|---|---|
| **1** | **Perkuliahan FATISDA** *(Gedung B FMIPA Lt.4, Sekolah Pascasarjana, UPT TIK)* | Tema 3 — KHS & Nilai Mahasiswa | Array 2D nilai 4 mata kuliah nyata (*Konsep Pemrograman, Sistem Digital, Statistika Probabilitas, Kalkulus*), tambah/hapus mahasiswa, `nested if` konversi huruf, hitung IPK × SKS, **Quick Sort Rekursif**, & kuis interaktif. |
| **2** | **Perpustakaan Pusat UNS** | Tema 1 — Manajemen Perpustakaan | **Single Linked List** katalog buku (tambah, edit, hapus, cari `strstr`), pinjam/kembali + denda, **Doubly Linked List** riwayat maju/mundur, baca buku tambah Social Stat, & rekursi total stok. |
| **3** | **Minimarket Ngoresan** | Tema 2 — Kasir Minimarket | **Single Linked List** keranjang belanja, rekursi total harga, diskon 10%, cetak struk, kerja part-time, **Array 2D** rekap penjualan harian, & transfer item ke Tas. |
| **4** | **Klinik Pratama UNS** | Tema 4 — Antrean Klinik | **Single Linked List** antrean prioritas (darurat/lansia menyela), **Circular Linked List** rotasi jadwal dokter jaga, **Doubly Linked List** riwayat pasien dilayani, & berobat. |
| **5** | **Velvet Cinema (Solo Paragon)** | Tema 5 — Reservasi Bioskop | 3 pilihan film & jadwal, **Array 2D** denah kursi (`nested loop`), tarif otomatis Weekday/Weekend/VIP, rekursi cari kursi berdampingan, & ajak Confidant. |
| **6** | **Kost Jebres & Pemutar Musik** | Tema 6 — Playlist Musik | **Circular Doubly Linked List** (`next`/`prev`/Repeat All), tambah/hapus/cari lagu, **sort judul/durasi**, mode *Shuffle*, rekursi total durasi, & tidur/ganti hari. |
| **7** | **Tas Pemain & Gudang Logistik** | Tema 7 — Inventaris Gudang | **Nested Struct** (`BarangInv` + `Supplier`), peringatan stok menipis, pakai item HP/SP dari **Single Linked List** Tas, & beri hadiah ke Confidant. |
| **8** | **Cognitive Palace / Arcade** | Tema 8 — Game Berbasis Papan | *Shadow Sweep* (Minesweeper 2D + **Flood Fill Rekursif** + **Doubly Linked List Undo**), *Tic-Tac-Toe vs Cognitive AI*, & Leaderboard (**Single Linked List**). |

---

## Struktur Direktori

```text
Kentingan_Days_FATISDA/
├── src/
│   ├── kentingan.h       # Konstanta, enum, struct, dan prototipe seluruh fungsi
│   ├── main.c            # Entry point, dual mode, HUD Persona-style, & loop menu utama
│   ├── utils.c           # Validasi input aman (fgets/sscanf), ANSI theme, & konversi nilai
│   ├── storage.c         # Auto-seed, alokasi Linked List, save/load atomik, & free() memori
│   ├── story_events.c    # 6 Canon Events, Objective Tracker, & Multiple Endings
│   ├── campus_modules.c  # Modul Perkuliahan FATISDA, Perpustakaan Pusat, & Klinik Pratama
│   └── town_modules.c    # Modul Minimarket, Tas/Gudang, Bioskop, Kost Musik, & Arcade
├── test/
│   ├── uat_test.py       # Skrip uji otomatis end-to-end (14 skenario)
│   └── UAT_LOG.md        # Log hasil pengujian UAT terbaru
├── doc/
│   └── README.md         # Catatan dokumentasi teknis tambahan
├── Makefile              # Target kompilasi, clean, dan test
├── build.bat             # Skrip build & run sekali klik untuk Windows
├── .gitignore
└── README.md
```

---

## Cara Kompilasi & Menjalankan

### Windows (via Command Prompt / PowerShell)
```powershell
gcc -Wall -Wextra -std=c99 src/main.c src/utils.c src/storage.c src/story_events.c src/campus_modules.c src/town_modules.c -o kentingan_days.exe -lm
.\kentingan_days.exe
```
Atau jalankan langsung `build.bat`. Untuk terminal tanpa dukungan warna ANSI, gunakan flag `--plain`:
```powershell
.\kentingan_days.exe --plain
```

### Linux / macOS / MSYS2 (via `make`)
```bash
make
./kentingan_days
```

---

## Pengujian Otomatis (UAT)

Seluruh skenario (Startup Dual Mode, validasi anti-crash, seluruh 8 modul lokasi, 6 Canon Events hingga Ending, serta Save/Load atomik) diuji secara otomatis:
```bash
python test/uat_test.py
```
Hasil pengujian terbaru tercatat di [`test/UAT_LOG.md`](test/UAT_LOG.md) dengan status **14/14 PASSED** dan kompilasi **0 errors, 0 warnings**.
