/*
 * <@
 * (KU//
 *  "
 *  ROCK CHALK 
 *  EECS 348 ASSIGNMENT 7
 *  By Lucas Frias
 *  Description: Runs SQL commands querying info on students.
 *  Inputs: N/A (requires SQL files in CWD)
 *  Output: stdout of values and changes.
 *  Collaborators: Chat GPT 6.0 generating the initial file, nothing further.
 *  Author: Lucas Scott Frias (from GPT 6.0)
 *  Created 11/25/2026
 *
 * Requirements:
 *   - Extract Assignment7SQLTables.zip first.
 *   - The five .SQL files should be in ./Assignment7_SQL_tables/
 *   - Install MariaDB Connector/C++ and compile with its include/library flags.
 *
 * Example compile command (adjust for your installation):
 *   g++ -std=c++17 Assignment7.cpp -o Assignment7 \
 *       $(mariadb_config --cflags --libs) -lmariadbcpp
 *
 * Some installations provide a different pkg-config / linker command for
 * MariaDB Connector/C++; use the command supplied with your installation.
 */

#include <mariadb/conncpp.hpp>

#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <regex>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

//database, uses password in macro here
#define DB_HOST "mysql.eecs.ku.edu"
#define DB_USER "348f26_l382f965"
#define DB_PASSWORD "gaumanp6rQxG"
#define DB_NAME "348f26_l382f965"

// Overland Park has multiple ZIP codes. Replace this placeholder with
// BOB NORBERT'S actual new ZIP code before running the program.
#define BOB_NEW_ZIP "66214"

class Assignment7 {
    //assignment7 class, the basic driver class for the assignment.
    //this acts as a facade for our class.
private:
    sql::Driver* driver; //makes the main sql driver
    std::unique_ptr<sql::Connection> connection; //make a pointer for our connection

    const std::string scriptDirectory = "Assignment7_SQL_tables/"; //define sql directory

    // Read one supplied SQL script and rename every table identifier.
    std::string readAndRenameScript(const std::string& fileName,
                                    const std::string& tableName) {
        //try to open a file stream with the given input
        std::ifstream input(scriptDirectory + fileName);

        if (!input) {
            //this doesn't work, the file path doesn't exist or something
            throw std::runtime_error(
                "Cannot open " + scriptDirectory + fileName +
                ". Extract the ZIP and check the folder name.");
        }

        std::ostringstream buffer;
        //make a buffer, read the file into the buffer
        buffer << input.rdbuf();
        std::string contents = buffer.str();

        // Match whole words, case-insensitively, so Student becomes Student7,
        // without accidentally changing a longer identifier.

        //this code is some weird regexing that ChatGPT needs to continue in order to access
        //SQL data safely, by the whole name
        const std::regex tablePattern("\\b" + tableName + "\\b",
                                      std::regex_constants::icase);
        return std::regex_replace(contents, tablePattern, tableName + "7");
    }

    // Execute each semicolon-terminated statement in a supplied SQL file.

    void createAndLoadTable(const std::string& fileName,
                            const std::string& tableName) {
        //loads the script, and runs it
        const std::string script = readAndRenameScript(fileName, tableName);
        //make a script statement
        std::stringstream statements(script);
    
        std::string statementText;
        
        //create a unique pointer to the staetment from our connection
        std::unique_ptr<sql::Statement> statement(
            connection->createStatement());

        //while we can still get a line where the statement doesn't terminate by ;
        while (std::getline(statements, statementText, ';')) {
            // Ignore blank statements.
            if (statementText.find_first_not_of(" \t\r\n") ==
                std::string::npos) {
                continue;
            }
            //if the statement isn't empty, execute it
            statement->execute(statementText);
        }

        //loaded the table, display it
        std::cout << "Created and loaded " << tableName << "7.\n";
    }

