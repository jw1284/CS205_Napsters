/**
 * Table class, upon instantiation the table object connects the user data to the database. Also allows the user
 * to make certain queries to access other tables within the database.
 * @author Jasmina F
 */
#include <iostream>
#include <sstream>
#include "table.h"
#include <sqlite3.h>
#include <vector>
#include <stdlib.h>

/**
 * Constructor
 * @param dbName name of database
 * @param dbLocation location of database
 */
Table::Table(std::string dbName, std::string dbLocation) : Database(dbName,dbLocation) {}

/**
 * Destructor
 */
Table::~Table() {}

/**
 * The callback after the size is computed. SQLite will pass the results of the call and this function
 * will manipulate and make changes to the DBTable object.(incomplete)
 * @param data
 * @param argc
 * @param argv
 * @param azColName
 * @return
 */
int cb_size(void *data, // pointer to the passed data structure
            int argc, // number of items in a single tuple
            char **argv, // an array of strings that contain the obtained data
            char **azColName) { // an array of strings that contain the attribute name
    // If no data is presented generate error message.
    if (argc < 1) {
        std::cerr << "No data presented to callback "
                  << "argc = " << argc
                  << std::endl;
    } else {
        // Store size in passed integer variable.
        int *obj = (int *) data;
        *obj = atoi(argv[0]);
    }
    return 0;
}

/**
 * This is a callback function that is sent to the library and used to parse the sql request being sent
 * to the database.
 * @param data
 * @param argc
 * @param argv
 * @param azColName
 * @return
 */
int cb_select_all(void *data,
                  int argc,
                  char **argv,
                  char **azColName) {
    if (argc < 1) {
        std::cerr << "No data presented to callback "
                  << "argc = " << argc
                  << std::endl;
    }
    std::vector<std::vector<std::string>> *dv = (std::vector<std::vector<std::string>> *) data;
    // store result from select call
    if (dv->size() == 0) { // when empty, store the attribute names
        dv->push_back(std::vector<std::string>(0)); // first item are attributes
        dv->push_back(std::vector<std::string>(0)); // second item are first line of data
        for (int i = 0; i < argc; i++) {
            (*dv)[0].push_back(azColName[i]);
            (*dv)[1].push_back((argv[i] ? std::string(argv[i]) : "NULL"));
        }
    } else {
        int row = dv->size();
        dv->push_back(std::vector<std::string>(0)); // first item are attributes
        for (int i = 0; i < argc; i++) {
            (*dv)[row].push_back((argv[i] ? std::string(argv[i]) : "NULL"));
        }
    }
    return 0;
}
/**
 * Determine how big the table is
 * @param query the requested query
 * @return the size of the table
 */
int Table::size_query(std::string query) {
    // determine how big the table is
    std::string sql = query;
    // Initialize local variables.
    int retCode = 0;
    char *zErrMsg = 0;
    // Call sqlite to run the SQL call using the
    // callback to store any results.
    int size_value = 0;
    retCode = sqlite3_exec(m_curr_db, // pointer to the database
                           sql.c_str(), // the char array containing the query
                           cb_size, // the call back to catch the data
                           (void *) &size_value, // the pointer where the data will be stored
                           &zErrMsg); // an indication what went wrong
    // Verify a successful can and process an errors.
    if (retCode != SQLITE_OK) {
        std::cerr << sql
                  << std::endl;
        std::cerr << "SQL error: "
                  << zErrMsg
                  << std::endl;
        sqlite3_free(zErrMsg);
    }
    return size_value;
}

/**
 * Select all elements in table that match the given query
 * @param query SQLite query specifies which items to select
 * @return table elements that match the query
 */
std::string Table::select_all_query(std::string query) {
    // select all the rows from the table and print result
    std::string sql = query;
    std::string result;
    // Initialize local variables.
    int retCode = 0;
    char *zErrMsg = 0;
    std::vector<std::vector<std::string>> dv(0);
    // Call sqlite to run the SQL call using the
    // callback to store any results.
    retCode = sqlite3_exec(m_curr_db,
                           sql.c_str(),
                           cb_select_all, // different call back
                           (void *) &dv, // pointer to a 2D vector array
                           &zErrMsg);
    // Verify a successful can and process an errors.
    if (retCode != SQLITE_OK) {
        std::cerr << sql
                  << std::endl
                  << "SQL error: "
                  << zErrMsg;
        sqlite3_free(zErrMsg);
    }
    // build a 2D array to store the result data
    for (std::vector<std::string> &sv: dv) {
        if (!sv.empty()) {
            for (std::string &s: sv) {
                result += " " + s;
            }
        }
    }
    result += "\n";
    return result;
}

/**
 * Select all elements in table (without attribute name) that match the given query
 * @param query SQLite query specifies which items to select
 * @return table elements that match the query
 */
