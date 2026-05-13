#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QSet>
#include "datamanager.h"
#include "loginpage.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private:
    DataManager data;
    QStackedWidget *stack;

    // PAGES
    QWidget *home;
    QWidget *events;
    QWidget *clubs;
    QWidget *sga;
    QWidget *announcements;
    LoginPage *loginPage;

    // FIX: now properly declared
    QSet<QString> joinedClubs;

    QWidget* createHome();
    QWidget* createEvents();
    QWidget* createClubs();
    QWidget* createSGA();
    QWidget* createAnnouncements();

    void applyStyle();
};

#endif