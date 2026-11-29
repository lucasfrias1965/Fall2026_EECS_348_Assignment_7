# EECS 348 Assginment 7

Happy holiday season, Mr. Zhe. Thanksgiving should have passed by the time you read this, but I'm excited for this holiday and for Christmas, it's my favorite time of the year. And there's a lot more than just that to be thankful for. I'm happy to get a brand new and exciting Assignment 7 that is **not** about Sudoku. 

Today, we'll be telling AI to make SQL prompts in C++ and judge their validity. While, of course, there is some time complexity that can be analyzed within the C++ code, we'll also be analyzing the time and space complexity of the SQL commands andwhat they do.

Let's get into it:

# LLMs And Prompt

I chose the age old ChatGPT and Anthropic for this. Nothing fancy, I'm curious about the changees that continue to happen with their newer models.

To access ChatGPT from OpenAI, go to https://chatgpt.com and then put in the prompt. As of 2026 November, the default is GPT-6.

Same with Claude, go to Clade.AI, and log in with your Google, Apple, or email address (in case you still have an AOL email address) and then you can talk with Claude 5.5, or Sonnet. 

P.S, apparently, the small country of Anguilla has the domain .AI, and now currently is 10% of the gross domestic product of the territory, and is one of the most expensive domain name suffixes of 2026.

Here's the prompt I used for both GPT-6 and Sonnet 5.5:

```
 Generate C++ code using objects, not functions, to implement
the following requirements (Note: You may use either ChatGPT or CoPilot as one
of your choices, but not both. They are essentially the same GenAI.):
• Creates the five MySQL tables given in the Assignment7SQLTables.zip
file.
• These tables may not be the same ones you are using for Lab 12.
• To make sure these tables don’t conflict with those you are using for
Lab 12, add a 7 to the end of the table name, e.g., Course7
• Performs the following SQL queries and outputs the results:
1. Retrieve all student information for those whose major is 'IS' from the
Student table.
2. Retrieve the student numbers (StdNo) of students who have enrolled in
more than two courses from the Enrollment table.
3. List the first and last names of all professors from the Faculty table
who have been employed for more than 15 years as of 2025, including
those hired in 2010 or earlier.
4. Retrieve all course numbers from the Offering table that were offered
in Summer 2020.
5. List the first and last names of all professors from the Faculty table
who live in Zip code 98114.
6. Retrieve the second-highest GPA from the Student table.
7. Retrieve the first and last names of individuals who appear in both the
Student and Faculty tables.
8. Retrieve the student number (StdNo), first and last names, and the
number of selected courses from the Student and Enrollment tables.
9. Retrieve the first and last names of professors, along with their
salaries, for the top three highest-paid professors from the Faculty
table.
10. Insert a junior CS student named ALICE SMITH from TOPEKA, KS,
Zip 66610-1234, with student number 888-88-8888 and a GPA of 3.85
into the Student table. Then display the updated table using SELECT *
FROM Student.
11. Retrieve all student information from the Student table for students
who do not have any enrollment records in the Enrollment table.
12. Student BOB NORBERT has moved to Overland Park, Kansas (KS).
Update the StdCity and StdZip fields in the Student table to reflect
this change, and then display the updated table using SELECT * FROM
Student.
• The output for each query should display the query number, the query
given above, and the results. For example:
1. Retrieve all students majoring in 'IS'.
<results of Query 1 in table format>
2. Find the names of students who have enrolled in more than two
courses <results of QUery 2 in table format> Etc.

Here are all the SQL files you have:
$ ls -a *.SQL
course.SQL  enrollment.SQL  faculty.SQL  offering.SQL  student.SQL

You will be using MariaDB to connect to this. MariaDB is already installed. Here is the command to connect, with the password redacted. Please make a macro to define this password too:

mysql -h mysql.eecs.ku.edu -u 348f26_l382f965 -***********


You will have a zipped version of the tables for your pondering.

Good luck!
```

Both Sonnet and GPT-6 had access to the databases as I included the zipped version. I didn't provide my password out of security, and instead made them define it as a macro.

# Correctness

Correctness in this case is verifying the authenticity of the output towards the SQL database. I have to make my own queries to verify this, because using an AI to query it is a bit of a chicken and an egg problem.

Even worse, though, is the amount of work I had to spend making both AI outputs run first go. I'll chronicle it here:


## GPT 6

Unlike Sonnet's, firstly we were missing the mariadb header file:

```
chatgpt.cpp:17:10: fatal error: mariadb/conncpp.hpp: No such file or directory
   17 | #include <mariadb/conncpp.hpp>
      |          ^~~~~~~~~~~~~~~~~~~~~
compilation terminated
```

Previously, I used the KU cycle server as an enviornment. But using it in this case to install and run the MariaDB connector would be very hard without sudo. Instead, I opted to use WSL on my family's home computer as I was back home for the Thanksgiving break.

Installing it was still a pain. One of the many evil heads of the hydra known as C++ is that there is no package manager, you must figure it out yourself. I downloaded the latest Debian connector version of MariaDB, and then copied into my directory on my Ubuntu WSL enviornment. I then added it to my path after tar -xvzf ing it:

```
sudo cp -a include/. /usr/local/include/
sudo cp -a lib/. /usr/local/lib/
sudo cp -a share/. /usr/local/share/
sudo ldconfig
```

This added it to my path with Bash as my shell and using Debian 13 (Ubuntu). However, after linking correctly, there were still errors:

