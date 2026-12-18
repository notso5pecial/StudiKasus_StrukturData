#include "matakuliah.h"

#include <QDialog>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPushButton>
#include <QSpinBox>
#include <QTableWidget>
#include <QVBoxLayout>

std::vector<MataKuliah> dataAwal() {
    return {
        {"IF101", "Algoritma dan Pemrograman",      3, 1, {}},
        {"IF102", "Matematika Diskrit",             3, 1, {}},
        {"IF103", "Kalkulus",                       3, 1, {}},
        {"IF104", "Pengantar Teknologi Informasi",  2, 1, {}},
        {"IF201", "Struktur Data",                  3, 2, {"IF101"}},
        {"IF202", "Basis Data",                     3, 2, {"IF101"}},
        {"IF203", "Aljabar Linear",                 3, 2, {"IF103"}},
        {"IF204", "Sistem Digital",                 2, 2, {}},
        {"IF301", "Algoritma Lanjut",               3, 3, {"IF201"}},
        {"IF302", "Pemrograman Berorientasi Objek", 3, 3, {"IF201"}},
        {"IF303", "Sistem Operasi",                 3, 3, {"IF201"}},
        {"IF304", "Statistika",                     3, 3, {"IF103"}},
        {"IF401", "Analisis Algoritma",             3, 4, {"IF301"}},
        {"IF402", "Jaringan Komputer",              3, 4, {"IF303"}},
        {"IF403", "Rekayasa Perangkat Lunak",       3, 4, {"IF302"}},
        {"IF205", "Pemrograman Web",                3, 2, {"IF101"}},
        {"IF305", "Analisis dan Desain Sistem",     3, 3, {"IF202"}},
        {"IF306", "Organisasi dan Arsitektur Komputer", 3, 3, {"IF204"}},
        {"IF501", "Kecerdasan Buatan",              3, 5, {"IF301"}},
        {"IF502", "Pemrograman Mobile",             3, 5, {"IF302"}},
        {"IF503", "Keamanan Informasi",             3, 5, {"IF402"}},
        {"IF504", "Data Mining",                    3, 5, {"IF202", "IF304"}},
        {"IF505", "Interaksi Manusia dan Komputer", 2, 5, {"IF403"}},
        {"IF601", "Machine Learning",               3, 6, {"IF501"}},
        {"IF602", "Komputasi Awan",                 3, 6, {"IF402"}},
        {"IF603", "Pengujian Perangkat Lunak",      3, 6, {"IF403"}},
        {"IF604", "Sistem Terdistribusi",           3, 6, {"IF402"}},
        {"IF701", "Metodologi Penelitian",          2, 7, {"IF304"}},
        {"IF702", "Kerja Praktik",                  2, 7, {"IF403"}},
        {"IF801", "Skripsi",                        6, 8, {"IF701"}}
    };
}

int cariIndeksKode(const std::vector<MataKuliah>& data, const std::string& kode) {
    for (int i = 0; i < static_cast<int>(data.size()); i++) {
        if (data[i].kode == kode) return i;
    }
    return -1;
}

bool kodeSudahAda(const std::vector<MataKuliah>& data, const std::string& kode) {
    return cariIndeksKode(data, kode) != -1;
}

bool sksValid(int sks)      { return sks >= 1 && sks <= 6; }

bool semesterValid(int smt) { return smt >= 1 && smt <= 8; }

bool prasyaratValid(const std::vector<MataKuliah>& data,
                    const std::vector<std::string>& pr,
                    QString* pesan) {
    for (const std::string& p : pr) {
        if (!kodeSudahAda(data, p)) {
            if (pesan)
                *pesan = QString("Prasyarat %1 tidak ada di daftar mata kuliah.")
                             .arg(QString::fromStdString(p));
            return false;
        }
    }
    return true;
}

static QString gabungPrasyarat(const std::vector<std::string>& pr) {
    if (pr.empty()) return "-";
    QString hasil;
    for (size_t i = 0; i < pr.size(); i++) {
        if (i > 0) hasil += ", ";   
        hasil += QString::fromStdString(pr[i]);
    }
    return hasil;
}

