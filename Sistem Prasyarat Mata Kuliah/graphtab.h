#ifndef GRAPHTAB_H
#define GRAPHTAB_H

#include <QWidget>
#include <vector>
#include "matakuliah.h"

class QPushButton;
class QListWidget;
class QComboBox;
class QLabel;
class QLineEdit;

class GraphTab : public QWidget {
    Q_OBJECT

public:
    explicit GraphTab(std::vector<MataKuliah>* kodeMK, QWidget* parent = nullptr);

public slots:
    void muatUlangPilihan();
    void muatUrutan();   // isi daftar urutan topologis (dipanggil juga saat demo)

protected:
    void showEvent(QShowEvent* event) override;

private slots:
    void onValidasiClicked();
    void onLihatPrasyarat();

private:
    std::vector<MataKuliah>* data;

    QListWidget* listurut;
    QLineEdit* editRencana;
    QPushButton* btnValidasi;
    QLabel* labelValidasi;
    QComboBox* pilihPrasyarat;
    QPushButton* btnPrasyarat;
    QListWidget* listPrasyarat;
};

#endif