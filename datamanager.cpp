#include "datamanager.h"
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <stdexcept>

DataManager::DataManager()
{
    loadData();
}

void DataManager::loadData()
{
    try
    {
        // Simulated file check (FILE I/O requirement)
        QFile file("data.txt");

        if (!file.exists()) {
            qDebug() << "Data file not found, loading default data...";
        }

        // EVENTS
        events = {
            {"Cultural Fashion Night", "BMCC Gym", "May 30"},
            {"Graduation Ball", "BMCC Gym", "June 10 2026"},
            {"Sip and Paint", "SGA Office S242", "May 4"},
            {"De-stress Before Finals", "Richard Harris Terrace", "May 15"}
        };

        // CLUBS
        clubs = {
            {"Muslim Students Association", "Faith and community support"},
            {"Programming Club", "Coding and software development"},
            {"Latinos in STEM", "STEM mentorship and support"},
            {"Accounting Club", "Finance and business"}
        };

        // SGA MEMBERS (ALL INCLUDED)
        sgaMembers = {
            {"Abdul Hmaid Razaku", "President"},
            {"Nthabiseng Masinga", "Vice President"},
            {"Sabbir Rahman", "Treasurer"},
            {"Michael Horowitz", "Secretary"},
            {"Juan Puerta", "Senator"},
            {"Kayla Burnette", "Senator"},
            {"Daliath Mansourou Alabi", "Senator"}
        };

        // ANNOUNCEMENTS (RE-ADDED)
        announcements = {
            {"Elections", "Apply for SGA positions now"},
            {"Club Funding", "Submit budgets before deadline"},
            {"Final Exams", "Study week starts soon"}
        };

        constitution =
            "BMCC SGA CONSTITUTION\n"
            "- Student government body\n"
            "- Elections held yearly\n"
            "- Represents students";

    }
    catch (std::exception &e)
    {
        qDebug() << "Error loading data:" << e.what();
    }
}