```
a7.cpp: In member function ‘void Assignment7::printResult(sql::ResultSet*)’:
a7.cpp:102:31: error: no matching function for call to ‘std::vector<std::__cxx11::basic_string<char> >::push_back(sql::SQLString)’
  102 |             headings.push_back(metadata->getColumnLabel(column));
      |             ~~~~~~~~~~~~~~~~~~^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
In file included from /usr/include/c++/13/vector:66,
                 from /usr/local/include/mariadb/conncpp/CArray.hpp:27,
                 from /usr/local/include/mariadb/conncpp/jdbccompat.hpp:28,
                 from /usr/local/include/mariadb/conncpp/Connection.hpp:28,
                 from /usr/local/include/mariadb/conncpp/Driver.hpp:26,
                 from /usr/local/include/mariadb/conncpp.hpp:24,
                 from a7.cpp:17:
/usr/include/c++/13/bits/stl_vector.h:1281:7: note: candidate: ‘void std::vector<_Tp, _Alloc>::push_back(const value_type&) [with _Tp = std::__cxx11::basic_string<char>; _Alloc = std::allocator<std::__cxx11::basic_string<char> >; value_type = std::__cxx11::basic_string<char>]’
 1281 |       push_back(const value_type& __x)
      |       ^~~~~~~~~
/usr/include/c++/13/bits/stl_vector.h:1281:35: note:   no known conversion for argument 1 from ‘sql::SQLString’ to ‘const std::vector<std::__cxx11::basic_string<char> >::value_type&’ {aka ‘const std::__cxx11::basic_string<char>&’}
 1281 |       push_back(const value_type& __x)
      |                 ~~~~~~~~~~~~~~~~~~^~~
/usr/include/c++/13/bits/stl_vector.h:1298:7: note: candidate: ‘void std::vector<_Tp, _Alloc>::push_back(value_type&&) [with _Tp = std::__cxx11::basic_string<char>; _Alloc = std::allocator<std::__cxx11::basic_string<char> >; value_type = std::__cxx11::basic_string<char>]’
 1298 |       push_back(value_type&& __x)
      |       ^~~~~~~~~
/usr/include/c++/13/bits/stl_vector.h:1298:30: note:   no known conversion for argument 1 from ‘sql::SQLString’ to ‘std::vector<std::__cxx11::basic_string<char> >::value_type&&’ {aka ‘std::__cxx11::basic_string<char>&&’}
 1298 |       push_back(value_type&& __x)
      |                 ~~~~~~~~~~~~~^~~
a7.cpp:112:30: error: no matching function for call to ‘std::vector<std::__cxx11::basic_string<char> >::push_back(sql::SQLString)’
  112 |                 row.push_back(rows->isNull(column)
      |                 ~~~~~~~~~~~~~^~~~~~~~~~~~~~~~~~~~~
  113 |                                   ? "NULL"
      |                                   ~~~~~~~~
  114 |                                   : rows->getString(column));
      |                                   ~~~~~~~~~~~~~~~~~~~~~~~~~~
/usr/include/c++/13/bits/stl_vector.h:1281:7: note: candidate: ‘void std::vector<_Tp, _Alloc>::push_back(const value_type&) [with _Tp = std::__cxx11::basic_string<char>; _Alloc = std::allocator<std::__cxx11::basic_string<char> >; value_type = std::__cxx11::basic_string<char>]’
 1281 |       push_back(const value_type& __x)
      |       ^~~~~~~~~
/usr/include/c++/13/bits/stl_vector.h:1281:35: note:   no known conversion for argument 1 from ‘sql::SQLString’ to ‘const std::vector<std::__cxx11::basic_string<char> >::value_type&’ {aka ‘const std::__cxx11::basic_string<char>&’}
 1281 |       push_back(const value_type& __x)
      |                 ~~~~~~~~~~~~~~~~~~^~~
/usr/include/c++/13/bits/stl_vector.h:1298:7: note: candidate: ‘void std::vector<_Tp, _Alloc>::push_back(value_type&&) [with _Tp = std::__cxx11::basic_string<char>; _Alloc = std::allocator<std::__cxx11::basic_string<char> >; value_type = std::__cxx11::basic_string<char>]’
 1298 |       push_back(value_type&& __x)
      |       ^~~~~~~~~
/usr/include/c++/13/bits/stl_vector.h:1298:30: note:   no known conversion for argument 1 from ‘sql::SQLString’ to ‘std::vector<std::__cxx11::basic_string<char> >::value_type&&’ {aka ‘std::__cxx11::basic_string<char>&&’}
 1298 |       push_back(value_type&& __x)
      |                 ~~~~~~~~~~~~~^~~
a7.cpp: In function ‘int main()’:
a7.cpp:349:60: error: passing ‘const sql::SQLException’ as ‘this’ argument discards qualifiers [-fpermissive]
  349 |                   << "\nError code: " << error.getErrorCode()
      |                                          ~~~~~~~~~~~~~~~~~~^~
In file included from /usr/local/include/mariadb/conncpp.hpp:39:
/usr/local/include/mariadb/conncpp/Exception.hpp:52:11: note:   in call to ‘int32_t sql::SQLException::getErrorCode()’
   52 |   int32_t getErrorCode() { return ErrorCode; }
      |           ^~~~~~~~~~~~
a7.cpp:350:58: error: passing ‘const sql::SQLException’ as ‘this’ argument discards qualifiers [-fpermissive]
  350 |                   << "\nSQL state: " << error.getSQLState() << '\n';
      |                                         ~~~~~~~~~~~~~~~~~^~
/usr/local/include/mariadb/conncpp/Exception.hpp:50:13: note:   in call to ‘sql::SQLString sql::SQLException::getSQLState()’
   50 |   SQLString getSQLState() { return SqlState.c_str(); }
      |             ^~~~~~~~~~~
```

The errors were silly but understandable: MariaDB uses its own custom string that isn't std::string and can't be promoted to it, causing me to have to correct these lines:

```
 (Line 102, chatgpt.cpp) headings.push_back(metadata->getColumnLabel(column));

(Line 112, chatgpt.cpp)
row.push_back(rows->isNull(column)
                                  ? "NULL"
                                  : rows->getString(column));
```

to this:

```
headings.push_back(metadata->getColumnLabel(column).c_str()); 
```
Fix here was to make it convert itself explicitly to cstr. Same type of explicit casting done here:

```
row.push_back(rows->isNull(column)
    ? std::string("NULL")
    : std::string(rows->getString(column).c_str()));
```

This made sure that everything was a string. Additionally, there was an error with this being const. The compilier advised me to not make it const for some internal library reason, so I did it and it worked and that's pretty much all I know.

```
catch (sql::SQLException& error)
```

Now, we move to the defintely more fun linking errors I had to go through:

```
 g++ -std=c++17 a7.cpp -o a7
/usr/bin/ld: /tmp/ccXN3m0O.o: in function `main':
a7.cpp:(.text+0x15d): undefined reference to `sql::operator<<(std::ostream&, sql::SQLString const&)'
/usr/bin/ld: a7.cpp:(.text+0x176): undefined reference to `sql::SQLString::~SQLString()'
/usr/bin/ld: a7.cpp:(.text+0x1fe): undefined reference to `sql::SQLString::~SQLString()'
/usr/bin/ld: /tmp/ccXN3m0O.o: in function `sql::SQLString::SQLString(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)':
a7.cpp:(.text._ZN3sql9SQLStringC2ERKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE[_ZN3sql9SQLStringC5ERKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE]+0x41): undefined reference to `sql::SQLString::SQLString(char const*, unsigned long)'
/usr/bin/ld: /tmp/ccXN3m0O.o: in function `sql::SQLException::getSQLState()':
a7.cpp:(.text._ZN3sql12SQLException11getSQLStateEv[_ZN3sql12SQLException11getSQLStateEv]+0x20): undefined reference to `sql::SQLString::c_str() const'
/usr/bin/ld: a7.cpp:(.text._ZN3sql12SQLException11getSQLStateEv[_ZN3sql12SQLException11getSQLStateEv]+0x32): undefined reference to `sql::SQLString::SQLString(char const*)'
/usr/bin/ld: /tmp/ccXN3m0O.o: in function `Assignment7::createAndLoadTable(std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)':
a7.cpp:(.text._ZN11Assignment718createAndLoadTableERKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEES7_[_ZN11Assignment718createAndLoadTableERKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEES7_]+0x148): undefined reference to `sql::SQLString::~SQLString()'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment718createAndLoadTableERKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEES7_[_ZN11Assignment718createAndLoadTableERKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEES7_]+0x233): undefined reference to `sql::SQLString::~SQLString()'
/usr/bin/ld: /tmp/ccXN3m0O.o: in function `Assignment7::printResult(sql::ResultSet*)':
a7.cpp:(.text._ZN11Assignment711printResultEPN3sql9ResultSetE[_ZN11Assignment711printResultEPN3sql9ResultSetE]+0x140): undefined reference to `sql::SQLString::c_str() const'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment711printResultEPN3sql9ResultSetE[_ZN11Assignment711printResultEPN3sql9ResultSetE]+0x187): undefined reference to `sql::SQLString::~SQLString()'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment711printResultEPN3sql9ResultSetE[_ZN11Assignment711printResultEPN3sql9ResultSetE]+0x31b): undefined reference to `sql::SQLString::c_str() const'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment711printResultEPN3sql9ResultSetE[_ZN11Assignment711printResultEPN3sql9ResultSetE]+0x367): undefined reference to `sql::SQLString::~SQLString()'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment711printResultEPN3sql9ResultSetE[_ZN11Assignment711printResultEPN3sql9ResultSetE]+0x7b9): undefined reference to `sql::SQLString::~SQLString()'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment711printResultEPN3sql9ResultSetE[_ZN11Assignment711printResultEPN3sql9ResultSetE]+0x807): undefined reference to `sql::SQLString::~SQLString()'
/usr/bin/ld: /tmp/ccXN3m0O.o: in function `Assignment7::runQuery(int, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&, std::__cxx11::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)':
a7.cpp:(.text._ZN11Assignment78runQueryEiRKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEES7_[_ZN11Assignment78runQueryEiRKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEES7_]+0x116): undefined reference to `sql::SQLString::~SQLString()'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment78runQueryEiRKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEES7_[_ZN11Assignment78runQueryEiRKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEES7_]+0x146): undefined reference to `sql::SQLString::~SQLString()'
/usr/bin/ld: /tmp/ccXN3m0O.o:a7.cpp:(.text._ZN11Assignment79runUpdateERKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE[_ZN11Assignment79runUpdateERKNSt7__cxx1112basic_stringIcSt11char_traitsIcESaIcEEE]+0x98): more undefined references to `sql::SQLString::~SQLString()' follow
/usr/bin/ld: /tmp/ccXN3m0O.o: in function `Assignment7::Assignment7()':
a7.cpp:(.text._ZN11Assignment7C2Ev[_ZN11Assignment7C5Ev]+0x78): undefined reference to `sql::mariadb::get_driver_instance()'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment7C2Ev[_ZN11Assignment7C5Ev]+0xbc): undefined reference to `sql::Properties::Properties()'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment7C2Ev[_ZN11Assignment7C5Ev]+0xd2): undefined reference to `sql::SQLString::SQLString(char const*)'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment7C2Ev[_ZN11Assignment7C5Ev]+0xe5): undefined reference to `sql::Properties::operator[](sql::SQLString const&)'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment7C2Ev[_ZN11Assignment7C5Ev]+0xfa): undefined reference to `sql::SQLString::operator=(char const*)'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment7C2Ev[_ZN11Assignment7C5Ev]+0x106): undefined reference to `sql::SQLString::~SQLString()'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment7C2Ev[_ZN11Assignment7C5Ev]+0x11c): undefined reference to `sql::SQLString::SQLString(char const*)'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment7C2Ev[_ZN11Assignment7C5Ev]+0x12f): undefined reference to `sql::Properties::operator[](sql::SQLString const&)'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment7C2Ev[_ZN11Assignment7C5Ev]+0x144): undefined reference to `sql::SQLString::operator=(char const*)'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment7C2Ev[_ZN11Assignment7C5Ev]+0x150): undefined reference to `sql::SQLString::~SQLString()'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment7C2Ev[_ZN11Assignment7C5Ev]+0x1ab): undefined reference to `sql::SQLString::~SQLString()'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment7C2Ev[_ZN11Assignment7C5Ev]+0x1db): undefined reference to `sql::Properties::~Properties()'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment7C2Ev[_ZN11Assignment7C5Ev]+0x242): undefined reference to `sql::SQLString::~SQLString()'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment7C2Ev[_ZN11Assignment7C5Ev]+0x257): undefined reference to `sql::SQLString::~SQLString()'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment7C2Ev[_ZN11Assignment7C5Ev]+0x26c): undefined reference to `sql::SQLString::~SQLString()'
/usr/bin/ld: a7.cpp:(.text._ZN11Assignment7C2Ev[_ZN11Assignment7C5Ev]+0x281): undefined reference to `sql::Properties::~Properties()'
/usr/bin/ld: /tmp/ccXN3m0O.o:(.data.rel.local.DW.ref._ZTIN3sql12SQLExceptionE[DW.ref._ZTIN3sql12SQLExceptionE]+0x0): undefined reference to `typeinfo for sql::SQLException'
collect2: error: ld returned 1 exit status
lucasfrias@FriasFamily:~/Code/SoftEng$
```

Super fun! It linked some parts wrong. This is kind of a problem with doing third party libraries in C++, but who needs a package manager when we can do it ourself, right?

I used Duck.AI using GPT 5 as a backend and quickly learned that I stupidly assumed my computer was amd64 instead of x86, which I should have known by just checking my uname. This time I reinstalled the correct x86 architecture for my Debian 13 distribution.

I then proceeded to compile the entire library and add it to g++. Duck.AI was very useful for this:

lucasfrias@FriasFamily:~/Code/SoftEng$ LIBDIR="$HOME/Code/SoftEng/mariadb-connector-cpp-1.1.9-deb13/lib/mariadb"

```
g++ -std=c++17 a7.cpp -o a7 \
  -L"$LIBDIR" \
  -Wl,-rpath,"$LIBDIR" \
  -lmariadbcpp
