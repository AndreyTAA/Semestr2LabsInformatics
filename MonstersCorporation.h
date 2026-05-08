#ifndef MAINWINDOWSEQUENCES_H
#define MAINWINDOWSEQUENCES_H


#include <QMainWindow>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QListWidget>
#include <QTextEdit>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QComboBox>
#include <QMessageBox>
#include <QInputDialog>
#include <QMap>
#include <QSet>
#include <QTimer>
#include <QMovie>
#include <QSoundEffect>
#include <QToolTip>
#include <QElapsedTimer>
#include <QDialog>
#include <QGroupBox>
#include <QGridLayout>
#include <QCoreApplication>
#include <cmath>
#include <type_traits>

#include "Sequence.h"
#include "ArraySequence.h"
#include "LinkedListSequence.h"
#include "SegmentedDeque.h"
#include "ZipUnzip.h"

template<typename T>
QString valueToString(const T& v) {
    if constexpr (std::is_same_v<T, int>) return QString::number(v);
    else if constexpr (std::is_same_v<T, double>) return QString::number(v);
    else if constexpr (std::is_same_v<T, char>) return QString(QLatin1Char(v));
    else if constexpr (std::is_same_v<T, std::string>) return QString::fromStdString(v);
    else return "";
}
template<typename T>
QString tupleToString(const std::tuple<T,T>& t) {
    return "(" + valueToString(std::get<0>(t)) + "," + valueToString(std::get<1>(t)) + ")";
}

class MainWindowSequences : public QMainWindow {
    Q_OBJECT
public:
    MainWindowSequences(QWidget *parent = nullptr);
    ~MainWindowSequences();

private slots:
    void onTypeChanged(int index);
    void onCreateSequence();
    void onRefreshList();
    void onSequenceClicked(QListWidgetItem *item);
    void onAppend();
    void onPrepend();
    void onInsertAt();
    void onRemoveAt();
    void onGetFirstLast();
    void onGetSubsequence();
    void onMap();
    void onReduce();
    void onWhere();
    void onConcat();
    void onSlice();
    void onZip();
    void onUnzip();
    void onSort();
    void onFindSubsequence();
    void onMerge();
    void onRunTests();
    void onRunBenchmark();

private:
    QListWidget *listSequences;
    QTextEdit *textDisplay;
    QLabel *labelCurrent;
    QLabel *labelFirstLast;
    QLabel *labelResult;
    QLineEdit *editValue;
    QLineEdit *editIndex;
    QLineEdit *editStart;
    QLineEdit *editCount;
    QComboBox *comboType;
    QComboBox *comboMapFunc;
    QComboBox *comboReduceFunc;
    QComboBox *comboWherePred;
    QComboBox *comboSeqType;
    Sequence<std::tuple<int,int>>* currentZippedInt = nullptr;
    Sequence<std::tuple<double,double>>* currentZippedDouble = nullptr;
    Sequence<std::tuple<char,char>>* currentZippedChar = nullptr;
    Sequence<std::tuple<std::string,std::string>>* currentZippedString = nullptr;

    QPushButton *btnCreate, *btnRefresh;
    QPushButton *btnAppend, *btnPrepend, *btnInsertAt, *btnRemoveAt, *btnFirstLast;
    QPushButton *btnSubsequence, *btnMap, *btnReduce, *btnWhere, *btnConcat, *btnSlice;
    QPushButton *btnZip, *btnUnzip, *btnSort, *btnFindSubseq, *btnMerge, *btnRunTests, *btnRunBenchmark;

    QMap<QString, Sequence<int>*> mapInt;
    QMap<QString, Sequence<double>*> mapDouble;
    QMap<QString, Sequence<char>*> mapChar;
    QMap<QString, Sequence<std::string>*> mapString;

    QSet<QString> zippedNames;


    QString currentName;
    int currentType;
    Sequence<int>* currentSeqInt = nullptr;
    Sequence<double>* currentSeqDouble = nullptr;
    Sequence<char>* currentSeqChar = nullptr;
    Sequence<std::string>* currentSeqString = nullptr;
    QMap<QString, Sequence<std::tuple<int,int>>*> zippedInt;
    QMap<QString, Sequence<std::tuple<double,double>>*> zippedDouble;
    QMap<QString, Sequence<std::tuple<char,char>>*> zippedChar;
    QMap<QString, Sequence<std::tuple<std::string,std::string>>*> zippedString;

    QLabel *helperLabel;
    QMovie *helperMovie;
    QTimer *helperTimer;
    QSoundEffect *soundEffect;

    void setupUI();
    void updateSequenceList();
    void updateCurrentDisplay();
    void clearCurrent();
    void showHelper(QWidget *target, const QString &message);
    void showHelper(const QPoint &globalPos, const QString &message);
    template<typename T>
    Sequence<T>* createSequenceByType(int type);
    void runTestsForSelectedType();
    template<typename T>
    void runTestsForType(int seqTypeIdx, const QString& containerName, QTextEdit *output);
    template<typename T>
    void runSingleTest(QTextEdit *output, const QString& testName, const QString& description,
                       const QString& expected, const QString& actual, bool passed);
    void runBenchmarkForSelectedType();
    template<typename T>
    void runBenchmarkForType(int seqTypeIdx, const QString& containerName, QTextEdit *output);
};

inline MainWindowSequences::MainWindowSequences(QWidget *parent)
    : QMainWindow(parent), currentType(0), currentSeqInt(nullptr), currentSeqDouble(nullptr),
    currentSeqChar(nullptr), currentSeqString(nullptr), currentZippedInt(nullptr), currentZippedDouble(nullptr), currentZippedChar(nullptr), currentZippedString(nullptr) {
    setupUI();
    updateSequenceList();
    setStyleSheet(
        "QMainWindow {"
        "    background-image: url(D:/Laba3/MikeFon.jpg);"
        "    background-repeat: no-repeat;"
        "    background-position: center;"
        "    background-size: cover;"
        "}"
        "QListWidget, QTextEdit, QLineEdit, QComboBox {"
        "    background-color: rgba(255,255,255,200);"
        "}"
        "QPushButton {"
        "    background-color: #4CAF50; color: white; border: none;"
        "    padding: 5px; border-radius: 3px;"
        "}"
        "QPushButton:hover { background-color: #45a049; }"
        );
}

inline MainWindowSequences::~MainWindowSequences() {
    qDeleteAll(mapInt);
    qDeleteAll(mapDouble);
    qDeleteAll(mapChar);
    qDeleteAll(mapString);
    qDeleteAll(zippedInt);
    qDeleteAll(zippedDouble);
    qDeleteAll(zippedChar);
    qDeleteAll(zippedString);
}

