#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include "models.h"
#include <vector>
#include <QString>

class DataManager
{
public:
    std::vector<Event> events;
    std::vector<Club> clubs;
    std::vector<SGAMember> sgaMembers;   // FIXED HERE
    std::vector<Announcement> announcements;

    QString constitution;

    DataManager();
    void loadData();
    void saveLogToFile();
};

#endif