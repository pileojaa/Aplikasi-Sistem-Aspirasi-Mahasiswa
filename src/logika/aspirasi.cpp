// aspirasi.cpp - isi: inisialisasiData, kirimSuara, prosesTop3, tutupSemester,
//              teksTop3, teksLaporan
#include <sstream>
#include "aspirasi.h"
#include "logika/data.h"
#include "logika/utilitas.h"
#include "logika/masalah.h"
#include "logika/validasi.h"
#include "logika/penyimpanan.h"
using namespace std;

bool inisialisasiData() {
    if (!muatData()) {
        tambahMasalah("Kualitas Dosen", 1);
        tambahMasalah("Fasilitas Gedung", 2);
        tambahMasalah("Renovasi Gedung Kelas", 2);
        tambahMasalah("Internet & WiFi Kampus", 0);
        tambahMasalah("Kegiatan Diluar Matakuliah", 1);
        simpanData();
        return false;
    }
    return true;
}

// ------------------------------------------
// kirimSuara(...)
// Fungsi : versi GUI dari isiFormulir(). Urutan pengecekan sama dengan
//          versi console: nama, format NIM, NIM belum memilih, fakultas
//          & jurusan, lalu pilihan masalah (atau masalah baru), keterangan.
// ------------------------------------------
bool kirimSuara(const string& nama, const string& nim,
                const string& fakultas, const string& jurusan,
                int pilihan, int kelompokBaru, const string& masalahBaru,
                const string& keterangan, string& pesan) {
    if (jumlahPemilih >= MAX_PEMILIH) {
        pesan = "Maaf, jumlah pemilih sudah penuh.";
        return false;
    }
    if (nama.empty()) {
        pesan = "Nama tidak boleh kosong!";
        return false;
    }
    if (!formatNIMBenar(nim)) {
        pesan = "NIM tidak valid! Harus berupa angka " + to_string(NIM_MIN) +
                " sampai " + to_string(NIM_MAX) + " digit.";
        return false;
    }
    if (sudahMemilih(nim)) {
        pesan = "NIM " + nim + " sudah pernah memilih! Satu NIM hanya satu suara.";
        return false;
    }
    if (fakultas.empty() || jurusan.empty()) {
        pesan = "Fakultas dan Jurusan tidak boleh kosong!";
        return false;
    }

    if (pilihan == 0) {
        // --- ajukan masalah baru ---
        if (jumlahMasalah >= MAX_MASALAH) {
            pesan = "Maaf, daftar masalah sudah penuh.";
            return false;
        }
        if (kelompokBaru < 1 || kelompokBaru > 3) {
            pesan = "Kelompok tidak valid!";
            return false;
        }
        if (masalahBaru.empty()) {
            pesan = "Masalah tidak boleh kosong!";
            return false;
        }
        tambahMasalah(masalahBaru, kelompokBaru - 1);
        pilihan = jumlahMasalah;   // nomor masalah yang baru saja ditambahkan
    } else if (pilihan < 1 || pilihan > jumlahMasalah) {
        pesan = "Nomor masalah tidak valid!";
        return false;
    } else if (statusMasalah[pilihan - 1] == 1) {
        pesan = "Masalah itu sudah tuntas, pilih yang lain.";
        return false;
    }

    string ket = keterangan.empty() ? "-" : keterangan;

    namaPemilih[jumlahPemilih] = bersihkanTeks(nama);
    nimPemilih[jumlahPemilih] = nim;
    fakultasPemilih[jumlahPemilih] = bersihkanTeks(fakultas);
    jurusanPemilih[jumlahPemilih] = bersihkanTeks(jurusan);
    masalahDipilih[jumlahPemilih] = pilihan - 1;
    keteranganPemilih[jumlahPemilih] = bersihkanTeks(ket);
    jumlahPemilih++;

    simpanData();
    pesan = "Suara dari " + nama + " untuk \"" + namaMasalah[pilihan - 1] +
            "\" sudah dicatat & disimpan.";
    return true;
}