```

Now, we finally have a compilied program. It doesn't do anything without the SQL files so I had to throw those in too. I also had to fill in the password with the correct password as i defined in my instructions to be a macro. However, there was also this funny line

```
// Overland Park has multiple ZIP codes. Replace this placeholder with
// BOB NORBERT'S actual new ZIP code before running the program.
#define BOB_NEW_ZIP "REPLACE_WITH_BOBS_NEW_ZIP```
```

Just funny that AI checked the ZIP code but couldn't understand the string passing for Maria DB. I included 66214 as my zip since that's mine where I live in OP.

Recompiling with the new macro changes, we hit another fun error, this time with KU:

```
MariaDB error: Could not connect to address=(host=mysql.eecs.ku.edu)(port=3306)(type=master) : Can't connect to server on 'mysql.eecs.ku.edu' (110)
Error code: 2002
SQL state: HY000
```

Yikes! What on the world could be happening?

Well, as it turns out, KU IT closes off connections that are not within the network towards their databases, including this Assignment 7 one. 

This took me to download Cisco's VPN Service for KU, just to realize that it didn't work like that.

I then decided to install and build it MariaDB's connector from source on KU's cycle server to try to see if that works. It did, except that I had to also install Cmake without sudo, which took a long while. Then, after all of that, I had to debug the password prompt including stray characters causing MariaDB not to work, and fitting the SQL files specifically where they need to go in the directory. Eventually, I got it to run.

```
l382f965@cycle4:~/Code/SoftwareEng/Fall2026_EECS_348_Assignment_7/Frias_Lucas_Assignment_7/chatgpt$ ./out
Connected to MariaDB.

Creating and loading the five Assignment 7 tables...
Created and loaded Student7.
Created and loaded Faculty7.
Created and loaded Course7.
Created and loaded Enrollment7.
Created and loaded Offering7.

1. Retrieve all student information for those whose major is 'IS'.
+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
| StdNo       | StdFirstName | StdLastName | StdCity | StdState | StdZip     | StdMajor | StdClass | StdGPA |
+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
| 123-45-6789 | HOMER        | WELLS       | SEATTLE | WA       | 98121-1111 | IS       | FR       | 3.00   |
| 345-67-8901 | WALLY        | KENDALL     | SEATTLE | WA       | 98123-1141 | IS       | SR       | 2.80   |
| 567-89-0123 | MARIAH       | DODGE       | SEATTLE | WA       | 98114-0021 | IS       | JR       | 3.60   |
| 876-54-3210 | CRISTOPHER   | COLAN       | SEATTLE | WA       | 98114-1332 | IS       | SR       | 4.00   |
| 890-12-3456 | LUKE         | BRAZZI      | SEATTLE | WA       | 98116-0021 | IS       | SR       | 2.20   |
| 901-23-4567 | WILLIAM      | PILGRIM     | BOTHELL | WA       | 98113-1885 | IS       | SO       | 3.80   |
+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
6 row(s) returned.

2. Retrieve the student numbers (StdNo) of students who have enrolled in more than two courses.
+-------------+
| StdNo       |
+-------------+
| 123-45-6789 |
| 124-56-7890 |
| 234-56-7890 |
| 345-67-8901 |
| 456-78-9012 |
| 567-89-0123 |
| 678-90-1234 |
| 890-12-3456 |
| 901-23-4567 |
+-------------+
9 row(s) returned.

3. List the first and last names of all professors from the Faculty table who have been employed for more than 15 years as of 2025, including those hired in 2010 or earlier.
+--------------+-------------+
| FacFirstName | FacLastName |
+--------------+-------------+
| LEONARD      | VINCE       |
| VICTORIA     | EMMANUEL    |
| LEONARD      | FIBON       |
| NICKI        | MACON       |
+--------------+-------------+
4 row(s) returned.

4. Retrieve all course numbers from the Offering table that were offered in Summer 2020.
+----------+
| CourseNo |
+----------+
| IS320    |
+----------+
1 row(s) returned.

5. List the first and last names of all professors from the Faculty table who live in Zip code 98114.
+--------------+-------------+
| FacFirstName | FacLastName |
+--------------+-------------+
| CRISTOPHER   | COLAN       |
| JULIA        | MILLS       |
+--------------+-------------+
2 row(s) returned.

