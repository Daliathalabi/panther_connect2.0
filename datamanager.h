#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include "models.h"
#include <vector>
#include <QString>
#include <QSet>

class DataManager
{
public:
    std::vector<Event> events;
    std::vector<Club> clubs;
    std::vector<SGAMember> sgaMembers;   // FIXED HERE
    std::vector<Announcement> announcements;

    QString constitution;

    QSet<QString> rsvpdEvents;
    QSet<QString> joinedClubs;

    DataManager();
    void loadData();
    void saveLogToFile();
};

#endif