std::string Table::select_query(std::string query) {
    // select all the rows from the table and print result
    std::string sql = query;
    std::string result;
    // Initialize local variables.
    int retCode = 0;
    char *zErrMsg = 0;
    std::vector<std::vector<std::string>> dv(0);
    // Call sqlite to run the SQL call using the
    // callback to store any results.
    retCode = sqlite3_exec(m_curr_db,
                           sql.c_str(),
                           cb_select_all, // different call back
                           (void *) &dv, // pointer to a 2D vector array
                           &zErrMsg);
    // Verify a successful can and process an errors.
    if (retCode != SQLITE_OK) {
        std::cerr << sql
                  << std::endl
                  << "SQL error: "
                  << zErrMsg;
        sqlite3_free(zErrMsg);
    }
    // get value without attribute name
    for (std::string s : (dv)[1]) {
        result += s;
    }
    return result;
}

/**
 * Find the number of elements (without attribute name) in the table that match the query
 * @param query SQLite query specifies which items to select
 * @return the number of items that the query pulls
 */
int Table::int_select_query(std::string query) {
    // select all the rows from the table and print result
    std::string sql = query;
    std::string result;
    // Initialize local variables.
    int retCode = 0;
    char *zErrMsg = 0;
    std::vector<std::vector<std::string>> dv(0);
    // Call sqlite to run the SQL call using the
    // callback to store any results.
    retCode = sqlite3_exec(m_curr_db,
                           sql.c_str(),
                           cb_select_all, // different call back
                           (void *) &dv, // pointer to a 2D vector array
                           &zErrMsg);
    // Verify a successful can and process an errors.
    if (retCode != SQLITE_OK) {
        throw std::exception();
    }
    // get value without attribute name
    // if the vector is empty, throws exception
    if (!dv.empty()) {
        for (std::string s : (dv)[1]) {
            result += s;
        }
        std::stringstream ss;
        int res;
        ss << result;
        ss >> res;
        return res;
    }
    else {
        throw std::exception();
    }
}

/**
 * Inserts a row into a table
 * @param query SQLite query specifies which item to insert
 */
void Table::insert(std::string query) {
    int retCode = 0;
    char *zErrMsg = 0;

    retCode = sqlite3_exec(m_curr_db,
                           query.c_str(),
                           0, // no call back needed for Insert
                           0, // no data structure needed
                           &zErrMsg);
    if( retCode != SQLITE_OK ) {
        throw std::exception();
    }
}

/**
 * Updates a row in the table
 * @param sql SQLite query specifies which item to update and what to update it to
 */
void Table::update(std::string sql) {
    int retCode =0;
    char *zErrMsg = 0;

    retCode = sqlite3_exec(m_curr_db,
                           sql.c_str(),
                           0, // no call back needed for Update
                           0, // no data structure needed
                           &zErrMsg);
    if( retCode != SQLITE_OK ){
        std::cerr << sql
                  << std::endl
                  << "SQL error: "
                  << zErrMsg;
        sqlite3_free(zErrMsg);
    }
}

/**
 * Deletes a row from the table
 * @param sql SQLite query specifies which item to remove
 */
void Table::deleteRow(std::string sql) {
    int retCode =0;
    char *zErrMsg = 0;

    retCode = sqlite3_exec(m_curr_db,
                           sql.c_str(),
                           0, // no call back needed for Delete
                           0, // no data structure needed
                           &zErrMsg);
    if( retCode != SQLITE_OK ){
        std::cerr << sql
                  << std::endl
                  << "SQL error: "
                  << zErrMsg;
        sqlite3_free(zErrMsg);
    }

}

/**
 * Find the number of elements in the table that match the query
 * @param query SQLite query specifies which items to select
 * @return the number of items that the query pulls
 */
std::vector<int> Table::int_select_all_query(std::string query) {
    // select all the rows from the table and print result
    std::string sql = query;
    std::string result;
    // Initialize local variables.
    int retCode = 0;
    char *zErrMsg = 0;
    std::vector<std::vector<std::string>> dv(0);
    std::vector<int> ints{};
    // Call sqlite to run the SQL call using the
    // callback to store any results.
    retCode = sqlite3_exec(m_curr_db,
                           sql.c_str(),
                           cb_select_all, // different call back
                           (void *) &dv, // pointer to a 2D vector array
                           &zErrMsg);
    // Verify a successful can and process an errors.
    if (retCode != SQLITE_OK) {
        std::cerr << sql
                  << std::endl
                  << "SQL error: "
                  << zErrMsg;
        sqlite3_free(zErrMsg);
    }
    // build a 2D array to store the result data
    if (!dv.empty()) {
        for (int i = 1; i < dv.size(); i++) {
            ints.push_back(stoi(dv[i][0]));
        }
    }
    else {
        throw std::exception();
    }

    return ints;
}