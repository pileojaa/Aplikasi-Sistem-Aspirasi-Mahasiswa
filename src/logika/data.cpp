// data.cpp - definisi variabel global
#include "data.h"
using namespace std;

string namaMasalah[MAX_MASALAH];
int kelompokMasalah[MAX_MASALAH];
int statusMasalah[MAX_MASALAH];
int jumlahMasalah = 0;
string namaKelompok[3] = {"Administrasi", "Akademik", "Fasilitas"};

string namaPemilih[MAX_PEMILIH];
string nimPemilih[MAX_PEMILIH];
string fakultasPemilih[MAX_PEMILIH];
string jurusanPemilih[MAX_PEMILIH];
int masalahDipilih[MAX_PEMILIH];
string keteranganPemilih[MAX_PEMILIH];
int jumlahPemilih = 0;

int top3[2][3] = {{-1, -1, -1}, {-1, -1, -1}};
bool sudahDiproses[2] = {false, false};
bool sudahDitutup[2] = {false, false};
