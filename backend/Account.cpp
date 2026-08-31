/**
 * The definitions of the declared methods its header file. Consists of the constructor for the account class,
 * the password checking method, and the user_id getter.
 *
 * @author Jasmina Frederico
 * @author Jasmine Williams
 * @author Gia Mazza
 * @author Imaan Ali
 */
#include "Account.h"

/**
 * Constructor for Account objects
 */
Account::Account() {
    db = new Table("napsters.sqlite","../database");
    accID = 0;
}

/**
 * Checks if the parameter is a username already stored in the database
 * @param user the suggested username
 * @return true if the username is stored, false if the username is unique
 */
bool Account::checkValidUser(string user){
    string query = "select username from users;";
    string users = db->select_all_query(query);
    //find() returns the index value, npos is the string version of null for C++
    if (users.find(user)==string::npos) {
        return false;
    }else{
        return true;
    }
}

/**
 * Compares the username and password inputted by the user to the data stored in the database
 * @param username username
 * @param password password
 * @return true if the passwords matches the account
 */
bool Account::login(std::string username,std::string password){
    if (!checkValidUser(username)) {
        return false;
    }
    string query = "select password from users where username = '" + username + "';";
    string pass = db->select_query(query);
    if (pass == password) {
        m_username = username;
        m_password = password;
        accID = getID(username);
        return true;
    }
    return false;
}

/**
 * Helper method that returns the id of username
 * @param user username
 * @return the id number of the user
 */
int Account::getID(string user){
    string query = "select user_id from users where username = '" + user + "';";
    string id = db->select_query(query);
    return stoi(id);
}

// need this method without a param for the upload nap spot to work
/**
 * Getter for the account ID number
 * @return the account ID
 */
int Account::getID(){
    return accID;
}

/**
 * Transfers the connection ID from one user to another, currently only allows one-to-one connection.
 * The old connection will have a connection IDs of null while the connection and user will have each
 * other's IDs as their connection IDs
 * @param user username that wants to change its connection id
 * @param oldC the old connection username
 * @param newC the new connection username
 * @return true if the transfer works, false if the original owner was never connected in the system.
 */
bool Account::transfer(string user, string oldC, string newC) {
    int userID = getID(user);
    int oldID = getID(oldC);
    int newID = getID(newC);
    // searches for the current user's connection id
    string query = "select connection_id from users where username = '" + user + "'";
    string check = db->select_query(query);//could be pet or owner
    //the connection IDs do not match
    if (stoi(check) != oldID) {
        cout << "The old owner provided is not the current owner" << endl;
        return false;
    } else {//nullifies the old connection
        string nulls = "update users set connection_id = null where user_ID = " + to_string(oldID) + ";";
        db->update(nulls);
    }
    //updates the users connection id
    string q1 = "update users set connection_id = " + to_string(newID) +
                " where user_ID = " + to_string(userID) + ";";
    db->update(q1);
    //updates the new connection id
    string q2 = "update users set connection_id = " + to_string(userID) +
                " where user_ID = " + to_string(newID) + ";";
    db->update(q2);
    return true;
}
string Account::showData(string u){
    string query = "select * from users where username ='"+u+"';";
    string check = db->select_all_query(query);
    string data = check.substr(46,check.length()-5);
    data.pop_back();
    return data;
}
/**
 * connects the pet to the owner by usernames
 * @param pet pet username
 * @param owner owner username
 * @return true if the connection was successful
 */
bool Account::connection(string pet, string owner){
    int p_id = getID(pet);
    int o_id = getID(owner);
    string query = "update users set connection_id = "+ to_string(p_id)+" where user_ID = "+to_string(o_id)
            +";";
    db->update(query);
    string test = "select username from users where connection_id = "+to_string(p_id)+";";
    string check = db->select_query(test);
    if(check == owner){
        return true;
    }else{
        return false;
    }
}
/**
 * Returns the current connection of the user
 * @param user username
 * @return the username of the connection to the user
 */
string Account::retrieveConnection(string user){
    string q1 = "select connection_id from users where username = \""+user+"\";";
    string connection = db->select_query(q1);
    string q2 = "select username from users where user_id = "+connection+";";
    string connected = db->select_query(q2);
    return connected;
}

/**
 * Destructor for the account class
 * Deletes the Table db
 */
Account::~Account() {
    delete db;
}
/**
 * inserts a new account into the database
 * @param username the username to be added
 * @param password the password associated with the username
 * @return true if account is successfully created, false if not
 */
bool Account::create_account(std::string type, std::string username, std::string password) {
    int size = stoi(db->select_query("select count(*) from users;"));
    accID = size+1;
    std::string query = "insert into users values (" + std::to_string(size+1) + ",'" + type +"','" + username + "','" + password + "','null');";
    try {
        if (check_avail_username(username)) {
            m_username = username;
            db->insert(query);
        } else {
            throw std::exception();
        }
    }
    catch (const std::exception &e) {
        return false;
    }
    return true;
}

/**
 * Determines if a username exists in the database already
 * to see if it is available for a new account
 * @param username the username to check
 * @return true if the username is not in the database, false if it is
 */
bool Account::check_avail_username(std::string username) {
    std::string query = "select count(*) from users where username = '" + username + "';";
    if (db->int_select_query(query) > 0) {
        return false;
    } else {
        return true;
    }
}