static std::vector<std::string> parsePrasyarat(const QString& teks) {
    std::vector<std::string> hasil;
    QString bersih = teks;
    bersih.replace(',', ' ');
    const QStringList bagian = bersih.split(' ', Qt::SkipEmptyParts);
    for (const QString& b : bagian) {
        if (b != "-") hasil.push_back(b.trimmed().toStdString());
    }
    return hasil;
}

namespace {

class FormMK : public QDialog {
public:
    FormMK(const std::vector<MataKuliah>& data, const MataKuliah* awal, QWidget* parent)
        : QDialog(parent), dataRef(data), modeEdit(awal != nullptr) {
        setWindowTitle(modeEdit ? "Edit Mata Kuliah" : "Tambah Mata Kuliah");
        setMinimumWidth(380);

        inKode = new QLineEdit(this);
        inNama = new QLineEdit(this);
        inSks = new QSpinBox(this);
        inSks->setRange(1, 6);
        inSmt = new QSpinBox(this);
        inSmt->setRange(1, 8);
        inPrasyarat = new QLineEdit(this);
        inPrasyarat->setPlaceholderText("contoh: IF101 IF102 (kosongkan jika tidak ada)");

        if (modeEdit) {
            inKode->setText(QString::fromStdString(awal->kode));
            inKode->setReadOnly(true);   // kode tidak bisa diubah
            inNama->setText(QString::fromStdString(awal->nama));
            inSks->setValue(awal->sks);
            inSmt->setValue(awal->semester);
            QString pr = gabungPrasyarat(awal->prasyarat);
            inPrasyarat->setText(pr == "-" ? "" : pr);
        }

        QFormLayout* form = new QFormLayout();
        form->addRow("Kode MK", inKode);
        form->addRow("Nama MK", inNama);
        form->addRow("SKS (1-6)", inSks);
        form->addRow("Semester (1-8)", inSmt);
        form->addRow("Prasyarat", inPrasyarat);

        QDialogButtonBox* tombol =
            new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
        connect(tombol, &QDialogButtonBox::accepted, this, &FormMK::accept);
        connect(tombol, &QDialogButtonBox::rejected, this, &FormMK::reject);

        QVBoxLayout* layout = new QVBoxLayout(this);
        layout->addLayout(form);
        layout->addWidget(tombol);
    }

    MataKuliah hasil() const {
        MataKuliah mk;
        mk.kode = inKode->text().trimmed().toStdString();
        mk.nama = inNama->text().trimmed().toStdString();
        mk.sks = inSks->value();
        mk.semester = inSmt->value();
        mk.prasyarat = parsePrasyarat(inPrasyarat->text());
        return mk;
    }

    void accept() override {
        MataKuliah mk = hasil();
        QString err;

        if (mk.kode.empty()) {
            err = "Kode tidak boleh kosong.";
        } else if (!modeEdit && kodeSudahAda(dataRef, mk.kode)) {
            err = QString("Kode %1 sudah ada.").arg(QString::fromStdString(mk.kode));
        } else if (mk.nama.empty()) {
            err = "Nama tidak boleh kosong.";
        } else if (!sksValid(mk.sks)) {
            err = "SKS harus 1 sampai 6.";
        } else if (!semesterValid(mk.semester)) {
            err = "Semester harus 1 sampai 8.";
        } else if (!prasyaratValid(dataRef, mk.prasyarat, &err)) {
            // err sudah terisi
        } else {
            for (const std::string& p : mk.prasyarat) {
                if (p == mk.kode) {
                    err = "Mata kuliah tidak boleh jadi prasyarat dirinya sendiri.";
                    break;
                }
            }
        }

        if (!err.isEmpty()) {
            QMessageBox::warning(this, "Input tidak valid", err);
            return;
        }
        QDialog::accept();
    }

private:
    const std::vector<MataKuliah>& dataRef;
    bool modeEdit;
    QLineEdit* inKode;
    QLineEdit* inNama;
    QSpinBox*  inSks;
    QSpinBox*  inSmt;
    QLineEdit* inPrasyarat;
};

}

MataKuliahTab::MataKuliahTab(std::vector<MataKuliah>* dataRef, QWidget* parent)
    : QWidget(parent), data(dataRef) {
    setupUI();
    refreshTabel();
}

