#ifndef FITUR5_TRAVERSAL_H
#define FITUR5_TRAVERSAL_H


#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

const int JUMLAH_TITIK_TRAVERSAL = 10;

// Adjacency list: graf[u] = daftar (tetangga, jarak km)
typedef vector<vector<pair<int, int> > > GrafWisata;

// Membangun graf 10 titik, 16 sisi, tidak berarah
inline void bangunGrafTraversal(GrafWisata& graf) {
    graf.assign(JUMLAH_TITIK_TRAVERSAL, vector<pair<int, int> >());

    int sisi[][3] = {
        {0, 1, 5}, {0, 2, 3}, {0, 4, 7},
        {1, 3, 4}, {1, 5, 6},
        {2, 4, 2}, {2, 6, 9},
        {3, 5, 3}, {3, 7, 8},
        {4, 6, 5}, {4, 8, 6},
        {5, 7, 4}, {5, 9, 7},
        {6, 8, 3},
        {7, 9, 2},
        {8, 9, 5}
    };

    for (int i = 0; i < 16; i++) {
        int u = sisi[i][0], v = sisi[i][1], w = sisi[i][2];
        graf[u].push_back(make_pair(v, w));
        graf[v].push_back(make_pair(u, w));   // dua arah
    }

    // Urutkan tetangga dari jarak terdekat (agar BFS mendahulukan lokasi terdekat)
    for (int u = 0; u < JUMLAH_TITIK_TRAVERSAL; u++) {
        for (size_t a = 0; a < graf[u].size(); a++) {
            for (size_t b = a + 1; b < graf[u].size(); b++) {
                bool tukar = graf[u][b].second < graf[u][a].second ||
                             (graf[u][b].second == graf[u][a].second &&
                              graf[u][b].first < graf[u][a].first);
                if (tukar) swap(graf[u][a], graf[u][b]);
            }
        }
    }
}

inline void tampilkanUrutan(const vector<int>& urutan) {
    for (size_t i = 0; i < urutan.size(); i++) {
        if (i) cout << " -> ";
        cout << urutan[i];
    }
    cout << endl;
}

// BFS memakai queue. 'tahap' menyimpan jarak (jumlah langkah) tiap titik dari awal
inline vector<int> bfsTraversal(const GrafWisata& graf, int awal, vector<int>& tahap) {
    vector<int> urutan;
    vector<bool> dikunjungi(JUMLAH_TITIK_TRAVERSAL, false);
    tahap.assign(JUMLAH_TITIK_TRAVERSAL, -1);

    queue<int> antrian;
    dikunjungi[awal] = true;
    tahap[awal] = 0;
    antrian.push(awal);

    while (!antrian.empty()) {
        int u = antrian.front();
        antrian.pop();
        urutan.push_back(u);

        for (size_t i = 0; i < graf[u].size(); i++) {
            int v = graf[u][i].first;
            if (!dikunjungi[v]) {
                dikunjungi[v] = true;
                tahap[v] = tahap[u] + 1;
                antrian.push(v);
            }
        }
    }
    return urutan;
}

// DFS rekursif. Tetangga ditelusuri dari nomor titik terkecil
inline void dfsRekursif(const GrafWisata& graf, int u,
                        vector<bool>& dikunjungi, vector<int>& urutan) {
    dikunjungi[u] = true;
    urutan.push_back(u);

    vector<int> tetangga;
    for (size_t i = 0; i < graf[u].size(); i++) tetangga.push_back(graf[u][i].first);
    sort(tetangga.begin(), tetangga.end());

    for (size_t i = 0; i < tetangga.size(); i++) {
        if (!dikunjungi[tetangga[i]]) dfsRekursif(graf, tetangga[i], dikunjungi, urutan);
    }
}

inline vector<int> dfsTraversal(const GrafWisata& graf, int awal) {
    vector<int> urutan;
    vector<bool> dikunjungi(JUMLAH_TITIK_TRAVERSAL, false);
    dfsRekursif(graf, awal, dikunjungi, urutan);
    return urutan;
}

// Menu Fitur 5 (dipanggil dari main.cpp)
inline void fitur5_Traversal() {
    GrafWisata graf;
    bangunGrafTraversal(graf);

    cout << "\n=== FITUR 5: REKOMENDASI URUTAN KUNJUNGAN (BFS & DFS) ===" << endl;
    cout << "Titik awal: Titik 0 (Bandara / Terminal Pusat)" << endl;

    // BFS
    vector<int> tahap;
    vector<int> urutanBFS = bfsTraversal(graf, 0, tahap);
    cout << "\n--- BFS (lokasi terdekat per tahap) ---" << endl;
    cout << "Urutan : ";
    tampilkanUrutan(urutanBFS);

    int tahapMaks = 0;
    for (int i = 0; i < JUMLAH_TITIK_TRAVERSAL; i++) tahapMaks = max(tahapMaks, tahap[i]);
    for (int t = 0; t <= tahapMaks; t++) {
        cout << "  Tahap " << t << " : ";
        bool pertama = true;
        for (size_t i = 0; i < urutanBFS.size(); i++) {
            if (tahap[urutanBFS[i]] == t) {
                if (!pertama) cout << ", ";
                cout << urutanBFS[i];
                pertama = false;
            }
        }
        cout << endl;
    }

    // DFS
    vector<int> urutanDFS = dfsTraversal(graf, 0);
    cout << "\n--- DFS (eksplorasi rute mendalam) ---" << endl;
    cout << "Urutan : ";
    tampilkanUrutan(urutanDFS);
}

#endif