inline void MainWindowSequences::setupUI() {
    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QVBoxLayout *mainLayout = new QVBoxLayout(central);

    QHBoxLayout *topSelect = new QHBoxLayout;
    topSelect->addWidget(new QLabel("Тип данных:"));
    comboType = new QComboBox;
    comboType->addItems({"int", "double", "char", "std::string"});
    topSelect->addWidget(comboType);
    topSelect->addWidget(new QLabel("Тип контейнера:"));
    comboSeqType = new QComboBox;
    comboSeqType->addItems({"ArraySequence", "LinkedListSequence", "SegmentedDeque"});
    topSelect->addWidget(comboSeqType);
    topSelect->addStretch();
    mainLayout->addLayout(topSelect);

    QHBoxLayout *topLayout = new QHBoxLayout;
    listSequences = new QListWidget;
    listSequences->setFixedWidth(250);
    topLayout->addWidget(listSequences);
    textDisplay = new QTextEdit;
    textDisplay->setReadOnly(true);
    topLayout->addWidget(textDisplay);
    mainLayout->addLayout(topLayout);

    QHBoxLayout *infoLayout = new QHBoxLayout;
    labelCurrent = new QLabel("Текущая: не выбрана");
    labelFirstLast = new QLabel("Первый/последний: —");
    labelResult = new QLabel("Reduce: —");
    infoLayout->addWidget(labelCurrent);
    infoLayout->addWidget(labelFirstLast);
    infoLayout->addWidget(labelResult);
    mainLayout->addLayout(infoLayout);

    QHBoxLayout *inputLayout = new QHBoxLayout;
    editValue = new QLineEdit; editValue->setPlaceholderText("Значение");
    editIndex = new QLineEdit; editIndex->setPlaceholderText("Индекс");
    editStart = new QLineEdit; editStart->setPlaceholderText("Начало");
    editCount = new QLineEdit; editCount->setPlaceholderText("Количество");
    inputLayout->addWidget(editValue);
    inputLayout->addWidget(editIndex);
    inputLayout->addWidget(editStart);
    inputLayout->addWidget(editCount);
    mainLayout->addLayout(inputLayout);

    QHBoxLayout *comboLayout = new QHBoxLayout;
    comboMapFunc = new QComboBox;
    comboMapFunc->addItems({"+1", "*2", "квадрат", "sin", "cos", "Прибавить...", "Умножить...", "Разделить..."});
    comboReduceFunc = new QComboBox;
    comboReduceFunc->addItems({"сумма", "произведение", "максимум"});
    comboWherePred = new QComboBox;
    comboWherePred->addItems({"положительные", "чётные"});
    comboLayout->addWidget(new QLabel("Map:"));
    comboLayout->addWidget(comboMapFunc);
    comboLayout->addWidget(new QLabel("Reduce:"));
    comboLayout->addWidget(comboReduceFunc);
    comboLayout->addWidget(new QLabel("Where:"));
    comboLayout->addWidget(comboWherePred);
    mainLayout->addLayout(comboLayout);

    QGridLayout *buttonGrid = new QGridLayout;
    btnCreate = new QPushButton("Создать");
    btnRefresh = new QPushButton("Обновить");
    btnAppend = new QPushButton("Append");
    btnPrepend = new QPushButton("Prepend");
    btnInsertAt = new QPushButton("InsertAt");
    btnRemoveAt = new QPushButton("RemoveAt");
    btnFirstLast = new QPushButton("First/Last");
    btnSubsequence = new QPushButton("Subsequence");
    btnMap = new QPushButton("Map");
    btnReduce = new QPushButton("Reduce");
    btnWhere = new QPushButton("Where");
    btnConcat = new QPushButton("Concat");
    btnSlice = new QPushButton("Slice");
    btnZip = new QPushButton("Zip");
    btnUnzip = new QPushButton("Unzip");
    btnSort = new QPushButton("Sort");
    btnFindSubseq = new QPushButton("FindSubseq");
    btnMerge = new QPushButton("Merge");
    btnRunTests = new QPushButton("Запустить тесты");
    btnRunBenchmark = new QPushButton("Бенчмарк (производительность)");

    buttonGrid->addWidget(btnCreate, 0,0); buttonGrid->addWidget(btnRefresh,0,1);
    buttonGrid->addWidget(btnAppend,0,2); buttonGrid->addWidget(btnPrepend,0,3);
    buttonGrid->addWidget(btnInsertAt,1,0); buttonGrid->addWidget(btnRemoveAt,1,1);
    buttonGrid->addWidget(btnFirstLast,1,2); buttonGrid->addWidget(btnSubsequence,1,3);
    buttonGrid->addWidget(btnMap,2,0); buttonGrid->addWidget(btnReduce,2,1);
    buttonGrid->addWidget(btnWhere,2,2); buttonGrid->addWidget(btnConcat,2,3);
    buttonGrid->addWidget(btnSlice,3,0); buttonGrid->addWidget(btnZip,3,1);
    buttonGrid->addWidget(btnUnzip,3,2); buttonGrid->addWidget(btnSort,3,3);
    buttonGrid->addWidget(btnFindSubseq,4,0); buttonGrid->addWidget(btnMerge,4,1);
    buttonGrid->addWidget(btnRunTests,4,2);
    buttonGrid->addWidget(btnRunBenchmark,4,3);
    mainLayout->addLayout(buttonGrid);

    helperLabel = new QLabel(this);
    helperMovie = new QMovie("D:/Laba3/MikeGIF.gif");
    helperLabel->setMovie(helperMovie);
    helperLabel->setScaledContents(true);
    helperLabel->resize(80,80);
    helperLabel->hide();
    helperTimer = new QTimer(this);
    helperTimer->setSingleShot(true);
    connect(helperTimer, &QTimer::timeout, helperLabel, &QLabel::hide);
    soundEffect = new QSoundEffect(this);
    soundEffect->setSource(QUrl::fromLocalFile("D:/Laba3/MikeVoice.wav"));
    soundEffect->setVolume(1.0);

    connect(comboType, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindowSequences::onTypeChanged);
    connect(listSequences, &QListWidget::itemClicked, this, &MainWindowSequences::onSequenceClicked);
    connect(btnCreate, &QPushButton::clicked, this, &MainWindowSequences::onCreateSequence);
    connect(btnRefresh, &QPushButton::clicked, this, &MainWindowSequences::onRefreshList);
    connect(btnAppend, &QPushButton::clicked, this, &MainWindowSequences::onAppend);
    connect(btnPrepend, &QPushButton::clicked, this, &MainWindowSequences::onPrepend);
    connect(btnInsertAt, &QPushButton::clicked, this, &MainWindowSequences::onInsertAt);
    connect(btnRemoveAt, &QPushButton::clicked, this, &MainWindowSequences::onRemoveAt);
    connect(btnFirstLast, &QPushButton::clicked, this, &MainWindowSequences::onGetFirstLast);
    connect(btnSubsequence, &QPushButton::clicked, this, &MainWindowSequences::onGetSubsequence);
    connect(btnMap, &QPushButton::clicked, this, &MainWindowSequences::onMap);
    connect(btnReduce, &QPushButton::clicked, this, &MainWindowSequences::onReduce);
    connect(btnWhere, &QPushButton::clicked, this, &MainWindowSequences::onWhere);
    connect(btnConcat, &QPushButton::clicked, this, &MainWindowSequences::onConcat);
    connect(btnSlice, &QPushButton::clicked, this, &MainWindowSequences::onSlice);
    connect(btnZip, &QPushButton::clicked, this, &MainWindowSequences::onZip);
    connect(btnUnzip, &QPushButton::clicked, this, &MainWindowSequences::onUnzip);
    connect(btnSort, &QPushButton::clicked, this, &MainWindowSequences::onSort);
    connect(btnFindSubseq, &QPushButton::clicked, this, &MainWindowSequences::onFindSubsequence);
    connect(btnMerge, &QPushButton::clicked, this, &MainWindowSequences::onMerge);
    connect(btnRunTests, &QPushButton::clicked, this, &MainWindowSequences::onRunTests);
    connect(btnRunBenchmark, &QPushButton::clicked, this, &MainWindowSequences::onRunBenchmark);
}

