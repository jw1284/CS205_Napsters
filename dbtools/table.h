/**
 * Header file for the table class
 * @author Jasmina F
 */

#ifndef JADE_TABLE_H
#define JADE_TABLE_H

#include <string>
#include "database.h"

/**
 * represents the database table.
 * The class provides methods to interact with a specific database table.
 */
class Table : public Database {
public:
    Table(std::string dbName, std::string dbLocation);

    ~Table();

    /**
     * retrieves teh size of the result set for the given query.
     *
     * @param query The SQL query
     * @return the size of the result set.
     */
    int size_query(std::string query);

    std::string select_all_query(std::string query);

    std::vector<int> int_select_all_query(std::string query);

    std::string select_query(std::string query);

    int int_select_query(std::string query);

    void insert(std::string query);

    void update(std::string sql);

    void deleteRow(std::string sql);
private:

};


#endif //JADE_TABLE_H