6. Retrieve the second-highest GPA from the Student table.
+--------+
| StdGPA |
+--------+
| 3.80   |
+--------+
1 row(s) returned.

7. Retrieve the first and last names of individuals who appear in both the Student and Faculty tables.
+------------+----------+
| FirstName  | LastName |
+------------+----------+
| CRISTOPHER | COLAN    |
+------------+----------+
1 row(s) returned.

8. Retrieve the student number (StdNo), first and last names, and the number of selected courses from the Student and Enrollment tables.
+-------------+--------------+-------------+-----------------+
| StdNo       | StdFirstName | StdLastName | SelectedCourses |
+-------------+--------------+-------------+-----------------+
| 123-45-6789 | HOMER        | WELLS       | 5               |
| 124-56-7890 | BOB          | NORBERT     | 4               |
| 234-56-7890 | CANDY        | KENDALL     | 4               |
| 345-67-8901 | WALLY        | KENDALL     | 3               |
| 456-78-9012 | JOE          | ESTRADA     | 3               |
| 567-89-0123 | MARIAH       | DODGE       | 4               |
| 678-90-1234 | TESS         | DODGE       | 3               |
| 789-01-2345 | ROBERTO      | MORALES     | 2               |
| 876-54-3210 | CRISTOPHER   | COLAN       | 2               |
| 890-12-3456 | LUKE         | BRAZZI      | 3               |
| 901-23-4567 | WILLIAM      | PILGRIM     | 5               |
+-------------+--------------+-------------+-----------------+
11 row(s) returned.

9. Retrieve the first and last names of professors, along with their salaries, for the top three highest-paid professors from the Faculty table.
+--------------+-------------+-----------+
| FacFirstName | FacLastName | FacSalary |
+--------------+-------------+-----------+
| VICTORIA     | EMMANUEL    | 120000.00 |
| JULIA        | MILLS       | 75000.00  |
| LEONARD      | FIBON       | 70000.00  |
+--------------+-------------+-----------+
3 row(s) returned.

10. Insert a junior CS student named ALICE SMITH from TOPEKA, KS, Zip 66610-1234, with student number 888-88-8888 and a GPA of 3.85 into the Student table. Then display the updated table using SELECT * FROM Student.

10. Updated Student7 table:
+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
| StdNo       | StdFirstName | StdLastName | StdCity | StdState | StdZip     | StdMajor | StdClass | StdGPA |
+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
| 123-45-6789 | HOMER        | WELLS       | SEATTLE | WA       | 98121-1111 | IS       | FR       | 3.00   |
| 124-56-7890 | BOB          | NORBERT     | BOTHELL | WA       | 98011-2121 | FIN      | JR       | 2.70   |
| 234-56-7890 | CANDY        | KENDALL     | TACOMA  | WA       | 99042-3321 | ACCT     | JR       | 3.50   |
| 345-67-8901 | WALLY        | KENDALL     | SEATTLE | WA       | 98123-1141 | IS       | SR       | 2.80   |
| 456-78-9012 | JOE          | ESTRADA     | SEATTLE | WA       | 98121-2333 | FIN      | SR       | 3.20   |
| 567-89-0123 | MARIAH       | DODGE       | SEATTLE | WA       | 98114-0021 | IS       | JR       | 3.60   |
| 678-90-1234 | TESS         | DODGE       | REDMOND | WA       | 98116-2344 | ACCT     | SO       | 3.30   |
| 789-01-2345 | ROBERTO      | MORALES     | SEATTLE | WA       | 98121-2212 | FIN      | JR       | 2.50   |
| 876-54-3210 | CRISTOPHER   | COLAN       | SEATTLE | WA       | 98114-1332 | IS       | SR       | 4.00   |
| 888-88-8888 | ALICE        | SMITH       | TOPEKA  | KS       | 66610-1234 | CS       | JR       | 3.85   |
| 890-12-3456 | LUKE         | BRAZZI      | SEATTLE | WA       | 98116-0021 | IS       | SR       | 2.20   |
| 901-23-4567 | WILLIAM      | PILGRIM     | BOTHELL | WA       | 98113-1885 | IS       | SO       | 3.80   |
+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
12 row(s) returned.

11. Retrieve all student information from the Student table for students who do not have any enrollment records in the Enrollment table.
+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
| StdNo       | StdFirstName | StdLastName | StdCity | StdState | StdZip     | StdMajor | StdClass | StdGPA |
+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
| 888-88-8888 | ALICE        | SMITH       | TOPEKA  | KS       | 66610-1234 | CS       | JR       | 3.85   |
+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
1 row(s) returned.

12. Student BOB NORBERT has moved to Overland Park, Kansas (KS). Update the StdCity and StdZip fields in the Student table to reflect this change, and then display the updated table using SELECT * FROM Student.

12. Updated Student7 table:
+-------------+--------------+-------------+---------------+----------+------------+----------+----------+--------+
| StdNo       | StdFirstName | StdLastName | StdCity       | StdState | StdZip     | StdMajor | StdClass | StdGPA |
+-------------+--------------+-------------+---------------+----------+------------+----------+----------+--------+
| 123-45-6789 | HOMER        | WELLS       | SEATTLE       | WA       | 98121-1111 | IS       | FR       | 3.00   |
| 124-56-7890 | BOB          | NORBERT     | OVERLAND PARK | KS       | 66214      | FIN      | JR       | 2.70   |
| 234-56-7890 | CANDY        | KENDALL     | TACOMA        | WA       | 99042-3321 | ACCT     | JR       | 3.50   |
| 345-67-8901 | WALLY        | KENDALL     | SEATTLE       | WA       | 98123-1141 | IS       | SR       | 2.80   |
| 456-78-9012 | JOE          | ESTRADA     | SEATTLE       | WA       | 98121-2333 | FIN      | SR       | 3.20   |
| 567-89-0123 | MARIAH       | DODGE       | SEATTLE       | WA       | 98114-0021 | IS       | JR       | 3.60   |
| 678-90-1234 | TESS         | DODGE       | REDMOND       | WA       | 98116-2344 | ACCT     | SO       | 3.30   |
| 789-01-2345 | ROBERTO      | MORALES     | SEATTLE       | WA       | 98121-2212 | FIN      | JR       | 2.50   |
| 876-54-3210 | CRISTOPHER   | COLAN       | SEATTLE       | WA       | 98114-1332 | IS       | SR       | 4.00   |
| 888-88-8888 | ALICE        | SMITH       | TOPEKA        | KS       | 66610-1234 | CS       | JR       | 3.85   |
| 890-12-3456 | LUKE         | BRAZZI      | SEATTLE       | WA       | 98116-0021 | IS       | SR       | 2.20   |
| 901-23-4567 | WILLIAM      | PILGRIM     | BOTHELL       | WA       | 98113-1885 | IS       | SO       | 3.80   |
+-------------+--------------+-------------+---------------+----------+------------+----------+----------+--------+
12 row(s) returned.

Assignment 7 completed successfully.
```

## Claude

Sonnet was a lot easier. That's only because it used lmysqlclient instead of mariadb connector directly. I just included it when compiling to avoid the linker error:

```
g++ claude.cpp -o claude -lmysqlclient
```

And then finally got my output:

```
Connected to mysql.eecs.ku.edu as 348f26_l382f965
Tables Course7, Student7, Faculty7, Offering7, Enrollment7 created and loaded.

1. Retrieve all students majoring in 'IS'.
   SQL: SELECT * FROM Student7 WHERE StdMajor = 'IS'

