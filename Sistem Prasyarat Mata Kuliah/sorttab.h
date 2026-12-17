#ifndef SORTTAB_H
#define SORTTAB_H

#include <QWidget>
#include <QComboBox>
#include <QPushButton>
#include <QTableWidget>
#include <QLabel>
#include <vector>
#include "matakuliah.h"

class SortTab : public QWidget {
    Q_OBJECT

public:
    explicit SortTab(const std::vector<MataKuliah>* dataRef, QWidget* parent = nullptr);

    void refreshData();

private slots:
    void onUrutkanClicked();

private:
    const std::vector<MataKuliah>* dataSumber; 

    QComboBox* comboAlgoritma;
    QPushButton* btnUrutkan;
    QLabel* labelWaktu;
    QLabel* labelPerbandingan;
    QTableWidget* tabelSebelum;
    QTableWidget* tabelSesudah;

    void setupUI();
    void isiTabel(QTableWidget* tabel, const std::vector<MataKuliah>& data);
    QString gabungPrasyarat(const std::vector<std::string>& pr);

    bool compareMultiKey(const MataKuliah& a, const MataKuliah& b);
    void insertionSortMultiKey(std::vector<MataKuliah>& data);
    void merge(std::vector<MataKuliah>& data, int left, int mid, int right);
    void mergeSortMultiKey(std::vector<MataKuliah>& data, int left, int right);
    void sortKodeForBinarySearch(std::vector<MataKuliah>& data);
};

#endif 