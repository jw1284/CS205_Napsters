/**
 * Header file for the account creation, declares the methods used.
 * @author Jasmina Frederico
 * @author Gia Mazza
 */

#ifndef JADE_ACCOUNT_H
#define JADE_ACCOUNT_H
#include <iostream>
#include "dbtools/table.h"
#include "dbtools/database.h"
#include <string.h>
#include <iostream>
#include <utility>
#include <limits>
using namespace std;

/**
 * @class Account
 * @brief Manages the user accounts and related fields
 */
class Account {
public:
    Account();
    bool checkValidUser(string user);
    bool login(std::string username, std::string password);
    int getID(string user);
    int getID();
    string showData(string u);
    bool transfer(string user, string oldC, string newC);
    bool connection(string pet, string owner);
    string retrieveConnection(string user);
    bool create_account(std::string type, std::string username, std::string password);
    bool check_avail_username(std::string username);
    ~Account();

private:
    //pointer to database table
    Table *db;
    string m_username;
    string m_password;
    int accID;
};


#endif //JADE_ACCOUNT_H

