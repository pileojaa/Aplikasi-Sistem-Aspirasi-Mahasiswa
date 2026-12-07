// masalah.cpp - tambahMasalah & hitungSuara
#include "masalah.h"
#include "logika/data.h"
#include "logika/utilitas.h"
using namespace std;

// ------------------------------------------
// tambahMasalah(nama, kelompok, status)
// Fungsi : menambahkan satu masalah baru ke daftar masalah.
// Input  : nama masalah, kelompoknya (0, 1, atau 2), dan status (default 0).
// Output : tidak ada (daftar masalah bertambah satu).
// ------------------------------------------
void tambahMasalah(string nama, int kelompok, int status) {
    if (jumlahMasalah >= MAX_MASALAH) return;
    namaMasalah[jumlahMasalah] = bersihkanTeks(nama);
    kelompokMasalah[jumlahMasalah] = kelompok;
    statusMasalah[jumlahMasalah] = status;
    jumlahMasalah++;
}

// ------------------------------------------
// hitungSuara(nomorMasalah)
// Fungsi : menghitung berapa pemilih yang memilih sebuah masalah.
// Input  : nomor urut masalah (0, 1, 2, ...).
// Output : jumlah suara masalah tersebut.
// ------------------------------------------
int hitungSuara(int nomorMasalah) {
    int total = 0;
    for (int i = 0; i < jumlahPemilih; i++) {
        if (masalahDipilih[i] == nomorMasalah) {
            total++;
        }
    }
    return total;
}

