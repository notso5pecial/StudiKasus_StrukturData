#ifndef MATAKULIAH_H
#define MATAKULIAH_H

#include <string>
#include <vector>
#include <QWidget>
#include <QString>

class QTableWidget;
class QPushButton;
class QLabel;

struct MataKuliah {
    std::string kode;
    std::string nama;
    int sks;
    int semester;
    std::vector<std::string> prasyarat;  
};

std::vector<MataKuliah> dataAwal();

int  cariIndeksKode(const std::vector<MataKuliah>& data, const std::string& kode);
bool kodeSudahAda(const std::vector<MataKuliah>& data, const std::string& kode);
bool sksValid(int sks);
bool semesterValid(int smt);
bool prasyaratValid(const std::vector<MataKuliah>& data,
                    const std::vector<std::string>& pr,
                    QString* pesan = nullptr);

class MataKuliahTab : public QWidget {
    Q_OBJECT

public:
    explicit MataKuliahTab(std::vector<MataKuliah>* dataRef, QWidget* parent = nullptr);

    void refreshTabel();

signals:
    void dataBerubah();   

private slots:
    void onTambah();
    void onEdit();
    void onHapus();

private:
    void setupUI();
    int  barisTerpilih() const;

    std::vector<MataKuliah>* data;

    QTableWidget* tabel;
    QPushButton*  btnTambah;
    QPushButton*  btnEdit;
    QPushButton*  btnHapus;
    QLabel*       labelJumlah;
};

#endif
