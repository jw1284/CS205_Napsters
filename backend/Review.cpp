/**
 * The Review Class allows users to upload a review for a napping spot
 *
 * @author Gia Mazza
 * @author Jasmina F
 * @author Imaan Ali
 */

#include <ctime>
#include "Review.h"

/**
 * Constructor for Review Objects
 * Opens a new Table
 */
Review::Review() {
    db = new Table("napsters.sqlite","../database");
}

/**
 * Uploads a review for a napping spot
 * @param rating the numerical rating associated with the review
 * @param content the text content of the review
 * @param uid the reviewer's user ID number
 * @param nsid the napping spot ID that the review is associated with
 * @return true if the review was successfully uploaded, false if not
 */
bool Review::create_review(int rating,std::string const& content,int uid,int nsid){
    int size = stoi(db->select_query("select count(*) from reviews;"));
    std::string query = "insert into reviews values (" + std::to_string(size+1) + "," + std::to_string(rating) +",'" + content + "'," + std::to_string(uid) + "," + std::to_string(nsid) + ");";
    try {
        db->insert(query);
    }
    catch (const std::exception &e) {
        return false;
    }
    return true;
}


/**
 * Destructor for Review Objects
 * Deletes the Table Object
 */
Review::~Review() {
    delete db;
}