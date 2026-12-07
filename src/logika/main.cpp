// main.cpp - titik masuk aplikasi Qt
#include <QApplication>
#include <QDir>
#include "gui/mainwindow.h"
#include "logika/aspirasi.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    // File data (data_*.txt) disimpan di folder yang sama dengan program.
    QDir::setCurrent(QCoreApplication::applicationDirPath());

    bool dataDimuat = inisialisasiData();

    MainWindow window(dataDimuat);
    window.show();
    return app.exec();
}
