#include "sorting.h"
#include "sorttab.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QHeaderView>
#include <QElapsedTimer>
#include <QMessageBox>

SortTab::SortTab(const std::vector<MataKuliah>* dataRef, QWidget* parent)
    : QWidget(parent), dataSumber(dataRef) {
    setupUI();
    refreshData();
}

void SortTab::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    QGroupBox* controlGroup = new QGroupBox("Pengaturan Sorting", this);
    QHBoxLayout* controlLayout = new QHBoxLayout(controlGroup);

    QLabel* lblPilih = new QLabel("Pilih Algoritma:", this);
    comboAlgoritma = new QComboBox(this);
    comboAlgoritma->addItem("Insertion Sort (Semester -> SKS)");
    comboAlgoritma->addItem("Merge Sort (Semester -> SKS)");
    comboAlgoritma->addItem("Urutkan berdasarkan Kode (untuk Binary Search)");

    btnUrutkan = new QPushButton("Urutkan", this);
    btnUrutkan->setMinimumWidth(120);

    controlLayout->addWidget(lblPilih);
    controlLayout->addWidget(comboAlgoritma, 1);
    controlLayout->addWidget(btnUrutkan);

    QGroupBox* infoGroup = new QGroupBox("Waktu Eksekusi (QElapsedTimer)", this);
    QVBoxLayout* infoLayout = new QVBoxLayout(infoGroup);

    labelWaktu = new QLabel("Waktu eksekusi: -", this);
    labelWaktu->setStyleSheet("font-weight: bold;");
    labelPerbandingan = new QLabel("Perbandingan (Insertion vs Merge Sort): klik Urutkan untuk melihat.", this);

    infoLayout->addWidget(labelWaktu);
    infoLayout->addWidget(labelPerbandingan);

    QHBoxLayout* tablesLayout = new QHBoxLayout();

    QGroupBox* groupSebelum = new QGroupBox("Data Sebelum Diurutkan", this);
    QVBoxLayout* layoutSebelum = new QVBoxLayout(groupSebelum);
    tabelSebelum = new QTableWidget(this);
    tabelSebelum->setColumnCount(5);
    tabelSebelum->setHorizontalHeaderLabels({"Kode", "Nama Mata Kuliah", "SKS", "Semester", "Prasyarat"});
    tabelSebelum->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabelSebelum->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabelSebelum->setSelectionBehavior(QAbstractItemView::SelectRows);
    layoutSebelum->addWidget(tabelSebelum);

    QGroupBox* groupSesudah = new QGroupBox("Data Sesudah Diurutkan", this);
    QVBoxLayout* layoutSesudah = new QVBoxLayout(groupSesudah);
    tabelSesudah = new QTableWidget(this);
    tabelSesudah->setColumnCount(5);
    tabelSesudah->setHorizontalHeaderLabels({"Kode", "Nama Mata Kuliah", "SKS", "Semester", "Prasyarat"});
    tabelSesudah->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabelSesudah->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabelSesudah->setSelectionBehavior(QAbstractItemView::SelectRows);
    layoutSesudah->addWidget(tabelSesudah);

    tablesLayout->addWidget(groupSebelum);
    tablesLayout->addWidget(groupSesudah);

    mainLayout->addWidget(controlGroup);
    mainLayout->addWidget(infoGroup);
    mainLayout->addLayout(tablesLayout, 1);

    connect(btnUrutkan, &QPushButton::clicked, this, &SortTab::onUrutkanClicked);
}

void SortTab::refreshData() {
    if (!dataSumber) return;
    isiTabel(tabelSebelum, *dataSumber);
}

QString SortTab::gabungPrasyarat(const std::vector<std::string>& pr) {
    if (pr.empty()) return "-";
    QString hasil;
    for (size_t i = 0; i < pr.size(); i++) {
        if (i > 0) hasil += ", ";
        hasil += QString::fromStdString(pr[i]);
    }
    return hasil;
}

void SortTab::isiTabel(QTableWidget* tabel, const std::vector<MataKuliah>& data) {
    tabel->setRowCount(static_cast<int>(data.size()));
    for (int i = 0; i < static_cast<int>(data.size()); i++) {
        const MataKuliah& mk = data[i];
        tabel->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(mk.kode)));
        tabel->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(mk.nama)));
        tabel->setItem(i, 2, new QTableWidgetItem(QString::number(mk.sks)));
        tabel->setItem(i, 3, new QTableWidgetItem(QString::number(mk.semester)));
        tabel->setItem(i, 4, new QTableWidgetItem(gabungPrasyarat(mk.prasyarat)));
    }
}

