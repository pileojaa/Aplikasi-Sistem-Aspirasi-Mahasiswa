// data.h - konstanta dan variabel global (data masalah, pemilih, Top 3)
#ifndef DATA_H
#define DATA_H

#include <string>

const int MAX_MASALAH = 50;
extern std::string namaMasalah[MAX_MASALAH];
extern int kelompokMasalah[MAX_MASALAH];   // 0=Administrasi, 1=Akademik, 2=Fasilitas
extern int statusMasalah[MAX_MASALAH];     // 0=belum tuntas, 1=tuntas
extern int jumlahMasalah;
extern std::string namaKelompok[3];

const int MAX_PEMILIH = 200;
extern std::string namaPemilih[MAX_PEMILIH];
extern std::string nimPemilih[MAX_PEMILIH];
extern std::string fakultasPemilih[MAX_PEMILIH];
extern std::string jurusanPemilih[MAX_PEMILIH];
extern int masalahDipilih[MAX_PEMILIH];
extern std::string keteranganPemilih[MAX_PEMILIH];
extern int jumlahPemilih;

// Ubah dua angka ini jika format NIM kampus berbeda.
const int NIM_MIN = 11;
const int NIM_MAX = 12;
const std::string PIN_ADMIN = "1234";

extern int top3[2][3];            // baris 0 = semester 1, baris 1 = semester 2
extern bool sudahDiproses[2];
extern bool sudahDitutup[2];

const std::string FILE_MASALAH  = "data_masalah.txt";
const std::string FILE_PEMILIH  = "data_pemilih.txt";
const std::string FILE_SEMESTER = "data_semester.txt";

#endif
