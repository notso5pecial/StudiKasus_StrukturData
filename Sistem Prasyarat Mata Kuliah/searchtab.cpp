#include "search.h"
#include "searchtab.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLineEdit>
#include <QPushButton>
#include <QTableWidget>
#include <QTableWidgetItem>
#include <QHeaderView>
#include <QAbstractItemView>
#include <QLabel>
#include <QStringList>
#include <algorithm>
#include <cctype>

namespace {

std::string kecil(std::string s) {
    for (char& c : s) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    return s;
}

std::vector<MataKuliah> linearSearchNama(const std::vector<MataKuliah>& data,
                                         const std::string& kata, int& cmp) {
    std::vector<MataKuliah> hasil;
    cmp = 0;
    const std::string k = kecil(kata);
    for (const MataKuliah& mk : data) {
        cmp++;
        if (kecil(mk.nama).find(k) != std::string::npos)
            hasil.push_back(mk);
    }
    return hasil;
}

int binarySearchKode(const std::vector<MataKuliah>& terurut,
                     const std::string& kode, int& cmp) {
    int kiri = 0;
    int kanan = static_cast<int>(terurut.size()) - 1;
    cmp = 0;
    while (kiri <= kanan) {
        int tengah = kiri + (kanan - kiri) / 2;
        cmp++;
        if (terurut[tengah].kode == kode) return tengah;
        if (terurut[tengah].kode < kode) kiri = tengah + 1;
        else kanan = tengah - 1;
    }
    return -1;
}

QString gabungPrasyarat(const std::vector<std::string>& pr) {
    if (pr.empty()) return "-";
    QStringList daftar;
    for (const std::string& p : pr)
        daftar << QString::fromStdString(p);
    return daftar.join(", ");
}

}

SearchTab::SearchTab(const std::vector<MataKuliah>* dataRef, QWidget* parent)
    : QWidget(parent), dataSumber(dataRef) {
    setupUI();
}

void SearchTab::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    QGroupBox* grupNama = new QGroupBox("Cari berdasarkan nama (Linear Search)", this);
    QHBoxLayout* layoutNama = new QHBoxLayout(grupNama);
    inputNama = new QLineEdit(this);
    inputNama->setPlaceholderText("Kata kunci nama, misal: data");
    QPushButton* btnNama = new QPushButton("Cari Nama", this);
    layoutNama->addWidget(inputNama, 1);
    layoutNama->addWidget(btnNama);

    QGroupBox* grupKode = new QGroupBox("Cari berdasarkan kode (Binary Search)", this);
    QHBoxLayout* layoutKode = new QHBoxLayout(grupKode);
    inputKode = new QLineEdit(this);
    inputKode->setPlaceholderText("Kode MK, misal: IF203");
    QPushButton* btnKode = new QPushButton("Cari Kode", this);
    layoutKode->addWidget(inputKode, 1);
    layoutKode->addWidget(btnKode);

    labelInfo = new QLabel(this);
    labelInfo->setStyleSheet("font-weight: bold;");

    tabelHasil = new QTableWidget(0, 5, this);
    tabelHasil->setHorizontalHeaderLabels({"Kode", "Nama Mata Kuliah", "SKS", "Semester", "Prasyarat"});
    tabelHasil->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabelHasil->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabelHasil->setSelectionBehavior(QAbstractItemView::SelectRows);

    mainLayout->addWidget(grupNama);
    mainLayout->addWidget(grupKode);
    mainLayout->addWidget(labelInfo);
    mainLayout->addWidget(tabelHasil, 1);

    connect(btnNama, &QPushButton::clicked, this, &SearchTab::onCariNama);
    connect(btnKode, &QPushButton::clicked, this, &SearchTab::onCariKode);
    connect(inputNama, &QLineEdit::returnPressed, this, &SearchTab::onCariNama);
    connect(inputKode, &QLineEdit::returnPressed, this, &SearchTab::onCariKode);
}

void SearchTab::onCariNama() {
    if (!dataSumber || dataSumber->empty()) {
        labelInfo->setText("Data mata kuliah masih kosong.");
        tabelHasil->setRowCount(0);
        return;
    }

    QString kata = inputNama->text().trimmed();
    if (kata.isEmpty()) {
        labelInfo->setText("Kata kunci tidak boleh kosong.");
        tabelHasil->setRowCount(0);
        return;
    }

    int cmp = 0;
    std::vector<MataKuliah> hasil = linearSearchNama(*dataSumber, kata.toStdString(), cmp);
    tampilkanHasil(hasil);

    if (hasil.empty())
        labelInfo->setText(QString("Tidak ditemukan mata kuliah dengan nama \"%1\". Perbandingan: %2")
                               .arg(kata).arg(cmp));
    else
        labelInfo->setText(QString("Ditemukan %1 data. Perbandingan: %2")
                               .arg(static_cast<int>(hasil.size())).arg(cmp));
}

void SearchTab::onCariKode() {
    if (!dataSumber || dataSumber->empty()) {
        labelInfo->setText("Data mata kuliah masih kosong.");
        tabelHasil->setRowCount(0);
        return;
    }

    QString kode = inputKode->text().trimmed().toUpper();
    if (kode.isEmpty()) {
        labelInfo->setText("Kode tidak boleh kosong.");
        tabelHasil->setRowCount(0);
        return;
    }

    std::vector<MataKuliah> terurut = *dataSumber;
    std::sort(terurut.begin(), terurut.end(),
              [](const MataKuliah& a, const MataKuliah& b) { return a.kode < b.kode; });

    int cmp = 0;
    int idx = binarySearchKode(terurut, kode.toStdString(), cmp);

    if (idx == -1) {
        tampilkanHasil({});
        labelInfo->setText(QString("Kode \"%1\" tidak ditemukan. Perbandingan: %2")
                               .arg(kode).arg(cmp));
    } else {
        tampilkanHasil({terurut[idx]});
        labelInfo->setText(QString("Ditemukan. Perbandingan: %1").arg(cmp));
    }
}

void SearchTab::tampilkanHasil(const std::vector<MataKuliah>& hasil) {
    tabelHasil->setRowCount(static_cast<int>(hasil.size()));
    for (int i = 0; i < static_cast<int>(hasil.size()); i++) {
        const MataKuliah& mk = hasil[i];
        tabelHasil->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(mk.kode)));
        tabelHasil->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(mk.nama)));
        tabelHasil->setItem(i, 2, new QTableWidgetItem(QString::number(mk.sks)));
        tabelHasil->setItem(i, 3, new QTableWidgetItem(QString::number(mk.semester)));
        tabelHasil->setItem(i, 4, new QTableWidgetItem(gabungPrasyarat(mk.prasyarat)));
    }
}