inline void MainWindowSequences::onTypeChanged(int idx) {
    currentType = idx;
    clearCurrent();
    updateSequenceList();
}

inline void MainWindowSequences::updateSequenceList() {
    listSequences->clear();
    if (currentType == 0) {
        for (const QString& name : mapInt.keys()) listSequences->addItem(name);
        for (const QString& name : zippedInt.keys()) listSequences->addItem(name + " [zipped]");
    } else if (currentType == 1) {
        for (const QString& name : mapDouble.keys()) listSequences->addItem(name);
        for (const QString& name : zippedDouble.keys()) listSequences->addItem(name + " [zipped]");
    } else if (currentType == 2) {
        for (const QString& name : mapChar.keys()) listSequences->addItem(name);
        for (const QString& name : zippedChar.keys()) listSequences->addItem(name + " [zipped]");
    } else {
        for (const QString& name : mapString.keys()) listSequences->addItem(name);
        for (const QString& name : zippedString.keys()) listSequences->addItem(name + " [zipped]");
    }
}

inline void MainWindowSequences::updateCurrentDisplay() {
    if (currentName.isEmpty()) {
        textDisplay->clear();
        return;
    }
    QString display;
    bool isZipped = zippedNames.contains(currentName);
    if (!isZipped) {

        if (currentType == 0 && currentSeqInt) {
            for (int i = 0; i < currentSeqInt->GetLength(); ++i)
                display += QString::number(currentSeqInt->Get(i)) + " ";
        } else if (currentType == 1 && currentSeqDouble) {
            for (int i = 0; i < currentSeqDouble->GetLength(); ++i)
                display += QString::number(currentSeqDouble->Get(i)) + " ";
        } else if (currentType == 2 && currentSeqChar) {
            for (int i = 0; i < currentSeqChar->GetLength(); ++i)
                display += QString(currentSeqChar->Get(i)) + " ";
        } else if (currentType == 3 && currentSeqString) {
            for (int i = 0; i < currentSeqString->GetLength(); ++i)
                display += QString::fromStdString(currentSeqString->Get(i)) + " ";
        } else {
            display = "Ошибка: последовательность не загружена";
        }
    } else {

        if (currentType == 0 && currentZippedInt) {
            display = "[ ";
            for (int i = 0; i < currentZippedInt->GetLength(); ++i) {
                display += tupleToString(currentZippedInt->Get(i));
                if (i < currentZippedInt->GetLength() - 1) display += ", ";
            }
            display += " ]";
        } else if (currentType == 1 && currentZippedDouble) {
            display = "[ ";
            for (int i = 0; i < currentZippedDouble->GetLength(); ++i) {
                display += tupleToString(currentZippedDouble->Get(i));
                if (i < currentZippedDouble->GetLength() - 1) display += ", ";
            }
            display += " ]";
        } else if (currentType == 2 && currentZippedChar) {
            display = "[ ";
            for (int i = 0; i < currentZippedChar->GetLength(); ++i) {
                display += tupleToString(currentZippedChar->Get(i));
                if (i < currentZippedChar->GetLength() - 1) display += ", ";
            }
            display += " ]";
        } else if (currentType == 3 && currentZippedString) {
            display = "[ ";
            for (int i = 0; i < currentZippedString->GetLength(); ++i) {
                display += tupleToString(currentZippedString->Get(i));
                if (i < currentZippedString->GetLength() - 1) display += ", ";
            }
            display += " ]";
        } else {
            display = "Zipped последовательность не загружена";
        }
    }
    textDisplay->setPlainText(display);
}

inline void MainWindowSequences::clearCurrent() {
    currentName.clear();
    currentSeqInt = nullptr;
    currentSeqDouble = nullptr;
    currentSeqChar = nullptr;
    currentSeqString = nullptr;
    currentZippedInt = nullptr;
    currentZippedDouble = nullptr;
    currentZippedChar = nullptr;
    currentZippedString = nullptr;
    labelCurrent->setText("Текущая: не выбрана");
    updateCurrentDisplay();
}

inline void MainWindowSequences::onSequenceClicked(QListWidgetItem *item) {
    QString displayName = item->text();
    bool isZipped = displayName.endsWith(" [zipped]");
    QString realName = isZipped ? displayName.left(displayName.length() - 9) : displayName;
    currentName = realName;

    if (currentType == 0) {
        currentSeqInt = nullptr;
        currentZippedInt = nullptr;
    } else if (currentType == 1) {
        currentSeqDouble = nullptr;
        currentZippedDouble = nullptr;
    } else if (currentType == 2) {
        currentSeqChar = nullptr;
        currentZippedChar = nullptr;
    } else if (currentType == 3) {
        currentSeqString = nullptr;
        currentZippedString = nullptr;
    }

    if (isZipped) {
        zippedNames.insert(realName);
        if (currentType == 0) {
            currentZippedInt = zippedInt.value(realName, nullptr);
        } else if (currentType == 1) {
            currentZippedDouble = zippedDouble.value(realName, nullptr);
        } else if (currentType == 2) {
            currentZippedChar = zippedChar.value(realName, nullptr);
        } else if (currentType == 3) {
            currentZippedString = zippedString.value(realName, nullptr);
        }
    } else {
        zippedNames.remove(realName);
        if (currentType == 0) {
            currentSeqInt = mapInt.value(realName, nullptr);
        } else if (currentType == 1) {
            currentSeqDouble = mapDouble.value(realName, nullptr);
        } else if (currentType == 2) {
            currentSeqChar = mapChar.value(realName, nullptr);
        } else if (currentType == 3) {
            currentSeqString = mapString.value(realName, nullptr);
        }
    }

    labelCurrent->setText(QString("Текущая: %1%2").arg(realName).arg(isZipped ? " [zipped]" : ""));
    updateCurrentDisplay();
}

template<typename T>
Sequence<T>* MainWindowSequences::createSequenceByType(int type) {
    if (type == 1) return new ArraySequence<T>();
    if (type == 2) return new LinkedListSequence<T>();
    return new SegmentedDeque<T>();
}

