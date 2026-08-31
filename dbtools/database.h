
/**
 * Header file for the database class
 * @author Jasmina F
 */


#ifndef JADE_DATABASE_H
#define JADE_DATABASE_H

#include <sqlite3.h>
#include <vector>
#include <string>
#include <stdlib.h>
#include <iostream>

/**
 * The Database connection. The class provides methods to connect to and interact with a SQLite database.
 */
class Database {
public:
    /**
     * Constructs a new database object with the database name and location.
     * @param dbName
     * @param dbLocation
     */
    Database(std::string dbName, std::string dbLocation);
    Database();
    ~Database();
    /**
     * Connects to databse. The method opens the connection to teh SQLite database.
     */
    void connect_to_db();
    sqlite3 *m_curr_db;
    std::string m_db_name;
    std::string m_db_location;

private:

};


#endif //JADE_DATABASE_H
