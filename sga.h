#ifndef SGA_H
#define SGA_H

#include <QWidget>
#include "datamanager.h"

class SGA : public QWidget
{
    Q_OBJECT

public:
    explicit SGA(DataManager *data, QWidget *parent = nullptr);

private:
    DataManager *data;
};

#endif