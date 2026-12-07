// aspirasi.h - logika aplikasi versi GUI (tanpa cout/cin).
// Fungsi di sini mengembalikan hasil/pesan sebagai teks, lalu GUI yang menampilkannya.
#ifndef ASPIRASI_H
#define ASPIRASI_H

#include <string>

// Memuat data dari file; jika belum ada, mengisi daftar masalah awal.
// Return true jika data lama berhasil dimuat.
bool inisialisasiData();

// Mengirim satu suara dari formulir.
//  pilihan      : 0 = ajukan masalah baru, 1..jumlahMasalah = nomor masalah
//  kelompokBaru : 1..3 (dipakai jika pilihan == 0)
//  masalahBaru  : teks masalah baru (dipakai jika pilihan == 0)
// Return true jika berhasil. Pesan sukses/gagal ada di 'pesan'.
bool kirimSuara(const std::string& nama, const std::string& nim,
                const std::string& fakultas, const std::string& jurusan,
                int pilihan, int kelompokBaru, const std::string& masalahBaru,
                const std::string& keterangan, std::string& pesan);

// Admin: proses Top 3 / tutup semester. Return true jika berhasil.
bool prosesTop3(int semester, std::string& pesan);
bool tutupSemester(int semester, std::string& pesan);

// Teks siap tampil
std::string teksTop3(int semester);
std::string teksLaporan();

#endif