inline void MainWindowSequences::onCreateSequence() {
    QString name = QInputDialog::getText(this, "Создать", "Имя:");
    if (name.isEmpty()) return;
    bool exists = false;
    if (currentType == 0) exists = mapInt.contains(name) || zippedInt.contains(name);
    else if (currentType == 1) exists = mapDouble.contains(name) || zippedDouble.contains(name);
    else if (currentType == 2) exists = mapChar.contains(name) || zippedChar.contains(name);
    else exists = mapString.contains(name) || zippedString.contains(name);
    if (exists) {
        QMessageBox::warning(this, "Ошибка", "Имя уже используется");
        return;
    }
    int seqTypeIdx = comboSeqType->currentIndex() + 1;
    int fill = QMessageBox::question(this, "Заполнение", "Заполнить значениями?", QMessageBox::Yes|QMessageBox::No);

    if (currentType == 0) {
        Sequence<int>* seq = createSequenceByType<int>(seqTypeIdx);
        if (fill == QMessageBox::Yes) {
            int size = QInputDialog::getInt(this, "Размер", "Размер:", 0, 0, 10000);
            int def = QInputDialog::getInt(this, "Значение", "Значение:", 0);
            for (int i = 0; i < size; ++i) seq->Append(def);
        } else {
            int size = QInputDialog::getInt(this, "Вручную", "Количество элементов:", 0, 0, 1000);
            for (int i = 0; i < size; ++i) {
                int val = QInputDialog::getInt(this, "Элемент", QString("Элемент %1:").arg(i));
                seq->Append(val);
            }
        }
        mapInt[name] = seq;
    } else if (currentType == 1) {
        Sequence<double>* seq = createSequenceByType<double>(seqTypeIdx);
        if (fill == QMessageBox::Yes) {
            int size = QInputDialog::getInt(this, "Размер", "Размер:", 0, 0, 10000);
            double def = QInputDialog::getDouble(this, "Значение", "Значение:", 0.0);
            for (int i = 0; i < size; ++i) seq->Append(def);
        } else {
            int size = QInputDialog::getInt(this, "Вручную", "Количество элементов:", 0, 0, 1000);
            for (int i = 0; i < size; ++i) {
                double val = QInputDialog::getDouble(this, "Элемент", QString("Элемент %1:").arg(i));
                seq->Append(val);
            }
        }
        mapDouble[name] = seq;
    } else if (currentType == 2) {
        Sequence<char>* seq = createSequenceByType<char>(seqTypeIdx);
        if (fill == QMessageBox::Yes) {
            int size = QInputDialog::getInt(this, "Размер", "Размер:", 0, 0, 10000);
            QString defStr = QInputDialog::getText(this, "Значение", "Символ (один):");
            char def = defStr.isEmpty() ? ' ' : defStr[0].toLatin1();
            for (int i = 0; i < size; ++i) seq->Append(def);
        } else {
            int size = QInputDialog::getInt(this, "Вручную", "Количество элементов:", 0, 0, 1000);
            for (int i = 0; i < size; ++i) {
                QString sym = QInputDialog::getText(this, "Элемент", QString("Символ %1:").arg(i));
                char c = sym.isEmpty() ? ' ' : sym[0].toLatin1();
                seq->Append(c);
            }
        }
        mapChar[name] = seq;
    } else if (currentType == 3) {
        Sequence<std::string>* seq = createSequenceByType<std::string>(seqTypeIdx);
        if (fill == QMessageBox::Yes) {
            int size = QInputDialog::getInt(this, "Размер", "Размер:", 0, 0, 10000);
            QString def = QInputDialog::getText(this, "Значение", "Строка:");
            for (int i = 0; i < size; ++i) seq->Append(def.toStdString());
        } else {
            int size = QInputDialog::getInt(this, "Вручную", "Количество элементов:", 0, 0, 1000);
            for (int i = 0; i < size; ++i) {
                QString val = QInputDialog::getText(this, "Элемент", QString("Строка %1:").arg(i));
                seq->Append(val.toStdString());
            }
        }
        mapString[name] = seq;
    }
    updateSequenceList();
}

inline void MainWindowSequences::onRefreshList() { updateSequenceList(); }

inline void MainWindowSequences::showHelper(QWidget *target, const QString &message) {
    if (helperTimer->isActive()) helperTimer->stop();
    QPoint globalTopLeft = target->mapToGlobal(QPoint(0,0));
    QPoint localPos = this->mapFromGlobal(globalTopLeft);
    int x = localPos.x() + target->width() + 10;
    int y = localPos.y();
    if (x + helperLabel->width() > this->width())
        x = localPos.x() - helperLabel->width() - 10;
    if (x < 0) x = 0;
    while (soundEffect->status() != QSoundEffect::Ready){
    }
    helperLabel->move(x, y);
    helperMovie->start();
    helperLabel->show();
    helperLabel->raise();
    helperTimer->start(4000);
    soundEffect->play();
    QToolTip::showText(target->mapToGlobal(QPoint(0,target->height())), message, target);
}

inline void MainWindowSequences::showHelper(const QPoint &globalPos, const QString &message) {
    if (helperTimer->isActive()) helperTimer->stop();
    QPoint localPos = this->mapFromGlobal(globalPos);
    int x = localPos.x() + 20;
    int y = localPos.y() - helperLabel->height()/2;
    if (x + helperLabel->width() > this->width())
        x = localPos.x() - helperLabel->width() - 20;
    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (y + helperLabel->height() > this->height())
        y = this->height() - helperLabel->height();
    while (soundEffect->status() != QSoundEffect::Ready){
    }
    helperLabel->move(x, y);
    helperMovie->start();
    helperLabel->show();
    helperLabel->raise();
    helperTimer->start(4000);
    soundEffect->play();
    QToolTip::showText(globalPos, message);
}