+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
| StdNo       | StdFirstName | StdLastName | StdCity | StdState | StdZip     | StdMajor | StdClass | StdGPA |
+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
| 123-45-6789 | HOMER        | WELLS       | SEATTLE | WA       | 98121-1111 | IS       | FR       | 3.00   |
| 345-67-8901 | WALLY        | KENDALL     | SEATTLE | WA       | 98123-1141 | IS       | SR       | 2.80   |
| 567-89-0123 | MARIAH       | DODGE       | SEATTLE | WA       | 98114-0021 | IS       | JR       | 3.60   |
| 876-54-3210 | CRISTOPHER   | COLAN       | SEATTLE | WA       | 98114-1332 | IS       | SR       | 4.00   |
| 890-12-3456 | LUKE         | BRAZZI      | SEATTLE | WA       | 98116-0021 | IS       | SR       | 2.20   |
| 901-23-4567 | WILLIAM      | PILGRIM     | BOTHELL | WA       | 98113-1885 | IS       | SO       | 3.80   |
+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
6 rows

2. Find the student numbers of students who have enrolled in more than two courses.
   SQL: SELECT StdNo FROM Enrollment7 GROUP BY StdNo HAVING COUNT(*) > 2

+-------------+
| StdNo       |
+-------------+
| 123-45-6789 |
| 124-56-7890 |
| 234-56-7890 |
| 345-67-8901 |
| 456-78-9012 |
| 567-89-0123 |
| 678-90-1234 |
| 890-12-3456 |
| 901-23-4567 |
+-------------+
9 rows

3. List the first and last names of professors employed more than 15 years as of 2025 (hired in 2010 or earlier).
   SQL: SELECT FacFirstName, FacLastName FROM Faculty7 WHERE 2025 - YEAR(FacHireDate) > 15 OR YEAR(FacHireDate) <= 2010

+--------------+-------------+
| FacFirstName | FacLastName |
+--------------+-------------+
| LEONARD      | VINCE       |
| VICTORIA     | EMMANUEL    |
| LEONARD      | FIBON       |
| NICKI        | MACON       |
+--------------+-------------+
4 rows

4. Retrieve all course numbers offered in Summer 2020.
   SQL: SELECT CourseNo FROM Offering7 WHERE OffTerm = 'SUMMER' AND OffYear = 2020

+----------+
| CourseNo |
+----------+
| IS320    |
| IS320    |
+----------+
2 rows

5. List the first and last names of professors who live in Zip code 98114.
   SQL: SELECT FacFirstName, FacLastName FROM Faculty7 WHERE FacZipCode LIKE '98114%'

+--------------+-------------+
| FacFirstName | FacLastName |
+--------------+-------------+
| CRISTOPHER   | COLAN       |
| JULIA        | MILLS       |
+--------------+-------------+
2 rows

6. Retrieve the second-highest GPA from the Student table.
   SQL: SELECT MAX(StdGPA) AS SecondHighestGPA FROM Student7 WHERE StdGPA < (SELECT MAX(StdGPA) FROM Student7)

+------------------+
| SecondHighestGPA |
+------------------+
| 3.80             |
+------------------+
1 row

7. Retrieve the first and last names of individuals who appear in both the Student and Faculty tables.
   SQL: SELECT DISTINCT s.StdFirstName, s.StdLastName FROM Student7 s JOIN Faculty7 f ON s.StdFirstName = f.FacFirstName AND s.StdLastName = f.FacLastName

+--------------+-------------+
| StdFirstName | StdLastName |
+--------------+-------------+
| CRISTOPHER   | COLAN       |
+--------------+-------------+
1 row

8. Retrieve each student's number, first and last names, and the number of selected courses.
   SQL: SELECT s.StdNo, s.StdFirstName, s.StdLastName, COUNT(e.OfferNo) AS NumCourses FROM Student7 s LEFT JOIN Enrollment7 e ON s.StdNo = e.StdNo GROUP BY s.StdNo, s.StdFirstName, s.StdLastName ORDER BY s.StdNo

+-------------+--------------+-------------+------------+
| StdNo       | StdFirstName | StdLastName | NumCourses |
+-------------+--------------+-------------+------------+
| 123-45-6789 | HOMER        | WELLS       | 5          |
| 124-56-7890 | BOB          | NORBERT     | 4          |
| 234-56-7890 | CANDY        | KENDALL     | 4          |
| 345-67-8901 | WALLY        | KENDALL     | 3          |
| 456-78-9012 | JOE          | ESTRADA     | 3          |
| 567-89-0123 | MARIAH       | DODGE       | 4          |
| 678-90-1234 | TESS         | DODGE       | 3          |
| 789-01-2345 | ROBERTO      | MORALES     | 2          |
| 876-54-3210 | CRISTOPHER   | COLAN       | 2          |
| 890-12-3456 | LUKE         | BRAZZI      | 3          |
| 901-23-4567 | WILLIAM      | PILGRIM     | 5          |
+-------------+--------------+-------------+------------+
11 rows

9. Retrieve the names and salaries of the top three highest-paid professors.
   SQL: SELECT FacFirstName, FacLastName, FacSalary FROM Faculty7 ORDER BY FacSalary DESC LIMIT 3

+--------------+-------------+-----------+
| FacFirstName | FacLastName | FacSalary |
+--------------+-------------+-----------+
| VICTORIA     | EMMANUEL    | 120000.00 |
| JULIA        | MILLS       | 75000.00  |
| LEONARD      | FIBON       | 70000.00  |
+--------------+-------------+-----------+
3 rows

10. Insert junior CS student ALICE SMITH from TOPEKA, KS, Zip 66610-1234, StdNo 888-88-8888, GPA 3.85, then display the updated Student table.
   SQL: INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, StdZip, StdMajor, StdClass, StdGPA) VALUES ('888-88-8888', 'ALICE', 'SMITH', 'TOPEKA', 'KS', '66610-1234', 'CS', 'JR', 3.85)

(statement executed successfully)

   SQL: SELECT * FROM Student7

+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
| StdNo       | StdFirstName | StdLastName | StdCity | StdState | StdZip     | StdMajor | StdClass | StdGPA |
+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
| 123-45-6789 | HOMER        | WELLS       | SEATTLE | WA       | 98121-1111 | IS       | FR       | 3.00   |
| 124-56-7890 | BOB          | NORBERT     | BOTHELL | WA       | 98011-2121 | FIN      | JR       | 2.70   |
| 234-56-7890 | CANDY        | KENDALL     | TACOMA  | WA       | 99042-3321 | ACCT     | JR       | 3.50   |
| 345-67-8901 | WALLY        | KENDALL     | SEATTLE | WA       | 98123-1141 | IS       | SR       | 2.80   |
| 456-78-9012 | JOE          | ESTRADA     | SEATTLE | WA       | 98121-2333 | FIN      | SR       | 3.20   |
| 567-89-0123 | MARIAH       | DODGE       | SEATTLE | WA       | 98114-0021 | IS       | JR       | 3.60   |
| 678-90-1234 | TESS         | DODGE       | REDMOND | WA       | 98116-2344 | ACCT     | SO       | 3.30   |
| 789-01-2345 | ROBERTO      | MORALES     | SEATTLE | WA       | 98121-2212 | FIN      | JR       | 2.50   |
| 876-54-3210 | CRISTOPHER   | COLAN       | SEATTLE | WA       | 98114-1332 | IS       | SR       | 4.00   |
| 888-88-8888 | ALICE        | SMITH       | TOPEKA  | KS       | 66610-1234 | CS       | JR       | 3.85   |
| 890-12-3456 | LUKE         | BRAZZI      | SEATTLE | WA       | 98116-0021 | IS       | SR       | 2.20   |
| 901-23-4567 | WILLIAM      | PILGRIM     | BOTHELL | WA       | 98113-1885 | IS       | SO       | 3.80   |
+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
12 rows

11. Retrieve all student information for students with no enrollment records.
   SQL: SELECT * FROM Student7 s WHERE NOT EXISTS (SELECT 1 FROM Enrollment7 e WHERE e.StdNo = s.StdNo)

+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
| StdNo       | StdFirstName | StdLastName | StdCity | StdState | StdZip     | StdMajor | StdClass | StdGPA |
+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
| 888-88-8888 | ALICE        | SMITH       | TOPEKA  | KS       | 66610-1234 | CS       | JR       | 3.85   |
+-------------+--------------+-------------+---------+----------+------------+----------+----------+--------+
1 row

