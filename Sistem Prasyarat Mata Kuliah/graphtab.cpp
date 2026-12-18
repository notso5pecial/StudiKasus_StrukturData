#include "graphtab.h"
#include "graph.h"

#include <algorithm>

#include <QComboBox>
#include <QGroupBox>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QPushButton>
#include <QRegularExpression>
#include <QShowEvent>
#include <QVBoxLayout>

GraphTab::GraphTab(vector<MataKuliah>* kodeMK, QWidget* parent)
    : QWidget(parent), data(kodeMK)
{
    // ---------- Kelompok 1: urutan topologis (hanya daftar) ----------
    listurut = new QListWidget;

    auto* layoutUrut = new QVBoxLayout;
    layoutUrut->addWidget(listurut);

    auto* groupUrut = new QGroupBox("Urutan topologis");
    groupUrut->setLayout(layoutUrut);

    // ---------- Kelompok 2: validasi rencana ----------
    editRencana = new QLineEdit;
    editRencana->setPlaceholderText("IF101 IF201 IF301");
    btnValidasi   = new QPushButton("Validasi");
    labelValidasi = new QLabel;
    labelValidasi->setWordWrap(true);

    auto* layoutValidasi = new QVBoxLayout;
    layoutValidasi->addWidget(editRencana);
    layoutValidasi->addWidget(btnValidasi);
    layoutValidasi->addWidget(labelValidasi);
    layoutValidasi->addStretch();

    auto* groupValidasi = new QGroupBox("Validasi rencana");
    groupValidasi->setLayout(layoutValidasi);

    // ---------- Kelompok 3: prasyarat ----------
    pilihPrasyarat = new QComboBox;
    btnPrasyarat   = new QPushButton("Lihat prasyarat");
    listPrasyarat  = new QListWidget;

    auto* layoutPrasyarat = new QVBoxLayout;
    layoutPrasyarat->addWidget(pilihPrasyarat);
    layoutPrasyarat->addWidget(btnPrasyarat);
    layoutPrasyarat->addWidget(listPrasyarat);

    auto* groupPrasyarat = new QGroupBox("Prasyarat");
    groupPrasyarat->setLayout(layoutPrasyarat);

    // ---------- Susun tiga kelompok berdampingan ----------
    auto* layoutUtama = new QHBoxLayout(this);
    layoutUtama->addWidget(groupUrut);
    layoutUtama->addWidget(groupValidasi);
    layoutUtama->addWidget(groupPrasyarat);

    // ---------- Sambungkan tombol ke fungsi ----------
    connect(btnValidasi,  &QPushButton::clicked, this, &GraphTab::onValidasiClicked);
    connect(btnPrasyarat, &QPushButton::clicked, this, &GraphTab::onLihatPrasyarat);
    // Tekan Enter di kolom rencana = klik tombol Validasi
    connect(editRencana,  &QLineEdit::returnPressed, this, &GraphTab::onValidasiClicked);

    muatUlangPilihan();   // isi dropdown
    muatUrutan();         // isi daftar urutan sejak awal
}

// Dipanggil Qt setiap kali tab ini tampil -> daftar urutan selalu segar
void GraphTab::showEvent(QShowEvent* event)
{
    QWidget::showEvent(event);   // perilaku bawaan, jangan dihapus
    muatUrutan();
}

void GraphTab::muatUrutan()
{
    listurut->clear();

    HasilTopo h = Graph(*data).topologicalSort();

    if (h.adaSiklus) {
        listurut->addItem("Terdeteksi siklus prasyarat, mata kuliah tidak bisa diurutkan.");
        listurut->addItem("Tersangkut akibat siklus:");
        for (const string& k : h.terlibat)
            listurut->addItem("   " + QString::fromStdString(k));
        return;
    }

    int nomor = 1;
    for (const string& k : h.urutan) {
        listurut->addItem(QString::number(nomor) + ". " + QString::fromStdString(k));
        nomor++;
    }
}

void GraphTab::muatUlangPilihan()
{
    pilihPrasyarat->clear();
    for (const MataKuliah& mk : *data) {
        QString tampilan = QString::fromStdString(mk.kode) + " - " +
                           QString::fromStdString(mk.nama);
        // Teks yang tampil: "IF401 - Analisis Algoritma"
        // Data tersembunyi yang dibawa: "IF401" (inilah yang dipakai logika)
        pilihPrasyarat->addItem(tampilan, QString::fromStdString(mk.kode));
    }
}

void GraphTab::onValidasiClicked()
{
    // Pecah teks "IF101 IF201 IF301" menjadi potongan per spasi
    QStringList bagian = editRencana->text().split(QRegularExpression("\\s+"),
                                                   Qt::SkipEmptyParts);
    if (bagian.isEmpty()) {
        labelValidasi->setStyleSheet("color: #c62828;");
        labelValidasi->setText("Isi rencana dulu, pisahkan kode dengan spasi.");
        return;
    }

    vector<string> rencana;
    for (const QString& s : bagian)
        rencana.push_back(s.toStdString());

    HasilValidasi hasil = Graph(*data).validasiRencana(rencana);

    labelValidasi->setStyleSheet(hasil.valid ? "color: #2e7d32;" : "color: #c62828;");
    labelValidasi->setText(QString::fromStdString(hasil.pesan));
}

void GraphTab::onLihatPrasyarat()
{
    listPrasyarat->clear();

    if (pilihPrasyarat->currentIndex() < 0) {
        listPrasyarat->addItem("Belum ada mata kuliah.");
        return;
    }

    string kode = pilihPrasyarat->currentData().toString().toStdString();

    Graph g(*data);
    vector<string> langsung = g.prasyaratLangsung(kode);
    vector<string> semua    = g.semuaPrasyarat(kode);

    if (semua.empty()) {
        listPrasyarat->addItem("Tidak punya prasyarat.");
        return;
    }

    for (const string& k : langsung)
        listPrasyarat->addItem("Langsung: " + QString::fromStdString(k));

    // Tidak langsung = ada di "semua" tapi tidak ada di "langsung"
    for (const string& k : semua) {
        bool termasukLangsung = std::find(langsung.begin(), langsung.end(), k) != langsung.end();
        if (!termasukLangsung)
            listPrasyarat->addItem("Tidak langsung: " + QString::fromStdString(k));
    }
}