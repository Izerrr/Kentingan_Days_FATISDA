import os
import subprocess
import sys

BASE_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
EXE_PATH = os.path.join(BASE_DIR, "kentingan_days.exe")
SAVE_PATH = os.path.join(BASE_DIR, "kentingan_save.dat")
LOG_PATH = os.path.join(BASE_DIR, "test", "UAT_LOG.md")


def run_scenario(name, inputs, expected_substrings):
    if os.path.exists(SAVE_PATH):
        os.remove(SAVE_PATH)

    payload = "\n".join(inputs) + "\n"
    proc = subprocess.run(
        [EXE_PATH, "--plain"],
        input=payload,
        text=True,
        capture_output=True,
        cwd=BASE_DIR,
        timeout=10,
    )
    out = proc.stdout + "\n" + proc.stderr
    missing = [s for s in expected_substrings if s not in out]
    passed = (proc.returncode == 0) and (len(missing) == 0)
    return {
        "name": name,
        "passed": passed,
        "returncode": proc.returncode,
        "missing": missing,
        "output": out,
    }


def main():
    if not os.path.exists(EXE_PATH):
        print(f"ERROR: {EXE_PATH} tidak ditemukan. Kompilasi terlebih dahulu.")
        sys.exit(1)

    scenarios = [
        (
            "U01 - Startup Campaign Mode, HUD Polos & Exit",
            ["1", "Rayhan", "21114012610126", "0"],
            ["KENTINGAN DAYS", "THE FATISDA CHRONICLES  -  S1 Informatika UNS", "Mahasiswa : Rayhan", "Mode: CAMPAIGN", "Seluruh memori dinamis telah dibebaskan"],
        ),
        (
            "U02 - Startup Freeplay/Asisten Mode & Peta 11 Materi",
            ["2", "Rayhan", "21114012610126", "4", "0"],
            ["Mode: FREEPLAY/ASISTEN", "PANDUAN CEPAT & PETA 11 MATERI PRAKTIKUM", "Recursion"],
        ),
        (
            "U03 - Validasi Input Aman (Anti-Crash)",
            ["2", "Rayhan", "21114012610126", "bukanangka", "99", "0"],
            ["Input tidak valid", "Masukkan angka antara 0 hingga 6", "Seluruh memori dinamis telah dibebaskan"],
        ),
        (
            "U04 - Peta Kentingan & Perkuliahan FATISDA (KHS, Tambah/Hapus Mhs, QuickSort, Kuliah)",
            ["2", "Rayhan", "21114012610126", "1", "1", "1", "3", "Bima F26", "2", "4", "1", "95", "4", "4", "5", "1", "2", "6", "Rayhan", "0", "0", "0"],
            ["PETA KENTINGAN & KOTA SOLO", "KARTU HASIL STUDI (KHS)", "RANKING MAHASISWA (Quick Sort Rekursif)", "Bima F26", "[BENAR!]"],
        ),
        (
            "U05 - Perpustakaan Pusat UNS (SLL Buku, Edit, Cari, Pinjam/Kembali, DLL Riwayat, Baca)",
            ["2", "Rayhan", "21114012610126", "1", "2", "1", "2", "209", "Struktur Data", "Wiranto", "2", "3", "209", "Clean Code C", "R. Martin", "3", "4", "Clean", "6", "209", "7", "209", "8", "2", "9", "209", "0", "0", "0"],
            ["Total eksemplar buku di katalog (Rekursif)", "Clean Code C", "RIWAYAT PEMINJAMAN PERPUSTAKAAN PUSAT UNS", "Membaca 'Clean Code C'"],
        ),
        (
            "U06 - Minimarket Ngoresan & Tas/Gudang (Tema 2 + Tema 7 Nested Struct + Rekap 2D)",
            ["2", "Rayhan", "21114012610126", "1", "4", "1", "2", "4", "2", "0", "60000", "3", "4", "0", "7", "1", "1", "2", "3", "1", "5", "0", "0", "0"],
            ["STRUK BELANJA MINIMARKET NGORESAN", "Diskon 10%", "REKAP PENJUALAN HARI KE-1", "ISI TAS PEMAIN", "LAPORAN GUDANG LOGISTIK", "[PERINGATAN: STOK MENIPIS!]"],
        ),
        (
            "U07 - Klinik Pratama UNS (SLL Prioritas + Circular LL Dokter + DLL Riwayat + Berobat)",
            ["2", "Rayhan", "21114012610126", "1", "3", "1", "2", "Andi", "Demam tinggi", "1", "3", "4", "5", "2", "6", "0", "0", "0"],
            ["ANTREAN PASIEN KLINIK PRATAMA UNS", "PRIORITAS/DARURAT", "[ROTASI] Shift berganti ke:", "RIWAYAT PASIEN DILAYANI", "HP & SP kembali penuh"],
        ),
        (
            "U08 - Velvet Cinema Solo Paragon (Multi-Film, Denah 2D, Rekursi, Confidant)",
            ["2", "Rayhan", "21114012610126", "1", "5", "1", "2", "2", "4", "3", "3", "1", "1", "1", "2", "5", "1", "1", "0", "0", "0"],
            ["[ LAYAR VELVET CINEMA ]", "[KETEMU] 3 kursi kosong bersebelahan", "Kursi A1 dipesan", "Kursi A1 dibatalkan"],
        ),
        (
            "U09 - Kost Jebres & Musik (Circular DLL, Sort, Shuffle, Belajar Mandiri/Kelompok, Tidur)",
            ["2", "Rayhan", "21114012610126", "1", "6", "1", "2", "3", "4", "5", "9", "Last Surprise", "Lyn", "235", "8", "2", "7", "Last", "6", "9", "11", "12", "1", "10", "0", "0", "0"],
            ["PLAYLIST KOST JEBRES", "Total durasi playlist (Rekursif)", "[SHUFFLE]", "Playlist berhasil diurutkan", "Lagu ID 9 dihapus", "Belajar Mandiri di Kost Jebres"],
        ),
        (
            "U10 - Cognitive Palace Arcade (Shadow Sweep + Undo DLL, Tic-Tac-Toe AI, Leaderboard)",
            ["2", "Rayhan", "21114012610126", "1", "8", "1", "1", "1", "9", "0", "2", "1", "1", "0", "3", "0", "0", "0"],
            ["COGNITIVE PALACE / ARCADE", "LEADERBOARD COGNITIVE PALACE"],
        ),
        (
            "U11 - Kampus Tutup di Akhir Pekan (Sabtu/Minggu) & Aksi Cepat Belajar Kelompok",
            [
                "1", "Rayhan", "21114012610126",
                "2", "4", "2", "4", "2", "4", "2", "4", "2", "4",  # Tidur 5x -> Hari 6 (Sabtu Pagi)
                "1", "1", "5", "0",                                # Coba kuliah di Sabtu -> TUTUP!
                "2", "2", "1",                                     # Aksi Cepat Belajar Kelompok di Sabtu!
                "0"
            ],
            ["[KAMPUS TUTUP]", "Sabtu", "Belajar Kelompok", "Knowledge +4"],
        ),
        (
            "U12 - Canon Event Story, Pengaturan & Campaign Ending",
            [
                "1", "Rayhan", "21114012610126",
                "3", "1",                 # Arc 1: PKKMB (hari->3)
                "2", "4",                 # Tidur -> Hari 4 (Arc 2)
                "3", "1",                 # Arc 2: Learning Labs
                "2", "4", "2", "4",       # Tidur -> Hari 6 (Arc 3)
                "3", "2",                 # Arc 3: SPECTRA
                "2", "4", "2", "4",       # Tidur -> Hari 8 (Arc 4)
                "3", "1",                 # Arc 4: CONSTELLA
                "2", "4", "2", "4",       # Tidur -> Hari 10 (Arc 5)
                "3",                      # Arc 5: Magang BEM
                "2", "4", "2", "4",       # Tidur -> Hari 12 (Arc 6)
                "3",                      # Arc 6: UAS Sprint -> Ending
                "6", "1", "2", "0",       # Pengaturan: Toggle Warna & Mode
                "0"
            ],
            ["EVALUASI AKHIR SEMESTER 1", "ENDING:", "Warna ANSI: ON"],
        ),
        (
            "U13 - Save Atomik ke kentingan_save.dat",
            ["1", "Rayhan", "21114012610126", "5", "0"],
            ["Progress tersimpan secara atomik"],
        ),
    ]

    results = []
    for name, inputs, expected in scenarios:
        res = run_scenario(name, inputs, expected)
        results.append(res)
        status = "PASS" if res["passed"] else "FAIL"
        print(f"[{status}] {name}")
        if not res["passed"]:
            print(f"       ReturnCode: {res['returncode']}, Missing: {res['missing']}")

    # U14 - Load Game dari kentingan_save.dat yang tersisa dari U13
    load_payload = "\n".join(["1", "0"]) + "\n"
    proc_load = subprocess.run(
        [EXE_PATH, "--plain"],
        input=load_payload,
        text=True,
        capture_output=True,
        cwd=BASE_DIR,
        timeout=10,
    )
    load_out = proc_load.stdout + "\n" + proc_load.stderr
    load_ok = (
        proc_load.returncode == 0
        and "Save data 'kentingan_save.dat' ditemukan" in load_out
        and "Mahasiswa : Rayhan" in load_out
        and "(21114012610126)" in load_out
    )
    results.append({
        "name": "U14 - Load Game dari kentingan_save.dat",
        "passed": load_ok,
        "returncode": proc_load.returncode,
        "missing": [] if load_ok else ["Load Game failed"],
        "output": load_out,
    })
    print(f"[{'PASS' if load_ok else 'FAIL'}] U14 - Load Game dari kentingan_save.dat")

    if os.path.exists(SAVE_PATH):
        os.remove(SAVE_PATH)

    total = len(results)
    passed_count = sum(1 for r in results if r["passed"])

    with open(LOG_PATH, "w", encoding="utf-8") as f:
        f.write("# UAT Execution Log - Kentingan Days: The FATISDA Chronicles\n\n")
        f.write(f"**Summary:** {passed_count}/{total} PASSED ({(passed_count/total)*100:.1f}%)\n\n")
        f.write("| ID & Skenario | Status | Return Code |\n")
        f.write("|---|---|---|\n")
        for r in results:
            st = "PASS" if r["passed"] else "FAIL"
            f.write(f"| {r['name']} | {st} | {r['returncode']} |\n")

    print(f"\nUAT COMPLETE: {passed_count}/{total} PASSED")
    if passed_count != total:
        sys.exit(1)


if __name__ == "__main__":
    main()
