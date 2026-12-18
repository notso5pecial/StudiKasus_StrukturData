#include "graphtab.h"
#include "graph.h"

#include<algorithm>
#include<QPushButton>
#include<QListWidget>
#include<QLineEdit>
#include<QLabel>
#include<QComboBox>
#include<QGroupBox>
#include<QHBoxLayout>
#include<QVBoxLayout>
#include<MessageBox>
#include<QRegularExprssion>

GraphTab::Graphtab(std::vector<MataKuliah>* kodeMK, QWidget* parent)
    : parent(parent), data(kodeMK)
    {
        listurut = new QListWidget;
        auto* LayoutUrut = new QVBoxLayout;
        LayoutUrut -> addWidget (listurut);

        auto* GroupUrut = new QGroupBox("Urutan Berdasarkan Topologi Sort");
        GroupUrut -> setLayout(LayoutUrut);


        editRencana = new QLineEdit;
        btnValidasi = new QPushButton("Validasi");
        labelValidasi = new QLabel;
        labelValidasi->setWordWrap(true);

        auto* LayoutValidasi = new QVBoxLayout;
        LayoutValidasi -> addWidget(editRencana);
        LayoutValidasi -> addWidget(btnValidasi);
        LayoutValidasi -> addWidget(labelValidasi);
        LayoutValidasi -> addStretch();

        auto* GroupValidasi = new QGroupBox("Validasi Rencana");
        GroupValidasi -> setLayout(LayoutValidasi);


        pilihPrasyarat = new QComboBox;
        btnPrasyarat = new QPushButton("Lihat Prasyarat");
        listPrasyarat = new QListWidget;

        auto* LayoutPrasyarat = new QVBoxLayout;
        LayoutPrasyarat -> addWidget(pilihPrasyarat);
        LayoutPrasyarat -> addWidget(btnPrasyarat);
        LayoutPrasyarat -> addWidget(listPrasyarat);

        auto* GroupPrasyarat = new QGroupBox("Mata Kuliah Prasyarat");
        GroupPrasyarat -> setLayout(LayoutPrasyarat);

        

        auto* LayoutUtama = new QHBoxLayout(this);
        LayoutUtama -> addWidget(GroupUrut);
        LayoutUtama -> addWidget(GroupValidasi);
        LayoutUtama -> addWidget(GroupPrasyarat);

        connect(btnValidasi, &QPushButton::clicked, this, &GraphTab::onValidasiClicked);
        connect(btnPrasyarat, &QPushButton::clicked, this, &GraphTab::onLihatPrasyarat);
        connect(editRencana, &QLineEdit::returnPressed, this, &GraphTab::onValidasiClicked);

        muatUlangPilihan();
        muatUrutan();
    }

void GraphTab::muatUrutan(QShowEvent* event){
    QWidget::showEvent(event);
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