inline void MainWindowSequences::onAppend() {
    if (currentType != 0 || !currentSeqInt) { showHelper(btnAppend, "Выберите обычную последовательность int"); return; }
    bool ok; int val = editValue->text().toInt(&ok);
    if (!ok) { showHelper(editValue, "Введите целое число"); return; }
    currentSeqInt->Append(val);
    updateCurrentDisplay();
}
inline void MainWindowSequences::onPrepend() {
    if (currentType != 0 || !currentSeqInt) { showHelper(btnPrepend, "Выберите обычную последовательность int"); return; }
    bool ok; int val = editValue->text().toInt(&ok);
    if (!ok) { showHelper(editValue, "Введите целое число"); return; }
    currentSeqInt->Prepend(val);
    updateCurrentDisplay();
}
inline void MainWindowSequences::onInsertAt() {
    if (currentType != 0 || !currentSeqInt) return;
    bool ok; int idx = editIndex->text().toInt(&ok);
    if (!ok) { showHelper(editIndex, "Введите индекс"); return; }
    int val = editValue->text().toInt(&ok);
    if (!ok) { showHelper(editValue, "Введите значение"); return; }
    try { currentSeqInt->InsertAt(val, idx); updateCurrentDisplay(); }
    catch (std::exception& e) { showHelper(editIndex, e.what()); }
}
inline void MainWindowSequences::onRemoveAt() {
    if (currentType != 0 || !currentSeqInt) return;
    bool ok; int idx = editIndex->text().toInt(&ok);
    if (!ok) { showHelper(editIndex, "Введите индекс"); return; }
    try { currentSeqInt->RemoveAt(idx); updateCurrentDisplay(); }
    catch (std::exception& e) { showHelper(editIndex, e.what()); }
}
inline void MainWindowSequences::onGetFirstLast() {
    if (currentType != 0 || !currentSeqInt) { showHelper(btnFirstLast, "Выберите обычную последовательность int"); return; }
    if (currentSeqInt->GetLength() == 0) { showHelper(btnFirstLast, "Пустая последовательность"); return; }
    labelFirstLast->setText(QString("Первый: %1, Последний: %2").arg(currentSeqInt->GetFirst()).arg(currentSeqInt->GetLast()));
}
inline void MainWindowSequences::onGetSubsequence() {
    if (currentType != 0 || !currentSeqInt) return;
    int start = QInputDialog::getInt(this, "Subsequence", "Начало:", 0, 0, currentSeqInt->GetLength()-1);
    int end = QInputDialog::getInt(this, "Subsequence", "Конец:", start, start, currentSeqInt->GetLength()-1);
    try {
        Sequence<int>* sub = currentSeqInt->GetSubsequence(start, end);
        QString name = QInputDialog::getText(this, "Сохранить", "Имя:");
        if (!name.isEmpty() && !mapInt.contains(name) && !zippedInt.contains(name)) {
            mapInt[name] = sub;
            updateSequenceList();
        } else delete sub;
    } catch (std::exception& e) { showHelper(btnSubsequence, e.what()); }
}
inline void MainWindowSequences::onMap() {
    if (currentType != 0 || !currentSeqInt) return;
    int idx = comboMapFunc->currentIndex();
    std::function<int(const int&)> func;
    if (idx == 0) func = [](int x){ return x+1; };
    else if (idx == 1) func = [](int x){ return x*2; };
    else if (idx == 2) func = [](int x){ return x*x; };
    else if (idx == 3) func = [](int x){ return (int)std::sin(x); };
    else if (idx == 4) func = [](int x){ return (int)std::cos(x); };
    else if (idx == 5) { int v = QInputDialog::getInt(this, "Добавить", "Число:"); if (!v) return; func = [v](int x){ return x+v; }; }
    else if (idx == 6) { int v = QInputDialog::getInt(this, "Умножить", "Число:"); if (!v) return; func = [v](int x){ return x*v; }; }
    else if (idx == 7) { int v = QInputDialog::getInt(this, "Разделить", "Делитель:"); if (v==0) { showHelper(comboMapFunc,"Делить на 0 нельзя"); return; } func = [v](int x){ return x/v; }; }
    else return;
    Sequence<int>* res = currentSeqInt->Map(func);
    QString name = QInputDialog::getText(this, "Сохранить Map", "Имя:");
    if (!name.isEmpty() && !mapInt.contains(name) && !zippedInt.contains(name)) {
        mapInt[name] = res;
        updateSequenceList();
    } else delete res;
}
inline void MainWindowSequences::onReduce() {
    if (currentType != 0 || !currentSeqInt) return;
    if (currentSeqInt->GetLength() == 0) { showHelper(btnReduce, "Пустая последовательность"); return; }
    int idx = comboReduceFunc->currentIndex();
    std::function<int(const int&,const int&)> func;
    int init;
    if (idx == 0) { func = [](int a,int b){ return a+b; }; init = 0; }
    else if (idx == 1) { func = [](int a,int b){ return a*b; }; init = 1; }
    else if (idx == 2) { func = [](int a,int b){ return std::max(a,b); }; init = currentSeqInt->Get(0); }
    else return;
    int res = currentSeqInt->Reduce(func, init);
    labelResult->setText(QString("Reduce: %1").arg(res));
}
inline void MainWindowSequences::onWhere() {
    if (currentType != 0 || !currentSeqInt) return;
    int idx = comboWherePred->currentIndex();
    std::function<bool(const int&)> pred;
    if (idx == 0) pred = [](int x){ return x>0; };
    else pred = [](int x){ return x%2==0; };
    Sequence<int>* res = currentSeqInt->Where(pred);
    QString name = QInputDialog::getText(this, "Сохранить Where", "Имя:");
    if (!name.isEmpty() && !mapInt.contains(name) && !zippedInt.contains(name)) {
        mapInt[name] = res;
        updateSequenceList();
    } else delete res;
}
inline void MainWindowSequences::onConcat() {
    if (currentType != 0 || !currentSeqInt || mapInt.size()<2) { showHelper(btnConcat, "Нужны две последовательности int"); return; }
    QStringList names = mapInt.keys();
    QString other = QInputDialog::getItem(this, "Concat", "Вторая:", names, 0, false);
    if (other.isEmpty() || other == currentName) return;
    Sequence<int>* res = currentSeqInt->Concat(mapInt[other]);
    QString newName = QInputDialog::getText(this, "Сохранить", "Имя:");
    if (!newName.isEmpty() && !mapInt.contains(newName) && !zippedInt.contains(newName)) {
        mapInt[newName] = res;
        updateSequenceList();
    } else delete res;
}
inline void MainWindowSequences::onSlice() {
    if (currentType != 0 || !currentSeqInt) return;
    bool ok1, ok2;
    int start = editStart->text().toInt(&ok1);
    int count = editCount->text().toInt(&ok2);
    if (!ok1 || !ok2) { showHelper(editStart, "Введите начальную позицию и количество"); return; }
    try {
        currentSeqInt->Slice(start, count, nullptr);
        updateCurrentDisplay();
    } catch (std::exception& e) { showHelper(editStart, e.what()); }
}
inline void MainWindowSequences::onZip() {

    int count = -1;
    if (currentType == 0) count = mapInt.size();
    else if (currentType == 1) count = mapDouble.size();
    else if (currentType == 2) count = mapChar.size();
    else count = mapString.size();
    if (count < 2) {
        showHelper(btnZip, "Нужны две обычные последовательности");
        return;
    }
    if (currentType == 0 && (!currentSeqInt)) { showHelper(btnZip, "Выберите первую последовательность"); return; }
    if (currentType == 1 && (!currentSeqDouble)) { showHelper(btnZip, "Выберите первую последовательность"); return; }
    if (currentType == 2 && (!currentSeqChar)) { showHelper(btnZip, "Выберите первую последовательность"); return; }
    if (currentType == 3 && (!currentSeqString)) { showHelper(btnZip, "Выберите первую последовательность"); return; }

    QStringList names;
    if (currentType == 0) names = mapInt.keys();
    else if (currentType == 1) names = mapDouble.keys();
    else if (currentType == 2) names = mapChar.keys();
    else names = mapString.keys();
    QString other = QInputDialog::getItem(this, "Zip", "Вторая последовательность:", names, 0, false);
    if (other.isEmpty() || other == currentName) return;

    if (currentType == 0) {
        Sequence<std::tuple<int,int>>* zipped = ZipSequences(currentSeqInt, mapInt[other]);
        QString zName = QInputDialog::getText(this, "Сохранить Zip", "Имя:");
        if (zName.isEmpty()) { delete zipped; return; }
        if (zippedInt.contains(zName) || mapInt.contains(zName)) {
            QMessageBox::warning(this, "Ошибка", "Имя уже существует");
            delete zipped;
            return;
        }
        zippedInt[zName] = zipped;
        zippedNames.insert(zName);
        updateSequenceList();
    } else if (currentType == 1) {
        Sequence<std::tuple<double,double>>* zipped = ZipSequences(currentSeqDouble, mapDouble[other]);
        QString zName = QInputDialog::getText(this, "Сохранить Zip", "Имя:");
        if (zName.isEmpty()) { delete zipped; return; }
        if (zippedDouble.contains(zName) || mapDouble.contains(zName)) {
            QMessageBox::warning(this, "Ошибка", "Имя уже существует");
            delete zipped;
            return;
        }
        zippedDouble[zName] = zipped;
        zippedNames.insert(zName);
        updateSequenceList();
    } else if (currentType == 2) {
        Sequence<std::tuple<char,char>>* zipped = ZipSequences(currentSeqChar, mapChar[other]);
        QString zName = QInputDialog::getText(this, "Сохранить Zip", "Имя:");
        if (zName.isEmpty()) { delete zipped; return; }
        if (zippedChar.contains(zName) || mapChar.contains(zName)) {
            QMessageBox::warning(this, "Ошибка", "Имя уже существует");
            delete zipped;
            return;
        }
        zippedChar[zName] = zipped;
        zippedNames.insert(zName);
        updateSequenceList();
    } else if (currentType == 3) {
        Sequence<std::tuple<std::string,std::string>>* zipped = ZipSequences(currentSeqString, mapString[other]);
        QString zName = QInputDialog::getText(this, "Сохранить Zip", "Имя:");
        if (zName.isEmpty()) { delete zipped; return; }
        if (zippedString.contains(zName) || mapString.contains(zName)) {
            QMessageBox::warning(this, "Ошибка", "Имя уже существует");
            delete zipped;
            return;
        }
        zippedString[zName] = zipped;
        zippedNames.insert(zName);
        updateSequenceList();
    }
}