void MataKuliahTab::setupUI() {
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    tabel = new QTableWidget(this);
    tabel->setColumnCount(5);
    tabel->setHorizontalHeaderLabels({"Kode", "Nama Mata Kuliah", "SKS", "Semester", "Prasyarat"});
    tabel->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tabel->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tabel->setSelectionBehavior(QAbstractItemView::SelectRows);
    tabel->setSelectionMode(QAbstractItemView::SingleSelection);

    btnTambah = new QPushButton("Tambah", this);
    btnEdit   = new QPushButton("Edit", this);
    btnHapus  = new QPushButton("Hapus", this);
    labelJumlah = new QLabel(this);

    QHBoxLayout* barTombol = new QHBoxLayout();
    barTombol->addWidget(labelJumlah);
    barTombol->addStretch();
    barTombol->addWidget(btnTambah);
    barTombol->addWidget(btnEdit);
    barTombol->addWidget(btnHapus);

    mainLayout->addWidget(tabel, 1);
    mainLayout->addLayout(barTombol);

    connect(btnTambah, &QPushButton::clicked, this, &MataKuliahTab::onTambah);
    connect(btnEdit,   &QPushButton::clicked, this, &MataKuliahTab::onEdit);
    connect(btnHapus,  &QPushButton::clicked, this, &MataKuliahTab::onHapus);
    connect(tabel, &QTableWidget::cellDoubleClicked, this, [this]() { onEdit(); });
}

void MataKuliahTab::refreshTabel() {
    tabel->setRowCount(static_cast<int>(data->size()));
    for (int i = 0; i < static_cast<int>(data->size()); i++) {
        const MataKuliah& mk = (*data)[i];
        tabel->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(mk.kode)));
        tabel->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(mk.nama)));
        tabel->setItem(i, 2, new QTableWidgetItem(QString::number(mk.sks)));
        tabel->setItem(i, 3, new QTableWidgetItem(QString::number(mk.semester)));
        tabel->setItem(i, 4, new QTableWidgetItem(gabungPrasyarat(mk.prasyarat)));
    }
    labelJumlah->setText(data->empty()
        ? "Data kosong."
        : QString("Daftar mata kuliah (%1)").arg(data->size()));
}

int MataKuliahTab::barisTerpilih() const {
    return tabel->currentRow();   
}

void MataKuliahTab::onTambah() {
    FormMK dlg(*data, nullptr, this);
    if (dlg.exec() != QDialog::Accepted) return;

    data->push_back(dlg.hasil());
    refreshTabel();
    emit dataBerubah();
}

void MataKuliahTab::onEdit() {
    int idx = barisTerpilih();
    if (idx < 0 || idx >= static_cast<int>(data->size())) {
        QMessageBox::information(this, "Info", "Pilih mata kuliah yang mau diedit dulu.");
        return;
    }

    FormMK dlg(*data, &(*data)[idx], this);
    if (dlg.exec() != QDialog::Accepted) return;

    (*data)[idx] = dlg.hasil();
    refreshTabel();
    tabel->selectRow(idx);
    emit dataBerubah();
}

void MataKuliahTab::onHapus() {
    int idx = barisTerpilih();
    if (idx < 0 || idx >= static_cast<int>(data->size())) {
        QMessageBox::information(this, "Info", "Pilih mata kuliah yang mau dihapus dulu.");
        return;
    }

    const std::string kode = (*data)[idx].kode;

    for (const MataKuliah& mk : *data) {
        for (const std::string& p : mk.prasyarat) {
            if (p == kode) {
                QMessageBox::warning(this, "Tidak bisa dihapus",
                    QString("%1 adalah prasyarat %2.")
                        .arg(QString::fromStdString(kode), QString::fromStdString(mk.kode)));
                return;
            }
        }
    }

    auto jawab = QMessageBox::question(this, "Hapus",
        QString("Hapus mata kuliah %1?").arg(QString::fromStdString(kode)));
    if (jawab != QMessageBox::Yes) return;

    data->erase(data->begin() + idx);
    refreshTabel();
    emit dataBerubah();
}
