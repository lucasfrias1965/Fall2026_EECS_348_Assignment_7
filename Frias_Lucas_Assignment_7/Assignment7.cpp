/*
 * <@
 * (KU//
 *  "
 *  ROCK CHALK 
 *  EECS 348 ASSIGNMENT 7
 *  By Lucas Frias
 *  Description: Runs SQL commands querying info on students.
 *  Inputs: N/A (the data from Assignment7SQLTables.zip is embedded below)
 *  Output: stdout of values and changes.
 *  Collaborators: Chat GPT 6.0 generating the initial file, nothing further.
 *    Claude (Opus 5.5, through Claude Code): corrected queries 3 and 5, embedded
 *    the five tables in this file, and moved the code to MySQL Connector/C++.
 *    Blocks Claude wrote or changed are marked "Claude:" in the comments.
 *  Author: Lucas Scott Frias (from GPT 6.0)
 *  Created 11/25/2026, revised 11/29/2026
 *
 * Compile on the cycle servers with:
 *   g++ Assignment7.cpp -o Assignment7 -lmysqlcppconn
 */

// Claude: MySQL Connector/C++ headers named in the assignment instructions

//like claude added at my request, we now will use the specified mysql header and connection
//requirements, these includes all map towards things we need
#include <mysql_driver.h>
#include <mysql_connection.h>
#include <cppconn/statement.h>
#include <cppconn/resultset.h>
#include <cppconn/resultset_metadata.h> // column names and counts for printing
#include <cppconn/exception.h>

//includes a bunch of utilized C++ stdlib libraries for runtime
#include <algorithm>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

//here i include my login, password, etc in a macro
//for runtime modularity. this makes it easier
//to change and modify, and was actually part
//of my initial prompt hehehe
#define DB_HOST "mysql.eecs.ku.edu"
#define DB_USER "348f26_l382f965"
#define DB_PASSWORD "gaumanp6rQxG"
#define DB_NAME "348f26_l382f965"

// Overland Park has multiple ZIP codes. Replace this placeholder with
// BOB NORBERT'S actual new ZIP code before running the program.

//here's the zip code input
#define BOB_NEW_ZIP "66214"


//claude now unceremoniously will recreate all the database files from scratch!!! yay!!!!
//this code is just monotonously copying Assignment7Tables.zip's contents into memory
//for execution when zhe grades this.

// Claude: the five supplied SQL scripts, embedded so no outside files are needed.
// Each script drops its old table, creates it again, and inserts the supplied
// rows. The only change from the zip is the 7 at the end of each table name.

// Claude: Student7 table definition and rows
const char* const STUDENT_SQL = R"SQL(
Drop TABLE IF EXISTS Student7;
CREATE TABLE Student7 (StdNo CHAR(11), StdFirstName VARCHAR(50), StdLastName VARCHAR(50), StdCity VARCHAR(50), StdState CHAR(2), StdZip CHAR(10), StdMajor CHAR(6), StdClass	CHAR(6), StdGPA	DECIMAL(3,2) DEFAULT 0,	PRIMARY KEY (StdNo));
INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('123-45-6789', 'HOMER', 'WELLS', 'SEATTLE', 'WA', 'IS', 'FR', 3.00, '98121-1111');
INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('124-56-7890', 'BOB', 'NORBERT', 'BOTHELL', 'WA', 'FIN', 'JR', 2.70, '98011-2121');
INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('234-56-7890', 'CANDY', 'KENDALL', 'TACOMA', 'WA', 'ACCT', 'JR', 3.50, '99042-3321');
INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('345-67-8901', 'WALLY', 'KENDALL', 'SEATTLE', 'WA', 'IS', 'SR', 2.80, '98123-1141');
INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('456-78-9012', 'JOE', 'ESTRADA', 'SEATTLE', 'WA', 'FIN', 'SR', 3.20, '98121-2333');
INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('567-89-0123', 'MARIAH', 'DODGE', 'SEATTLE', 'WA', 'IS', 'JR', 3.60, '98114-0021');
INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('678-90-1234', 'TESS', 'DODGE', 'REDMOND', 'WA', 'ACCT', 'SO', 3.30, '98116-2344');
INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('789-01-2345', 'ROBERTO', 'MORALES', 'SEATTLE', 'WA', 'FIN', 'JR', 2.50, '98121-2212');
INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('876-54-3210', 'CRISTOPHER', 'COLAN', 'SEATTLE', 'WA', 'IS', 'SR', 4.00, '98114-1332');
INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('890-12-3456', 'LUKE', 'BRAZZI', 'SEATTLE', 'WA', 'IS', 'SR', 2.20, '98116-0021');
INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdMajor, StdClass, StdGPA, StdZip) VALUES ('901-23-4567', 'WILLIAM', 'PILGRIM', 'BOTHELL', 'WA', 'IS', 'SO', 3.80, '98113-1885');
)SQL";

