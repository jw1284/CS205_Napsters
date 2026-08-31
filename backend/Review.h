//
// Created by Gia Mazza on 4/15/24.
//

#ifndef JADE_REVIEW_H
#define JADE_REVIEW_H

#include "dbtools/table.h"
#include "dbtools/database.h"

/**
 * @class Review
 * @brief Handles teh reviews
 */
class Review {
public:
    Review();
    ~Review();

    bool create_review(int rating,std::string const& content,int uid,int nsid);

private:
    Table *db;
};


#endif //JADE_REVIEW_H