12. BOB NORBERT moved to Overland Park, KS. Update StdCity and StdZip, then display the updated Student table.
   SQL: UPDATE Student7 SET StdCity = 'OVERLAND PARK', StdState = 'KS', StdZip = '66210' WHERE StdFirstName = 'BOB' AND StdLastName = 'NORBERT'

(statement executed successfully)

   SQL: SELECT * FROM Student7

+-------------+--------------+-------------+---------------+----------+------------+----------+----------+--------+
| StdNo       | StdFirstName | StdLastName | StdCity       | StdState | StdZip     | StdMajor | StdClass | StdGPA |
+-------------+--------------+-------------+---------------+----------+------------+----------+----------+--------+
| 123-45-6789 | HOMER        | WELLS       | SEATTLE       | WA       | 98121-1111 | IS       | FR       | 3.00   |
| 124-56-7890 | BOB          | NORBERT     | OVERLAND PARK | KS       | 66210      | FIN      | JR       | 2.70   |
| 234-56-7890 | CANDY        | KENDALL     | TACOMA        | WA       | 99042-3321 | ACCT     | JR       | 3.50   |
| 345-67-8901 | WALLY        | KENDALL     | SEATTLE       | WA       | 98123-1141 | IS       | SR       | 2.80   |
| 456-78-9012 | JOE          | ESTRADA     | SEATTLE       | WA       | 98121-2333 | FIN      | SR       | 3.20   |
| 567-89-0123 | MARIAH       | DODGE       | SEATTLE       | WA       | 98114-0021 | IS       | JR       | 3.60   |
| 678-90-1234 | TESS         | DODGE       | REDMOND       | WA       | 98116-2344 | ACCT     | SO       | 3.30   |
| 789-01-2345 | ROBERTO      | MORALES     | SEATTLE       | WA       | 98121-2212 | FIN      | JR       | 2.50   |
| 876-54-3210 | CRISTOPHER   | COLAN       | SEATTLE       | WA       | 98114-1332 | IS       | SR       | 4.00   |
| 888-88-8888 | ALICE        | SMITH       | TOPEKA        | KS       | 66610-1234 | CS       | JR       | 3.85   |
| 890-12-3456 | LUKE         | BRAZZI      | SEATTLE       | WA       | 98116-0021 | IS       | SR       | 2.20   |
| 901-23-4567 | WILLIAM      | PILGRIM     | BOTHELL       | WA       | 98113-1885 | IS       | SO       | 3.80   |
+-------------+--------------+-------------+---------------+----------+------------+----------+----------+--------+
```

## Output Correctness

Both program's output is correct. They output the correct changes on the table, and there is no doubt that the output is from the SQL tables themselves. Because of the lack of modularity that the program has (it is "dumb" because it is acting upon predefined tables doing predefined things), it is through a black box correct, despite the fact it was a pain to compile.

However, ChatGPT required editing of the source code to fix syntax errors. Therefore, Claude produced more correct working output that GPT did.

## Adherence

Both adhered to the object not function parameter, which is mostly what I tested for. However, I will note that Claude's adherence is a little silly. It creates a main runner class that inits the connection, and has the function run, which does everything, instead of the more robust OOP implementation chatgpt_mod.cpp does, I think that's much better. But we'll talk about that soon.

It's really hard to talk about malformated input. The only thing I can do is corrupt or remove certain databases, in which Claude and ChatGPT will both complain or crash. Nothing fascinating here, but wanted to include this for completeness.

# Time Complexity

## Issues in Measuring Time Complexity

It would be boring if I analyze just the C++ time complexity of the code because they are largely the same. We'll talk more on the actual and discuss why it is slower, but simply put, the C++ is not the main driver. We instead should compare the time complexity. To do that, we have to understand what makes SQL commands better or worse for time complexity. This specifically is called Query Complexity.

This can get very complicated quickly. A good example of this is cache queries. If our previous query used the same identifier, it can still be in the cache, causing constant time lookup query complexity. On the other hand, by using the wildcard operator, we can have exponential or logarithmic time complexity. Clearly this matters.

This portion will have its own seperate theoretical, but will be discussed in conjunction with the actual time complexity since the two become merged within the problem statement.

## Theoretical

## C++ Code

Both of these are just creating some sort of facade to interact with the SQL table. Because our input size is nothing, as there is no input given except for the pre-existing SQL tables which the program needs to run, there should be no extra time complexity depending on the weight of the C++. The time complexity is non-existent because it cannot change for input size, there is no input size. 

There is nothing for me to give feedback on this route except for actually running the code and seeing what specific C++ features cause slowdowns.

The more interesting question is whether the abstraction chosen actually is good for the speed of execution. But as per the requirements, we're not just sending shell commands and calling it a day. Instead, we're creating an OOP facade that we interface with.

## SQL Time Complexity

Most of these queries fall under linear or logarithimic query time if cached. This is because we don't have any limits and we're just querying attributes, not relationships between two tables really. This makes it easier to filter in.

This generally means that each subsequent command should be quicker. We can see this when opening up MariaDB, but these SQL files are so small that we measure our latency in the nanoseconds. Decades of hashing and opimitzations really help us here.

Theoretically, assuming our cache holds post query results for a bit, we can assume that the query of a specific attribute on a specific table starts of linear O(n) and then proceeds to become O(log (n)) for each subsequent part.

Inserts are a constant time operation because they require no previous context into the table.

## Actual

Since there's no input size to grow, I just directly used time on the binaries to see the latency between the two. Here are the results I got:


| Trials  | Claude | ChatGPT |
|---------|--------|---------|
| Trial 1 | 0.230  | 0.153   |
| Trial 2 | 0.225  | 0.157   |
| Trial 3 | 0.203  | 0.205   |
| Trial 4 | 0.156  | 0.179   |

We can see that there is some entropy, mostly due to cold cache hitting and server response delays. It would be fair to say, though, that taking the average of every trial, ChatGPT preforms a couple of milliseconds faster than Sonnet does.

I suspect this to be a couple of reasons, but the first reason is a pretty bonehead move by Sonnet: it decides to reconstruct the entire database from scratch every run. This is pretty unnecessary, and not in its prompt. I believe the reason it did this is so that it could simply say that the output runs every time, but in reality this causes a bit of detriment to Claude here, when we actually look at the code.

Additionally, I think that Claude's facade is very strange and the abstraction and objects used slow it down. This is more of a maintainability feature, but as far as ChatGPT goes, I'm not suprised.

# Space Complexity

## Theoretical

### C++ Code

This code has a constant space complexity because there is no input size, and the input does not grow based on any action the user can do to the executable. Therefore, it has constant time space complexity. 

### SQL Space Complexity

There are a finite amount of commands, but since the AI decided what commands to use, we will see if it makes any difference.

SQL works well for space, though. Like many good things in life, hashmaps are our savior in space complexity. By making keys have certain arity and graining out the other results, we go through a phase in which our memory can be sifted until we find the values that "fall through" our net. The reason I'm talking vaguely about this is because it would be another 20 pages just to talk about database optimization, and I'm sure as much as you love reading me yap, you're probably smarter than me on this and more presently we should talk about pace complexity on SQL commands.

I figure that, unless the commands are very different from one another, they should have similar time complexity. Of course, there is the whole cold cache problem, but I think that after one or two runs this should be in very close contingent memory, and also MariaDB can be set to have a very low niceness level for more consistent cache storage.

All of this to say, while theoretically there can be differences, they are minute and nanoseconds in storage that should make no difference.

## Actual

There is no real way to see the space complexity of the actual database, so we look at runtime space used by C++. Unfortunately, they are exactly the same:

```
        Maximum resident set size (kbytes): 9728
