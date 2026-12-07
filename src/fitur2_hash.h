#ifndef FITUR2_HASH_H
#define FITUR2_HASH_H

#include "data_paket.h"
#include <vector>
#include <list>

using namespace std;

class HashTablePaket {
private:
    static const int TABLE_SIZE = 23; // Bilangan prima terdekat > 20 untuk meminimalkan kolisi
    vector<list<PaketWisata>> table;

    int hashFunction(int id) const {
        return id % TABLE_SIZE;
    }

public:
    HashTablePaket() {
        table.resize(TABLE_SIZE);
    }

    // Memasukkan data paket ke dalam Hash Table
    void insert(const PaketWisata& paket) {
        int index = hashFunction(paket.id);
        table[index].push_back(paket);
    }

    // Mencari paket berdasarkan ID (Return pointer ke PaketWisata, atau nullptr jika tidak ditemukan)
    PaketWisata* searchByID(int id) {
        int index = hashFunction(id);
        for (auto& paket : table[index]) {
            if (paket.id == id) {
                return &paket;
            }
        }
        return nullptr;
    }

    // Menu interaksi Fitur 2
    void menuCariID() {
        int idCari;
        cout << "\n--- PENCARIAN PAKET WISATA (HASH TABLE) ---\n";
        cout << "Masukkan ID Paket (201 - 220): ";
        if (!(cin >> idCari)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[!] Input harus berupa angka.\n";
            return;
        }

        int indexHash = hashFunction(idCari);
        PaketWisata* hasil = searchByID(idCari);

        if (hasil != nullptr) {
            cout << "\n[V] Paket Ditemukan (Index Hash: " << indexHash << "):\n";
            cout << "    ID Paket    : " << hasil->id << "\n";
            cout << "    Nama Wisata : " << hasil->nama << "\n";
            cout << "    Kategori    : " << hasil->kategori << "\n";
            cout << "    Harga Tiket : Rp " << hasil->harga << "\n";
        } else {
            cout << "\n[X] Paket dengan ID " << idCari << " tidak ditemukan dalam database.\n";
        }
    }
};

#endif