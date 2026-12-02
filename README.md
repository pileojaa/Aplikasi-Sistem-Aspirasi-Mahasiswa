# Sistem Aspirasi Mahasiswa

Aplikasi desktop (C++17 + Qt 6 Widgets) untuk menampung aspirasi mahasiswa.
Mahasiswa memilih masalah kampus yang paling mendesak atau mengajukan masalah baru,
lalu admin merekap **Top 3 masalah** per semester dan menutup semester.

## Fitur

- **Formulir Aspirasi** – kirim suara (nama, NIM, fakultas, jurusan, pilihan masalah, keterangan) atau ajukan masalah baru.
- **Daftar Masalah** – lihat semua masalah, dapat difilter per kelompok (Administrasi, Akademik, Fasilitas).
- **Daftar Pemilih** – lihat dan cari data pemilih.
- **Laporan Rekap** – ringkasan hasil suara.
- **Admin** (dilindungi PIN) – proses Top 3 dan tutup semester (Top 3 ditandai tuntas).
- Data tersimpan otomatis ke file teks di folder program.

## Struktur Proyek

```
SistemAspirasiMahasiswa/
├── CMakeLists.txt
├── README.md
├── src/
│   ├── main.cpp              # titik masuk aplikasi Qt
│   ├── gui/                  # tampilan (Qt): MainWindow
│   │   ├── mainwindow.h
│   │   └── mainwindow.cpp
│   └── logika/               # logika aplikasi (tanpa Qt)
│       ├── data.*            # konstanta & data global
│       ├── utilitas.*        # fungsi bantu
│       ├── masalah.*         # pengelolaan daftar masalah
│       ├── validasi.*        # validasi input (NIM, dll.)
│       ├── penyimpanan.*     # simpan/muat file teks
│       └── logika.*          # alur utama (kirim suara, Top 3, laporan)
└── prototype/
    └── Aspirasiqt/           # prototipe Qt Design Studio (tidak ikut build)
```

## Build

Prasyarat: CMake ≥ 3.16, compiler C++17, dan Qt 6 (modul Widgets).

```bash
cmake -S . -B build
cmake --build build
```

Atau buka `CMakeLists.txt` langsung dengan **Qt Creator**.

## Konfigurasi

Ubah di `src/logika/data.h`:

| Konstanta | Fungsi | Default |
|-----------|--------|---------|
| `NIM_MIN` / `NIM_MAX` | Panjang NIM yang valid | 11 / 12 |
| `PIN_ADMIN` | PIN masuk admin | `1234` |

> Ganti `PIN_ADMIN` sebelum aplikasi dipakai sungguhan.

## Data

File `data_masalah.txt`, `data_pemilih.txt`, dan `data_semester.txt` dibuat otomatis
di folder yang sama dengan program saat dijalankan. File ini diabaikan oleh Git (lihat `.gitignore`).
