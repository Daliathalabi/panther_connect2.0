#include "loginpage.h"

#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QLineEdit>
#include <QMessageBox>

LoginPage::LoginPage(QWidget *parent)
    : QWidget(parent)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    // Title
    QLabel *title = new QLabel("Welcome to Panther Connect");
    title->setStyleSheet("font-size:24px; font-weight:bold;");

    // Input fields (optional but makes it more interactive)
    QLineEdit *nameInput = new QLineEdit;
    nameInput->setPlaceholderText("Enter Name");

    QLineEdit *idInput = new QLineEdit;
    idInput->setPlaceholderText("Enter Student ID");

    // Button
    QPushButton *loginBtn = new QPushButton("Login");

    layout->addWidget(title);
    layout->addWidget(nameInput);
    layout->addWidget(idInput);
    layout->addWidget(loginBtn);

    connect(loginBtn, &QPushButton::clicked, this, [=]() {

        QString name = nameInput->text();
        QString id = idInput->text();

        if (name.isEmpty() || id.isEmpty()) {
            QMessageBox::warning(this, "Error", "Please fill all fields");
            return;
        }

        QMessageBox::information(this, "Login", "Login successful!");

        // ✅ FIXED: must pass 2 arguments
        emit loginSuccess(name, id);
    });
}