/**
 * Header file for the NappingSpot class; connection to the table class
 * @author Jasmina F
 */

#ifndef JADE_NAPPINGSPOT_H
#define JADE_NAPPINGSPOT_H

#include "dbtools/database.h"
#include "dbtools/table.h"
#include <string_view>
#include <iostream>

/**
 * @class NappingSpot
 * @brief Manages the napping spots
 */

class NappingSpot {
public:
    Table db{"napsters.sqlite","../database"};

    NappingSpot(int id);
    NappingSpot();
    ~NappingSpot();

    int getID();

    // upload function
    bool upload_nap_spot(int userId,std::string const& title,std::string const& img,std::string const& desc,int isQuiet,int isNoisy,int allergy,int dogs,int cats,int inside,int outside);

    bool reserve_nap_spot(int userId, int id, int unixepoch,std::string date);

    bool upload_review(int userId, int id, int rating, std::string const &content);

    int get_avg_rating(int id);

    std::string get_recent_review(int id);

    // view function (select)
    std::string view_nap_spot();

    std::string getNapSpotTitle(int nsid);
    std::string getNapSpotDesc(int nsid);
    int checkOutside(int nsid);
    int checkInside(int nsid);
    int getNumSpots();

    // should be private - just here for unit test rn
    int m_user_id;
private:
    int m_id;

};


#endif //JADE_NAPPINGSPOT_H
