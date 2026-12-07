<div align="center">

# 🎓 Sistem Aspirasi Mahasiswa

**Aplikasi desktop untuk menyalurkan suara mahasiswa dan merekap masalah kampus yang paling mendesak.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![Qt](https://img.shields.io/badge/Qt-6%20Widgets-41CD52?logo=qt&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-%E2%89%A53.16-064F8C?logo=cmake&logoColor=white)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey)
![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)

</div>

---

## 📖 Tentang Aplikasi

Mahasiswa memilih **satu masalah kampus** yang paling mendesak, atau mengajukan masalah baru. Setiap semester, admin merekap **Top 3 masalah** dengan suara terbanyak, lalu menutup semester sehingga ketiganya ditandai **TUNTAS** dan tidak bisa dipilih lagi.

**Aturan inti**

- 🗳️ **1 NIM = 1 suara**
- 🏆 **Top 3** per semester, dihitung dari suara terbanyak
- ✅ Masalah Top 3 yang sudah ditutup berstatus **tuntas** dan keluar dari pilihan
- 🔐 Pengelolaan semester dilindungi **PIN admin**
- 💾 Data tersimpan otomatis ke file teks, tanpa database

---

## 📑 Daftar Isi

- [Fitur](#-fitur)
- [Mulai Cepat](#-mulai-cepat)
- [Panduan Pengguna](#-panduan-pengguna)
- [Cara Kerja](#-cara-kerja)
- [Arsitektur](#-arsitektur)
- [Referensi Teknis](#-referensi-teknis)
- [Format Data](#-format-data)
- [Konfigurasi](#-konfigurasi)
- [Pemecahan Masalah](#-pemecahan-masalah)
- [Batasan yang Diketahui](#-batasan-yang-diketahui)
- [Ide Pengembangan](#-ide-pengembangan)

---

## ✨ Fitur

| | Fitur | Deskripsi |
|---|-------|-----------|
| 📝 | **Formulir Aspirasi** | Kirim suara (nama, NIM, fakultas, jurusan, pilihan masalah, keterangan) atau ajukan masalah baru. |
| 📋 | **Daftar Masalah** | Semua masalah beserta jumlah suara dan status. Bisa difilter per kelompok. |
| 👥 | **Daftar Pemilih** | Data pemilih dengan pencarian berdasarkan NIM atau nama. |
| 📊 | **Laporan Rekap** | Total masalah, total pemilih, distribusi suara per kelompok, dan status tiap semester. |
| 🔑 | **Panel Admin** | Proses Top 3 dan tutup semester, dilindungi PIN dan dapat dikunci kembali. |
| 💾 | **Simpan Otomatis** | Disimpan setiap ada perubahan dan saat jendela ditutup. |

Kelompok masalah: **Administrasi · Akademik · Fasilitas**

---

## 🚀 Mulai Cepat

**Prasyarat:** CMake ≥ 3.16 · compiler C++17 · Qt 6 (modul Widgets)

```bash
git clone <url-repositori>
cd SistemAspirasiMahasiswa

cmake -S . -B build
cmake --build build
```

Jalankan file `AspirasiMahasiswa` (atau `AspirasiMahasiswa.exe` di Windows) dari folder `build`.

> 💡 **Qt Creator:** cukup buka `CMakeLists.txt`, pilih kit Qt 6, lalu tekan **Run**.

Pada peluncuran pertama, aplikasi membuat tiga file data di samping executable dan mengisi **5 masalah awal**:

| No | Masalah | Kelompok |
|----|---------|----------|
| 1 | Kualitas Dosen | Akademik |
| 2 | Fasilitas Gedung | Fasilitas |
| 3 | Renovasi Gedung Kelas | Fasilitas |
| 4 | Internet & WiFi Kampus | Administrasi |
| 5 | Kegiatan Diluar Matakuliah | Akademik |

---

## 🧭 Panduan Pengguna

### 👩‍🎓 Untuk Mahasiswa

1. Buka tab **Formulir Aspirasi**.
2. Isi **Nama**, **NIM** (angka saja, 11–12 digit), **Fakultas**, dan **Jurusan**.
3. Pada **Masalah dipilih**, pilih salah satu masalah, atau pilih `-- Ajukan masalah baru --`. Bila memilih opsi ini, isi **Kelompok** dan **Masalah** di kotak yang muncul.
4. Tambahkan **Keterangan** (opsional) lalu klik **Kirim Aspirasi**.

Anda hanya bisa mengirim **satu kali** per NIM, dan masalah berstatus *TUNTAS* tidak bisa dipilih.

### 🛠️ Untuk Admin

1. Buka tab **Admin** dan masukkan **PIN** (default `1234`). Label berubah menjadi *Terbuka*.
2. Pilih **Semester 1** atau **Semester 2**.
3. Klik **Proses Top 3** untuk menghitung tiga masalah teratas, lalu cek hasilnya di tab **Laporan Rekap**.
4. Klik **Tutup Semester** dan konfirmasi. Top 3 ditandai **TUNTAS**.
5. Klik **Kunci** setelah selesai.

> ⚠️ Semester 2 baru bisa diproses setelah Semester 1 **ditutup**. Semester yang sudah ditutup tidak bisa diproses ulang.

---

## ⚙️ Cara Kerja

### Alur Pengiriman Suara

```mermaid
flowchart TD
    A([Kirim Aspirasi]) --> B{Kapasitas<br/>pemilih penuh?}
    B -- Ya --> X1[/Ditolak/]
    B -- Tidak --> C{Nama kosong?}
    C -- Ya --> X1
    C -- Tidak --> D{NIM angka<br/>& 11–12 digit?}
    D -- Tidak --> X1
    D -- Ya --> E{NIM sudah<br/>pernah memilih?}
    E -- Ya --> X1
    E -- Tidak --> F{Fakultas & Jurusan<br/>terisi?}
    F -- Tidak --> X1
    F -- Ya --> G{Masalah baru?}
    G -- Ya --> H[Validasi kelompok & teks<br/>→ tambah masalah]
    G -- Tidak --> I{Masalah valid<br/>& belum tuntas?}
    I -- Tidak --> X1
    I -- Ya --> J
    H --> J[Catat suara]
    J --> K[(Simpan ke file)]
    K --> L([Berhasil])
```

### Status Semester

```mermaid
stateDiagram-v2
    [*] --> BelumDiproses
    BelumDiproses --> Diproses: Proses Top 3
    Diproses --> Diproses: Proses ulang<br/>(selama belum ditutup)
    Diproses --> Ditutup: Tutup Semester<br/>(Top 3 → TUNTAS)
    Ditutup --> [*]
```

Syarat tambahan: **Semester 2** hanya dapat diproses jika **Semester 1 sudah ditutup**.

### Algoritma Top 3

Diulang tiga kali (peringkat 1 → 3). Pada tiap putaran dipilih masalah dengan suara terbanyak yang:

- belum berstatus tuntas,
- belum terpilih di putaran sebelumnya,
- memiliki **lebih dari 0 suara**.

Jika tidak ada yang memenuhi, slot diisi `-1` dan ditampilkan sebagai *"[Tidak ada masalah tersisa]"*. Bila suara sama, masalah dengan **nomor urut lebih kecil** menang, karena perbandingan memakai `>` (bukan `>=`).

---

## 🏗️ Arsitektur

```mermaid
flowchart LR
    subgraph GUI["src/gui — Qt"]
        MW[MainWindow<br/>5 tab]
    end
    subgraph LOG["src/logika — C++ murni"]
        L[aspirasi]
        M[masalah]
        V[validasi]
        U[utilitas]
        P[penyimpanan]
        D[(data<br/>array global)]
    end
    F[(data_*.txt)]

    MW --> L
    MW --> M
    MW --> P
    MW --> U
    L --> M & V & P & U
    M --> D
    V --> D
    L --> D
    P <--> D
    P <--> F
```

| Lapisan | Lokasi | Qt? | Tugas |
|---------|--------|:---:|-------|
| **GUI** | `src/gui/` | ✅ | Menampilkan tab, tabel, dialog; memanggil fungsi logika. |
| **Logika** | `src/logika/` | ❌ | Validasi, hitung suara, Top 3, simpan/muat file. |

Fungsi logika **tidak mencetak apa pun**. Hasil dikembalikan sebagai `std::string` (parameter `pesan` atau teks siap tampil), lalu GUI menampilkannya. Pemisahan ini membuat logika mudah diuji dan dipakai ulang di antarmuka lain.

### Struktur Proyek

```
SistemAspirasiMahasiswa/
├── CMakeLists.txt
├── README.md
├── LICENSE.md
├── src/
│   ├── main.cpp                # titik masuk
│   ├── gui/
│   │   ├── mainwindow.h
│   │   └── mainwindow.cpp      # 5 tab + tema/stylesheet
│   └── logika/
│       ├── data.*              # konstanta & array global
│       ├── utilitas.*          # bersihkanTeks, cekPin
│       ├── masalah.*           # tambahMasalah, hitungSuara
│       ├── validasi.*          # formatNIMBenar, sudahMemilih
│       ├── penyimpanan.*       # simpanData, muatData
│       └── aspirasi.*          # alur utama
```

### Alur Peluncuran (`main.cpp`)

1. Membuat `QApplication`.
2. `QDir::setCurrent(applicationDirPath())` agar `data_*.txt` selalu berada di folder program.
3. `inisialisasiData()` memuat data lama, atau mengisi masalah awal jika belum ada.
4. Membuka `MainWindow`. Jika data lama berhasil dimuat, status bar menampilkan pesan selama 5 detik.

---

## 📚 Referensi Teknis

### Struktur Data (array global di `data.h`)

<details>
<summary><b>Masalah</b> — kapasitas 50</summary>

| Variabel | Tipe | Keterangan |
|----------|------|------------|
| `namaMasalah[]` | `string` | Nama masalah |
| `kelompokMasalah[]` | `int` | `0` Administrasi · `1` Akademik · `2` Fasilitas |
| `statusMasalah[]` | `int` | `0` belum tuntas · `1` tuntas |
| `jumlahMasalah` | `int` | Jumlah terdaftar |
| `namaKelompok[3]` | `string` | Nama tiga kelompok |

</details>

<details>
<summary><b>Pemilih</b> — kapasitas 200</summary>

| Variabel | Tipe | Keterangan |
|----------|------|------------|
| `namaPemilih[]` | `string` | Nama |
| `nimPemilih[]` | `string` | NIM |
| `fakultasPemilih[]` | `string` | Fakultas |
| `jurusanPemilih[]` | `string` | Jurusan |
| `masalahDipilih[]` | `int` | Indeks masalah (mulai 0) |
| `keteranganPemilih[]` | `string` | Alasan; `-` bila kosong |
| `jumlahPemilih` | `int` | Jumlah tercatat |

</details>

<details>
<summary><b>Semester</b></summary>

| Variabel | Tipe | Keterangan |
|----------|------|------------|
| `top3[2][3]` | `int` | Indeks masalah teratas; baris 0 = Smt 1, baris 1 = Smt 2; `-1` = kosong |
| `sudahDiproses[2]` | `bool` | Top 3 sudah dihitung |
| `sudahDitutup[2]` | `bool` | Semester sudah ditutup |

</details>

### Fungsi Publik

| Modul | Fungsi | Deskripsi |
|-------|--------|-----------|
| `aspirasi` | `bool inisialisasiData()` | Muat data; jika belum ada, isi 5 masalah awal. `true` bila data lama termuat. |
| | `bool kirimSuara(nama, nim, fakultas, jurusan, pilihan, kelompokBaru, masalahBaru, keterangan, pesan)` | Validasi dan catat satu suara. `pilihan = 0` → masalah baru; `1..jumlahMasalah` → nomor masalah. |
| | `bool prosesTop3(int semester, string& pesan)` | Hitung Top 3 semester. |
| | `bool tutupSemester(int semester, string& pesan)` | Tutup semester, tandai Top 3 tuntas. |
| | `string teksTop3(int semester)` | Teks hasil Top 3. |
| | `string teksLaporan()` | Teks laporan rekap. |
| `masalah` | `void tambahMasalah(string nama, int kelompok, int status = 0)` | Tambah masalah (diabaikan jika penuh). |
| | `int hitungSuara(int nomorMasalah)` | Jumlah pemilih untuk masalah itu. |
| `validasi` | `bool formatNIMBenar(string nim)` | Hanya angka, panjang `NIM_MIN`–`NIM_MAX`. |
| | `bool sudahMemilih(string nim)` | NIM sudah ada di daftar pemilih. |
| `penyimpanan` | `void simpanData()` | Tulis 3 file teks. |
| | `bool muatData()` | Baca 3 file teks; `false` jika `data_masalah.txt` belum ada. |
| `utilitas` | `string bersihkanTeks(string)` | Ganti `\|` menjadi `/`. |
| | `bool cekPin(const string&)` | Bandingkan dengan `PIN_ADMIN`. |

### Pesan Galat Pengiriman Suara

| Kondisi | Pesan |
|---------|-------|
| Pemilih penuh | `Maaf, jumlah pemilih sudah penuh.` |
| Nama kosong | `Nama tidak boleh kosong!` |
| NIM salah format | `NIM tidak valid! Harus berupa angka 11 sampai 12 digit.` |
| NIM sudah memilih | `NIM … sudah pernah memilih! Satu NIM hanya satu suara.` |
| Fakultas/jurusan kosong | `Fakultas dan Jurusan tidak boleh kosong!` |
| Daftar masalah penuh | `Maaf, daftar masalah sudah penuh.` |
| Kelompok tidak valid | `Kelompok tidak valid!` |
| Masalah baru kosong | `Masalah tidak boleh kosong!` |
| Nomor masalah salah | `Nomor masalah tidak valid!` |
| Masalah sudah tuntas | `Masalah itu sudah tuntas, pilih yang lain.` |

### Pesan Galat Admin

| Kondisi | Pesan |
|---------|-------|
| Semester ditutup (proses ulang) | `Semester N sudah ditutup! Tidak bisa diproses ulang.` |
| Smt 2 sebelum Smt 1 ditutup | `Tutup Semester 1 terlebih dahulu sebelum memproses Semester 2.` |
| Tutup sebelum diproses | `Semester N belum diproses. Jalankan Proses Top 3 dulu.` |
| Tutup dua kali | `Semester N memang sudah ditutup sebelumnya.` |
| PIN salah | `PIN salah!` |

### Antarmuka

| Tab | Isi |
|-----|-----|
| **Formulir Aspirasi** | Nama, NIM (input hanya angka, maks. `NIM_MAX`), Fakultas, Jurusan, pilihan masalah, grup *Masalah baru*, Keterangan, tombol **Kirim Aspirasi**. |
| **Daftar Masalah** | Filter kelompok + tabel *No · Masalah · Kelompok · Suara · Status*. |
| **Daftar Pemilih** | Kolom cari + tabel *No · Nama · NIM · Fakultas · Jurusan · Memilih · Keterangan*. |
| **Laporan Rekap** | Teks dari `teksLaporan()`. |
| **Admin** | Login PIN, **Kunci**, pilih semester, **Proses Top 3**, **Tutup Semester**. |

Tema (warna, radius, ukuran font) diatur di satu tabel `TEMA` pada `mainwindow.cpp` dan diterapkan lewat stylesheet global, jadi mengubah satu nilai mengubah seluruh tampilan.

---

## 💾 Format Data

Tiga file dibuat otomatis di folder executable. Kolom dipisah `|`. File ini diabaikan Git (`data_*.txt`).

**`data_masalah.txt`** — `nama|kelompok|status`
```
Kualitas Dosen|1|0
Fasilitas Gedung|2|0
```

**`data_pemilih.txt`** — `nama|nim|fakultas|jurusan|masalahDipilih|keterangan`
```
Budi|12345678901|Teknik|Informatika|0|Dosen sering absen
```

**`data_semester.txt`** — dua baris (Smt 1, Smt 2): `diproses|ditutup|top3[0]|top3[1]|top3[2]`
```
1|1|0|3|2
0|0|-1|-1|-1
```

> Untuk **reset total**, tutup aplikasi lalu hapus ketiga file `data_*.txt`.

---

## 🔧 Konfigurasi

Ubah di `src/logika/data.h`, lalu build ulang:

| Konstanta | Fungsi | Default |
|-----------|--------|---------|
| `NIM_MIN` / `NIM_MAX` | Panjang NIM valid | `11` / `12` |
| `PIN_ADMIN` | PIN admin | `"1234"` |
| `MAX_MASALAH` | Kapasitas masalah | `50` |
| `MAX_PEMILIH` | Kapasitas pemilih | `200` |

> ⚠️ **Wajib ganti `PIN_ADMIN`** sebelum dipakai sungguhan.

---

## 🩺 Pemecahan Masalah

| Gejala | Kemungkinan penyebab & solusi |
|--------|-------------------------------|
| `Could not find Qt6` saat CMake | Beri tahu CMake lokasi Qt: `cmake -S . -B build -DCMAKE_PREFIX_PATH=<folder Qt>/<versi>/<kit>` |
| Aplikasi tidak bisa dibuka di Windows (DLL hilang) | Jalankan `windeployqt AspirasiMahasiswa.exe` di folder executable. |
| Data hilang / tidak muncul | File dicari di folder **executable**, bukan folder kerja terminal. Pastikan Anda menjalankan dari build yang sama. |
| Aplikasi langsung tertutup saat start | File `data_*.txt` kemungkinan rusak (lihat [Batasan](#-batasan-yang-diketahui)). Perbaiki formatnya atau hapus file untuk reset. |
| "Maaf, jumlah pemilih sudah penuh." | Batas 200 tercapai. Naikkan `MAX_PEMILIH` lalu build ulang. |
| Mahasiswa tidak bisa memilih suatu masalah | Masalah itu sudah **TUNTAS** (Top 3 semester yang ditutup). |
| Semester 2 tidak bisa diproses | Tutup Semester 1 terlebih dahulu. |

---

## ⚠️ Batasan yang Diketahui

| Area | Catatan |
|------|---------|
| **Kapasitas** | Array statis: maks. 50 masalah dan 200 pemilih. |
| **Keamanan PIN** | PIN tertanam di kode sebagai teks biasa. |
| **Penyimpanan** | File teks tanpa enkripsi; tidak ada penguncian saat dua instance berjalan bersamaan. |
| **Pemuatan data** | `muatData()` memakai `stoi` tanpa penanganan galat; file yang rusak dapat menyebabkan aplikasi berhenti. |
| **Hanya satu masalah per suara** | Satu NIM hanya bisa memilih satu masalah. |
| **Anonimitas** | Nama dan NIM pemilih tampil di tab Daftar Pemilih tanpa pembatasan akses. |
| **Dua semester tetap** | Siklus dibatasi Semester 1 dan 2 (1 tahun). |
| **Proses ulang** | Top 3 boleh diproses ulang selama semester belum ditutup; hasil terakhir yang dipakai. |

---

## 🗺️ Ide Pengembangan

- [ ] Ganti array statis dengan `std::vector` agar kapasitas dinamis
- [ ] Bungkus `stoi` dengan `try/catch` agar file rusak tidak membuat aplikasi berhenti
- [ ] Simpan PIN sebagai hash dan/atau pindahkan ke file konfigurasi
- [ ] Pindah ke SQLite untuk data yang lebih besar dan aman
- [ ] Ekspor laporan ke CSV/PDF
- [ ] Tab admin untuk menghapus/menggabungkan masalah duplikat
- [ ] Grafik distribusi suara (mis. `Qt Charts`)
- [ ] Unit test untuk modul `logika` (karena sudah bebas Qt)
- [ ] Sembunyikan/anonimkan data pemilih bagi non-admin

---

## 📄 Lisensi

Proyek ini dirilis di bawah **[Lisensi MIT](LICENSE.md)**.

Copyright © 2026 pileojaa

Anda bebas menggunakan, menyalin, memodifikasi, menggabungkan, menerbitkan, mendistribusikan, mensublisensikan, dan/atau menjual salinan perangkat lunak ini, selama pemberitahuan hak cipta dan izin di atas disertakan dalam semua salinan atau bagian penting dari perangkat lunak. Perangkat lunak disediakan *"apa adanya"*, tanpa jaminan apa pun.

## 🤝 Kontribusi

*Issue* dan *pull request* dipersilakan.
