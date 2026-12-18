
#ifndef SORTING_H
#define SORTING_H

#include "matakuliah.h"
#include <vector>

using namespace std;

bool compareMultiKey(const MataKuliah& a, const MataKuliah& b);

void insertionSortMultiKey(vector<MataKuliah>& data);

void merge(vector<MataKuliah>& data, int left, int mid, int right);

void mergeSortMultiKey(vector<MataKuliah>& data, int left, int right);

void sortKodeForBinarySearch(vector<MataKuliah>& data);

#endif