inline void MainWindowSequences::onUnzip() {
    if (!zippedNames.contains(currentName)) {
        showHelper(btnUnzip, "Выберите zipped последовательность");
        return;
    }
    if (currentType == 0) {
        auto it = zippedInt.find(currentName);
        if (it == zippedInt.end()) return;
        auto [first, second] = UnzipSequences<int>(it.value());
        QString fName = QInputDialog::getText(this, "Unzip", "Имя первой последовательности:");
        QString sName = QInputDialog::getText(this, "Unzip", "Имя второй последовательности:");
        if (!fName.isEmpty() && !sName.isEmpty() && !mapInt.contains(fName) && !mapInt.contains(sName)) {
            mapInt[fName] = first;
            mapInt[sName] = second;
            delete it.value();
            zippedInt.erase(it);
            zippedNames.remove(currentName);
            updateSequenceList();
            clearCurrent();
        } else {
            delete first; delete second;
            showHelper(btnUnzip, "Неверные имена или имена уже существуют");
        }
    } else if (currentType == 1) {
        auto it = zippedDouble.find(currentName);
        if (it == zippedDouble.end()) return;
        auto [first, second] = UnzipSequences<double>(it.value());
        QString fName = QInputDialog::getText(this, "Unzip", "Имя первой последовательности:");
        QString sName = QInputDialog::getText(this, "Unzip", "Имя второй последовательности:");
        if (!fName.isEmpty() && !sName.isEmpty() && !mapDouble.contains(fName) && !mapDouble.contains(sName)) {
            mapDouble[fName] = first;
            mapDouble[sName] = second;
            delete it.value();
            zippedDouble.erase(it);
            zippedNames.remove(currentName);
            updateSequenceList();
            clearCurrent();
        } else {
            delete first; delete second;
            showHelper(btnUnzip, "Неверные имена или имена уже существуют");
        }
    } else if (currentType == 2) {
        auto it = zippedChar.find(currentName);
        if (it == zippedChar.end()) return;
        auto [first, second] = UnzipSequences<char>(it.value());
        QString fName = QInputDialog::getText(this, "Unzip", "Имя первой последовательности:");
        QString sName = QInputDialog::getText(this, "Unzip", "Имя второй последовательности:");
        if (!fName.isEmpty() && !sName.isEmpty() && !mapChar.contains(fName) && !mapChar.contains(sName)) {
            mapChar[fName] = first;
            mapChar[sName] = second;
            delete it.value();
            zippedChar.erase(it);
            zippedNames.remove(currentName);
            updateSequenceList();
            clearCurrent();
        } else {
            delete first; delete second;
            showHelper(btnUnzip, "Неверные имена или имена уже существуют");
        }
    } else if (currentType == 3) {
        auto it = zippedString.find(currentName);
        if (it == zippedString.end()) return;
        auto [first, second] = UnzipSequences<std::string>(it.value());
        QString fName = QInputDialog::getText(this, "Unzip", "Имя первой последовательности:");
        QString sName = QInputDialog::getText(this, "Unzip", "Имя второй последовательности:");
        if (!fName.isEmpty() && !sName.isEmpty() && !mapString.contains(fName) && !mapString.contains(sName)) {
            mapString[fName] = first;
            mapString[sName] = second;
            delete it.value();
            zippedString.erase(it);
            zippedNames.remove(currentName);
            updateSequenceList();
            clearCurrent();
        } else {
            delete first; delete second;
            showHelper(btnUnzip, "Неверные имена или имена уже существуют");
        }
    }
}

inline void MainWindowSequences::onSort() {
    if (currentType != 0 || !currentSeqInt) return;
    try { currentSeqInt->Sort(); updateCurrentDisplay(); }
    catch (std::exception& e) { showHelper(btnSort, e.what()); }
}
inline void MainWindowSequences::onFindSubsequence() {
    if (currentType != 0 || !currentSeqInt) return;
    QString patternStr = QInputDialog::getText(this, "FindSubsequence", "Введите подпоследовательность (числа через пробел):");
    if (patternStr.isEmpty()) return;
    QStringList parts = patternStr.split(' ', Qt::SkipEmptyParts);
    ArraySequence<int> pattern;
    for (const QString& p : parts) {
        bool ok; int v = p.toInt(&ok);
        if (!ok) { showHelper(btnFindSubseq, "Неверное число"); return; }
        pattern.Append(v);
    }
    int pos = currentSeqInt->FindSubsequence(pattern);
    QMessageBox::information(this, "Результат", pos == -1 ? "Не найдено" : QString("Найдено на позиции %1").arg(pos));
}
inline void MainWindowSequences::onMerge() {
    if (currentType != 0 || !currentSeqInt || mapInt.size()<2) { showHelper(btnMerge, "Нужны две последовательности int"); return; }
    QStringList names = mapInt.keys();
    QString other = QInputDialog::getItem(this, "Merge", "Вторая (должна быть отсортирована):", names, 0, false);
    if (other.isEmpty() || other == currentName) return;
    try { currentSeqInt->Merge(*mapInt[other]); updateCurrentDisplay(); }
    catch (std::exception& e) { showHelper(btnMerge, e.what()); }
}

template<typename T>
void MainWindowSequences::runSingleTest(QTextEdit *output, const QString& testName, const QString& description,
                                        const QString& expected, const QString& actual, bool passed) {
    output->append(QString("Тест: %1 \n %2 \n Ожидаемый результат: %3 \n Полученный результат: %4 \n Вердикт (Pass/Failed) : %5")
                       .arg(testName)
                       .arg(description)
                       .arg(expected)
                       .arg(actual)
                       .arg(passed ? "Pass" : "Fail"));
}

