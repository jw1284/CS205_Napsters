//
// Created by astro on 4/28/2024.
//

#ifndef JADE_RESERVATION_H
#define JADE_RESERVATION_H

#include "dbtools/database.h"
#include "dbtools/table.h"
#include <iostream>
#include <time.h>
#include <chrono>
#include <utility>

/**
 * @class Reservation
 * @brief Manages the reservation and gets date, title, user and napping spot ID's
 */
class Reservation {
public:
    Reservation(int id, int nsid, int userId, std::string const &title, int date,std::string const &strDate);
    virtual ~Reservation();
    std::string getStrDate();
    std::string getTitle();
    int getNapSpotID() const;
    int getUserID() const;

private:
    int m_id;
    std::string m_title;
    int m_date;
    std::string m_strDate;
    int m_napSpotID;
    int m_userID;

};


#endif //JADE_RESERVATION_H
