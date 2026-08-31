/**
 * The napping spot class. The instantiated objects will be given an unique id upon upload
 * @author Jasmina F
 * @author Gia Mazza
 */
#include "nappingspot.h"
#include "Review.h"

/**
 * Constructor for Napping Spot objects
 */
NappingSpot::NappingSpot() {
    m_user_id = 0;
}

/**
 * Constructor for Napping Spot objects with an id parameter
 * @param id the id to make the napping spot with
 */
NappingSpot::NappingSpot(int id) {
    m_user_id = 0;
    m_id = id;
}

/**
 * Getter for the Napping Spot ID number
 * @return the Napping Spot ID number
 */
int NappingSpot::getID() {
    return m_id;
}

/**
 * Uploads a new napping spot.
 * @param userId The ID of the user uploading the napping spot.
 * @param title The title of the napping spot.
 * @param img The image URL of the napping spot.
 * @param desc The description of the napping spot.
 **/
bool NappingSpot::upload_nap_spot(int userId, std::string const& title,std::string const& img, std::string const& desc,int isQuiet,int isNoisy,int allergy,int dogs,int cats,int inside, int outside) {
    m_user_id = userId;
    // getID() returns -1 if no ID is found
    if (userId == -1) {
        return false;
    }
    int size = db.size_query("select count(*) from nappingSpots;");
    std::string sql = "insert into nappingSpots values (" + std::to_string(size+1) + ",'" + title + "',\"" + desc + "\"," +
                      std::to_string(userId) + ",0,0,\""+img+"\"," + std::to_string(isQuiet) + "," + std::to_string(isNoisy)
                      + "," + std::to_string(allergy) + "," + std::to_string(dogs) + "," + std::to_string(cats) +"," + std::to_string(inside) + "," + std::to_string(outside) + ");";
    try {
        db.insert(sql);
    }
    catch (const std::exception &e) {
        return false;
    }
    return true;
}

/**
 * Getter for the number of napping spots in the database, using SQLite
 * @return total number of napping spots
 */
int NappingSpot::getNumSpots() {
    return db.int_select_query("select count(*) from nappingSpots;");
}

/**
 * Getter for the nap spot title, using SQLite
 * @param nsid the ID of the nap spot to find the title of
 * @return the title of the napping spot
 */
std::string NappingSpot::getNapSpotTitle(int nsid) {
    return db.select_query("select title from nappingSpots where napSpot_id = " + std::to_string(nsid)+";");
}

/**
 * Getter for the nap spot description, using SQLite
 * @param nsid the ID of the nap spot to find the description of
 * @return the description of the napping spot
 */
std::string NappingSpot::getNapSpotDesc(int nsid) {
    return db.select_query("select description from nappingSpots where napSpot_id = " + std::to_string(nsid)+";");
}

/**
 * Checks if the napping spot is an outdoor one
 * @param nsid the ID of the nap spot to find if it is outside
 * @return 1 if outside, 0 if not
 */
int NappingSpot::checkOutside(int nsid) {
    return db.int_select_query("select outside from nappingSpots where napSpot_id = " + std::to_string(nsid)+";");
}

/**
 * Checks if the napping spot is an indoor one
 * @param nsid the ID of the nap spot to find if it is inside
 * @return 1 if inside, 0 if not
 */
int NappingSpot::checkInside(int nsid) {
    return db.int_select_query("select inside from nappingSpots where napSpot_id = " + std::to_string(nsid)+";");
}

/**
 * Shows all the napping spots stored in our database
 * @return a string version of our napping spots table
 */
std::string NappingSpot::view_nap_spot() {
    return db.select_all_query("select * from nappingSpots;");
}

/**
 * Reserves a napping spot
 * @param userId the ID of the user trying to reserve
 * @param id the ID of the napping spot being reserved
 * @param unixepoch the reservation date as an integer
 * @param date the the reservation date as a string
 * @return true if reservation was successful, false if not
 */
bool NappingSpot::reserve_nap_spot(int userId,int id, int unixepoch,std::string date) {
    m_user_id = userId;
    // getID() returns -1 if no ID is found
    if (userId == -1) {
        return false;
    }
    int size = db.size_query("select count(*) from reserve;");
    std::string sql = "insert into reserve values ("+std::to_string(size+1) + ","+std::to_string(userId)+","+std::to_string(id)+","+std::to_string(unixepoch)+",'"+date+"');";
    try {
        db.insert(sql);
    }
    catch (const std::exception &e) {
        return false;
    }
    return true;
}

/**
 * Destructor for Napping Spot Objects
 */
NappingSpot::~NappingSpot() {

}

/**
 * Uploads a review associated with a napping spot
 * @param userId the ID of the reviewer
 * @param id the ID of the napping spot being reviewed
 * @param rating the numerical rating of the napping spot
 * @param content the text review of the napping spot
 * @return true if review was uploaded successfully, false if not
 */
bool NappingSpot::upload_review(int userId, int id, int rating, const std::string &content) {
    Review r{};
    return r.create_review(rating,content,userId,id);
}

/**
 * Calculates the average rating for a napping spot
 * @param id the ID of the napping spot whose rating is being calculated
 * @return an integer average rating
 */
int NappingSpot::get_avg_rating(int id) {
    int avg = 0;
    try {
        std::vector<int> ratings = db.int_select_all_query("select rating from reviews where napSpot_id="+std::to_string(m_id)+";");
        if (!ratings.empty()) {
            for (int i : ratings) {
                avg += i;
            }
            avg /= ratings.size();
            return avg;
        }
        else {
            return -1;
        }
    }
    catch (const std::exception &e) {
        return -1;
    }
}

/**
 * Getter for the most recent review of a napping spot
 * @param id the ID of the napping spot
 * @return the string of the most recent review of the napping spot
 */
std::string NappingSpot::get_recent_review(int id) {
    std::string review;
    try {
        std::vector<int> ratings = db.int_select_all_query("select count(*) from reviews where napSpot_id="+std::to_string(m_id)+";");
        if (!ratings.empty()) {
            int recent = ratings.back();
            if (recent == 0) {
                return "No reviews yet!";
            }
            return db.select_query("select content from reviews where napSpot_id="+std::to_string(m_id)+" and review_id="+std::to_string(recent)+";");
        }
        else {
            return "No reviews yet!";
        }
    }
    catch (const std::exception &e) {
        return "No reviews yet!";
    }
}