    // Print a result set in a simple table format.
    void printResult(sql::ResultSet* result) {
        //print the result from a row of unique pointers
        std::unique_ptr<sql::ResultSet> rows(result);
        //get the metdaata pointer and the column
        sql::ResultSetMetaData* metadata = rows->getMetaData();
        const unsigned int columnCount = metadata->getColumnCount();

        //get the headings, and their sizes
        std::vector<std::string> headings;
        std::vector<std::size_t> widths(columnCount, 3);


        //all just prereq variables, now we just iterate through all of them  and push
        //the string representation of the data to each of the column headers in the initial point
        for (unsigned int column = 1; column <= columnCount; column++) {
            headings.push_back(metadata->getColumnLabel(column).c_str() );
            widths[column - 1] = std::max(
                widths[column - 1], headings.back().length());
        }

        // buffer the rows so column widths can be sized to their contents.
        // this just adds the spacing there so that's cool
        std::vector<std::vector<std::string>> data;
        //while there is still another row
        while (rows->next()) {

            std::vector<std::string> row;
            for (unsigned int column = 1; column <= columnCount; column++) {
                row.push_back(rows->isNull(column)
                        ? std::string("NULL")
                        : std::string(rows->getString(column).c_str()));

                widths[column - 1] =
                    std::max(widths[column - 1], row.back().length());
            }
            data.push_back(row);
        }
        //fix by lucas -> made this not do lambda scope capturing because it's confusing and uncessary
        //however!! future person, this is an inbuilt lambda. i made the syntax less bad but it still smells
        //consider fixing this more and making this a method, but this works well for the functionality implemented
        //and is still maintainable because of this comment right here
        const auto printSeparator = [](std::vector<std::size_t> w){
            for (std::size_t width : w) {
                std::cout << '+' << std::string(width+ 2, '-');
            }
            std::cout << "+\n";
        };

        printSeparator(widths);
        //print the column labels
        for (unsigned int column = 0; column < columnCount; column++) {
            std::cout << "| " << std::left
                      << std::setw(static_cast<int>(widths[column]))
                      << headings[column] << ' ';
        }
        std::cout << "|\n";
        //print the output of all of the values.
        //first seperate
        printSeparator(widths);

        //now print all output
        for (const auto& row : data) {
            for (unsigned int column = 0; column < columnCount; column++) {
                std::cout << "| " << std::left
                          << std::setw(static_cast<int>(widths[column]))
                          << row[column] << ' ';
            }
            std::cout << "|\n";
        }
        //print seperator
        printSeparator(widths);

        //seems a little late to do this but print data is empty
        if (data.empty()) {
            std::cout << "(No rows returned.)\n";
        } else {
            std::cout << data.size() << " row(s) returned.\n";
        }
    }

    // Display the query number, assignment wording, and returned table.
    void runQuery(int number, const std::string& description,
                  const std::string& query) {
        //print the number and discrpintion, then create a pointer for the
        //statement from the string
        std::cout << "\n" << number << ". " << description << "\n";
        //we do that pointer stuff here
        std::unique_ptr<sql::Statement> statement(
            connection->createStatement());
        //then we print the result
        printResult(statement->executeQuery(query));
    }

    // Execute an INSERT or UPDATE statement that does not return rows.
    void runUpdate(const std::string& sqlText) {
        //make a unique pointer, and then execute that statement
        std::unique_ptr<sql::Statement> statement(
            connection->createStatement());
        //execute that statement on an UPDATE, this doesn't return rows.
        statement->executeUpdate(sqlText);
    }

public:
    Assignment7() : driver(nullptr) {
        //this is the arity of when we don't have an init method
        driver = sql::mariadb::get_driver_instance();
        
        //now lets make the URL connection from our host locally inside
        const std::string url =
            "jdbc:mariadb://" DB_HOST ":3306/" DB_NAME;

        //set up the properties of the username and password
        sql::Properties properties;
        properties["user"] = DB_USER;
        properties["password"] = DB_PASSWORD;

        //sets up some config to reset the values and allow for changes to happen instantly
        connection.reset(driver->connect(url, properties));
        connection->setAutoCommit(true);
    }

