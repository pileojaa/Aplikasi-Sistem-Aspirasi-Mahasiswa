// penyimpanan.cpp - simpanData & muatData
#include <fstream>
#include <sstream>
#include "penyimpanan.h"
#include "logika/data.h"
#include "logika/masalah.h"
using namespace std;

// ------------------------------------------
// simpanData()
// Fungsi : menyimpan seluruh data masalah, data pemilih, dan status
//          semester ke file teks secara otomatis menggunakan fstream.
// Input  : tidak ada (membaca dari array global).
// Output : tidak ada (menulis ke 3 file .txt).
// ------------------------------------------
void simpanData() {
    // 1. Simpan Data Masalah
    ofstream fMasalah(FILE_MASALAH);
    if (fMasalah.is_open()) {
        for (int i = 0; i < jumlahMasalah; i++) {
            fMasalah << namaMasalah[i] << "|"
                     << kelompokMasalah[i] << "|"
                     << statusMasalah[i] << "\n";
        }
        fMasalah.close();
    }

    // 2. Simpan Data Pemilih
    ofstream fPemilih(FILE_PEMILIH);
    if (fPemilih.is_open()) {
        for (int i = 0; i < jumlahPemilih; i++) {
            fPemilih << namaPemilih[i] << "|"
                     << nimPemilih[i] << "|"
                     << fakultasPemilih[i] << "|"
                     << jurusanPemilih[i] << "|"
                     << masalahDipilih[i] << "|"
                     << keteranganPemilih[i] << "\n";
        }
        fPemilih.close();
    }

    // 3. Simpan Status Semester & Top 3
    ofstream fSemester(FILE_SEMESTER);
    if (fSemester.is_open()) {
        for (int s = 0; s < 2; s++) {
            fSemester << sudahDiproses[s] << "|"
                      << sudahDitutup[s] << "|"
                      << top3[s][0] << "|"
                      << top3[s][1] << "|"
                      << top3[s][2] << "\n";
        }
        fSemester.close();
    }
}

// ------------------------------------------
// muatData()
// Fungsi : memuat kembali data masalah, pemilih, dan status semester
//          dari file teks saat program dijalankan.
// Input  : tidak ada (membaca dari 3 file .txt).
// Output : true jika file ditemukan dan berhasil dimuat, false jika belum ada.
// ------------------------------------------
bool muatData() {
    ifstream fMasalah(FILE_MASALAH);
    if (!fMasalah.is_open()) {
        return false;   // file belum ada (program baru pertama kali dijalankan)
    }

    string baris;

    // 1. Muat Data Masalah
    jumlahMasalah = 0;
    while (getline(fMasalah, baris) && jumlahMasalah < MAX_MASALAH) {
        if (baris.empty()) continue;
        stringstream ss(baris);
        string nama, kelStr, statStr;
        getline(ss, nama, '|');
        getline(ss, kelStr, '|');
        getline(ss, statStr, '|');
        tambahMasalah(nama, stoi(kelStr), stoi(statStr));
    }
    fMasalah.close();

    // 2. Muat Data Pemilih
    ifstream fPemilih(FILE_PEMILIH);
    if (fPemilih.is_open()) {
        jumlahPemilih = 0;
        while (getline(fPemilih, baris) && jumlahPemilih < MAX_PEMILIH) {
            if (baris.empty()) continue;
            stringstream ss(baris);
            string pilStr;
            getline(ss, namaPemilih[jumlahPemilih], '|');
            getline(ss, nimPemilih[jumlahPemilih], '|');
            getline(ss, fakultasPemilih[jumlahPemilih], '|');
            getline(ss, jurusanPemilih[jumlahPemilih], '|');
            getline(ss, pilStr, '|');
            getline(ss, keteranganPemilih[jumlahPemilih], '|');
            masalahDipilih[jumlahPemilih] = stoi(pilStr);
            jumlahPemilih++;
        }
        fPemilih.close();
    }

    // 3. Muat Status Semester & Top 3
    ifstream fSemester(FILE_SEMESTER);
    if (fSemester.is_open()) {
        int s = 0;
        while (getline(fSemester, baris) && s < 2) {
            if (baris.empty()) continue;
            stringstream ss(baris);
            string pStr, tStr, t0, t1, t2;
            getline(ss, pStr, '|');
            getline(ss, tStr, '|');
            getline(ss, t0, '|');
            getline(ss, t1, '|');
            getline(ss, t2, '|');
            sudahDiproses[s] = (stoi(pStr) == 1);
            sudahDitutup[s]  = (stoi(tStr) == 1);
            top3[s][0] = stoi(t0);
            top3[s][1] = stoi(t1);
            top3[s][2] = stoi(t2);
            s++;
        }
        fSemester.close();
    }

    return true;
}

