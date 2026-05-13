#ifndef MODELS_H
#define MODELS_H

#include <QString>

struct Event {
    QString name;
    QString location;
    QString date;
};

struct Club {
    QString name;
    QString description;
};

struct SGAMember {
    QString name;
    QString role;
};

struct Announcement {
    QString title;
    QString message;
};

#endif