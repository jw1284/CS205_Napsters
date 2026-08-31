/**
 * The database class. Gives the database object a name and a location
 * @author Jasmina F
 */
#include "database.h"

/**
 * Constructs a new Database object with the given database name and location.
 *
 * @param dbName
 * @param dbLocation
 */
Database::Database(std::string dbName, std::string dbLocation) {

    m_db_name = dbName;
    m_db_location = dbLocation;

    int retCode = 0;

    std::string full_name = m_db_location + "/" + m_db_name;
    //--------------------------------------------------------------
    // open the database and check return codes
    retCode = sqlite3_open(full_name.c_str(), &m_curr_db);
    if (retCode) {
        std::cerr << "Database does not open -- "
               << sqlite3_errmsg(m_curr_db)
               << "\n";
        std::cerr << " File -- " << full_name << "\n";
        exit(0);
    }
}
/**
 * Default constructor for Database class
 */
Database::Database() {

}
/**
 * Destructor for Database class
 */
Database::~Database() {
    sqlite3_close(m_curr_db);
}
