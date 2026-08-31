//
// Created by astro on 4/10/2024.
//

#ifndef JADE_MODEL_H
#define JADE_MODEL_H


#include <string>
#include "Account.h"
#include "Review.h"
#include "nappingspot.h"
#include "backend/Reservation.h"

/**
 * @class Model
 * @brief Manages the applications logic and data flow
 */
class Model {
public:
    Model();
    ~Model();
    bool login(std::string const& username, std::string const& password);
    bool upload_nap_spot(std::string const& title, std::string const& url, std::string const& desc,int isQuiet,int isNoisy,int allergy,int dogs,int cats,int inside,int outside);
    bool isLoggedIn() const;
    bool upload_review(int rating,std::string const& content,int uid,int nsid);
    bool create_acc(std::string const& type, std::string const& username, std::string const& password);
    bool transfer(string pet, string ownerOld, string ownerNew);
    string retrieve(string user);
    string show(string user);
    std::string getNapSpotTitle(int nsid);
    std::string getNapSpotDesc(int nsid);
    std::string getNapSpotImg(int nsid);
    int getNumNapSpots();
    int accGetID() const;
    Reservation getReservation(int id);
    std::vector<int> getReservationIDs();
    Account getAccount();

private:
    bool m_loggedIn;
    int accID;
    Account *acc;
    Review *review;
    NappingSpot *napspot;
    Table *db;

};


#endif //JADE_MODEL_H
