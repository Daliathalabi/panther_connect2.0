#include "sga.h"

#include <QDebug>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDesktopServices>
#include <QUrl>

SGA::SGA(DataManager *dm, QWidget *parent)
    : QWidget(parent), data(dm), constitutionVisible(false)
{
    QVBoxLayout *layout = new QVBoxLayout(this);

    QLabel *title = new QLabel("SGA Members");
    title->setStyleSheet("font-size:22px; font-weight:bold;");
    layout->addWidget(title);

    // BMCC SGA official link
    QLabel *link = new QLabel(
        "<a href='https://www.bmcc.cuny.edu/student-affairs/student-activities/sga/'>"
        "Visit BMCC SGA Official Page →</a>");
    link->setOpenExternalLinks(true);
    link->setStyleSheet("font-size:14px;");
    layout->addWidget(link);

    // Clickable member buttons — open dialog on click
    for (const SGAMember &m : data->sgaMembers)
    {
        QPushButton *btn = new QPushButton(m.name + "  —  " + m.role);
        btn->setStyleSheet("text-align:left; padding:6px;");
        connect(btn, &QPushButton::clicked, [this, m]() {
            showMemberDialog(m);
        });
        layout->addWidget(btn);
    }

    // Constitution toggle (collapsed by default)
    toggleBtn = new QPushButton("Show Constitution");
    layout->addWidget(toggleBtn);

    constitutionLabel = new QLabel(data->constitution);
    constitutionLabel->setWordWrap(true);
    constitutionLabel->setVisible(false);
    layout->addWidget(constitutionLabel);

    connect(toggleBtn, &QPushButton::clicked, [this]() {
        constitutionVisible = !constitutionVisible;
        constitutionLabel->setVisible(constitutionVisible);
        toggleBtn->setText(constitutionVisible ? "Hide Constitution" : "Show Constitution");
    });

    QPushButton *back = new QPushButton("Back");
    connect(back, &QPushButton::clicked, this, &SGA::backRequested);
    layout->addWidget(back);
}

void SGA::showMemberDialog(const SGAMember &member)
{
    try
    {
        QDialog dialog(this);
        dialog.setWindowTitle(member.name);
        QVBoxLayout *layout = new QVBoxLayout(&dialog);

        QLabel *name  = new QLabel("<b>Name:</b>  " + member.name);
        QLabel *role  = new QLabel("<b>Role:</b>  " + member.role);
        QLabel *email = new QLabel("<b>Email:</b> " + member.email);
        name->setTextFormat(Qt::RichText);
        role->setTextFormat(Qt::RichText);
        email->setTextFormat(Qt::RichText);

        layout->addWidget(name);
        layout->addWidget(role);
        layout->addWidget(email);

        QDialogButtonBox *buttons = new QDialogButtonBox(QDialogButtonBox::Ok);
        connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
        layout->addWidget(buttons);

        dialog.exec();
    }
    catch (std::exception &e)
    {
        qDebug() << "Error showing member dialog:" << e.what();
    }
}