// Claude: Faculty7 table definition and rows
const char* const FACULTY_SQL = R"SQL(
Drop table if exists Faculty7;
CREATE TABLE Faculty7 (FacNo	CHAR(11), FacFirstName VARCHAR(30), FacLastName	VARCHAR(30), FacCity VARCHAR(30),FacState CHAR(2), FacDept CHAR(10), FacRank CHAR(4), FacSalary	DECIMAL(10,2), FacSupervisor CHAR(11), FacHireDate	DATE, FacZipCode CHAR(10), PRIMARY KEY (FacNo));
INSERT INTO Faculty7 (FacNo, FacFirstName, FacLastName, FacCity, FacState, FacDept, FacRank, FacSalary, FacSupervisor, FacHireDate, FacZipCode) VALUES ('543-21-0987', 'VICTORIA', 'EMMANUEL', 'BOTHELL', 'WA', 'MS','PROF', 120000.0, NULL, '2008-04-15', '98011-2242');
INSERT INTO Faculty7 (FacNo, FacFirstName, FacLastName, FacCity, FacState, FacDept, FacRank, FacSalary, FacSupervisor, FacHireDate, FacZipCode) VALUES ('765-43-2109', 'NICKI', 'MACON', 'BELLEVUE', 'WA', 'FIN', 'PROF', 65000.00, NULL, '2009-04-11', '98015-9945');
INSERT INTO Faculty7 (FacNo, FacFirstName, FacLastName, FacCity, FacState, FacDept, FacRank, FacSalary, FacSupervisor, FacHireDate, FacZipCode) VALUES ('654-32-1098', 'LEONARD', 'FIBON', 'SEATTLE', 'WA', 'MS', 'ASSC', 70000.00, '543-21-0987', '2006-05-01', '98121-0094');
INSERT INTO Faculty7 (FacNo, FacFirstName, FacLastName, FacCity, FacState, FacDept, FacRank, FacSalary, FacSupervisor, FacHireDate, FacZipCode) VALUES ('098-76-5432', 'LEONARD', 'VINCE', 'SEATTLE', 'WA', 'MS', 'ASST', 35000.00, '654-32-1098', '2007-04-10', '98111-9921');
INSERT INTO Faculty7 (FacNo, FacFirstName, FacLastName, FacCity, FacState, FacDept, FacRank, FacSalary, FacSupervisor, FacHireDate, FacZipCode) VALUES ('876-54-3210', 'CRISTOPHER', 'COLAN', 'SEATTLE', 'WA', 'MS', 'ASST', 40000.00, '654-32-1098', '2011-03-01', '98114-1332');
INSERT INTO Faculty7 (FacNo, FacFirstName, FacLastName, FacCity, FacState, FacDept, FacRank, FacSalary, FacSupervisor, FacHireDate, FacZipCode) VALUES ('987-65-4321', 'JULIA', 'MILLS', 'SEATTLE', 'WA', 'FIN', 'ASSC', 75000.00, '765-43-2109', '2012-03-15', '98114-9954');
)SQL";

// Claude: Course7 table definition and rows
const char* const COURSE_SQL = R"SQL(
Drop table if exists Course7;
CREATE TABLE Course7 (CourseNo CHAR(6), CrsDesc VARCHAR(50), CrsUnits INTEGER, PRIMARY KEY (CourseNo));
INSERT INTO Course7 (CourseNo, CrsDesc, CrsUnits) VALUES ('FIN300', 'FUNDAMENTALS OF FINANCE', 4);
INSERT INTO Course7 (CourseNo, CrsDesc, CrsUnits) VALUES ('FIN450', 'PRINCIPLES OF INVESTMENTS', 4);
INSERT INTO Course7 (CourseNo, CrsDesc, CrsUnits) VALUES ('FIN480', 'CORPORATE FINANCE', 4);
INSERT INTO Course7 (CourseNo, CrsDesc, CrsUnits) VALUES ('IS320', 'FUNDAMENTALS OF BUSINESS PROGRAMMING', 4);
INSERT INTO Course7 (CourseNo, CrsDesc, CrsUnits) VALUES ('IS460', 'SYSTEMS ANALYSIS', 4);
INSERT INTO Course7 (CourseNo, CrsDesc, CrsUnits) VALUES ('IS470', 'BUSINESS DATA COMMUNICATIONS', 4);
INSERT INTO Course7 (CourseNo, CrsDesc, CrsUnits) VALUES ('IS480', 'FUNDAMENTALS OF DATABASE MANAGEMENT', 4);
)SQL";

