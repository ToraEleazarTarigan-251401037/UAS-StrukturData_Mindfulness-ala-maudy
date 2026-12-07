#include <iostream>
#include <vector>
#include "data_paket.h"
#include "fitur2_hash.h"

// Nanti tinggal di-uncomment setelah file teman-temanmu selesai di-push:
// #include "fitur1_3_sortsearch.h"
// #include "fitur4_booking.h"
// #include "fitur5_traversal.h"
// #include "fitur6_7_optimasi.h"

using namespace std;

int main() {
    // 1. Inisialisasi data paket & masukkan ke Hash Table
    vector<PaketWisata> daftarPaket = getDaftarPaketAwal();
    HashTablePaket hashPaket;
    for (const auto& p : daftarPaket) {
        hashPaket.insert(p);
    }

    int pilihan;
    do {
        cout << "\n======================================================\n";
        cout << "       NUSANTARA TOUR & TRAVEL - TERMINAL SYSTEM      \n";
        cout << "            Kelompok: Mindfulness ala maudy           \n";
        cout << "======================================================\n";
        cout << "0. Lihat Semua Daftar Paket Wisata\n";
        cout << "1. Urutkan Paket Wisata (Sorting)\n";
        cout << "2. Cari Paket Berdasarkan ID Paket (Hash Table)\n";
        cout << "3. Cari Paket Berdasarkan Nama / Harga (Searching)\n";
        cout << "4. Keranjang Booking & Riwayat Pemesanan (Array & Hash)\n";
        cout << "5. Rekomendasi Urutan Kunjungan Wisata (BFS & DFS)\n";
        cout << "6. Hitung Rute Terpendek & Biaya Transportasi (Dijkstra)\n";
        cout << "7. Perencanaan Jalur Shuttle Bus Wisata (MST)\n";
        cout << "8. Keluar\n";
        cout << "------------------------------------------------------\n";
        cout << "Pilih menu (0-8): ";
        
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[!] Pilihan tidak valid.\n";
            continue;
        }

        switch (pilihan) {
            case 0:
                tampilkanTabelPaket(daftarPaket);
                break;
            case 1:
                // Panggil fungsi dari fitur1_3_sortsearch.h (Arie)
                cout << "[Info] Modul Fitur 1 (Arie) siap dihubungkan.\n";
                break;
            case 2:
                // Bagian Tora
                hashPaket.menuCariID();
                break;
            case 3:
                // Panggil fungsi dari fitur1_3_sortsearch.h (Arie)
                cout << "[Info] Modul Fitur 3 (Arie) siap dihubungkan.\n";
                break;
            case 4:
                // Panggil fungsi dari fitur4_booking.h (Athallah)
                cout << "[Info] Modul Fitur 4 (Athallah) siap dihubungkan.\n";
                break;
            case 5:
                // Panggil fungsi dari fitur5_traversal.h (Yuvensius)
                cout << "[Info] Modul Fitur 5 (Yuvensius) siap dihubungkan.\n";
                break;
            case 6:
                // Panggil fungsi dari fitur6_7_optimasi.h (Natanael)
                cout << "[Info] Modul Fitur 6 (Natanael) siap dihubungkan.\n";
                break;
            case 7:
                // Panggil fungsi dari fitur6_7_optimasi.h (Natanael)
                cout << "[Info] Modul Fitur 7 (Natanael) siap dihubungkan.\n";
                break;
            case 8:
                cout << "Terima kasih telah menggunakan Nusantara Tour & Travel!\n";
                break;
            default:
                cout << "[!] Menu tidak tersedia.\n";
        }
    } while (pilihan != 8);

    return 0;
}