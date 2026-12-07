// validasi.cpp - formatNIMBenar & sudahMemilih
#include "validasi.h"
#include "logika/data.h"
using namespace std;

// ------------------------------------------
// formatNIMBenar(nim)   --> PENGECEK NIM bagian 1
// Fungsi : mengecek apakah NIM berbentuk benar:
//          hanya berisi angka dan panjangnya antara NIM_MIN s/d NIM_MAX.
// Input  : NIM (teks).
// Output : true jika format benar, false jika salah.
// ------------------------------------------
bool formatNIMBenar(string nim) {
    int panjang = nim.length();
    if (panjang < NIM_MIN || panjang > NIM_MAX) {
        return false;
    }
    for (int i = 0; i < panjang; i++) {
        if (nim[i] < '0' || nim[i] > '9') {
            return false;   // ada karakter yang bukan angka
        }
    }
    return true;
}

// ------------------------------------------
// sudahMemilih(nim)   --> PENGECEK NIM bagian 2
// Fungsi : mengecek apakah NIM ini sudah pernah memilih
//          (mencegah mahasiswa mengisi dua kali).
// Input  : NIM (teks).
// Output : true jika NIM sudah ada di daftar pemilih, false jika belum.
// ------------------------------------------
bool sudahMemilih(string nim) {
    for (int i = 0; i < jumlahPemilih; i++) {
        if (nimPemilih[i] == nim) {
            return true;
        }
    }
    return false;
}