// Claude: Enrollment7 table definition and rows
const char* const ENROLLMENT_SQL = R"SQL(
Drop table if exists Enrollment7;
CREATE TABLE Enrollment7 (OfferNo INTEGER, StdNo CHAR(11), EnrGrade DECIMAL(3,2), PRIMARY KEY (OfferNo, StdNo));
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (1234, '123-45-6789', 3.30);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (1234, '234-56-7890', 3.50);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (1234, '345-67-8901', 3.20);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (1234, '456-78-9012', 3.10);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (1234, '567-89-0123', 3.80);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (1234, '678-90-1234', 3.40);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (4321, '123-45-6789', 3.50);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (4321, '124-56-7890', 3.20);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (4321, '789-01-2345', 3.50);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (4321, '876-54-3210', 3.10);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (4321, '890-12-3456', 3.40);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (4321, '901-23-4567', 3.10);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5555, '123-45-6789', 3.20);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5555, '124-56-7890', 2.70);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5678, '123-45-6789', 3.20);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5678, '234-56-7890', 2.80);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5678, '345-67-8901', 3.30);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5678, '456-78-9012', 3.40);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5678, '567-89-0123', 2.60);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5679, '123-45-6789', 2.00);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5679, '124-56-7890', 3.70);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5679, '678-90-1234', 3.30);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5679, '789-01-2345', 3.80);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5679, '890-12-3456', 2.90);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (5679, '901-23-4567', 3.10);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (6666, '234-56-7890', 3.10);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (6666, '567-89-0123', 3.60);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (7777, '876-54-3210', 3.40);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (7777, '890-12-3456', 3.70);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (7777, '901-23-4567', 3.40);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (9876, '124-56-7890', 3.50);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (9876, '234-56-7890', 3.20);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (9876, '345-67-8901', 3.20);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (9876, '456-78-9012', 3.40);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (9876, '567-89-0123', 2.60);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (9876, '678-90-1234', 3.30);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (9876, '901-23-4567', 4.00);
INSERT INTO Enrollment7 (OfferNO, StdNo, EnrGrade) VALUES (1111, '901-23-4567', 0.00);
)SQL";

// Claude: Offering7 table definition and rows
const char* const OFFERING_SQL = R"SQL(
Drop table if exists Offering7;
CREATE TABLE Offering7 (OfferNo INTEGER, CourseNo CHAR(6), OffTerm CHAR(6), OffYear INTEGER, OffLocation VARCHAR(30), OffTime VARCHAR(10), FacNo CHAR(11), OffDays CHAR(6) DEFAULT 'MW', PRIMARY KEY (OfferNo));
INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (1111, 'IS320', 'SUMMER', 2020, 'BLM302', '10:30:00', NULL, 'MW');
INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (1234, 'IS320', 'FALL', 2019, 'BLM302', '10:30:00', '098-76-5432', 'MW');
INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (2222, 'IS460', 'SUMMER', 2019, 'BLM412', '13:30:00', NULL, 'TTH');
INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (3333, 'IS320', 'SPRING', 2020, 'BLM214', '08:30:00', '098-76-5432', 'MW');
INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (4321, 'IS320', 'FALL', 2019, 'BLM214', '15:30:00', '098-76-5432', 'TTH');
INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (4444, 'IS320', 'WINTER', 2020, 'BLM302', '15:30:00', '543-21-0987', 'TTH');
INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (5555, 'FIN300', 'WINTER', 2020, 'BLM207', '08:30:00', '765-43-2109', 'MW');
INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (5678, 'IS480', 'WINTER', 2020, 'BLM302', '10:30:00', '987-65-4321', 'MW');
INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (5679, 'IS480', 'SPRING', 2020, 'BLM412', '15:30:00', '876-54-3210', 'TTH');
INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (6666, 'FIN450', 'WINTER', 2020, 'BLM212', '10:30:00', '987-65-4321', 'TTH');
INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (7777, 'FIN480', 'SPRING', 2020, 'BLM305', '13:30:00', '765-43-2109', 'MW');
INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (8888, 'IS320', 'SUMMER', 2020, 'BLM405', '13:30:00', '654-32-1098', 'MW');
INSERT INTO Offering7 (OfferNo, CourseNo, OffTerm, OffYear, OffLocation, OffTime, FacNo, OffDays) VALUES (9876, 'IS460', 'SPRING', 2020, 'BLM307', '13:30:00', '654-32-1098', 'TTH');
)SQL";

