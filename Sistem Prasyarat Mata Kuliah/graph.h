#ifndef GRAPH_H
#define GRAPH_H

#include "matakuliah.h"
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <sstream>
#include <vector>
#include <string>
#include <iostream>

// Dibutuhkan karena kode di bawah memakai vector, string tanpa awalan std::
using namespace std;

struct HasilTopo {
    vector<string> urutan;   // urutan topologis (parsial kalau ada siklus)
    bool adaSiklus;
    vector<string> terlibat; // matkul yang tersangkut siklus
};

// Hasil validasi rencana: logika hanya mengembalikan hasil,
// yang menampilkan pesan adalah CLI (cout) atau GUI (QLabel).
struct HasilValidasi {
    bool valid;
    string pesan;
};

class Graph {
private:
    int n;
    vector<vector<int>> adj;   // adj[u]  = matkul yang butuh u sebagai prasyarat (u -> v)
    vector<vector<int>> radj;  // radj[v] = prasyarat v
    vector<string> kode;
    unordered_map<string, int> idx;

public:
    explicit Graph(const vector<MataKuliah>& data) {
        n = (int)data.size();
        adj.assign(n, {});
        radj.assign(n, {});
        kode.resize(n);
        for (int i = 0; i < n; i++) {
            kode[i] = data[i].kode;
            idx[kode[i]] = i;
        }
        for (int v = 0; v < n; v++) {
            for (const string& p : data[v].prasyarat) {
                auto it = idx.find(p);
                if (it == idx.end()) continue;   // prasyarat tidak dikenal, abaikan
                int u = it->second;
                adj[u].push_back(v);             // edge: prasyarat -> matkul
                radj[v].push_back(u);
            }
        }
    }

    // Kahn's algorithm + deteksi siklus
    HasilTopo topologicalSort() const {
        vector<int> indeg(n, 0);
        for (int u = 0; u < n; u++)
            for (int v : adj[u]) indeg[v]++;

        queue<int> q;
        for (int i = 0; i < n; i++)
            if (indeg[i] == 0) q.push(i);

        HasilTopo h;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            h.urutan.push_back(kode[u]);
            for (int v : adj[u])
                if (--indeg[v] == 0) q.push(v);
        }
        h.adaSiklus = ((int)h.urutan.size() != n);
        if (h.adaSiklus) {
            for (int i = 0; i < n; i++)
                if (indeg[i] > 0) h.terlibat.push_back(kode[i]);
        }
        return h;
    }

    // Validasi rencana urutan pengambilan; alasan kegagalan dikembalikan di .pesan
    HasilValidasi validasiRencana(const vector<string>& rencana) const {
        unordered_map<string, int> posisi;
        for (int i = 0; i < (int)rencana.size(); i++) {
            if (!idx.count(rencana[i]))
                return {false, "Kode " + rencana[i] + " tidak ada di daftar."};
            if (posisi.count(rencana[i]))
                return {false, "Kode " + rencana[i] + " muncul lebih dari sekali."};
            posisi[rencana[i]] = i;
        }
        for (const string& k : rencana) {
            int v = idx.at(k);
            for (int u : radj[v]) {
                if (!posisi.count(kode[u]))
                    return {false, k + " butuh " + kode[u] + ", tapi belum ada di rencana."};
                if (posisi[kode[u]] > posisi[k])
                    return {false, k + " diambil sebelum prasyaratnya (" + kode[u] + ")."};
            }
        }
        return {true, "Rencana valid."};
    }

    // Prasyarat langsung (satu tingkat)
    vector<string> prasyaratLangsung(const string& k) const {
        vector<string> hasil;
        auto it = idx.find(k);
        if (it == idx.end()) return hasil;
        for (int u : radj[it->second]) hasil.push_back(kode[u]);
        return hasil;
    }

    // Semua prasyarat (langsung + tidak langsung), BFS di graph terbalik
    vector<string> semuaPrasyarat(const string& k) const {
        vector<string> hasil;
        auto it = idx.find(k);
        if (it == idx.end()) return hasil;
        vector<bool> visited(n, false);
        queue<int> q;
        visited[it->second] = true;
        q.push(it->second);
        while (!q.empty()) {
            int v = q.front(); q.pop();
            for (int u : radj[v]) {
                if (!visited[u]) {
                    visited[u] = true;
                    q.push(u);
                    hasil.push_back(kode[u]);
                }
            }
        }
        return hasil;
    }
};

// Pakai di editMK: apakah perubahan prasyarat akan menimbulkan siklus?
inline bool editMenimbulkanSiklus(const vector<MataKuliah>& data,
                                  const string& kode,
                                  const vector<string>& prasyaratBaru) {
    vector<MataKuliah> salinan = data;
    for (MataKuliah& mk : salinan)
        if (mk.kode == kode) mk.prasyarat = prasyaratBaru;
    return Graph(salinan).topologicalSort().adaSiklus;
}

#endif