template<typename T>
void MainWindowSequences::runTestsForType(int seqTypeIdx, const QString& containerName, QTextEdit *output) {
    Sequence<T>* seq = createSequenceByType<T>(seqTypeIdx);
    if (!seq) return;

    output->append(QString("\n=== Тестирование %1 (%2) ===\n").arg(containerName).arg(comboType->currentText()));


    seq->Append(T(10));
    seq->Append(T(20));
    seq->Append(T(30));
    bool appendOk = (seq->GetLength() == 3 && seq->Get(0) == T(10) && seq->Get(1) == T(20) && seq->Get(2) == T(30));
    runSingleTest<T>(output, "Append", "Добавление 10,20,30 в конец",
                     "Длина=3, элементы 10,20,30",
                     QString("Длина=%1, элементы %2,%3,%4").arg(seq->GetLength()).arg(valueToString(seq->Get(0))).arg(valueToString(seq->Get(1))).arg(valueToString(seq->Get(2))),
                     appendOk);


    seq->Prepend(T(5));
    bool prependOk = (seq->GetLength() == 4 && seq->Get(0) == T(5));
    runSingleTest<T>(output, "Prepend", "Добавление 5 в начало",
                     "Длина=4, первый элемент=5",
                     QString("Длина=%1, первый элемент=%2").arg(seq->GetLength()).arg(valueToString(seq->Get(0))),
                     prependOk);


    seq->InsertAt(T(15), 2);
    bool insertOk = (seq->GetLength() == 5 && seq->Get(2) == T(15));
    runSingleTest<T>(output, "InsertAt", "Вставка 15 на позицию 2",
                     "Длина=5, элемент на позиции 2 = 15",
                     QString("Длина=%1, элемент[2]=%2").arg(seq->GetLength()).arg(valueToString(seq->Get(2))),
                     insertOk);


    seq->RemoveAt(2);
    bool removeOk = (seq->GetLength() == 4 && seq->Get(2) == T(20));
    runSingleTest<T>(output, "RemoveAt", "Удаление элемента на позиции 2",
                     "Длина=4, элемент[2]=20",
                     QString("Длина=%1, элемент[2]=%2").arg(seq->GetLength()).arg(valueToString(seq->Get(2))),
                     removeOk);


    T first = seq->GetFirst();
    T last = seq->GetLast();
    bool firstLastOk = (first == T(5) && last == T(30));
    runSingleTest<T>(output, "GetFirst/GetLast", "Первый и последний элементы",
                     "Первый=5, последний=30",
                     QString("Первый=%1, последний=%2").arg(valueToString(first)).arg(valueToString(last)),
                     firstLastOk);


    Sequence<T>* sub = seq->GetSubsequence(1, 2);
    bool subOk = (sub->GetLength() == 2 && sub->Get(0) == T(10) && sub->Get(1) == T(20));
    runSingleTest<T>(output, "GetSubsequence", "Подпоследовательность с 1 по 2",
                     "Длина=2, элементы 10,20",
                     QString("Длина=%1, элементы %2,%3").arg(sub->GetLength()).arg(valueToString(sub->Get(0))).arg(valueToString(sub->Get(1))),
                     subOk);
    delete sub;


    Sequence<T>* mapped = seq->Map([](const T& x) { return x + T(1); });
    bool mapOk = (mapped->GetLength() == 4 && mapped->Get(0) == T(6) && mapped->Get(1) == T(11));
    runSingleTest<T>(output, "Map", "Прибавить 1 к каждому элементу",
                     "Элементы: 6,11,21,31",
                     QString("Элементы: %1,%2,%3,%4").arg(valueToString(mapped->Get(0))).arg(valueToString(mapped->Get(1))).arg(valueToString(mapped->Get(2))).arg(valueToString(mapped->Get(3))),
                     mapOk);
    delete mapped;


    T sum = seq->Reduce([](const T& a, const T& b) { return a + b; }, T(0));
    T expectedSum = T(5+10+20+30);
    bool reduceOk = (sum == expectedSum);
    runSingleTest<T>(output, "Reduce", "Сумма элементов",
                     QString("Сумма = %1").arg(valueToString(expectedSum)),
                     QString("Сумма = %1").arg(valueToString(sum)),
                     reduceOk);


    Sequence<T>* filtered = seq->Where([](const T& x) { return x > T(10); });
    bool whereOk = (filtered->GetLength() == 2 && filtered->Get(0) == T(20) && filtered->Get(1) == T(30));
    runSingleTest<T>(output, "Where", "Отбор элементов > 10",
                     "Длина=2, элементы 20,30",
                     QString("Длина=%1, элементы %2,%3").arg(filtered->GetLength()).arg(valueToString(filtered->Get(0))).arg(valueToString(filtered->Get(1))),
                     whereOk);
    delete filtered;


    Sequence<T>* second = createSequenceByType<T>(seqTypeIdx);
    second->Append(T(100));
    second->Append(T(200));
    Sequence<T>* concated = seq->Concat(second);
    bool concatOk = (concated->GetLength() == 6 && concated->Get(4) == T(100) && concated->Get(5) == T(200));
    runSingleTest<T>(output, "Concat", "Конкатенация с [100,200]",
                     "Длина=6, последние два 100,200",
                     QString("Длина=%1, элементы[4]=%2, [5]=%3").arg(concated->GetLength()).arg(valueToString(concated->Get(4))).arg(valueToString(concated->Get(5))),
                     concatOk);
    delete second;
    delete concated;


    Sequence<T>* sliceSeq = createSequenceByType<T>(seqTypeIdx);
    for (int i = 1; i <= 5; ++i) sliceSeq->Append(T(i));
    sliceSeq->Slice(1, 2, nullptr);
    bool sliceOk = (sliceSeq->GetLength() == 3 && sliceSeq->Get(0) == T(1) && sliceSeq->Get(1) == T(4) && sliceSeq->Get(2) == T(5));
    runSingleTest<T>(output, "Slice", "Удаление 2 элементов с позиции 1",
                     "Длина=3, элементы 1,4,5",
                     QString("Длина=%1, элементы %2,%3,%4").arg(sliceSeq->GetLength()).arg(valueToString(sliceSeq->Get(0))).arg(valueToString(sliceSeq->Get(1))).arg(valueToString(sliceSeq->Get(2))),
                     sliceOk);
    delete sliceSeq;


    Sequence<T>* unsorted = createSequenceByType<T>(seqTypeIdx);
    unsorted->Append(T(30));
    unsorted->Append(T(10));
    unsorted->Append(T(20));
    unsorted->Sort();
    bool sortOk = (unsorted->GetLength() == 3 && unsorted->Get(0) == T(10) && unsorted->Get(1) == T(20) && unsorted->Get(2) == T(30));
    runSingleTest<T>(output, "Sort", "Сортировка [30,10,20]",
                     "[10,20,30]",
                     QString("[%1,%2,%3]").arg(valueToString(unsorted->Get(0))).arg(valueToString(unsorted->Get(1))).arg(valueToString(unsorted->Get(2))),
                     sortOk);
    delete unsorted;


    ArraySequence<T> pattern;
    pattern.Append(T(20));
    pattern.Append(T(30));
    int pos = seq->FindSubsequence(pattern);
    bool findOk = (pos == 2);
    runSingleTest<T>(output, "FindSubsequence", "Поиск подпоследовательности [20,30]",
                     "Позиция 2",
                     QString("Позиция %1").arg(pos),
                     findOk);


    Sequence<T>* sorted1 = createSequenceByType<T>(seqTypeIdx);
    sorted1->Append(T(1));
    sorted1->Append(T(5));
    Sequence<T>* sorted2 = createSequenceByType<T>(seqTypeIdx);
    sorted2->Append(T(2));
    sorted2->Append(T(3));
    sorted1->Merge(*sorted2);
    bool mergeOk = (sorted1->GetLength() == 4 && sorted1->Get(0) == T(1) && sorted1->Get(1) == T(2) && sorted1->Get(2) == T(3) && sorted1->Get(3) == T(5));
    runSingleTest<T>(output, "Merge", "Слияние [1,5] и [2,3]",
                     "[1,2,3,5]",
                     QString("[%1,%2,%3,%4]").arg(valueToString(sorted1->Get(0))).arg(valueToString(sorted1->Get(1))).arg(valueToString(sorted1->Get(2))).arg(valueToString(sorted1->Get(3))),
                     mergeOk);
    delete sorted2;
    delete sorted1;
    if (seqTypeIdx == 3) {
        SegmentedDeque<T>* dq = dynamic_cast<SegmentedDeque<T>*>(seq);
        if (dq) {
            int before = dq->GetBlockCount();
            size_t blockSize = 256;
            for (size_t i = 0; i < blockSize + 10; ++i) {
                dq->Append(T(99)); // любое значение
            }
            int after = dq->GetBlockCount();
            output->append(QString("\n--- Тест переполнения блока (SegmentedDeque) ---"));
            output->append(QString("Количество блоков до: %1, после добавления %2 элементов: %3")
                               .arg(before).arg(blockSize + 10).arg(after));
            bool blockPass = (after > before);
            output->append(QString("Вердикт : %1").arg(blockPass ? "Pass" : "Fail"));

        }
    }

    if (seqTypeIdx == 3) {
        SegmentedDeque<T>* dq = dynamic_cast<SegmentedDeque<T>*>(seq);
        if (dq) {
            SegmentedDeque<T> testDeque;
            size_t blockSize = 256;
            for (size_t i = 0; i < blockSize * 2 + 10; ++i) {
                testDeque.Append(T(i));
            }
            int beforeBlocks = testDeque.GetBlockCount();
            output->append(QString("\n--- Тест уменьшения блоков при удалении (SegmentedDeque) ---"));
            output->append(QString("Количество блоков до удаления: %1").arg(beforeBlocks));

            for (size_t i = 0; i < blockSize; ++i) {
                testDeque.RemoveAt(0);
            }
            int afterBlocks = testDeque.GetBlockCount();
            output->append(QString("После удаления %1 элементов с начала количество блоков: %2")
                               .arg(blockSize).arg(afterBlocks));
            bool pass = (afterBlocks < beforeBlocks);
            output->append(QString("Вердикт : %1 (ожидается уменьшение)").arg(pass ? "Pass" : "Fail"));
        }
    }

    delete seq;
}

