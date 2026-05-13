#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include "datamanager.h"
#include "loginpage.h"
#include "sga.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);

private:
    DataManager data;
    QStackedWidget *stack;

    QWidget   *home;
    QWidget   *events;
    QWidget   *clubs;
    SGA       *sgaPage;
    QWidget   *announcements;
    LoginPage *loginPage;

    QWidget* createHome();
    QWidget* createEvents();
    QWidget* createClubs();
    QWidget* createAnnouncements();

    void applyStyle();
};

#endif
