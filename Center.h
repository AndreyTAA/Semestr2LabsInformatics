#ifndef CENTER_H
#define CENTER_H
#include "MainWindowChar.h"
#include "MainWindowDouble.h"
#include "MainWindowInt.h"
#include "MainWindowString.h"
#include <QApplication>
int  run(int argc, char *argv[]){
    QApplication a(argc, argv);
    QStringList types = {"Целые числа", "Вещественные числа", "Символы", "Строки"};
    bool ok;
    QString choice = QInputDialog::getItem(nullptr, "Выбор типа данных",
                                           "Выберите тип данных для последовательностей:",
                                           types, 0, false, &ok);
    if (!ok || choice.isEmpty())
        return 0;

    if (choice == "Целые числа") {
        MainWindowInt w;
        w.show();
        return a.exec();
    } else if (choice == "Вещественные числа") {
        MainWindowDouble w;
        w.show();
        return a.exec();
    } else if (choice == "Символы") {
        MainWindowChar w;
        w.show();
        return a.exec();
    } else if (choice == "Строки") {
        MainWindowString w;
        w.show();
        return a.exec();
    }
    return 1;
}
#endif // CENTER_H
