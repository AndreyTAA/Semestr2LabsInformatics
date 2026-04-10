/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QListWidget>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTextEdit>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QListWidget *listSequences;
    QTextEdit *textDisplay;
    QLabel *labelCurrent;
    QLabel *labelFirstLast;
    QLabel *labelResult;
    QLineEdit *editValue;
    QLineEdit *editIndex;
    QLineEdit *editStart;
    QLineEdit *editCount;
    QComboBox *comboMapFunc;
    QComboBox *comboReduceFunc;
    QComboBox *comboWherePred;
    QPushButton *btnCreate;
    QPushButton *btnSelect;
    QPushButton *btnRefresh;
    QPushButton *btnAppend;
    QPushButton *btnPrepend;
    QPushButton *btnInsertAt;
    QPushButton *btnRemoveAt;
    QPushButton *btnFirstLast;
    QPushButton *btnMap;
    QPushButton *btnReduce;
    QPushButton *btnWhere;
    QPushButton *btnConcat;
    QPushButton *btnSlice;
    QPushButton *btnZip;
    QPushButton *btnUnzip;
    QPushButton *btnIterator;
    QPushButton *btnSubsequence;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(800, 600);
        MainWindow->setStyleSheet(QString::fromUtf8("background-image: url(C:/Users/tereh/Downloads/Sakura.jpg) 0 0 0 0 stretch stretch;"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        listSequences = new QListWidget(centralwidget);
        listSequences->setObjectName("listSequences");
        listSequences->setGeometry(QRect(270, 70, 256, 192));
        listSequences->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        textDisplay = new QTextEdit(centralwidget);
        textDisplay->setObjectName("textDisplay");
        textDisplay->setGeometry(QRect(340, 280, 104, 75));
        textDisplay->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        labelCurrent = new QLabel(centralwidget);
        labelCurrent->setObjectName("labelCurrent");
        labelCurrent->setGeometry(QRect(290, 510, 201, 20));
        labelCurrent->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        labelFirstLast = new QLabel(centralwidget);
        labelFirstLast->setObjectName("labelFirstLast");
        labelFirstLast->setGeometry(QRect(282, 460, 211, 20));
        labelFirstLast->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        labelResult = new QLabel(centralwidget);
        labelResult->setObjectName("labelResult");
        labelResult->setGeometry(QRect(580, 520, 191, 20));
        labelResult->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        editValue = new QLineEdit(centralwidget);
        editValue->setObjectName("editValue");
        editValue->setGeometry(QRect(180, 370, 113, 26));
        editValue->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: red;\n"
"font-weight: bold;"));
        editIndex = new QLineEdit(centralwidget);
        editIndex->setObjectName("editIndex");
        editIndex->setGeometry(QRect(670, 310, 113, 26));
        editIndex->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: red;\n"
"font-weight: bold;"));
        editStart = new QLineEdit(centralwidget);
        editStart->setObjectName("editStart");
        editStart->setGeometry(QRect(140, 150, 113, 26));
        editStart->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: red;\n"
"font-weight: bold;"));
        editCount = new QLineEdit(centralwidget);
        editCount->setObjectName("editCount");
        editCount->setGeometry(QRect(140, 180, 113, 26));
        editCount->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: red;\n"