void SortTab::onUrutkanClicked() {
    if (!dataSumber || dataSumber->empty()) {
        QMessageBox::information(this, "Info", "Data mata kuliah masih kosong.");
        return;
    }

    isiTabel(tabelSebelum, *dataSumber);

    int pilihan = comboAlgoritma->currentIndex();
    std::vector<MataKuliah> salinan = *dataSumber;

    QElapsedTimer timer;
    qint64 waktuPilihanNs = 0;

    if (pilihan == 0) {
        timer.start();
        insertionSortMultiKey(salinan);
        waktuPilihanNs = timer.nsecsElapsed();
        labelWaktu->setText(QString("Waktu eksekusi (Insertion Sort): %1 ns (%2 µs)")
                                .arg(waktuPilihanNs)
                                .arg(waktuPilihanNs / 1000.0, 0, 'f', 2));
    } else if (pilihan == 1) {
        timer.start();
        if (!salinan.empty()) {
            mergeSortMultiKey(salinan, 0, static_cast<int>(salinan.size()) - 1);
        }
        waktuPilihanNs = timer.nsecsElapsed();
        labelWaktu->setText(QString("Waktu eksekusi (Merge Sort): %1 ns (%2 µs)")
                                .arg(waktuPilihanNs)
                                .arg(waktuPilihanNs / 1000.0, 0, 'f', 2));
    } else if (pilihan == 2) {
        timer.start();
        sortKodeForBinarySearch(salinan);
        waktuPilihanNs = timer.nsecsElapsed();
        labelWaktu->setText(QString("Waktu eksekusi (Sort by Kode): %1 ns (%2 µs)")
                                .arg(waktuPilihanNs)
                                .arg(waktuPilihanNs / 1000.0, 0, 'f', 2));
    }

    isiTabel(tabelSesudah, salinan);

    std::vector<MataKuliah> salinanIns = *dataSumber;
    std::vector<MataKuliah> salinanMerge = *dataSumber;

    timer.restart();
    insertionSortMultiKey(salinanIns);
    qint64 waktuInsNs = timer.nsecsElapsed();

    timer.restart();
    if (!salinanMerge.empty()) {
        mergeSortMultiKey(salinanMerge, 0, static_cast<int>(salinanMerge.size()) - 1);
    }
    qint64 waktuMergeNs = timer.nsecsElapsed();

    labelPerbandingan->setText(
        QString("Perbandingan (Semester -> SKS)  |  Insertion Sort: %1 ns  vs  Merge Sort: %2 ns")
            .arg(waktuInsNs)
            .arg(waktuMergeNs));
}


bool SortTab::compareMultiKey(const MataKuliah& a, const MataKuliah& b) {
    if (a.semester != b.semester) {
        return a.semester < b.semester;
    }
    return a.sks < b.sks;
}

void SortTab::insertionSortMultiKey(std::vector<MataKuliah>& data) {
    int n = static_cast<int>(data.size());
    for (int i = 1; i < n; i++) {
        MataKuliah key = data[i];
        int j = i - 1;
        while (j >= 0 && compareMultiKey(key, data[j])) {
            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = key;
    }
}

void SortTab::merge(std::vector<MataKuliah>& data, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    std::vector<MataKuliah> L(n1), R(n2);
    for (int i = 0; i < n1; i++) L[i] = data[left + i];
    for (int j = 0; j < n2; j++) R[j] = data[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (compareMultiKey(L[i], R[j])) {
            data[k] = L[i];
            i++;
        } else {
            data[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        data[k] = L[i];
        i++;
        k++;
    }
    while (j < n2) {
        data[k] = R[j];
        j++;
        k++;
    }
}

void SortTab::mergeSortMultiKey(std::vector<MataKuliah>& data, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortMultiKey(data, left, mid);
        mergeSortMultiKey(data, mid + 1, right);
        merge(data, left, mid, right);
    }
}

void SortTab::sortKodeForBinarySearch(std::vector<MataKuliah>& data) {
    int n = static_cast<int>(data.size());
    for (int i = 1; i < n; i++) {
        MataKuliah key = data[i];
        int j = i - 1;
        while (j >= 0 && data[j].kode > key.kode) {
            data[j + 1] = data[j];
            j--;
        }
        data[j + 1] = key;
    }
}