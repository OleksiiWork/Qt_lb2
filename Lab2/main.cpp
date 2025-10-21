#include "mainwindow.h"

#include <QApplication>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    //створення головного вікна
    MainWindow w;

    //параметри вікна
    w.setWindowTitle("ЛР2 (Варіант 4): Робота зі списком");
    w.resize(400, 300);

    //вікно
    w.show();

    //обробка подій
    return app.exec();
}