"font-weight: bold;"));
        comboMapFunc = new QComboBox(centralwidget);
        comboMapFunc->addItem(QString());
        comboMapFunc->addItem(QString());
        comboMapFunc->addItem(QString());
        comboMapFunc->addItem(QString());
        comboMapFunc->addItem(QString());
        comboMapFunc->addItem(QString());
        comboMapFunc->addItem(QString());
        comboMapFunc->addItem(QString());
        comboMapFunc->setObjectName("comboMapFunc");
        comboMapFunc->setGeometry(QRect(680, 440, 76, 26));
        comboReduceFunc = new QComboBox(centralwidget);
        comboReduceFunc->addItem(QString());
        comboReduceFunc->addItem(QString());
        comboReduceFunc->addItem(QString());
        comboReduceFunc->setObjectName("comboReduceFunc");
        comboReduceFunc->setGeometry(QRect(680, 490, 76, 26));
        comboWherePred = new QComboBox(centralwidget);
        comboWherePred->addItem(QString());
        comboWherePred->addItem(QString());
        comboWherePred->setObjectName("comboWherePred");
        comboWherePred->setGeometry(QRect(230, 420, 76, 26));
        btnCreate = new QPushButton(centralwidget);
        btnCreate->setObjectName("btnCreate");
        btnCreate->setGeometry(QRect(562, 40, 221, 29));
        btnCreate->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        btnSelect = new QPushButton(centralwidget);
        btnSelect->setObjectName("btnSelect");
        btnSelect->setGeometry(QRect(542, 80, 271, 29));
        btnSelect->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        btnRefresh = new QPushButton(centralwidget);
        btnRefresh->setObjectName("btnRefresh");
        btnRefresh->setGeometry(QRect(532, 130, 261, 29));
        btnRefresh->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        btnAppend = new QPushButton(centralwidget);
        btnAppend->setObjectName("btnAppend");
        btnAppend->setGeometry(QRect(570, 180, 221, 29));
        btnAppend->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        btnPrepend = new QPushButton(centralwidget);
        btnPrepend->setObjectName("btnPrepend");
        btnPrepend->setGeometry(QRect(630, 240, 151, 29));
        btnPrepend->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        btnInsertAt = new QPushButton(centralwidget);
        btnInsertAt->setObjectName("btnInsertAt");
        btnInsertAt->setGeometry(QRect(550, 270, 241, 29));
        btnInsertAt->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        btnRemoveAt = new QPushButton(centralwidget);
        btnRemoveAt->setObjectName("btnRemoveAt");
        btnRemoveAt->setGeometry(QRect(480, 340, 321, 29));
        btnRemoveAt->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        btnFirstLast = new QPushButton(centralwidget);
        btnFirstLast->setObjectName("btnFirstLast");
        btnFirstLast->setGeometry(QRect(572, 390, 221, 29));
        btnFirstLast->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        btnMap = new QPushButton(centralwidget);
        btnMap->setObjectName("btnMap");
        btnMap->setGeometry(QRect(570, 440, 93, 29));
        btnMap->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        btnReduce = new QPushButton(centralwidget);
        btnReduce->setObjectName("btnReduce");
        btnReduce->setGeometry(QRect(570, 490, 93, 29));
        btnReduce->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        btnWhere = new QPushButton(centralwidget);
        btnWhere->setObjectName("btnWhere");
        btnWhere->setGeometry(QRect(0, 420, 211, 29));
        btnWhere->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        btnConcat = new QPushButton(centralwidget);
        btnConcat->setObjectName("btnConcat");
        btnConcat->setGeometry(QRect(20, 290, 281, 29));
        btnConcat->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        btnSlice = new QPushButton(centralwidget);
        btnSlice->setObjectName("btnSlice");
        btnSlice->setGeometry(QRect(20, 160, 93, 29));
        btnSlice->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        btnZip = new QPushButton(centralwidget);
        btnZip->setObjectName("btnZip");
        btnZip->setGeometry(QRect(30, 30, 93, 29));
        btnZip->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        btnUnzip = new QPushButton(centralwidget);
        btnUnzip->setObjectName("btnUnzip");
        btnUnzip->setGeometry(QRect(30, 90, 93, 29));
        btnUnzip->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        btnIterator = new QPushButton(centralwidget);
        btnIterator->setObjectName("btnIterator");
        btnIterator->setGeometry(QRect(30, 220, 201, 29));
        btnIterator->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        btnSubsequence = new QPushButton(centralwidget);
        btnSubsequence->setObjectName("btnSubsequence");
        btnSubsequence->setGeometry(QRect(30, 460, 231, 29));
        btnSubsequence->setStyleSheet(QString::fromUtf8("background-color: #ff9800;\n"
"color: white;\n"
"font-weight: bold;"));
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 800, 26));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        labelCurrent->setText(QCoreApplication::translate("MainWindow", "No sequence selected", nullptr));
        labelFirstLast->setText(QCoreApplication::translate("MainWindow", "First/Last: \320\277\320\276\320\272\320\260 \320\275\320\265 \320\262\321\213\320\277\320\276\320\273\320\275\320\265\320\275\320\276", nullptr));
        labelResult->setText(QCoreApplication::translate("MainWindow", "\320\240\320\265\320\267\321\203\320\273\321\214\321\202\320\260\321\202 Reduce: none", nullptr));
