#ifndef DATA_PAKET_H
#define DATA_PAKET_H

#include <iostream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

struct PaketWisata {
    int id;
    string nama;
    string kategori;
    int harga;
};

// Inisialisasi 20 Data Paket Wisata sesuai Soal Versi B
inline vector<PaketWisata> getDaftarPaketAwal() {
    return {
        {201, "Trekking Air Terjun Sipiso-piso", "Alam", 150000},
        {202, "Camping Bukit Holbung", "Alam", 200000},
        {203, "Snorkeling Pulau Weh", "Alam", 350000},
        {204, "Sunrise Gunung Sibayak", "Alam", 175000},
        {205, "Wisata Danau Toba & Samosir", "Alam", 250000},
        {206, "Tur Kuliner Malam Merdeka Walk", "Kuliner", 120000},
        {207, "Wisata Kopi Tradisional Sidikalang", "Kuliner", 95000},
        {208, "Food Tour Durian & Seafood", "Kuliner", 180000},
        {209, "Kelas Masak Masakan Tradisional", "Kuliner", 220000},
        {210, "Jajanan Pasar Lama Heritage", "Kuliner", 85000},
        {211, "Tur Istana Maimun & Masjid Raya", "Sejarah", 75000},
        {212, "Kunjungan Museum Negeri", "Sejarah", 50000},
        {213, "Wisata Rumah Tjong A Fie", "Sejarah", 65000},
        {214, "Napak Tilas Desa Adat Huta Siallagan", "Sejarah", 110000},
        {215, "Eksplorasi Benteng & Gedung Tua", "Sejarah", 90000},
        {216, "Tiket Terusan Mikie Funland", "Hiburan", 135000},
        {217, "Wahana Air Waterpark", "Hiburan", 100000},
        {218, "Konser Musik & Festival Budaya", "Hiburan", 275000},
        {219, "Taman Hiburan Malam & Bianglala", "Hiburan", 80000},
        {220, "Wahana Outbound & Flying Fox", "Hiburan", 160000}
    };
}

// Helper function untuk mencetak tabel paket wisata
inline void tampilkanTabelPaket(const vector<PaketWisata>& daftar) {
    cout << "================================================================================\n";
    cout << left << setw(6) << "ID"
         << setw(40) << "Nama Paket Wisata"
         << setw(14) << "Kategori"
         << right << setw(16) << "Harga Tiket" << "\n";
    cout << "================================================================================\n";
    for (const auto& p : daftar) {
        cout << left << setw(6) << p.id
             << setw(40) << p.nama
             << setw(14) << p.kategori
             << "Rp " << right << setw(13) << p.harga << "\n";
    }
    cout << "================================================================================\n";
}

#endif