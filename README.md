# Sistem Aspirasi Mahasiswa

Aplikasi desktop untuk mengumpulkan suara mahasiswa tentang masalah kampus dan merekap tiga masalah yang paling mendesak setiap semester.

Dibuat dengan C++17 dan Qt 6 (Widgets), dibangun memakai CMake. Data disimpan di file teks, tanpa database.

## Ringkasan

Setiap mahasiswa memilih satu masalah kampus yang paling mendesak, atau mengajukan masalah baru. Di akhir semester, admin merekap **Top 3** masalah dengan suara terbanyak, lalu menutup semester. Tiga masalah tersebut berstatus **TUNTAS** dan tidak bisa dipilih lagi.

Aturan utama:

- Satu NIM hanya boleh memberi satu suara.
- NIM harus berupa angka sepanjang 11 sampai 12 digit.
- Masalah dikelompokkan menjadi Administrasi, Akademik, dan Fasilitas.
- Pengelolaan semester dilindungi PIN admin.
- Siklus dibatasi dua semester. Semester 2 baru bisa diproses setelah Semester 1 ditutup.
- Data tersimpan otomatis setiap ada perubahan.

Kapasitas bawaan: 50 masalah dan 200 pemilih.

## Fitur

| Tab | Fungsi |
|-----|--------|
| Formulir Aspirasi | Mengirim suara atau mengajukan masalah baru. |
| Daftar Masalah | Melihat semua masalah, jumlah suara, dan statusnya. Bisa difilter per kelompok. |
| Daftar Pemilih | Melihat data pemilih dan mencari berdasarkan NIM atau nama. |
| Laporan Rekap | Total masalah, total pemilih, distribusi suara per kelompok, dan status tiap semester. |
| Admin | Proses Top 3 dan tutup semester (perlu PIN). |

## Instalasi

Prasyarat: CMake 3.16 atau lebih baru, compiler C++17, dan Qt 6 dengan modul Widgets.

```bash
git clone https://github.com/pileojaa/Aplikasi-Sistem-Aspirasi-Mahasiswa.git
cd Aplikasi-Sistem-Aspirasi-Mahasiswa

cmake -S . -B build
cmake --build build
```

Jalankan `AspirasiMahasiswa` (atau `AspirasiMahasiswa.exe` di Windows) dari folder `build`. Jika Qt tidak ditemukan, tambahkan `-DCMAKE_PREFIX_PATH=<folder Qt>/<versi>/<kit>` pada perintah `cmake` pertama.

Dengan Qt Creator, cukup buka `CMakeLists.txt`, pilih kit Qt 6, lalu jalankan.

Pada peluncuran pertama, aplikasi membuat tiga file data di folder yang sama dengan executable dan mengisi lima masalah awal:

| No | Masalah | Kelompok |
|----|---------|----------|
| 1 | Kualitas Dosen | Akademik |
| 2 | Fasilitas Gedung | Fasilitas |
| 3 | Renovasi Gedung Kelas | Fasilitas |
| 4 | Internet & WiFi Kampus | Administrasi |
| 5 | Kegiatan Diluar Matakuliah | Akademik |

## Panduan Penggunaan

### Untuk mahasiswa

1. Buka tab **Formulir Aspirasi**.
2. Isi **Nama**, **NIM** (angka saja, 11 sampai 12 digit), **Fakultas**, dan **Jurusan**.
3. Pada **Masalah dipilih**, pilih salah satu masalah dari daftar.
   - Untuk mengajukan masalah baru, pilih `-- Ajukan masalah baru --`. Kotak **Masalah baru** akan muncul, lalu pilih **Kelompok** dan tulis masalahnya.
4. Isi **Keterangan** bila perlu. Kolom ini boleh dikosongkan.
5. Klik **Kirim Aspirasi**. Pesan konfirmasi muncul jika suara berhasil dicatat.

Hal yang perlu diperhatikan:

- Satu NIM hanya bisa mengirim satu kali. Pengiriman kedua akan ditolak.
- Masalah berstatus **TUNTAS** tidak bisa dipilih.
- Masalah baru yang diajukan langsung masuk ke daftar dan menerima suara pengaju sebagai suara pertamanya.

### Melihat data

- **Daftar Masalah**: gunakan menu *Filter kelompok* untuk menyaring berdasarkan Administrasi, Akademik, atau Fasilitas.
- **Daftar Pemilih**: ketik NIM atau nama pada kolom pencarian.
- **Laporan Rekap**: menampilkan ringkasan seluruh data dan hasil Top 3 yang sudah diproses.

### Untuk admin