class Assignment7 {
    //assignment7 class, the basic driver class for the assignment.
    //this acts as a facade for our entire assignment, 
    //and controls SQL and the memory that we have. 

private:
    sql::Driver* driver; //makes the main sql driver
    std::unique_ptr<sql::Connection> connection; //make a pointer for our connection


    //previous chatgpt took each command and ran it from the SQL file
    //here, we just do the same thing but with our
    //SQL statement which already exists, no weird processing necessary!!

    // Execute each semicolon-terminated statement in an embedded SQL script.
    // Claude: takes the script text itself instead of a file to read

    //basically, takes a table and the loooong SQL string and returns a table
    //which exists within our connection to the mysql server
    //running on ku's servers.

    void createAndLoadTable(const std::string& script,
                            const std::string& tableName) {
        //put the script in a stream so it can be split at each semicolon
        std::stringstream statements(script);
        //we send this to connections 
        std::string statementText;
        
        //create a unique pointer to the staetment from our connection
        std::unique_ptr<sql::Statement> statement(
            connection->createStatement());

        //while we can still get a line where the statement doesn't terminate by ;
        while (std::getline(statements, statementText, ';')) {
            // remove all of those blank statements
            
            //if the string is all whitespace, just continue
            if (statementText.find_first_not_of(" \t\r\n") ==
                std::string::npos) {
                //npos is basically the null term \0, and first not of checks every char within thestr. 
                continue;
            }
            //if the statement isn't empty, execute it
            statement->execute(statementText);
        }

        //give some feedback for our poor user
        std::cout << "Created and loaded " << tableName << "7.\n";
    }

    //print result, given a result set from our sql command
    //show it to the world.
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
            //make a row vector string, and then keep pushing back values for our info and data
            std::vector<std::string> row;
            for (unsigned int column = 1; column <= columnCount; column++) {
                row.push_back(rows->isNull(column)
                        ? std::string("NULL")
                        : std::string(rows->getString(column).c_str()));

                widths[column - 1] =
                    std::max(widths[column - 1], row.back().length());
            }
            //push back tdata into the row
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

    // runs a query, while displaying information about it that
    //would make doctor j very very proud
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

    //runs an update, sets an element but does not actually do any displaying
    //pretty much just a mask for doing statement->executeUpdate() for our
    //given connection
    void runUpdate(const std::string& sqlText) {
        //make a unique pointer, and then execute that statement
        std::unique_ptr<sql::Statement> statement(
            connection->createStatement());
        //execute that statement on an UPDATE, this doesn't return rows.
        statement->executeUpdate(sqlText);
    }

public:
    //this is our init method basically just getting everything set up
    Assignment7() : driver(nullptr) {
        //this is the arity of when we don't have an init parameter
        driver = get_driver_instance(); // Claude: MySQL driver
        
        // Claude: log in to the server over TCP, then select our database
        connection.reset(driver->connect("tcp://" DB_HOST ":3306",
                                         DB_USER, DB_PASSWORD));
        connection->setSchema(DB_NAME);
        //save each change as soon as its statement runs
        connection->setAutoCommit(true);
    }

    void run() {
        //run, the main loop
        std::cout << "Connected to MySQL.\n\n";
        std::cout << "Creating and loading the five Assignment 7 tables...\n";

        // Claude: run each embedded script to drop, create, and fill its table
        //just create and load the tables
        createAndLoadTable(STUDENT_SQL, "Student");
        createAndLoadTable(FACULTY_SQL, "Faculty");
        createAndLoadTable(COURSE_SQL, "Course");
        createAndLoadTable(ENROLLMENT_SQL, "Enrollment");
        createAndLoadTable(OFFERING_SQL, "Offering");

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
        //this is just a simple selector (Claude: restored the space before FROM)
        runQuery(
            3,
            "List the first and last names of all professors from the Faculty "
            "table who have been employed for more than 15 years as of 2025, "
            "including those hired in 2010 or earlier.",
            "SELECT FacFirstName, FacLastName "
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
        //Claude: uses LIKE because zips are stored as ZIP+4 (e.g. 98114-1332)
        runQuery(
            5,
            "List the first and last names of all professors from the Faculty "
            "table who live in Zip code 98114.",
            "SELECT FacFirstName, FacLastName "
            "FROM Faculty7 "
            "WHERE FacZipCode LIKE '98114%'");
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
        std::cerr << "MySQL error: " << error.what()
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