// ------------------------------------------
// prosesTop3(semester) - versi GUI (pesan dikembalikan, tidak dicetak)
// ------------------------------------------
bool prosesTop3(int semester, string& pesan) {
    if (semester != 1 && semester != 2) {
        pesan = "Semester tidak valid!";
        return false;
    }
    if (sudahDitutup[semester - 1]) {
        pesan = "Semester " + to_string(semester) + " sudah ditutup! Tidak bisa diproses ulang.";
        return false;
    }
    if (semester == 2 && !sudahDitutup[0]) {
        pesan = "Tutup Semester 1 terlebih dahulu sebelum memproses Semester 2.";
        return false;
    }

    bool sudahDipilih[MAX_MASALAH] = {false};
    for (int urutan = 0; urutan < 3; urutan++) {
        int terbaik = -1;
        int suaraTerbanyak = 0;
        for (int i = 0; i < jumlahMasalah; i++) {
            if (statusMasalah[i] == 1) continue;
            if (sudahDipilih[i]) continue;
            int suara = hitungSuara(i);
            if (suara > suaraTerbanyak) {
                suaraTerbanyak = suara;
                terbaik = i;
            }
        }
        top3[semester - 1][urutan] = terbaik;
        if (terbaik != -1) sudahDipilih[terbaik] = true;
    }
    sudahDiproses[semester - 1] = true;
    simpanData();
    pesan = "Top 3 Semester " + to_string(semester) + " berhasil diproses.";
    return true;
}

// ------------------------------------------
// tutupSemester(semester) - versi GUI
// ------------------------------------------
bool tutupSemester(int semester, string& pesan) {
    if (semester != 1 && semester != 2) {
        pesan = "Semester tidak valid!";
        return false;
    }
    if (sudahDitutup[semester - 1]) {
        pesan = "Semester " + to_string(semester) + " memang sudah ditutup sebelumnya.";
        return false;
    }
    if (!sudahDiproses[semester - 1]) {
        pesan = "Semester " + to_string(semester) + " belum diproses. Jalankan Proses Top 3 dulu.";
        return false;
    }

    ostringstream out;
    out << "6 BULAN BERLALU, SEMESTER " << semester << " SELESAI\n";
    for (int i = 0; i < 3; i++) {
        int nomor = top3[semester - 1][i];
        if (nomor != -1) {
            statusMasalah[nomor] = 1;
            out << ">> \"" << namaMasalah[nomor] << "\" dinyatakan TUNTAS.\n";
        }
    }
    sudahDitutup[semester - 1] = true;
    simpanData();
    pesan = out.str();
    return true;
}

// ------------------------------------------
// teksTop3(semester) - hasil Top 3 sebagai teks
// ------------------------------------------
string teksTop3(int semester) {
    ostringstream out;
    out << "FOKUS MASALAH SEMESTER " << semester << " (6 BULAN)\n";
    if (!sudahDiproses[semester - 1]) {
        out << "Belum diproses.\n";
        return out.str();
    }
    for (int i = 0; i < 3; i++) {
        int nomor = top3[semester - 1][i];
        if (nomor != -1) {
            out << i + 1 << ". " << namaMasalah[nomor]
                << " [" << namaKelompok[kelompokMasalah[nomor]] << "]"
                << " | Suara: " << hitungSuara(nomor) << "\n";
        } else {
            out << i + 1 << ". [Tidak ada masalah tersisa]\n";
        }
    }
    return out.str();
}

// ------------------------------------------
// teksLaporan() - versi teks dari laporanRekap()
// ------------------------------------------
string teksLaporan() {
    ostringstream out;
    out << "LAPORAN REKAP ASPIRASI MAHASISWA (1 TAHUN)\n";
    out << "Total Masalah Terdaftar : " << jumlahMasalah << "\n";
    out << "Total Pemilih Masuk     : " << jumlahPemilih << "\n";

    int suaraKelompok[3] = {0, 0, 0};
    for (int i = 0; i < jumlahPemilih; i++) {
        suaraKelompok[kelompokMasalah[masalahDipilih[i]]]++;
    }
    out << "\nDistribusi Suara per Kelompok:\n";
    for (int k = 0; k < 3; k++) {
        out << "- " << namaKelompok[k] << " : " << suaraKelompok[k] << " suara\n";
    }

    for (int s = 1; s <= 2; s++) {
        out << "\nStatus Semester " << s << ": ";
        if (sudahDitutup[s - 1]) out << "SELESAI (TUNTAS)\n";
        else if (sudahDiproses[s - 1]) out << "SUDAH DIPROSES (BELUM DITUTUP)\n";
        else out << "BELUM DIPROSES\n";

        if (sudahDiproses[s - 1]) {
            for (int i = 0; i < 3; i++) {
                int nomor = top3[s - 1][i];
                if (nomor != -1) {
                    out << "  " << i + 1 << ". " << namaMasalah[nomor]
                        << " (" << hitungSuara(nomor) << " suara)\n";
                }
            }
        }
    }
    return out.str();
}
