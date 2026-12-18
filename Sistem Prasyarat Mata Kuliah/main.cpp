
#include <QApplication>
#include <QMainWindow>
#include <QTabWidget>
#include <vector>

#include "matakuliah.h"
#include "sorttab.h"
#include "searchtab.h"
#include "graphtab.h"

int main(int argc, char* argv[]) {
    QApplication app(argc, argv);

    std::vector<MataKuliah> data = dataAwal();

    QMainWindow window;
    window.setWindowTitle("Sistem Prasyarat Mata Kuliah");
    window.resize(1000, 600);

    QTabWidget* tabs = new QTabWidget(&window);

    MataKuliahTab* tabData = new MataKuliahTab(&data);
    SortTab* tabSort = new SortTab(&data);
    SearchTab* tabSearch = new SearchTab(&data);
    GraphTab* tabGraph = new GraphTab(&data);

    tabs->addTab(tabData, "Mata Kuliah");
    tabs->addTab(tabSort, "Sorting");
    tabs->addTab(tabSearch, "Searching");
    tabs->addTab(tabGraph, "Graph");

    QObject::connect(
        tabData, &MataKuliahTab::dataBerubah,
        tabSort, &SortTab::refreshData
    );

    QObject::connect(
        tabData, &MataKuliahTab::dataBerubah,
        tabGraph, &GraphTab::muatUlangPilihan
    );

    QObject::connect(
        tabData, &MataKuliahTab::dataBerubah,
        tabGraph, &GraphTab::muatUrutan
    );

    window.setCentralWidget(tabs);
    window.show();

    return app.exec();
}
