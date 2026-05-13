#include "mainwindow.h"
#include "datamanager.h"
#include "sga.h"

#include <QStackedWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setFixedSize(1280, 800);

    stack = new QStackedWidget(this);

    home          = createHome();
    events        = createEvents();
    clubs         = createClubs();
    sgaPage       = new SGA(&data, this);
    announcements = createAnnouncements();

    stack->addWidget(home);
    stack->addWidget(events);
    stack->addWidget(clubs);
    stack->addWidget(sgaPage);
    stack->addWidget(announcements);

    connect(sgaPage, &SGA::backRequested, [=]() {
        stack->setCurrentWidget(home);
    });

    setCentralWidget(stack);

    applyStyle();
}

/* ---------------- HOME ---------------- */
QWidget* MainWindow::createHome()
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);

    QLabel *title = new QLabel("Panther Connect");
    title->setStyleSheet("font-size:28px; font-weight:bold;");

    QPushButton *goEvents        = new QPushButton("Events");
    QPushButton *goClubs         = new QPushButton("Clubs");
    QPushButton *goSGA           = new QPushButton("SGA");
    QPushButton *goAnnouncements = new QPushButton("Announcements");

    connect(goEvents, &QPushButton::clicked, [=]() {
        stack->setCurrentWidget(events);
    });
    connect(goClubs, &QPushButton::clicked, [=]() {
        stack->setCurrentWidget(clubs);
    });
    connect(goSGA, &QPushButton::clicked, [=]() {
        stack->setCurrentWidget(sgaPage);
    });
    connect(goAnnouncements, &QPushButton::clicked, [=]() {
        stack->setCurrentWidget(announcements);
    });

    layout->addWidget(title);
    layout->addWidget(goEvents);
    layout->addWidget(goClubs);
    layout->addWidget(goSGA);
    layout->addWidget(goAnnouncements);

    return page;
}

/* ---------------- EVENTS ---------------- */
QWidget* MainWindow::createEvents()
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);

    QLabel *title = new QLabel("Events");
    title->setStyleSheet("font-size:22px; font-weight:bold;");
    layout->addWidget(title);

    for (const Event &e : data.events)
    {
        QWidget *row = new QWidget;
        QHBoxLayout *h = new QHBoxLayout(row);

        QLabel *info = new QLabel(e.name + " | " + e.location + " | " + e.date);

        QPushButton *rsvpBtn = new QPushButton("RSVP");

        if (data.rsvpdEvents.contains(e.name))
        {
            rsvpBtn->setText("Going ✓");
            rsvpBtn->setEnabled(false);
        }

        connect(rsvpBtn, &QPushButton::clicked, [this, rsvpBtn, e]() mutable {
            data.rsvpdEvents.insert(e.name);
            rsvpBtn->setText("Going ✓");
            rsvpBtn->setEnabled(false);
            data.saveLogToFile();
        });

        h->addWidget(info);
        h->addWidget(rsvpBtn);
        layout->addWidget(row);
    }

    QPushButton *back = new QPushButton("Back");
    connect(back, &QPushButton::clicked, [=]() {
        stack->setCurrentWidget(home);
    });
    layout->addWidget(back);

    return page;
}

/* ---------------- CLUBS ---------------- */
QWidget* MainWindow::createClubs()
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);

    QLabel *title = new QLabel("Clubs");
    title->setStyleSheet("font-size:22px; font-weight:bold;");
    layout->addWidget(title);

    for (const Club &c : data.clubs)
    {
        QWidget *row = new QWidget;
        QHBoxLayout *h = new QHBoxLayout(row);

        QLabel *name = new QLabel(c.name);
        QLabel *desc = new QLabel(c.description);

        QPushButton *joinBtn = new QPushButton("Join");

        if (data.joinedClubs.contains(c.name))
        {
            joinBtn->setText("Joined");
            joinBtn->setEnabled(false);
        }

        connect(joinBtn, &QPushButton::clicked, [this, joinBtn, c]() mutable {
            data.joinedClubs.insert(c.name);
            joinBtn->setText("Joined");
            joinBtn->setEnabled(false);
            data.saveLogToFile();
        });

        h->addWidget(name);
        h->addWidget(desc);
        h->addWidget(joinBtn);
        layout->addWidget(row);
    }

    QPushButton *back = new QPushButton("Back");
    connect(back, &QPushButton::clicked, [=]() {
        stack->setCurrentWidget(home);
    });
    layout->addWidget(back);

    return page;
}

/* ---------------- ANNOUNCEMENTS ---------------- */
QWidget* MainWindow::createAnnouncements()
{
    QWidget *page = new QWidget;
    QVBoxLayout *layout = new QVBoxLayout(page);

    QLabel *title = new QLabel("Announcements");
    title->setStyleSheet("font-size:22px; font-weight:bold;");
    layout->addWidget(title);

    for (const Announcement &a : data.announcements)
    {
        QLabel *label = new QLabel(a.title + ": " + a.message);
        layout->addWidget(label);
    }

    QPushButton *back = new QPushButton("Back");
    connect(back, &QPushButton::clicked, [=]() {
        stack->setCurrentWidget(home);
    });
    layout->addWidget(back);

    return page;
}

/* ---------------- STYLE ---------------- */
void MainWindow::applyStyle()
{
    this->setStyleSheet(
        "QWidget { background-color: white; }"
        "QPushButton { background-color: #005EB8; color: white; padding: 8px; font-size: 14px; }"
        "QPushButton:hover { background-color: #F7941D; }"
        "QLabel { font-size: 14px; }"
    );
}
