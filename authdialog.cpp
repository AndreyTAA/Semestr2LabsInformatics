#include "authdialog.h"
#include "registerdialog.h"

AuthDialog::AuthDialog(QWidget *parent) : QDialog(parent)
{
    setWindowTitle("Авторизация");
    setMinimumSize(400, 300);
    setWindowFlags(windowFlags() | Qt::WindowMaximizeButtonHint);


    setStyleSheet("QDialog { background-image: url(D:/Laba3/AuthFon.jpg); background-repeat: no-repeat; background-position: center; background-size: cover; }"
                  "QLabel { color: white; font-weight: bold; background-color: rgba(0,0,0,150); border-radius: 3px; padding: 2px; }"
                  "QLineEdit { background-color: white; color: black; border: 1px solid gray; border-radius: 3px; padding: 3px; }"
                  "QPushButton { background-color: #4CAF50; color: white; border: none; border-radius: 5px; padding: 5px; }"
                  "QPushButton:hover { background-color: #45a049; }");


    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setAlignment(Qt::AlignCenter);

    QLabel *titleLabel = new QLabel("Добро пожаловать в Корпорацию мультяшек");
    titleLabel->setFont(QFont("Arial", 16, QFont::Bold));
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setWordWrap(true);
    titleLabel->setStyleSheet("background-color: rgba(0,0,0,150); color: white; border-radius: 5px; padding: 10px; margin: 10px;");
    mainLayout->addWidget(titleLabel);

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

    loginButton = new QPushButton("Войти");
    registerButton = new QPushButton("Зарегистрироваться");
    containerLayout->addWidget(loginButton);
    containerLayout->addWidget(registerButton);

    mainLayout->addWidget(container);

    connect(loginButton, &QPushButton::clicked, this, &AuthDialog::onLoginButtonClicked);
    connect(registerButton, &QPushButton::clicked, this, &AuthDialog::onRegisterButtonClicked);

    ensureUserFile();
}

void AuthDialog::ensureUserFile()
{
    QString filePath = QDir::current().absoluteFilePath("users.txt");
    if (!QFile::exists(filePath)) {
        QFile file(filePath);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out << "admin:admin123\n";
            out << "user:pass\n";
            file.close();
        }
    }
}

bool AuthDialog::checkCredentials(const QString& username, const QString& password)
{
    QString filePath = QDir::current().absoluteFilePath("users.txt");
    QFile file(filePath);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
        return false;

    QTextStream in(&file);
    while (!in.atEnd()) {
        QString line = in.readLine();
        QStringList parts = line.split(':');
        if (parts.size() == 2) {
            if (parts[0] == username && parts[1] == password)
                return true;
        }
    }
    return false;
}

void AuthDialog::onLoginButtonClicked()
{
    QString username = usernameEdit->text();
    QString password = passwordEdit->text();

    if (username.isEmpty() || password.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите логин и пароль");
        return;
    }

    if (checkCredentials(username, password)) {
        QMessageBox::information(this, "Успех", "Авторизация успешна!");
        accept();
    } else {
        QMessageBox::warning(this, "Ошибка", "Неверный логин или пароль");
        usernameEdit->clear();
        passwordEdit->clear();
        usernameEdit->setFocus();
    }
}

void AuthDialog::onRegisterButtonClicked()
{
    RegisterDialog regDialog(this);
    if (regDialog.exec() == QDialog::Accepted) {
        QMessageBox::information(this, "Информация", "Теперь вы можете войти с новыми учётными данными.");
    }
}