    void run() {
        //run, the main loop
        std::cout << "Connected to MariaDB.\n\n";
        std::cout << "Creating and loading the five Assignment 7 tables...\n";

        // The supplied SQL files contain DROP, CREATE, and INSERT statements.
        // Only the table names are changed; the supplied data is preserved.
        // to this effet, this is better than what claude does, and is more tacit. 
        // kept all of this functionality because its beteter:w
        //
        createAndLoadTable("student.SQL", "Student");
        createAndLoadTable("faculty.SQL", "Faculty");
        createAndLoadTable("course.SQL", "Course");
        createAndLoadTable("enrollment.SQL", "Enrollment");
        createAndLoadTable("offering.SQL", "Offering");

        //this instruction is good, we're just getting IS majors
        runQuery(
            1,
            "Retrieve all student information for those whose major is 'IS'.",
            "SELECT * FROM Student7 WHERE StdMajor = 'IS'");
        //this one is fine, gets students who have
        //taken more than two other courses that are different
        runQuery(
            2,
            "Retrieve the student numbers (StdNo) of students who have "
            "enrolled in more than two courses.",
            "SELECT StdNo "
            "FROM Enrollment7 "
            "GROUP BY StdNo "
            "HAVING COUNT(DISTINCT OfferNo) > 2");
        //this is just a simple selector
        runQuery(
            3,
            "List the first and last names of all professors from the Faculty "
            "table who have been employed for more than 15 years as of 2025, "
            "including those hired in 2010 or earlier.",
            "SELECT FacFirstName, FacLastName"
            "FROM Faculty7 "
            "WHERE FacHireDate <= '2010-12-31'");
        //simple query specifying the range of year and season
        runQuery(
            4,
            "Retrieve all course numbers from the Offering table that were "
            "offered in Summer 2020.",
            "SELECT DISTINCT CourseNo "
            "FROM Offering7 "
            "WHERE UPPER(OffTerm) = 'SUMMER' AND OffYear = 2020");
        //this one is also chill, we just do a zipcode.
        //slightly changed to remove ambiguity from like
        runQuery(
            5,
            "List the first and last names of all professors from the Faculty "
            "table who live in Zip code 98114.",
            "SELECT FacFirstName, FacLastName "
            "FROM Faculty7 "
            "WHERE FacZipCode = '98114'");
        //get the second GPA through deliminating the results, smart
        runQuery(
            6,
            "Retrieve the second-highest GPA from the Student table.",
            "SELECT DISTINCT StdGPA "
            "FROM Student7 "
            "ORDER BY StdGPA DESC "
            "LIMIT 1 OFFSET 1");
        //gets the first and last names through filtering with INNER to do exclusion
        //like a ven diagram would
        runQuery(
            7,
            "Retrieve the first and last names of individuals who appear in "
            "both the Student and Faculty tables.",
            "SELECT DISTINCT s.StdFirstName AS FirstName, "
            "s.StdLastName AS LastName "
            "FROM Student7 s "
            "INNER JOIN Faculty7 f "
            "ON s.StdFirstName = f.FacFirstName "
            "AND s.StdLastName = f.FacLastName");
        // displays a bunch of student info, does alright
        runQuery(
            8,
            "Retrieve the student number (StdNo), first and last names, and "
            "the number of selected courses from the Student and Enrollment "
            "tables.",
            "SELECT s.StdNo, s.StdFirstName, s.StdLastName, "
            "COUNT(DISTINCT e.OfferNo) AS SelectedCourses "
            "FROM Student7 s "
            "LEFT JOIN Enrollment7 e ON s.StdNo = e.StdNo "
            "GROUP BY s.StdNo, s.StdFirstName, s.StdLastName "
            "ORDER BY s.StdNo");
        //this will get the faculty of the highest, uses 3 to limit to top higest
        //this is pretty useful to get ordering by using DESC (descending) to only get 
        //what Maria determines to be the highest values
        runQuery(
            9,
            "Retrieve the first and last names of professors, along with "
            "their salaries, for the top three highest-paid professors "
            "from the Faculty table.",
            "SELECT FacFirstName, FacLastName, FacSalary "
            "FROM Faculty7 "
            "ORDER BY FacSalary DESC "
            "LIMIT 3");
        //adds our junior info here, using the select student.
        //hey since you're reading this comment, thanks for grading this, and if you're the guy
        //i'm gonna send this too, hi and sorry for the yap comments
        std::cout
            << "\n10. Insert a junior CS student named ALICE SMITH from "
               "TOPEKA, KS, Zip 66610-1234, with student number "
               "888-88-8888 and a GPA of 3.85 into the Student table. "
               "Then display the updated table using SELECT * FROM Student.\n";

        // ON DUPLICATE KEY UPDATE makes the program safe to run again.
        // this is our safe update feature, pretty gnarly
        runUpdate(
            "INSERT INTO Student7 "
            "(StdNo, StdFirstName, StdLastName, StdCity, StdState, StdZip, "
            "StdMajor, StdClass, StdGPA) "
            "VALUES ('888-88-8888', 'ALICE', 'SMITH', 'TOPEKA', 'KS', "
            "'66610-1234', 'CS', 'JR', 3.85) "
            "ON DUPLICATE KEY UPDATE "
            "StdFirstName = VALUES(StdFirstName), "
            "StdLastName = VALUES(StdLastName), "
            "StdCity = VALUES(StdCity), "
            "StdState = VALUES(StdState), "
            "StdZip = VALUES(StdZip), "
            "StdMajor = VALUES(StdMajor), "
            "StdClass = VALUES(StdClass), "
            "StdGPA = VALUES(StdGPA)");
        //display the updates one
        runQuery(10, "Updated Student7 table:",
                 "SELECT * FROM Student7");

        //gets all the students who don't have enrollment
        runQuery(
            11,
            "Retrieve all student information from the Student table for "
            "students who do not have any enrollment records in the "
            "Enrollment table.",
            "SELECT s.* "
            "FROM Student7 s "
            "WHERE NOT EXISTS "
            "(SELECT 1 FROM Enrollment7 e WHERE e.StdNo = s.StdNo)");

        std::cout
            << "\n12. Student BOB NORBERT has moved to Overland Park, Kansas "
               "(KS). Update the StdCity and StdZip fields in the Student "
               "table to reflect this change, and then display the updated "
               "table using SELECT * FROM Student.\n";

        //catch if the user doesn't define the macro with the new zip, this is very
        //key for our maintainability to maintain this and the error code
        const std::string newZip = BOB_NEW_ZIP;
        if (newZip == "REPLACE_WITH_BOBS_NEW_ZIP") {
            throw std::runtime_error(
                "Before running Query 12, replace BOB_NEW_ZIP at the top "
                "of the source code with Bob Norbert's actual ZIP code. "
                "Overland Park has multiple ZIP codes.");
        }

        // The assignment gives the new city and state, but not the ZIP code.
        // The ZIP must be supplied rather than guessed.
        const std::string updateBob =
            "UPDATE Student7 "
            "SET StdCity = 'OVERLAND PARK', StdState = 'KS', StdZip = '" +
            newZip +
            "' WHERE StdFirstName = 'BOB' AND StdLastName = 'NORBERT'";

        runUpdate(updateBob);
        //display our updated values
        runQuery(12, "Updated Student7 table:",
                 "SELECT * FROM Student7");
        //return sucess!!
        std::cout << "\nAssignment 7 completed successfully.\n";
    }
};

int main() {
    //attempt to connect and then run all of our lovely SQL commands
    try {
        Assignment7 assignment;
        assignment.run();
    } catch (sql::SQLException& error) {
        //if there's an error, display it and refuse to run
        //then return 1
        std::cerr << "MariaDB error: " << error.what()
                  << "\nError code: " << error.getErrorCode()
                  << "\nSQL state: " << error.getSQLState() << '\n';
        return 1;
    } catch (const std::exception& error) {
        //otherwise, tehre's a program error so display that and return
        std::cerr << "Program error: " << error.what() << '\n';
        return 1;
    }
    //otherwise everything went without a hitch so return 0 and we're done
    return 0;
}
