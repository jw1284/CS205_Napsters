/**
 * The Reservation Class provides several methods to allow a user to reserve a napping spot
 *
 * @author Jasmina F
 */

#include "Reservation.h"

/**
 * Constructor for Reservation objects
 * @param id the unique ID number of the reservation
 * @param nsid the ID of the napping spot the reservation is associated with
 * @param userId the ID of the reserver
 * @param title the title of the spot being reserved
 * @param date the integer date of the reservation
 * @param strDate the string date of the reservation
 */
Reservation::Reservation(int id, int nsid, int userId, std::string const &title, int date,std::string const &strDate) {
    m_id = id;
    m_title = title;
    m_date = date;
    m_strDate = strDate;
    m_napSpotID = nsid;
    m_userID = userId;
}

/**
 * Gets the string date of the reservation
 * @return string date of the reservation
 */
std::string Reservation::getStrDate() {
    return m_strDate;
}

/**
 * Destructor for Reservation objects
 */
Reservation::~Reservation() {

}

/**
 * Getter for the title of the reserved spot
 * @return the reserved napping spot's title
 */
std::string Reservation::getTitle() {
    return m_title;
}

/**
 * Getter for the ID of the reserved spot
 * @return the reserved napping spot's ID number
 */
int Reservation::getNapSpotID() const {
    return m_napSpotID;
}

/**
 * Getter for the user ID who is reserving the spot
 * @return the reserver's ID number
 */
int Reservation::getUserID() const {
    return m_userID;
}