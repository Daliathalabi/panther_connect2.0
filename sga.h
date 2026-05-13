#ifndef SGA_H
#define SGA_H

#include <QWidget>
#include <QLabel>
#include <QPushButton>
#include "datamanager.h"

class SGA : public QWidget
{
    Q_OBJECT

public:
    explicit SGA(DataManager *data, QWidget *parent = nullptr);

signals:
    void backRequested();

private:
    DataManager *data;
    QLabel      *constitutionLabel;
    QPushButton *toggleBtn;
    bool         constitutionVisible;

    void showMemberDialog(const SGAMember &member);
};

#endif
