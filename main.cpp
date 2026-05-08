#include <QApplication>
#include "authdialog.h"
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    AuthDialog auth;
    if (auth.exec() == QDialog::Accepted) {
        MainWindow w;
        w.show();
        return a.exec();
    } else {
        return 0;
    }
}


// В тесты сделать чтоб добавилось больше элементов чем размер блока