1. Buka tab **Admin**, masukkan **PIN** (bawaan `1234`), lalu klik **Masuk** atau tekan Enter. Label berubah dari *Terkunci* menjadi *Terbuka*.
2. Pilih **Semester 1** atau **Semester 2**.
3. Klik **Proses Top 3**. Hasilnya tampil di panel dan di tab **Laporan Rekap**. Proses boleh diulang selama semester belum ditutup, dan hasil terakhir yang dipakai.
4. Klik **Tutup Semester** dan konfirmasi. Tiga masalah teratas ditandai **TUNTAS**. Langkah ini tidak bisa dibatalkan.
5. Klik **Kunci** setelah selesai.

Aturan semester:

- Semester yang sudah ditutup tidak bisa diproses ulang.
- Semester tidak bisa ditutup sebelum diproses.
- Semester 2 hanya bisa diproses setelah Semester 1 ditutup.

### Cara Top 3 dihitung

Pilih tiga kali, berurutan dari peringkat 1 sampai 3. Pada tiap putaran dipilih masalah dengan suara terbanyak yang belum tuntas, belum terpilih di putaran sebelumnya, dan punya lebih dari nol suara. Bila suara sama, masalah dengan nomor urut lebih kecil menang. Jika tidak ada masalah yang memenuhi syarat, slot tersebut ditampilkan sebagai *[Tidak ada masalah tersisa]*.

## Penyimpanan Data

Tiga file dibuat otomatis di folder executable, dengan kolom dipisahkan tanda `|`:

| File | Isi |
|------|-----|
| `data_masalah.txt` | `nama\|kelompok\|status` |
| `data_pemilih.txt` | `nama\|nim\|fakultas\|jurusan\|masalahDipilih\|keterangan` |
| `data_semester.txt` | Dua baris (Semester 1 dan 2): `diproses\|ditutup\|top3[0]\|top3[1]\|top3[2]` |

Untuk mengulang dari awal, tutup aplikasi lalu hapus ketiga file tersebut.

## Konfigurasi

Ubah nilai berikut di `src/core/data.h`, lalu build ulang.

| Konstanta | Fungsi | Bawaan |
|-----------|--------|--------|
| `NIM_MIN`, `NIM_MAX` | Panjang NIM yang valid | 11 dan 12 |
| `PIN_ADMIN` | PIN admin | `"1234"` |
| `MAX_MASALAH` | Kapasitas masalah | 50 |
| `MAX_PEMILIH` | Kapasitas pemilih | 200 |

Ganti `PIN_ADMIN` sebelum aplikasi dipakai sungguhan.

## Struktur Proyek

```
.
├── CMakeLists.txt
├── LICENSE
├── README.md
└── src/
    ├── app/    main.cpp (titik masuk)
    ├── core/   logika aplikasi tanpa Qt: data, validasi, masalah,
    │           penyimpanan, utilitas, aspirasi
    └── ui/     mainwindow (lima tab dan tema tampilan)
```

Logika di `core` tidak mencetak apa pun. Hasilnya dikembalikan sebagai teks, lalu `ui` yang menampilkannya. Pemisahan ini memudahkan pengujian dan penggunaan ulang di antarmuka lain.

## Pemecahan Masalah

| Gejala | Penyebab dan solusi |
|--------|---------------------|
| `Could not find Qt6` | Atur `CMAKE_PREFIX_PATH` ke folder instalasi Qt. |
| DLL hilang di Windows | Jalankan `windeployqt AspirasiMahasiswa.exe` di folder executable. |
| Data tidak muncul | File dicari di folder executable, bukan folder kerja terminal. Jalankan dari build yang sama. |
| Aplikasi langsung tertutup saat dibuka | File `data_*.txt` kemungkinan rusak. Perbaiki formatnya atau hapus file untuk reset. |
| Pemilih tidak bisa memilih suatu masalah | Masalah itu sudah TUNTAS. |
| Semester 2 tidak bisa diproses | Tutup Semester 1 terlebih dahulu. |
| "Jumlah pemilih sudah penuh" | Batas 200 tercapai. Naikkan `MAX_PEMILIH` dan build ulang. |

## Batasan yang Diketahui

- Kapasitas tetap karena memakai array statis.
- PIN tertanam di kode sebagai teks biasa.
- File data tidak dienkripsi dan tidak aman bila dua instance berjalan bersamaan.
- Pemuatan data memakai `stoi` tanpa penanganan galat, sehingga file yang rusak dapat menghentikan aplikasi.
- Nama dan NIM pemilih tampil di tab Daftar Pemilih tanpa pembatasan akses.
- Siklus dibatasi dua semester.

## Rencana Pengembangan

- Ganti array statis dengan `std::vector`.
- Tangani galat saat memuat data.
- Simpan PIN sebagai hash di file konfigurasi.
- Ekspor laporan ke CSV atau PDF.
- Sembunyikan data pemilih dari non-admin.
- Tambahkan unit test untuk modul `core`.

## Lisensi

Dirilis di bawah [Lisensi MIT](LICENSE). Copyright (c) 2026 pileojaa.