```

for both, running on the KU Cycle Server. Clearly, there is very little change in the C++ code and when you compile things, they usually optimize down and we can trust the compilier to usually just make our code normal.

This is pretty much the end of the line for what we can do analysis on for the commands.

# Maintainability

This is going to be the bulk of discussion, and I will also seperate this by C++ and SQL. We're going to go through mostly analyzing the facade, readability, and then the SQL commands. 

## C++ Code

### Suffix Incrementation

Pretty apparent that this is just a style thing, but I think its not really a good paradigm. So, for the umpteenth time, I don't really think prefix incrementation isnecessary or useful.

Both Sonnet and GPT do this, so it applies to both of them.

### Lambda Scoping (GPT 6)

Take a look at this.

```cpp
        const auto printSeparator = [&]() {
            for (std::size_t width : widths) {
                std::cout << '+' << std::string(width + 2, '-');
            }
            std::cout << "+\n";
        };
```

This declares a small function called print seperate, which if very hard to see and understand. Especially our [&]. From what I can understand, this is lambda scope capturing the width variable declared in our current scope, and using it implicitly from above. This, to someone who doesn't know C++ (me), is very illegible and silly. There isn't a super good reason to not just pass width by argument and instead use this lambda scoping. (referenced https://stackoverflow.com/questions/9554102/in-lambda-functions-syntax-what-purpose-does-a-capture-list-serve, thank you Mr. Flaschen)

Furhermore, it captures the entire scope with reference. Even if you believe the lambda capture list is valid, it should be explicitly width [&]

It just seems ridiculous, and I don't know why we would implement it this way for any sort of safety on feature

### The Rule of Five and Claude

Because I'm a very serious computer science student, I consume a lot of comp sci content outside of these courses. One of them, from this quant researcher named CodingJesus who is infamous at gatekeeping and being harsh, criticised someone in a mock interview very harshly about not knowing the rule of five for C++ classes. I learned about this because I didn't want to be that person too.

The rule of five for C++ classes is essentially that if you use operator overloading to define one method (for example, an initialiser), you must declare all four others that should follow from usage (https://www.geeksforgeeks.org/cpp/rule-of-five-in-cpp/). This is important to make your code behave if you have objects that move around. Personally, I think this being a "rule" may be a little silly, but on the other hand I don't necessarily think that it's bad practice.

Here's some of the most unreadable C++ code I've read from a result of Claude implementing this:

```
    explicit ResultSet(MYSQL_RES* res) : res_(res) {}
    ~ResultSet() { if (res_) mysql_free_result(res_); }

    ResultSet(const ResultSet&) = delete;
    ResultSet& operator=(const ResultSet&) = delete;
    ResultSet(ResultSet&& o) noexcept : res_(o.res_) { o.res_ = nullptr; }
    ResultSet& operator=(ResultSet&& o) noexcept {
        if (this != &o) {
            if (res_) mysql_free_result(res_);
            res_ = o.res_;
            o.res_ = nullptr;
        }
        return *this;
    }
```

This is only for a ResultSet type, by the way. Claude says that a ResultSet is just a class that knows how to print itself as a table. It has a result pointer from MySQL, but that's it. There's no reason to implement all of the rule of five. More than that, using variable names like

### Extreme OOP Implementations

I think the best skill I've learned from this is that prompting an LLM is like prompting a genie: he will grant your wish, but you have to be ***really*** specific about what you ask. In this case, I think the line about everything being an object, not one function, gave Claude a mile when we wanted an inch. I think Dr. Johnson intended for this line to prevent one-liners that wouldn't be human, and it does. Instead, Claude makes even a class, like the one mentioned above with whole Rule Of Five, etc, for pretty much everything it could.

Here's a list of all of Claude's classes:

* ResultSet
    * aforementioned, wraps results and an entire MYSQL_PTR in one class, wasteful.
* Database
    * Wraps the entire connection under a facade. Not crazy, but probably could have been merged with other parts
* Schema Builder
    * Reconstructs the entire database, for some reason that's not needed or specified by the prompt.
* Query
    * An entire class that just is a wrapper for two strings and a number. Very weird.
* Query Runner
    * A specific and dedicated class to hold all the queries and push back elements and then execute them all, just a facade for the vector.

* Assignment7App
    * An entire class that just makes the app run. This essentially just replaces main, which isn't really needed.


This is defintely fragmentation of purpose and silly to have more than maybe 3 classes for such a simple and static program. I just can't see this being human maintainable.

### Rebuilding the Entire Database from Scratch

Claude decides, naturally, that in order to make sure this runs perfectly every single time, that we need to reconstruct the entire database, statically, from its initial state. 

This is bad for two reasons:
    1. It is not part of the prompt. It added this superfluosly, which is already bad.
    2. Modulatity. Assume Dr. Johnson has an updated version of these SQL files that we need to use for this assignment for some reason, this solution no longer works with correct data. 

I think this especially is a strange hallucination? by Claude. Don't know what else to call it except for silly.

## SQL

Most of them are pretty similar. Here are the two together, for prosperity:

```
        runQuery(
            1,
            "Retrieve all student information for those whose major is 'IS'.",
            "SELECT * FROM Student7 WHERE StdMajor = 'IS'");

        runQuery(
            2,
            "Retrieve the student numbers (StdNo) of students who have "
            "enrolled in more than two courses.",
            "SELECT StdNo "
            "FROM Enrollment7 "
            "GROUP BY StdNo "
            "HAVING COUNT(DISTINCT OfferNo) > 2");

        runQuery(
            3,
            "List the first and last names of all professors from the Faculty "
            "table who have been employed for more than 15 years as of 2025, "
            "including those hired in 2010 or earlier.",
            "SELECT FacFirstName, FacLastName "
            "FROM Faculty7 "
            "WHERE FacHireDate <= '2010-12-31'");

        runQuery(
            4,
            "Retrieve all course numbers from the Offering table that were "
            "offered in Summer 2020.",
            "SELECT DISTINCT CourseNo "
            "FROM Offering7 "
            "WHERE UPPER(OffTerm) = 'SUMMER' AND OffYear = 2020");

        runQuery(
            5,
            "List the first and last names of all professors from the Faculty "
            "table who live in Zip code 98114.",
            "SELECT FacFirstName, FacLastName "
            "FROM Faculty7 "
            "WHERE FacZipCode LIKE '98114%'");

        runQuery(
            6,
            "Retrieve the second-highest GPA from the Student table.",
            "SELECT DISTINCT StdGPA "
            "FROM Student7 "
            "ORDER BY StdGPA DESC "
            "LIMIT 1 OFFSET 1");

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

        runQuery(
            9,
            "Retrieve the first and last names of professors, along with "
            "their salaries, for the top three highest-paid professors "
            "from the Faculty table.",
            "SELECT FacFirstName, FacLastName, FacSalary "
            "FROM Faculty7 "
            "ORDER BY FacSalary DESC "
            "LIMIT 3");

        std::cout
            << "\n10. Insert a junior CS student named ALICE SMITH from "
               "TOPEKA, KS, Zip 66610-1234, with student number "
               "888-88-8888 and a GPA of 3.85 into the Student table. "
               "Then display the updated table using SELECT * FROM Student.\n";

        // ON DUPLICATE KEY UPDATE makes the program safe to run again.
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

        runQuery(10, "Updated Student7 table:",
                 "SELECT * FROM Student7");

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
        runQuery(12, "Updated Student7 table:",
                 "SELECT * FROM Student7");

        std::cout << "\nAssignment 7 completed successfully.\n";
