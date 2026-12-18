#ifndef SEARCHTAB_H
#define SEARCHTAB_H

#include <QWidget>
#include <vector>
#include "matakuliah.h"

class QLineEdit;
class QTableWidget;
class QLabel;

class SearchTab : public QWidget {
    Q_OBJECT

public:
    explicit SearchTab(const std::vector<MataKuliah>* dataRef, QWidget* parent = nullptr);

private slots:
    void onCariNama();
    void onCariKode();

private:
    void setupUI();
    void tampilkanHasil(const std::vector<MataKuliah>& hasil);

    const std::vector<MataKuliah>* dataSumber;

    QLineEdit* inputNama;
    QLineEdit* inputKode;
    QTableWidget* tabelHasil;
    QLabel* labelInfo;
};

#endif
