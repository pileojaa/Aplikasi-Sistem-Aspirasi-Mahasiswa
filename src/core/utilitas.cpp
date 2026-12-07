// utilitas.cpp - bersihkanTeks & cekPin
#include "utilitas.h"
#include "logika/data.h"
using namespace std;

// ------------------------------------------
// bersihkanTeks(teks)
// Fungsi : mengganti karakter '|' menjadi '/' agar tidak merusak
//          format pemisah kolom saat disimpan ke file teks.
// Input  : teks asli dari pengguna.
// Output : teks yang aman untuk disimpan ke file.
// ------------------------------------------
string bersihkanTeks(string teks) {
    for (size_t i = 0; i < teks.length(); i++) {
        if (teks[i] == '|') {
            teks[i] = '/';
        }
    }
    return teks;
}


// ------------------------------------------
// cekPin(pin)
// Fungsi : mengecek PIN admin (versi GUI, PIN datang dari dialog/kolom input).
// Input  : PIN yang diketik.
// Output : true jika PIN benar, false jika salah.
// ------------------------------------------
bool cekPin(const string& pin) {
    return pin == PIN_ADMIN;
}
