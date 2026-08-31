/**
 * The Model Class maintains connections between the backend classes to allow them to work together
 *
 * @author Jasmina F
 * @author Gia Mazza
 * @Author Jasmine Williams
 */

#include <glibmm/ustring.h>
#include "Model.h"
#include "nappingspot.h"

/**
 * Constructor for Model objects
 */
Model::Model() {
    acc = new Account();
    review = new Review();
    napspot = new NappingSpot();
    m_loggedIn = false;
    db = new Table("napsters.sqlite","../database");
}

/**
 * Getter for a pointer to the account object variable
 * @return a pointer to acc
 */
Account Model::getAccount() {
    return *acc;
}

/**
 * Attempts to log the user in using the account class
 * @param username user input for username
 * @param password user input for password
 * @return true if log in was successful, false if not
 */
bool Model::login(std::string const& username, std::string const& password) {
    bool valid = acc->login(username,password); // true if matches
    valid ? m_loggedIn = true : m_loggedIn = false;
    if (m_loggedIn) {
        accID = acc->getID();
    }

    return m_loggedIn;
}

/**
 * Getter for the account ID
 * @return the account ID
 */
int Model::accGetID() const {
    return accID;
}

/**
 * Uploads a napping spot, using the napping spot method
 * @param title nap spot title
 * @param url image url
 * @param desc description of the napping spot
 * @param isQuiet 1 if quiet hashtag is selected, 0 if not
 * @param isNoisy 1 if noisy hashtag is selected, 0 if not
 * @param allergy 1 if allergy-friendly hashtag is selected, 0 if not
 * @param dogs 1 if dogs-only hashtag is selected, 0 if not
 * @param cats 1 if cats-only hashtag is selected, 0 if not
 * @param inside 1 if inside is selected, 0 if not
 * @param outside 1 if outside is selected, 0 if not
 * @return true if upload was successful, false if not
 */
bool Model::upload_nap_spot(std::string const& title, std::string const& url, std::string const& desc,int isQuiet,int isNoisy,int allergy,int dogs,int cats,int inside,int outside) {
    return napspot->upload_nap_spot(accID,title,url,desc,isQuiet,isNoisy,allergy,dogs,cats,inside,outside);
}

/**
 * Uploads a review using review class methods
 * @param rating the numerical rating of the napping spot
 * @param content the text content of the review
 * @param uid the ID number of the reviewer
 * @param nsid the ID number of the nap spot under review
 * @return true if upload was successful, false if not
 */
bool Model::upload_review(int rating,std::string const& content,int uid,int nsid) {
    return review->create_review(rating,content,accID,nsid);
}

/**
 * Getter for the number of napping spots
 * @return total number of napping spots
 */
int Model::getNumNapSpots() {
    return napspot->getNumSpots();
}

/**
 * checks if the user is logged in to an account
 * @return true if logged in, false if not
 */
bool Model::isLoggedIn() const {
    return m_loggedIn;
}

/**
 * Destructor for Model objects
 */
Model::~Model() {
    delete acc;
    delete review;
    delete napspot;
    delete db;
}

/**
 * Calls the Create Account Method from the Account Class
 * @param type User Type
 * @param username username
 * @param password user's password
 * @return true if account was successfully created, false if not
 */
bool Model::create_acc(const string &type, const string &username, const string &password) {
    if(acc->create_account(type,username,password)) {
        accID = acc->getID();
        m_loggedIn = true;
        return true;
    }
    return false;
}
/**
 * Calls the connect method from the Account Class
 * @param pet pet username
 * @param owner owner username
 * @return true if the become connected
 */
bool Model::transfer(std::string pet, std::string ownerOld, std::string ownerNew) {
    return acc->transfer(pet,ownerOld,ownerNew);
}
/**
 * Calls the retrieve connection method from the Account Class
 * @param user username of logged user
 * @return returns who the user is currently connected to
 */
string Model::retrieve(std::string user) {
    return acc->retrieveConnection(user);
}

/**
 * Getter for reservations
 * @param id ID number of the reservation to get
 * @return the reservation matching the provided ID number
 */
Reservation Model::getReservation(int id) {
    int date = db->int_select_query("select reserve_date from reserve where reserve_id=" + std::to_string(id)+";");
    int nsid = db->int_select_query("select napSpot_id from reserve where reserve_id="+std::to_string(id) +";");
    std::string title = db->select_query("select title from nappingSpots where napSpot_id="+std::to_string(nsid)+";");
    std::string strDate = db->select_query("select str_date from reserve where reserve_id ="+std::to_string(id)+";");
    Reservation r{id,nsid,accID,title,date,strDate};
    return r;
}

/**
 * Gets all of the user's reservations
 * @return a vector of reservations associated with the current user
 */
std::vector<int> Model::getReservationIDs() {
    try {
        return db->int_select_all_query("select reserve_id from reserve where user_id="+std::to_string(accID)+";");
    }
    catch (const std::exception &e) {
        std::vector<int> empty;
        return empty;
    }
}

/**
 * Shows the data stored for the profile
*/
string Model::show(string user){
    return acc->showData(user);
}