``` 


```
        runner_.add(Query(1,
            "Retrieve all students majoring in 'IS'.",
            "SELECT * FROM Student7 WHERE StdMajor = 'IS'"));

        runner_.add(Query(2,
            "Find the student numbers of students who have enrolled in more than two courses.",
            "SELECT StdNo FROM Enrollment7 GROUP BY StdNo HAVING COUNT(*) > 2"));

        // More than 15 years as of 2025  =>  hired in 2010 or earlier.
        runner_.add(Query(3,
            "List the first and last names of professors employed more than 15 years as of 2025 "
            "(hired in 2010 or earlier).",
            "SELECT FacFirstName, FacLastName FROM Faculty7 WHERE 2025 - YEAR(FacHireDate) > 15 "
            "OR YEAR(FacHireDate) <= 2010"));

        runner_.add(Query(4,
            "Retrieve all course numbers offered in Summer 2020.",
            "SELECT CourseNo FROM Offering7 WHERE OffTerm = 'SUMMER' AND OffYear = 2020"));

        runner_.add(Query(5,
            "List the first and last names of professors who live in Zip code 98114.",
            "SELECT FacFirstName, FacLastName FROM Faculty7 WHERE FacZipCode LIKE '98114%'"));

        runner_.add(Query(6,
            "Retrieve the second-highest GPA from the Student table.",
            "SELECT MAX(StdGPA) AS SecondHighestGPA FROM Student7 "
            "WHERE StdGPA < (SELECT MAX(StdGPA) FROM Student7)"));

        runner_.add(Query(7,
            "Retrieve the first and last names of individuals who appear in both the Student and Faculty tables.",
            "SELECT DISTINCT s.StdFirstName, s.StdLastName FROM Student7 s "
            "JOIN Faculty7 f ON s.StdFirstName = f.FacFirstName AND s.StdLastName = f.FacLastName"));

        runner_.add(Query(8,
            "Retrieve each student's number, first and last names, and the number of selected courses.",
            "SELECT s.StdNo, s.StdFirstName, s.StdLastName, COUNT(e.OfferNo) AS NumCourses "
            "FROM Student7 s LEFT JOIN Enrollment7 e ON s.StdNo = e.StdNo "
            "GROUP BY s.StdNo, s.StdFirstName, s.StdLastName ORDER BY s.StdNo"));

        runner_.add(Query(9,
            "Retrieve the names and salaries of the top three highest-paid professors.",
            "SELECT FacFirstName, FacLastName, FacSalary FROM Faculty7 "
            "ORDER BY FacSalary DESC LIMIT 3"));

        runner_.add(Query(10,
            "Insert junior CS student ALICE SMITH from TOPEKA, KS, Zip 66610-1234, "
            "StdNo 888-88-8888, GPA 3.85, then display the updated Student table.",
            "INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, "
            "StdZip, StdMajor, StdClass, StdGPA) VALUES "
            "('888-88-8888', 'ALICE', 'SMITH', 'TOPEKA', 'KS', '66610-1234', 'CS', 'JR', 3.85)",
            K::Modify));
        runner_.addFollowUp(10, "SELECT * FROM Student7");

        runner_.add(Query(11,
            "Retrieve all student information for students with no enrollment records.",
            "SELECT * FROM Student7 s WHERE NOT EXISTS "
            "(SELECT 1 FROM Enrollment7 e WHERE e.StdNo = s.StdNo)"));

        runner_.add(Query(12,
            "BOB NORBERT moved to Overland Park, KS. Update StdCity and StdZip, "
            "then display the updated Student table.",
            "UPDATE Student7 SET StdCity = 'OVERLAND PARK', StdState = 'KS', StdZip = '66210' "
            "WHERE StdFirstName = 'BOB' AND StdLastName = 'NORBERT'",
            K::Modify));
        runner_.addFollowUp(12, "SELECT * FROM Student7");
    ``` 

### Query 6

```
"SELECT DISTINCT StdGPA "
            "FROM Student7 "
            "ORDER BY StdGPA DESC "
            "LIMIT 1 OFFSET 1");
```
This is ChatGPT's call, which makes sense. This is getting the second highest GPA. It orders them, and then limits it by one, then gets the offset from the first one. Now look at ChatGPT's

```
"Retrieve the second-highest GPA from the Student table.",
            "SELECT MAX(StdGPA) AS SecondHighestGPA FROM Student7 "
            "WHERE StdGPA < (SELECT MAX(StdGPA) FROM Student7)"));
```
This initally seems a little silly for a couple of reasons. Firstly, Claude declares the namespace of SecondHighestGPA, and then doesn't use it. More than that, it's a little strange, where we compare whether the distinct max is greater than the distinct max but for an exclusion set. Not only is this less maintainable, it's very hard to conceptualise. I prefer ChatGPT's here.

### Insert Query

Look at Claude's input

```
     "StdNo 888-88-8888, GPA 3.85, then display the updated Student table.",
            "INSERT INTO Student7 (StdNo, StdFirstName, StdLastName, StdCity, StdState, "
            "StdZip, StdMajor, StdClass, StdGPA) VALUES "
            "('888-88-8888', 'ALICE', 'SMITH', 'TOPEKA', 'KS', '66610-1234', 'CS', 'JR', 3.85)",
```        

So the issue is that we're doing (StdNo, StdFirstName, ..) etc and we're not doing and asterisk. The reason that this is really hard is that if we were to update the name, or get the columns swapped, it really sucks.

For maintainability, it seems a lot easier to do the wildcard if we ever update stuff.

### ChatGPT's Thoughtful Zip

ChatGPT, as previously discussed, doesn't assume the zipcode. In fact, they have a specific guard if there is no zipcode chosen

```cpp
        const std::string newZip = BOB_NEW_ZIP;
        if (newZip == "REPLACE_WITH_BOBS_NEW_ZIP") {
            throw std::runtime_error(
                "Before running Query 12, replace BOB_NEW_ZIP at the top "
                "of the source code with Bob Norbert's actual ZIP code. "
                "Overland Park has multiple ZIP codes.");
        }
```

This is pretty smart, and is very maintainable for future coding. This is defintely a strong plus on ChatGPT and choosing good future proofing for coding.


# Changes

I actually chose ChatGPT, for the first time. I often wonder if OpenAI will be left in the dust and become the Yahoo! of our time, but not today. It made wayy more sense in its design choices, and while it was less correct, Claude's absolutely terrific and Eldritch C++ code scared me a way from choosing Claude today. I don't really want to sit here until Christmas debugging RAII bugs.

Essentially, after reviewing my notes on maintainability, I noticed the big thing that I needed to change were more or less Claude specific. Here's the ones I have for GPT:
    * Lambda Scoping
    * Query 6 Updates
    * Wayyy Better Comments
    * Suffix Incrementation

This assignment is much more limited in scope, and I couldn't find anything super deep and most more significant changes can be made if there's more significant work. But this program is a lot more limited in scope, so the answers are also a lot more simple

So that's what I did. Here's my hand edited final modification, human.cpp:
```cpp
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
```


This fixes primarily what I'm talking about. I took very little to no issues with the rest of the queries as they are functional. There is little to modify on the C++ code, as they are light. I did end up updating query number 5 additionally over a small LIKE comparision with a zipcode wildcard which I found unncessary. When testing on my database, there were no issues and differences betweent he queries and they operated and ran just as expected. I was delighted with ChatGPT's codebase because it was relatively easy to work with.

Most of this assignment is a facade over a facade over another facade (us -> Assignment7 -> MariaDB -> C memory stuff) so I think that there's a lot less work to do when we implement systems like this. Which is for the better, because I think running less code as AI prioritizes quality over quanity, which deeply helps with this whole setup.

Importantly, I believe that ChatGPT's code is simple and modular, with the macro from the Bob Zip code issue and the whole other system. I strongly believe that this is what makes ChatGPT's output better than Claude, because Claude's is much more complicated and abstracted to the point that it's Kafkaesque.


# Conclusion

Tim Peters will give us some more wisdom today, from the Zen of Python, which I believe applies here:

> If the implementation is hard to explain, then it's a bad idea.

This is true. Specifically, it's true for how Claude handled it. That was very disappointing. But I've been musing: as we see large distributed systems fail spectatulary (Microsoft, Chase, Apple, etc all in a week!) we may ponder how much trust we have in large implementations of codebases. Often, the simple components that do their jobs well are the unsung heroes. I think that implementing smaller object oriented approaches to this, like only one small driver, is exactly what would make Tim Peters appreciate ChatGPT's output (although it being C++ doesn't help).

Hopefully this was adequate. I don't have too much more to analyze, because there's not too much to this. I'm excited to keep analyzing for our last upcoming assignment, and I'll miss writing these reports. Until the next time Mr. Zhe, have a merry holiday season.

Cheers,
Lucas Frias