inline void MainWindowSequences::runTestsForSelectedType() {
    int seqTypeIdx = comboSeqType->currentIndex() + 1;
    QString containerName = comboSeqType->currentText();
    QDialog *testDialog = new QDialog(this);
    testDialog->setWindowTitle("Результаты функциональных тестов");
    testDialog->resize(800, 500);
    QVBoxLayout *layout = new QVBoxLayout(testDialog);
    QTextEdit *output = new QTextEdit;
    output->setReadOnly(true);
    output->setFontFamily("Courier New");
    layout->addWidget(output);
    QPushButton *closeBtn = new QPushButton("Закрыть");
    layout->addWidget(closeBtn);
    connect(closeBtn, &QPushButton::clicked, testDialog, &QDialog::accept);

    output->append("=== Функциональное тестирование операций последовательности ===\n");
    if (currentType == 3) {
        output->append("Тесты для типа std::string не поддерживаются из-за отсутствия операций сложения/сравнения с числами.\n");
        output->append("Пожалуйста, выберите числовой тип (int, double, char).");
    } else {
        if (currentType == 0) {
            runTestsForType<int>(seqTypeIdx, containerName, output);
        } else if (currentType == 1) {
            runTestsForType<double>(seqTypeIdx, containerName, output);
        } else if (currentType == 2) {
            runTestsForType<char>(seqTypeIdx, containerName, output);
        }
    }
    testDialog->exec();
    delete testDialog;
}

inline void MainWindowSequences::onRunTests() {
    runTestsForSelectedType();
}


template<typename T>
void MainWindowSequences::runBenchmarkForType(int seqTypeIdx, const QString& containerName, QTextEdit *output) {
    Sequence<T>* seq = createSequenceByType<T>(seqTypeIdx);
    if (!seq) return;

    output->append(QString("\n=== Бенчмарк %1 (%2) ===\n").arg(containerName).arg(comboType->currentText()));

    const int N = 10000;
    QElapsedTimer timer;


    timer.start();
    for (int i = 0; i < N; ++i) seq->Append(T(1));
    output->append(QString("Append %1 элементов: %2 ms").arg(N).arg(timer.elapsed()));


    timer.restart();
    for (int i = 0; i < N/10; ++i) seq->Prepend(T(1));
    output->append(QString("Prepend %1 элементов: %2 ms").arg(N/10).arg(timer.elapsed()));


    timer.restart();
    for (int i = 0; i < N; ++i) seq->Get(rand() % seq->GetLength());
    output->append(QString("Get %1 случайных обращений: %2 ms").arg(N).arg(timer.elapsed()));

    timer.restart();
    int insCount = N/100;
    for (int i = 0; i < insCount; ++i) seq->InsertAt(T(5), seq->GetLength()/2);
    output->append(QString("InsertAt %1 раз: %2 ms").arg(insCount).arg(timer.elapsed()));


    timer.restart();
    int remCount = N/100;
    for (int i = 0; i < remCount; ++i) seq->RemoveAt(seq->GetLength()/2);
    output->append(QString("RemoveAt %1 раз: %2 ms").arg(remCount).arg(timer.elapsed()));


    timer.restart();
    seq->Sort();
    output->append(QString("Sort: %1 ms").arg(timer.elapsed()));

    delete seq;
}

inline void MainWindowSequences::runBenchmarkForSelectedType() {
    int seqTypeIdx = comboSeqType->currentIndex() + 1;
    QString containerName = comboSeqType->currentText();
    QDialog *benchDialog = new QDialog(this);
    benchDialog->setWindowTitle("Результаты бенчмарка (производительность)");
    benchDialog->resize(600, 400);
    QVBoxLayout *layout = new QVBoxLayout(benchDialog);
    QTextEdit *output = new QTextEdit;
    output->setReadOnly(true);
    output->setFontFamily("Courier New");
    layout->addWidget(output);
    QPushButton *closeBtn = new QPushButton("Закрыть");
    layout->addWidget(closeBtn);
    connect(closeBtn, &QPushButton::clicked, benchDialog, &QDialog::accept);

    output->append("=== Измерение производительности операций ===\n");
    if (currentType == 3) {
        output->append("Бенчмарк для типа std::string не поддерживается из-за отсутствия операций сложения/сравнения с числами.\n");
        output->append("Пожалуйста, выберите числовой тип (int, double, char).");
    } else {
        if (currentType == 0) {
            runBenchmarkForType<int>(seqTypeIdx, containerName, output);
        } else if (currentType == 1) {
            runBenchmarkForType<double>(seqTypeIdx, containerName, output);
        } else if (currentType == 2) {
            runBenchmarkForType<char>(seqTypeIdx, containerName, output);
        }
    }
    benchDialog->exec();
    delete benchDialog;
}

inline void MainWindowSequences::onRunBenchmark() {
    runBenchmarkForSelectedType();
}

#endif // MAINWINDOWSEQUENCES_H
