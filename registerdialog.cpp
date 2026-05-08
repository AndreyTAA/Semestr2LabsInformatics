#include "registerdialog.h"

RegisterDialog::RegisterDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Регистрация");
    setMinimumSize(400, 350);
    setWindowFlags(windowFlags() | Qt::WindowMaximizeButtonHint);

    setStyleSheet("QDialog { background-image: url(D:/Laba3/AuthFon.jpg); background-repeat: no-repeat; background-position: center; background-size: cover; }"
                  "QLabel { color: white; font-weight: bold; background-color: rgba(0,0,0,150); border-radius: 3px; padding: 2px; }"
                  "QLineEdit { background-color: white; color: black; border: 1px solid gray; border-radius: 3px; padding: 3px; }"
                  "QPushButton { background-color: #4CAF50; color: white; border: none; border-radius: 5px; padding: 5px; }"
                  "QPushButton:hover { background-color: #45a049; }");

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setAlignment(Qt::AlignCenter);

    QWidget *container = new QWidget(this);
    container->setFixedWidth(350);
    QVBoxLayout *containerLayout = new QVBoxLayout(container);



    containerLayout->addWidget(new QLabel("Имя пользователя:"));
    usernameEdit = new QLineEdit;
    containerLayout->addWidget(usernameEdit);

    containerLayout->addWidget(new QLabel("Пароль:"));
    passwordEdit = new QLineEdit;
    passwordEdit->setEchoMode(QLineEdit::Password);
    containerLayout->addWidget(passwordEdit);

    containerLayout->addWidget(new QLabel("Подтвердите пароль:"));
    confirmEdit = new QLineEdit;
    confirmEdit->setEchoMode(QLineEdit::Password);
    containerLayout->addWidget(confirmEdit);

    registerButton = new QPushButton("Зарегистрироваться");
    containerLayout->addWidget(registerButton);

    mainLayout->addWidget(container);

    connect(registerButton, &QPushButton::clicked, this, &RegisterDialog::onRegisterButtonClicked);
}

bool RegisterDialog::isUsernameExists(const QString& username)
{
    QString filePath = QDir::current().absoluteFilePath("users.txt");
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(':');
        if (parts.size() == 2 && parts[0] == username)
            return true;
    }
    return false;
}

void RegisterDialog::saveUser(const QString& username, const QString& password)
{
    QString filePath = QDir::current().absoluteFilePath("users.txt");
    QFile file(filePath);
    if (file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);
        out << username << ":" << password << "\n";
        file.close();
    }
}

void RegisterDialog::onRegisterButtonClicked()
{
    QString username = usernameEdit->text();
    QString password = passwordEdit->text();
    QString confirm = confirmEdit->text();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Заполните все поля");
        return;
    }

    if (password != confirm) {
        QMessageBox::warning(this, "Ошибка", "Пароли не совпадают");
        return;
    }

    if (isUsernameExists(username)) {
        QMessageBox::warning(this, "Ошибка", "Пользователь с таким именем уже существует");
        return;
    }

    saveUser(username, password);
    QMessageBox::information(this, "Успех", "Регистрация прошла успешно!\nТеперь вы можете войти.");
    accept();
}
