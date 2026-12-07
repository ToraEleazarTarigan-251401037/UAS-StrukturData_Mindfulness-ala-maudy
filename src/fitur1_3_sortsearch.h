#ifndef FITUR1_3_SORTSEARCH_H
#define FITUR1_3_SORTSEARCH_H

#include <iostream>
#include <vector>
#include <string>
#include <cctype>
#include "data_paket.h"

using namespace std;
inline bool harusDuluan(const PaketWisata& a, const PaketWisata& b, int mode) {
    if (mode == 1) {
        // kategori A-Z; kalo kategorinya sama, yang lebih murah duluan
        if (a.kategori != b.kategori) {
            return a.kategori < b.kategori;
        }
        return a.harga <= b.harga;
    } else if (mode == 2) {
        // harga termurah ke termahal (ascending)
        return a.harga <= b.harga;
    } else {
        // harga termahal ke termurah (descending)
        return a.harga >= b.harga; 
    }
}

// merge atau gabungin dulu buat search
inline void merge(vector<PaketWisata>& arr, int left, int mid, int right, int mode) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<PaketWisata> L(n1), R(n2);
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (harusDuluan(L[i], R[j], mode)) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
   
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// pecah barisannya
inline void mergeSort(vector<PaketWisata>& arr, int left, int right, int mode) {
    if (left < right) {
        int mid = left + (right - left) / 2;

        mergeSort(arr, left, mid, mode);
        mergeSort(arr, mid + 1, right, mode);

        merge(arr, left, mid, right, mode);
    }
}

inline void fitur1_Sorting(vector<PaketWisata> daftarPaket) {
    
    int pil; 

    cout << "=== MENU FITUR ===" << endl;
    cout << "1. Kategori" << endl;
    cout << "2. Harga Termurah -> Termahal" << endl;
    cout << "3. Harga Termahal -> Termurah" << endl;

    cout << "Pilihanmu: "; cin >> pil;

    if (pil >= 1 && pil <= 3) {
        mergeSort(daftarPaket, 0, daftarPaket.size() - 1, pil);
        tampilkanTabelPaket(daftarPaket);
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

// Helper mengubah teks ke huruf kecil semua agar pencarian tidak sensitif huruf besar/kecil
inline string toLowerStr(string teks) {
    for (int i = 0; i < (int)teks.size(); i++) {
        teks[i] = (char)tolower((unsigned char)teks[i]);
    }
    return teks;
}


// FITUR 3A: LINEAR SEARCH BERDASARKAN NAMA DESTINASI
// Menelusuri daftar satu per satu dari indeks 0 sampai akhir
inline void linearSearchNama(const vector<PaketWisata>& daftarPaket) {
    string keyword;
    cout << "\nMasukkan kata kunci nama destinasi (misal: Toba, Maimun): ";
    cin.ignore(10000, '\n');
    getline(cin, keyword);

    string keyLower = toLowerStr(keyword);
    vector<PaketWisata> hasil;

    for (int i = 0; i < (int)daftarPaket.size(); i++) {
        string namaLower = toLowerStr(daftarPaket[i].nama);
        if (namaLower.find(keyLower) != string::npos) {
            hasil.push_back(daftarPaket[i]);
        }
    }

    if (hasil.empty()) {
        cout << "[!] Tidak ada paket wisata dengan kata kunci \"" << keyword << "\".\n";
    } else {
        cout << "\n[Hasil Linear Search] Ditemukan " << hasil.size() << " paket:\n";
        tampilkanTabelPaket(hasil);
    }
}


// FITUR 3B: BINARY SEARCH BERDASARKAN KISARAN HARGA (MIN - MAX)
// Data diurutkan ascending dulu, lalu dicari batas bawah dengan binary search
inline void binarySearchHarga(vector<PaketWisata> daftarPaket) {
    int hargaMin, hargaMax;
    cout << "\nMasukkan harga minimum (Rp): ";
    if (!(cin >> hargaMin)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "[!] Input harga minimum tidak valid.\n";
        return;
    }

    cout << "Masukkan harga maksimum (Rp): ";
    if (!(cin >> hargaMax)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "[!] Input harga maksimum tidak valid.\n";
        return;
    }

    if (hargaMin > hargaMax) {
        cout << "[!] Harga minimum tidak boleh lebih besar dari harga maksimum.\n";
        return;
    }

    // 1. Wajib urutkan ascending dulu sebelum binary search
    if (!daftarPaket.empty()) {
        mergeSort(daftarPaket, 0, (int)daftarPaket.size() - 1, 2);
    }

    // 2. Binary search untuk mencari indeks pertama dengan harga >= hargaMin
    int left = 0;
    int right = (int)daftarPaket.size() - 1;
    int startIdx = -1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (daftarPaket[mid].harga >= hargaMin) {
            startIdx = mid;
            right = mid - 1; // Geser ke kiri untuk cari kecocokan paling awal
        } else {
            left = mid + 1;
        }
    }

    // 3. Ambil semua paket mulai dari startIdx selama harga <= hargaMax
    vector<PaketWisata> hasil;
    if (startIdx != -1) {
        for (int i = startIdx; i < (int)daftarPaket.size() && daftarPaket[i].harga <= hargaMax; i++) {
            hasil.push_back(daftarPaket[i]);
        }
    }

    if (hasil.empty()) {
        cout << "[!] Tidak ada paket wisata pada rentang Rp " << hargaMin << " - Rp " << hargaMax << ".\n";
    } else {
        cout << "\n[Hasil Binary Search] Ditemukan " << hasil.size() << " paket:\n";
        tampilkanTabelPaket(hasil);
    }
}

// MENU UTAMA FITUR 3: SEARCHING
inline void fitur3_Searching(const vector<PaketWisata>& daftarPaket) {
    if (daftarPaket.empty()) {
        cout << "[!] Data paket wisata kosong.\n";
        return;
    }

    int pil;
    cout << "\n=== MENU PENCARIAN PAKET WISATA ===\n";
    cout << "1. Cari Berdasarkan Nama Destinasi (Linear Search)\n";
    cout << "2. Cari Berdasarkan Kisaran Harga (Binary Search)\n";
    cout << "Pilihanmu: ";

    if (!(cin >> pil)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "[!] Pilihan tidak valid.\n";
        return;
    }

    if (pil == 1) {
        linearSearchNama(daftarPaket);
    } else if (pil == 2) {
        binarySearchHarga(daftarPaket);
    } else {
        cout << "[!] Pilihan tidak tersedia.\n";
    }
}

#endif