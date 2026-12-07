#ifndef FITUR4_BOOKING_H
#define FITUR4_BOOKING_H
#include "data_paket.h"
#include <iostream>
#include <vector>
#include <list>
#include <string>
using namespace std;

class KeranjangBooking {
private:
    static const int MAX_ITEM = 50;
    PaketWisata keranjang[MAX_ITEM];
    int jumlahItem;

public:
    KeranjangBooking() : jumlahItem(0) {}

    int size() const {
        return jumlahItem;
    }

    int kapasitasMaksimal() const {
        return MAX_ITEM;
    }

    bool kosong() const {
        return jumlahItem == 0;
    }

    bool penuh() const {
        return jumlahItem >= MAX_ITEM;
    }

    // Cek apakah paket dengan ID tertentu sudah ada di keranjang
    bool sudahAda(int id) const {
        for (int i = 0; i < jumlahItem; i++) {
            if (keranjang[i].id == id) return true;
        }
        return false;
    }

    // Menambahkan paket ke keranjang. Mengembalikan false jika keranjang penuh.
    bool tambah(const PaketWisata& paket) {
        if (penuh()) return false;
        keranjang[jumlahItem] = paket;
        jumlahItem++;
        return true;
    }

    // Menghapus paket berdasarkan ID, lalu menggeser elemen setelahnya.
    bool hapusByID(int id) {
        for (int i = 0; i < jumlahItem; i++) {
            if (keranjang[i].id == id) {
                for (int j = i; j < jumlahItem - 1; j++) {
                    keranjang[j] = keranjang[j + 1];
                }
                jumlahItem--;
                return true;
            }
        }
        return false;
    }

    const PaketWisata* getItem(int index) const {
        if (index < 0 || index >= jumlahItem) return nullptr;
        return &keranjang[index];
    }

    long long totalHarga() const {
        long long total = 0;
        for (int i = 0; i < jumlahItem; i++) {
            total += keranjang[i].harga;
        }
        return total;
    }

    void kosongkan() {
        jumlahItem = 0;
    }

    void tampilkan() const {
        cout << "------------------------------------------------------------------------------\n";
        cout << left << setw(4)  << "No"
             << setw(6)  << "ID"
             << setw(40) << "Nama Paket Wisata"
             << setw(14) << "Kategori"
             << right << setw(16) << "Harga Tiket" << "\n";
        cout << "------------------------------------------------------------------------------\n";

        if (jumlahItem == 0) {
            cout << left << setw(4) << "-"
                 << "Keranjang masih kosong.\n";
        } else {
            for (int i = 0; i < jumlahItem; i++) {
                cout << left << setw(4)  << (i + 1)
                     << setw(6)  << keranjang[i].id
                     << setw(40) << keranjang[i].nama
                     << setw(14) << keranjang[i].kategori
                     << "Rp " << right << setw(13) << keranjang[i].harga << "\n";
            }
        }

        cout << "------------------------------------------------------------------------------\n";
        cout << right << setw(80) << "TOTAL: Rp " << setw(12) << totalHarga() << "\n";
        cout << "------------------------------------------------------------------------------\n";
    }
};

// -------------------- Data Riwayat Pemesanan --------------------
struct RekamBooking {
    int idBooking;
    vector<PaketWisata> daftarPaket;
    long long totalBiaya;
};

// -------------------- Hash Table Riwayat Pemesanan --------------------
class HashTableRiwayat {
private:
    static const int TABLE_SIZE = 101; // Bilangan prima untuk meminimalkan kolisi
    vector<list<RekamBooking> > table;

    int hashFunction(int idBooking) const {
        return idBooking % TABLE_SIZE;
    }

public:
    HashTableRiwayat() {
        table.resize(TABLE_SIZE);
    }

    // Menyimpan satu transaksi pemesanan ke dalam Hash Table
    void insert(const RekamBooking& rekam) {
        int index = hashFunction(rekam.idBooking);
        table[index].push_back(rekam);
    }

    // Mencari riwayat berdasarkan ID Booking.
    // Mengembalikan pointer ke data, atau nullptr jika tidak ditemukan.
    RekamBooking* searchByID(int idBooking) {
        int index = hashFunction(idBooking);
        for (auto& rekam : table[index]) {
            if (rekam.idBooking == idBooking) {
                return &rekam;
            }
        }
        return nullptr;
    }

    int indexHash(int idBooking) const {
        return hashFunction(idBooking);
    }
};

// -------------------- Helper Fitur 4 --------------------
inline const PaketWisata* cariPaketFitur4(const vector<PaketWisata>& daftar, int id) {
    for (size_t i = 0; i < daftar.size(); i++) {
        if (daftar[i].id == id) return &daftar[i];
    }
    return nullptr;
}

inline bool bacaAngkaFitur4(const string& prompt, int& nilai) {
    cout << prompt;
    if (!(cin >> nilai)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "[!] Input harus berupa angka.\n";
        return false;
    }
    return true;
}

// Menampilkan rincian satu transaksi riwayat pemesanan
inline void tampilkanRiwayatFitur4(const RekamBooking& rekam, int indexHash) {
    cout << "\n[V] Riwayat Ditemukan (Index Hash: " << indexHash << ")\n";
    cout << "==============================================================\n";
    cout << "ID Booking  : " << rekam.idBooking << "\n";
    cout << "Jumlah Paket: " << rekam.daftarPaket.size() << " paket\n";
    cout << "==============================================================\n";

    tampilkanTabelPaket(rekam.daftarPaket);

    cout << right << setw(62) << "Total Biaya: Rp " << setw(12) << rekam.totalBiaya << "\n";
    cout << "==============================================================\n";
}

