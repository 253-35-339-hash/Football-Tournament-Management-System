# FOOTBALL TOURNAMENT MANAGEMENT SYSTEM

## 1. INTRODUCTION

The Football Tournament Management System (FTMS) is a console-based application developed using the C programming language as an academic group project.

The purpose of this project is to manage football tournament-related activities through a single system. It provides different functionalities for managing teams, tournaments, matches, fixtures, rankings, and financial records.

The system provides two types of access: Admin and Guest. The Admin has access to management functionalities, while Guest users can view available information.

The application also uses file handling to save and retrieve data, allowing information to be maintained even after the program is closed.

## 2. PROJECT FEATURES

### A. Admin Registration and Login

1. Admin registration.
2. Admin login for accessing administrative functionalities.
3. Restriction on multiple admin registrations.

### B. Guest User

1. View registered teams.
2. View tournament details.
3. View match information.
4. View rankings and standings.
5. View financial reports.

### C. Team Management

1. Register new teams.
2. View all registered teams.
3. Search for teams using Team ID.
4. Edit existing team information.
5. Remove teams.

### D. Tournament Management

1. Create new tournaments.
2. View tournament details.
3. Edit tournament information.
4. Delete tournaments.
5. Select participating teams.
6. Choose between Round Robin and Knockout tournament formats.

### E. Match Management

1. Generate tournament fixtures.
2. Record match results.
3. View match information.
4. Automatically progress winners to the next round in Knockout tournaments.

### F. Ranking and Standings

1. Calculate points based on match results.
2. Calculate wins, draws, and losses.
3. Calculate goals scored and goals conceded.
4. Calculate goal difference.
5. Sort teams according to their performance.
6. Display the league standings table.

### G. Financial Management

1. Manage tournament income.
2. Manage tournament expenses.
3. Generate financial reports.

### H. File Management

1. Save application data into files.
2. Load previously saved data.
3. Maintain information between program executions.

## 3. TECHNOLOGIES AND CONCEPTS USED

A. Programming Language: C

B. Development Concepts:

1. Structures
2. Functions
3. Arrays
4. Conditional Statements
5. Loops
6. String Handling
7. File Handling

## 4. DATA STORAGE

The system uses file handling to store and retrieve important information, including administrator details, team records, tournament information, match records, and financial data.

The application supports automatic data saving during relevant operations, as well as manual saving and loading through the File Management module.

This helps maintain previously stored information when the program is closed and executed again.

## 5. HOW TO RUN THE PROJECT

1. Download the source code from this repository.
2. Open the source file using a C compiler or IDE.
3. Compile the program using a C compiler.
4. Run the compiled program.
5. Follow the instructions displayed in the console.

Example compilation command using GCC:

`gcc project.c -o project`

To run on Windows:

`project.exe`

**Note:** The data files are not included in this repository. The application can create and manage its data files during execution.

## 6. PROJECT OBJECTIVE

The main objective of this project is to apply the concepts learned in C programming to develop a practical management system.

Through this project, we aim to demonstrate the use of structures, functions, arrays, conditional statements, loops, and file handling in developing a complete console-based application.

## 7. PROJECT INFORMATION

A. Project Name: Football Tournament Management System

B. Short Name: FTMS

C. Programming Language: C

D. Project Type: Academic Group Project

E. Application Type: Console-Based Application

