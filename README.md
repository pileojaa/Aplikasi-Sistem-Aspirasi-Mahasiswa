<div align="center">

# 🎓 Sistem Aspirasi Mahasiswa

**Suarakan masalah kampus, temukan prioritasnya.**

Aplikasi desktop untuk menampung aspirasi mahasiswa dan merekap **Top 3 masalah paling mendesak** setiap semester.

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![Qt 6](https://img.shields.io/badge/Qt-6%20Widgets-41CD52?logo=qt&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-%E2%89%A5%203.16-064F8C?logo=cmake&logoColor=white)
![License](https://img.shields.io/badge/License-MIT-yellow.svg)

</div>

---

## 📖 Tentang Proyek

Banyak masalah kampus (administrasi, akademik, fasilitas) tidak pernah terdata dengan jelas.
Sistem ini memberi mahasiswa satu tempat untuk **memilih masalah yang paling mendesak** atau
**mengajukan masalah baru**. Di akhir semester, admin merekap suara terbanyak menjadi
**Top 3 prioritas**, lalu menutup semester dan menandai ketiganya sebagai *tuntas*.

## ✨ Fitur

| Tab | Fungsi |
|-----|--------|
| 📝 **Formulir Aspirasi** | Kirim suara (nama, NIM, fakultas, jurusan, pilihan masalah, keterangan) atau ajukan masalah baru |
| 📋 **Daftar Masalah** | Lihat semua masalah, dapat difilter per kelompok: *Administrasi*, *Akademik*, *Fasilitas* |
| 👥 **Daftar Pemilih** | Lihat dan cari data pemilih |
| 📊 **Laporan Rekap** | Ringkasan hasil suara |
| 🔐 **Admin** (PIN) | Proses Top 3 dan tutup semester (Top 3 ditandai tuntas) |

**Aturan penting**

- Satu NIM hanya dapat memilih **satu kali**.
- NIM harus berupa angka dengan panjang **11–12 digit** (dapat diubah, lihat [Konfigurasi](#️-konfigurasi)).
- Data disimpan otomatis dan dimuat kembali saat aplikasi dibuka.

## 🚀 Memulai

### Prasyarat

- **CMake** ≥ 3.16
- Compiler **C++17** (GCC, Clang, atau MSVC/MinGW)
- **Qt 6** dengan modul *Widgets*

### Build dari terminal

```bash
git clone <url-repositori>
cd SistemAspirasiMahasiswa

cmake -S . -B build
cmake --build build
```

Hasil build berupa executable `AspirasiMahasiswa` di dalam folder `build/`.

### Build dengan Qt Creator

1. Buka **File → Open File or Project…**
2. Pilih `CMakeLists.txt`
3. Pilih kit Qt 6, lalu tekan **Run** (`Ctrl+R`)

> 💡 Jika CMake tidak menemukan Qt, tambahkan `-DCMAKE_PREFIX_PATH=<folder-instalasi-Qt>`
> pada perintah `cmake` pertama.

## ⚙️ Konfigurasi

Ubah di [`src/logika/data.h`](src/logika/data.h), lalu build ulang:

| Konstanta | Fungsi | Default |
|-----------|--------|:-------:|
| `NIM_MIN` / `NIM_MAX` | Rentang panjang NIM yang valid | `11` / `12` |
| `PIN_ADMIN` | PIN untuk masuk ke tab Admin | `1234` |
| `MAX_MASALAH` | Kapasitas daftar masalah | `50` |
| `MAX_PEMILIH` | Kapasitas jumlah pemilih | `200` |

> ⚠️ **Ganti `PIN_ADMIN` sebelum aplikasi dipakai sungguhan.**

## 🗂️ Struktur Proyek

```
SistemAspirasiMahasiswa/
├── CMakeLists.txt
├── README.md
├── LICENSE.md
└── src/
    ├── main.cpp              # titik masuk aplikasi Qt
    ├── gui/                  # tampilan (Qt)
    │   ├── mainwindow.h
    │   └── mainwindow.cpp
    └── logika/               # logika aplikasi (tanpa Qt)
        ├── data.*            # konstanta & data global
        ├── utilitas.*        # fungsi bantu
        ├── masalah.*         # pengelolaan daftar masalah
        ├── validasi.*        # validasi input (NIM, dll.)
        ├── penyimpanan.*     # simpan/muat file teks
        └── aspirasi.*        # alur utama (kirim suara, Top 3, laporan)
```

**Arsitektur:** kode dipisah menjadi dua lapisan. Folder `logika/` murni C++ standar
(tanpa Qt) sehingga mudah diuji dan dipakai ulang, sedangkan `gui/` hanya menampilkan
hasil dan meneruskan input ke lapisan logika. Semua `#include` relatif terhadap `src/`,
misalnya `#include "logika/data.h"`.

## 💾 Penyimpanan Data

Tiga file teks dibuat otomatis di folder yang sama dengan program saat dijalankan:

| File | Isi |
|------|-----|
| `data_masalah.txt` | Daftar masalah, kelompok, dan status tuntas |
| `data_pemilih.txt` | Data pemilih beserta pilihan dan keterangannya |
| `data_semester.txt` | Hasil Top 3 dan status proses/tutup tiap semester |

File ini berisi data pribadi mahasiswa dan diabaikan oleh Git (lihat `.gitignore`).
Untuk mengulang dari awal, tutup aplikasi lalu hapus ketiga file tersebut.

## 🤝 Berkontribusi

Saran dan perbaikan sangat diterima.

1. *Fork* repositori ini
2. Buat branch fitur: `git checkout -b fitur/nama-fitur`
3. *Commit* perubahan: `git commit -m "Tambah nama-fitur"`
4. *Push* dan buka *Pull Request*

## 📄 Lisensi

Dirilis di bawah [Lisensi MIT](LICENSE.md) © 2026 pileojaa.