// -------------------- Menu Fitur 4 --------------------
inline void fitur4_Booking() {
    // static agar isi keranjang dan riwayat tetap tersimpan
    // ketika pengguna kembali ke menu utama lalu membuka Fitur 4 lagi.
    static KeranjangBooking keranjang;
    static HashTableRiwayat riwayat;
    static int idBookingBerikutnya = 1001;

    vector<PaketWisata> daftarPaket = getDaftarPaketAwal();

    int pilihan;
    do {
        cout << "\n==============================================================\n";
        cout << "     FITUR 4: KERANJANG BOOKING & RIWAYAT PEMESANAN           \n";
        cout << "==============================================================\n";
        cout << "Isi keranjang: " << keranjang.size()
             << "/" << keranjang.kapasitasMaksimal() << " paket\n";
        cout << "--------------------------------------------------------------\n";
        cout << "1. Tambah Paket ke Keranjang\n";
        cout << "2. Hapus Paket dari Keranjang\n";
        cout << "3. Lihat Isi Keranjang & Total Harga\n";
        cout << "4. Checkout & Simpan Riwayat Pemesanan\n";
        cout << "5. Cari Riwayat Pemesanan (ID Booking)\n";
        cout << "0. Kembali ke Menu Utama\n";
        cout << "--------------------------------------------------------------\n";

        if (!bacaAngkaFitur4("Pilih sub-menu (0-5): ", pilihan)) {
            continue;
        }

        switch (pilihan) {
            case 1: {
                cout << "\n--- DAFTAR PAKET WISATA ---\n";
                tampilkanTabelPaket(daftarPaket);

                int idPaket;
                if (!bacaAngkaFitur4("Masukkan ID Paket yang ingin ditambahkan: ", idPaket)) {
                    break;
                }

                const PaketWisata* paket = cariPaketFitur4(daftarPaket, idPaket);
                if (paket == nullptr) {
                    cout << "[X] Paket dengan ID " << idPaket << " tidak ditemukan.\n";
                } else if (keranjang.sudahAda(idPaket)) {
                    cout << "[!] Paket \"" << paket->nama << "\" sudah ada di keranjang.\n";
                } else if (keranjang.penuh()) {
                    cout << "[!] Keranjang penuh (maksimal "
                         << keranjang.kapasitasMaksimal() << " paket).\n";
                } else {
                    keranjang.tambah(*paket);
                    cout << "[V] Berhasil menambahkan \"" << paket->nama
                         << "\" ke keranjang.\n";
                }
                break;
            }

            case 2: {
                cout << "\n--- HAPUS PAKET DARI KERANJANG ---\n";
                if (keranjang.kosong()) {
                    cout << "[!] Keranjang masih kosong, tidak ada paket yang bisa dihapus.\n";
                    break;
                }

                keranjang.tampilkan();

                int idPaket;
                if (!bacaAngkaFitur4("Masukkan ID Paket yang ingin dihapus: ", idPaket)) {
                    break;
                }

                if (keranjang.hapusByID(idPaket)) {
                    cout << "[V] Paket dengan ID " << idPaket
                         << " berhasil dihapus dari keranjang.\n";
                } else {
                    cout << "[X] Paket dengan ID " << idPaket
                         << " tidak ada di dalam keranjang.\n";
                }
                break;
            }

            case 3: {
                cout << "\n--- ISI KERANJANG BOOKING ---\n";
                keranjang.tampilkan();
                break;
            }

            case 4: {
                cout << "\n--- CHECKOUT PEMESANAN ---\n";
                if (keranjang.kosong()) {
                    cout << "[!] Keranjang masih kosong. Tambahkan paket terlebih dahulu.\n";
                    break;
                }

                keranjang.tampilkan();

                RekamBooking rekam;
                rekam.idBooking = idBookingBerikutnya;
                rekam.totalBiaya = keranjang.totalHarga();
                for (int i = 0; i < keranjang.size(); i++) {
                    rekam.daftarPaket.push_back(*keranjang.getItem(i));
                }

                riwayat.insert(rekam);

                cout << "\n[V] Checkout berhasil!\n";
                cout << "    ID Booking : " << rekam.idBooking << "\n";
                cout << "    Total Biaya: Rp " << rekam.totalBiaya << "\n";
                cout << "    Simpan ID Booking tersebut untuk melacak riwayat pemesanan.\n";

                keranjang.kosongkan();
                idBookingBerikutnya++;
                break;
            }

            case 5: {
                cout << "\n--- CARI RIWAYAT PEMESANAN (HASH TABLE) ---\n";
                int idCari;
                if (!bacaAngkaFitur4("Masukkan ID Booking: ", idCari)) {
                    break;
                }

                RekamBooking* hasil = riwayat.searchByID(idCari);
                if (hasil != nullptr) {
                    tampilkanRiwayatFitur4(*hasil, riwayat.indexHash(idCari));
                } else {
                    cout << "[X] Riwayat dengan ID Booking " << idCari
                         << " tidak ditemukan.\n";
                }
                break;
            }

            case 0:
                cout << "Kembali ke menu utama...\n";
                break;

            default:
                cout << "[!] Sub-menu tidak tersedia.\n";
        }
    } while (pilihan != 0);
}

#endif