#if QT_CONFIG(tooltip)
        editValue->setToolTip(QCoreApplication::translate("MainWindow", "<html><head/><body><p>\320\232\320\260\320\272\320\276\320\265 \321\207\320\270\321\201\320\273\320\276 \320\262\321\201\321\202\320\260\320\262\320\270\321\202\321\214</p><p><br/></p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        editValue->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
#if QT_CONFIG(tooltip)
        editIndex->setToolTip(QCoreApplication::translate("MainWindow", "<html><head/><body><p>\320\235\320\260 \320\272\320\260\320\272\320\276\320\271 \320\277\320\276\320\267\320\270\321\206\320\270\320\270 \320\262\321\201\321\202\320\260\320\262\320\270\321\202\321\214 \320\270\320\273\320\270 \321\203\320\264\320\260\320\273\320\270\321\202\321\214</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
#if QT_CONFIG(tooltip)
        editStart->setToolTip(QCoreApplication::translate("MainWindow", "<html><head/><body><p align=\"center\">&quot;\320\232\320\260\320\272\320\276\320\265 \320\275\320\260\321\207\320\260\320\273\320\276 \321\203 Slice&quot;</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        editStart->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
#if QT_CONFIG(tooltip)
        editCount->setToolTip(QCoreApplication::translate("MainWindow", "<html><head/><body><p>\320\232\320\260\320\272\320\276\320\265 \321\207\320\270\321\201\320\273\320\276 \321\215\320\273\320\265\320\274\320\265\320\275\321\202\320\262\320\276 \320\264\320\273\321\217 \320\274\320\265\321\202\320\276\320\264\320\260 Slice</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        editCount->setText(QCoreApplication::translate("MainWindow", "1", nullptr));
        comboMapFunc->setItemText(0, QCoreApplication::translate("MainWindow", "+1", nullptr));
        comboMapFunc->setItemText(1, QCoreApplication::translate("MainWindow", "*2", nullptr));
        comboMapFunc->setItemText(2, QCoreApplication::translate("MainWindow", "\320\222\320\276\320\267\320\262\320\265\321\201\321\202\320\270 \320\262 \320\272\320\262\320\260\320\264\321\200\320\260\321\202", nullptr));
        comboMapFunc->setItemText(3, QCoreApplication::translate("MainWindow", "sin", nullptr));
        comboMapFunc->setItemText(4, QCoreApplication::translate("MainWindow", "cos", nullptr));
        comboMapFunc->setItemText(5, QCoreApplication::translate("MainWindow", "\320\237\321\200\320\270\320\261\320\260\320\262\320\270\321\202\321\214 \321\207\320\270\321\201\320\273\320\276", nullptr));
        comboMapFunc->setItemText(6, QCoreApplication::translate("MainWindow", "\320\243\320\274\320\275\320\276\320\266\320\270\321\202\321\214 \320\275\320\260", nullptr));
        comboMapFunc->setItemText(7, QCoreApplication::translate("MainWindow", "\320\224\320\265\320\273\320\265\320\275\320\270\320\265 \320\275\320\260 ", nullptr));

#if QT_CONFIG(tooltip)
        comboMapFunc->setToolTip(QCoreApplication::translate("MainWindow", "<html><head/><body><p>\320\222\321\213\320\261\320\265\321\200\320\270\321\202\320\265 \320\276\320\277\320\265\321\200\320\260\321\206\320\270\321\216 \320\264\320\273\321\217 Map</p></body></html>", nullptr));
#endif // QT_CONFIG(tooltip)
        comboReduceFunc->setItemText(0, QCoreApplication::translate("MainWindow", "sum", nullptr));
        comboReduceFunc->setItemText(1, QCoreApplication::translate("MainWindow", "product", nullptr));
        comboReduceFunc->setItemText(2, QCoreApplication::translate("MainWindow", "max", nullptr));

        comboWherePred->setItemText(0, QCoreApplication::translate("MainWindow", "even", nullptr));
        comboWherePred->setItemText(1, QCoreApplication::translate("MainWindow", "positive", nullptr));

        btnCreate->setText(QCoreApplication::translate("MainWindow", "\320\241\320\276\320\267\320\264\320\260\321\202\321\214 \320\277\320\276\321\201\320\273\320\265\320\264\320\276\320\262\320\260\321\202\320\265\320\273\321\214\320\275\320\276\321\201\321\202\321\214", nullptr));
        btnSelect->setText(QCoreApplication::translate("MainWindow", "\320\222\321\213\320\261\321\200\320\260\321\202\321\214 \321\202\320\265\320\272\321\203\321\211\321\216 \320\277\320\276\321\201\320\273\320\265\320\264\320\276\320\262\320\260\321\202\320\265\320\273\321\214\320\275\320\276\321\201\321\202\321\214", nullptr));
        btnRefresh->setText(QCoreApplication::translate("MainWindow", "\320\236\320\261\320\275\320\276\320\262\320\270\321\202\321\214 \321\201\320\277\320\270\321\201\320\276\320\272 \320\277\320\276\321\201\320\273\320\265\320\264\320\276\320\262\320\260\321\202\320\265\320\273\321\214\320\275\320\276\321\201\321\202\320\265\320\271", nullptr));
        btnAppend->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \320\262 \320\272\320\276\320\275\320\265\321\206 \321\207\320\270\321\201\320\273\320\276", nullptr));
        btnPrepend->setText(QCoreApplication::translate("MainWindow", "\320\224\320\276\320\261\320\260\320\262\320\270\321\202\321\214 \320\262 \320\275\320\260\321\207\320\260\320\273\320\276 ", nullptr));
        btnInsertAt->setText(QCoreApplication::translate("MainWindow", "\320\222\321\201\321\202\320\260\320\262\320\270\321\202\321\214 \320\275\320\260 \320\272\320\260\320\272\321\203\321\216-\321\202\320\276 \320\277\320\276\320\267\320\270\321\206\320\270\321\216", nullptr));
        btnRemoveAt->setText(QCoreApplication::translate("MainWindow", "\320\243\320\264\320\260\320\273\320\270\321\202\321\214 \320\275\320\260 \320\276\320\277\321\200\320\265\320\264\320\265\320\273\320\265\320\275\320\275\320\276\320\271 \320\277\320\276\320\267\320\270\321\206\320\270\320\270 \321\215\320\273\320\265\320\274\320\265\320\275\321\202", nullptr));
        btnFirstLast->setText(QCoreApplication::translate("MainWindow", "\320\222\320\267\321\217\321\202\321\214 \320\277\320\265\321\200\320\262\320\276\320\265 \320\270\320\273\320\270 \320\277\320\276\321\201\320\273\320\265\320\264\320\275\320\265\320\265", nullptr));
        btnMap->setText(QCoreApplication::translate("MainWindow", "Map", nullptr));
        btnReduce->setText(QCoreApplication::translate("MainWindow", "Reduce", nullptr));
        btnWhere->setText(QCoreApplication::translate("MainWindow", "\320\237\321\200\320\270\320\274\320\265\320\275\320\270\321\202\321\214 \321\204\320\270\320\273\321\214\321\202\321\200 (Where)", nullptr));
        btnConcat->setText(QCoreApplication::translate("MainWindow", "\320\241\320\276\320\265\320\264\320\270\320\275\320\270\321\202\321\214 \320\264\320\262\320\265 \320\277\320\276\321\201\320\273\320\265\320\264\320\276\320\262\320\260\321\202\320\265\320\273\321\214\320\275\320\276\321\201\321\202\320\270", nullptr));
        btnSlice->setText(QCoreApplication::translate("MainWindow", "Slice", nullptr));
        btnZip->setText(QCoreApplication::translate("MainWindow", "Zip", nullptr));
        btnUnzip->setText(QCoreApplication::translate("MainWindow", "Unzip", nullptr));
        btnIterator->setText(QCoreApplication::translate("MainWindow", "\320\237\320\276\320\272\320\260\320\267\320\260\321\202\321\214 \321\215\320\273\320\265\320\274\320\265\320\275\321\202\321\213", nullptr));
        btnSubsequence->setText(QCoreApplication::translate("MainWindow", "\320\222\320\267\321\217\321\202\321\214 \320\277\320\276\320\264\320\277\320\276\321\201\320\273\320\265\320\264\320\276\320\262\320\260\321\202\320\265\320\273\321\214\320\275\320\276\321\201\321\202\321\214", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
