
#ifndef SEARCHING_H
#define SEARCHING_H

#include "matakuliah.h"
#include <vector>
#include <string>

using namespace std;

vector<MataKuliah> linearSearchNama(
    const vector<MataKuliah>& data,
    const string& kw,
    int& cmp
);

vector<MataKuliah> salinanTerurut(
    const vector<MataKuliah>& data
);

int binarySearchKode(
    const vector<MataKuliah>& terurut,
    const string& kode,
    int& cmp
);

int linearSearchKode(
    const vector<MataKuliah>& data,
    const string& kode,
    int& cmp
);

void tampilkanPrasyarat(
    const vector<MataKuliah>& data,
    const string& kode
);

void laporanPerbandingan(
    const vector<MataKuliah>& data
);

#endif
