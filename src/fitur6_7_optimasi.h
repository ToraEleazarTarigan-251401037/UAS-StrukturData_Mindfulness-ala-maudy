#ifndef FITUR6_7_OPTIMASI_H
#define FITUR6_7_OPTIMASI_H

#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>
#include <limits>
#include <tuple>

using namespace std;
const int JUMLAH_TITIK_WISATA = 10;
const int TARIF_PER_KM = 3500;

inline void bangunGrafWisata(vector<vector<pair<int,int> > >& graf) {
    graf.assign(JUMLAH_TITIK_WISATA, vector<pair<int,int> >());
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
        graf[v].push_back(make_pair(u, w));
    }
}

inline vector<int> dijkstraShortestPath(const vector<vector<pair<int,int> > >& graf,
                                        int sumber, vector<int>& prev) {
    const int INF = numeric_limits<int>::max();
    vector<int> dist(JUMLAH_TITIK_WISATA, INF);
    prev.assign(JUMLAH_TITIK_WISATA, -1);
    dist[sumber] = 0;
    priority_queue<pair<int,int>, vector<pair<int,int> >, greater<pair<int,int> > > pq;
    pq.push(make_pair(0, sumber));

    while (!pq.empty()) {
        pair<int,int> atas = pq.top(); pq.pop();
        int d = atas.first;
        int u = atas.second;
        if (d != dist[u]) continue;
        for (size_t i = 0; i < graf[u].size(); i++) {
            int v = graf[u][i].first;
            int w = graf[u][i].second;
            if (dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                prev[v] = u;
                pq.push(make_pair(dist[v], v));
            }
        }
    }
    return dist;
}

inline vector<int> rekonstruksiJalur(int tujuan, const vector<int>& prev) {
    vector<int> jalur;
    for (int v = tujuan; v != -1; v = prev[v]) jalur.push_back(v);
    reverse(jalur.begin(), jalur.end());
    return jalur;
}

inline void tampilkanJalur(const vector<int>& jalur) {
    for (size_t i = 0; i < jalur.size(); i++) {
        if (i) cout << " -> ";
        cout << jalur[i];
    }
}

inline void fitur6_Dijkstra() {
    vector<vector<pair<int,int> > > graf;
    bangunGrafWisata(graf);

    cout << "\n=== FITUR 6: DIJKSTRA dari Titik 0 ===" << endl;
    vector<int> prev;
    vector<int> dist = dijkstraShortestPath(graf, 0, prev);

    cout << "Tujuan | Jarak (km) | Biaya (Rp) | Jalur" << endl;
    for (int t = 0; t < JUMLAH_TITIK_WISATA; t++) {
        cout << "  " << t << "    |     " << dist[t]
             << "     | " << dist[t] * TARIF_PER_KM << " | ";
        tampilkanJalur(rekonstruksiJalur(t, prev));
        cout << endl;
    }

    int tujuan;
    cout << "\nMasukkan titik tujuan (1-9): ";
    if (!(cin >> tujuan)) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Input harus berupa angka 1-9." << endl;
        return;
    }
    cout << "Jalur: ";
    tampilkanJalur(rekonstruksiJalur(tujuan, prev));
    cout << "\nTotal jarak: " << dist[tujuan] << " km"
         << "\nEstimasi biaya: Rp " << dist[tujuan] * TARIF_PER_KM << endl;
}

inline vector<tuple<int,int,int> > minimumSpanningTree(const vector<vector<pair<int,int> > >& graf,
                                                       int& totalBobot) {
    const int INF = numeric_limits<int>::max();
    vector<int> key(JUMLAH_TITIK_WISATA, INF), parent(JUMLAH_TITIK_WISATA, -1);
    vector<bool> inMST(JUMLAH_TITIK_WISATA, false);
    key[0] = 0;
    priority_queue<pair<int,int>, vector<pair<int,int> >, greater<pair<int,int> > > pq;
    pq.push(make_pair(0, 0));

    while (!pq.empty()) {
        int u = pq.top().second; pq.pop();
        if (inMST[u]) continue;
        inMST[u] = true;
        for (size_t i = 0; i < graf[u].size(); i++) {
            int v = graf[u][i].first;
            int w = graf[u][i].second;
            if (!inMST[v] && w < key[v]) {
                key[v] = w;
                parent[v] = u;
                pq.push(make_pair(key[v], v));
            }
        }
    }

    vector<tuple<int,int,int> > mst;
    totalBobot = 0;
    for (int v = 1; v < JUMLAH_TITIK_WISATA; v++) {
        if (parent[v] != -1) {
            mst.push_back(make_tuple(parent[v], v, key[v]));
            totalBobot += key[v];
        }
    }
    return mst;
}

inline void fitur7_MST() {
    vector<vector<pair<int,int> > > graf;
    bangunGrafWisata(graf);

    cout << "\n=== FITUR 7: MST (Prim) - Rute Shuttle Bus ===" << endl;
    int totalBobot = 0;
    vector<tuple<int,int,int> > mst = minimumSpanningTree(graf, totalBobot);
    for (size_t i = 0; i < mst.size(); i++) {
        int u = get<0>(mst[i]);
        int v = get<1>(mst[i]);
        int w = get<2>(mst[i]);
        cout << "Edge " << u << " - " << v << " : " << w << " km" << endl;
    }
    cout << "Total jarak MST: " << totalBobot << " km" << endl;
    cout << "Total biaya operasional (sekali jalan penuh): Rp "
         << totalBobot * TARIF_PER_KM << endl;
}

#endif
