// Yusuf Arda Ermis P494117

// I confirm that this assignment is my own work. Where I have referred to sources,
// I have provided citations as comments in the code.
//
// File name: main.cpp
//
// Purpose of this file:
// This file contains the main control logic of the friend database application.
// It is responsible for:
// - loading friend records from the data file,
// - validating user input,
// - displaying and processing the menu,
// - adding, deleting, updating, and searching friend records,
// - calculating BMI values for stored friends,
// - supporting milestone 5 by allowing filtered search results
//   to be displayed on screen and/or saved to a separate file.
//
// This file works together with:
// - Friend.h   -> contains the Friend class declaration
// - Friend.cpp -> contains the Friend class function definitions

// - To run code :   g++ main.cpp Friend.cpp -o main
//                   ./main

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <stdexcept>
#include <cctype>
#include "Friend.h"

using namespace std;

/*
    Function: isLettersOnlyName

    Purpose:
    Validates text entered for a person's name or surname.

    Why this function is needed:
    In the earlier version of the program, numeric values such as "24"
    could incorrectly be accepted as a name or surname. This function
    prevents that problem by checking whether the input follows simple
    name rules.

    Validation rules used:
    - the text must not be empty
    - the text must contain at least one alphabetic character
    - digits are not allowed
    - only letters, apostrophe ('), and hyphen (-) are accepted

    Parameters:
    - text: the string entered by the user

    Return value:
    - true  -> the input is considered a valid name/surname
    - false -> the input is invalid
*/
bool isLettersOnlyName(const string& text)
{
    if (text.empty())
    {
        return false;
    }

    bool hasLetter = false;

    for (int i = 0; i < text.length(); i++)
    {
        char ch = text[i];

        if (isalpha(static_cast<unsigned char>(ch)))
        {
            hasLetter = true;
        }
        else if (ch == '-' || ch == '\'')
        {
            // Hyphen and apostrophe are allowed in names.
            // Examples: Anne-Marie, O'Neil
        }
        else
        {
            return false;
        }
    }

    return hasLetter;
}

/*
    Function: getValidatedNameInput

    Purpose:
    Reads a name or surname from the user and keeps asking until
    a valid value is entered.

    Why this function is useful:
    Instead of repeating the same validation code in add, delete,
    update, and search operations, this function centralises the
    validation in one place. This improves readability and also
    supports the DRY (Don't Repeat Yourself) principle.

    Parameters:
    - prompt: the message shown to the user before input is entered

    Return value:
    - a validated name/surname string
*/
string getValidatedNameInput(const string& prompt)
{
    string value;

    while (true)
    {
        cout << prompt;
        cin >> value;

        if (isLettersOnlyName(value))
        {
            return value;
        }

        cout << "Invalid input. Please enter letters only for name/surname." << endl;
    }
}

/*
    Function: getStringInput

    Purpose:
    Reads a general text input and makes sure the entered value is not empty.

    Notes:
    This helper function is useful when an input does not need the stricter
    name validation rules, but still must not be blank.

    Parameters:
    - prompt: the message displayed before input

    Return value:
    - a non-empty string
*/
string getStringInput(const string& prompt)
{
    string value;

    while (true)
    {
        cout << prompt;
        cin >> value;

        if (!value.empty())
        {
            return value;
        }

        cout << "Invalid input. Please try again." << endl;
    }
}

/*
    Function: getYesNoInput

    Purpose:
    Reads a yes/no answer from the user and only accepts the values
    "y" or "n".

    Why this function is needed:
    A normal cin >> answer statement can allow many unexpected inputs.
    For example, the user could type "abc", "5", or "yes". This function
    forces the user to enter only a valid menu-style yes/no response,
    making the search process safer and easier to use.

    Parameters:
    - prompt: the question displayed to the user

    Return value:
    - 'y' if the user chooses yes
    - 'n' if the user chooses no
*/
char getYesNoInput(const string& prompt)
{
    string input;

    while (true)
    {
        cout << prompt;
        cin >> input;

        input = toLowerCase(input);

        if (input == "y" || input == "n")
        {
            return input[0];
        }

        cout << "Invalid input. Please enter only y or n." << endl;
    }
}

/*
    Function: getIntInput

    Purpose:
    Safely reads an integer input from the user and validates that
    it falls within a required range.

    Why this function is needed:
    Without validation, entering letters or invalid values for fields
    such as age, grade, or menu choice could cause the program to fail
    or behave unexpectedly. This function prevents such crashes and
    improves the user experience.

    Parameters:
    - prompt: text shown to the user
    - minValue: minimum allowed integer value
    - maxValue: maximum allowed integer value

    Return value:
    - a validated integer between minValue and maxValue
*/
int getIntInput(const string& prompt, int minValue, int maxValue)
{
    int value;

    while (true)
    {
        cout << prompt;
        cin >> value;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a whole number." << endl;
            continue;
        }

        if (value < minValue || value > maxValue)
        {
            cout << "Value must be between " << minValue << " and " << maxValue << "." << endl;
            continue;
        }

        return value;
    }
}

/*
    Function: getDoubleInput

    Purpose:
    Safely reads a decimal number from the user and validates that
    it falls within an allowed range.

    Why this function is needed:
    Fields such as height and weight require decimal values. If the user
    types invalid text or unrealistic numbers, the data should not be
    accepted. This function ensures that only safe and reasonable values
    are stored in the database.

    Parameters:
    - prompt: text shown to the user
    - minValue: minimum allowed decimal value
    - maxValue: maximum allowed decimal value

    Return value:
    - a validated double value
*/
double getDoubleInput(const string& prompt, double minValue, double maxValue)
{
    double value;

    while (true)
    {
        cout << prompt;
        cin >> value;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a numeric value." << endl;
            continue;
        }

        if (value < minValue || value > maxValue)
        {
            cout << "Value must be between " << minValue << " and " << maxValue << "." << endl;
            continue;
        }

        return value;
    }
}

/*
    Function: isDuplicate

    Purpose:
    Checks whether a friend with the same name and surname already exists
    in the database.

    Why this function is important:
    Duplicate records can make the database confusing and reduce usability.
    This function helps maintain cleaner data by preventing two identical
    friend identities from being stored.

    Comparison method:
    The comparison is case-insensitive, which means:
    "Ali Yilmaz" and "ali yilmaz" are treated as the same person.

    Parameters:
    - friends: the vector containing all stored friend records
    - name: the first name to check
    - surname: the surname to check

    Return value:
    - true  -> a matching friend already exists
    - false -> no duplicate was found
*/
bool isDuplicate(const vector<Friend>& friends, const string& name, const string& surname)
{
    for (int i = 0; i < friends.size(); i++)
    {
        if (toLowerCase(friends[i].getName()) == toLowerCase(name) &&
            toLowerCase(friends[i].getSurname()) == toLowerCase(surname))
        {
            return true;
        }
    }
    return false;
}

/*
    Function: readFile

    Purpose:
    Reads friend data from "friends.txt" and loads valid records into
    the vector used by the program.

    How the function works:
    - opens the data file
    - reads it line by line
    - splits each line using the '|' separator
    - checks that each line contains exactly 6 fields
    - converts string values into the correct data types
    - validates ranges and name/surname values
    - stores only valid records in the vector

    Error handling:
    - if the file cannot be opened, the program continues with an empty database
    - if a line is malformed, it is skipped
    - if conversion with stoi/stod fails, the record is skipped using try-catch

    Parameters:
    - friends: vector that will receive all valid friend records
*/
void readFile(vector<Friend>& friends)
{
    ifstream file("friends.txt");
    string line;

    if (!file.is_open())
    {
        cout << "File could not be opened. A new file will be created when data is saved." << endl;
        return;
    }

    while (getline(file, line))
    {
        if (line.empty())
        {
            continue;
        }

        vector<string> info = splitData(line);

        if (info.size() != 6)
        {
            cout << "Skipping invalid line: " << line << endl;
            continue;
        }

        try
        {
            string name = info[0];
            string surname = info[1];
            int age = stoi(info[2]);
            double height = stod(info[3]);
            double weight = stod(info[4]);
            int grade = stoi(info[5]);

            if (!isLettersOnlyName(name) || !isLettersOnlyName(surname))
            {
                cout << "Skipping invalid record with incorrect name/surname: " << line << endl;
                continue;
            }

            if (age < 1 || age > 120 || height <= 0 || height > 3 || weight <= 0 || weight > 500 || grade < 0 || grade > 100)
            {
                cout << "Skipping out-of-range record: " << line << endl;
                continue;
            }

            friends.push_back(Friend(name, surname, age, height, weight, grade));
        }
        catch (exception&)
        {
            cout << "Skipping invalid record due to conversion error: " << line << endl;
        }
    }

    file.close();
}

/*
    Function: saveFile

    Purpose:
    Saves the full current database to "friends.txt".

    How the function works:
    - opens the file for writing
    - overwrites previous file contents
    - writes each friend in a '|' separated format
    - closes the file after saving

    Why this function is important:
    The vector exists only while the program is running. This function
    makes the data persistent by storing it in the external text file.

    Parameters:
    - friends: vector containing all current friend records
*/
void saveFile(const vector<Friend>& friends)
{
    ofstream file("friends.txt");

    if (!file.is_open())
    {
        cout << "Error: file could not be opened for saving." << endl;
        return;
    }

    for (int i = 0; i < friends.size(); i++)
    {
        file << friends[i].toFileString();

        if (i != friends.size() - 1)
        {
            file << endl;
        }
    }

    file.close();
}

/*
    Function: saveResultsToFile

    Purpose:
    Saves filtered search results to a separate file called
    "filtered_results.txt".

    Why this function exists:
    This function was added to satisfy milestone 5, which requires the
    user to have the option to save filtered search results to a file.

    Parameters:
    - results: vector containing only the matched search results
*/
void saveResultsToFile(const vector<Friend>& results)
{
    ofstream file("filtered_results.txt");

    if (!file.is_open())
    {
        cout << "Error: filtered_results.txt could not be created." << endl;
        return;
    }

    for (int i = 0; i < results.size(); i++)
    {
        file << results[i].toFileString();

        if (i != results.size() - 1)
        {
            file << endl;
        }
    }

    file.close();
    cout << "Filtered results saved to filtered_results.txt" << endl;
}

/*
    Function: showFriends

    Purpose:
    Displays a list of friend records in a clear and readable format.

    Displayed information for each friend:
    - name
    - surname
    - age
    - height
    - weight
    - grade
    - BMI

    Why BMI is shown here:
    Including BMI in the display gives the user more useful information
    in one place and improves usability.

    Parameters:
    - friends: vector containing friend records to display
*/
void showFriends(const vector<Friend>& friends)
{
    if (friends.empty())
    {
        cout << "\nNo friends found in the database." << endl;
        return;
    }

    cout << "\nFriends in database" << endl;
    cout << "===================" << endl;

    for (int i = 0; i < friends.size(); i++)
    {
        cout << "\nFriend " << i + 1 << endl;
        cout << "Name    : " << friends[i].getName() << endl;
        cout << "Surname : " << friends[i].getSurname() << endl;
        cout << "Age     : " << friends[i].getAge() << endl;
        cout << "Height  : " << friends[i].getHeight() << endl;
        cout << "Weight  : " << fixed << setprecision(2) << friends[i].getWeight() << endl;
        cout << "Grade   : " << friends[i].getGrade() << endl;
        cout << "BMI     : " << fixed << setprecision(2) << friends[i].calculateBMI() << endl;
        cout << "--------------------" << endl;
    }

    cout << "\nTotal number of friends: " << friends.size() << endl;
}

/*
    Function: findFriendIndexByNameSurname

    Purpose:
    Searches the vector and finds the index position of a friend
    using name and surname.

    Why this function is useful:
    The earlier version of the program used index-based update and delete.
    That approach is less user-friendly in larger datasets. This function
    supports the improved design where the user selects a friend by
    name and surname instead.

    Comparison method:
    The comparison is case-insensitive.

    Parameters:
    - friends: vector containing all stored friend records
    - name: first name to search for
    - surname: surname to search for

    Return value:
    - index of the matching friend if found
    - -1 if no matching friend exists
*/
int findFriendIndexByNameSurname(const vector<Friend>& friends, const string& name, const string& surname)
{
    for (int i = 0; i < friends.size(); i++)
    {
        if (toLowerCase(friends[i].getName()) == toLowerCase(name) &&
            toLowerCase(friends[i].getSurname()) == toLowerCase(surname))
        {
            return i;
        }
    }

    return -1;
}

/*
    Function: addFriend

    Purpose:
    Adds a new friend record to the database after validating all user input.

    Steps performed:
    - asks the user for name and surname
    - validates that both values are suitable names
    - checks whether the friend already exists
    - reads age, height, weight, and grade with range validation
    - creates a new Friend object
    - stores it in the vector
    - saves the updated database to file

    Parameters:
    - friends: vector containing all stored friend records
*/
void addFriend(vector<Friend>& friends)
{
    cout << "\nEnter new friend's details" << endl;

    string name = getValidatedNameInput("Name: ");
    string surname = getValidatedNameInput("Surname: ");

    if (isDuplicate(friends, name, surname))
    {
        cout << "This friend already exists in the database." << endl;
        return;
    }

    int age = getIntInput("Age: ", 1, 120);
    double height = getDoubleInput("Height (in meters): ", 0.50, 2.50);
    double weight = getDoubleInput("Weight (in kg): ", 1.0, 500.0);
    int grade = getIntInput("Grade: ", 0, 100);

    friends.push_back(Friend(name, surname, age, height, weight, grade));
    saveFile(friends);

    cout << "\nFriend added successfully." << endl;
}

/*
    Function: deleteFriend

    Purpose:
    Removes a friend from the database using name and surname.

    Why this approach is better:
    Deleting by name and surname is more user-friendly than deleting
    by list number, especially as the database grows larger.

    Steps performed:
    - checks whether the database is empty
    - asks for the friend's name and surname
    - searches for the matching record
    - removes it from the vector if found
    - saves the updated data to file

    Parameters:
    - friends: vector containing all stored friend records
*/
void deleteFriend(vector<Friend>& friends)
{
    if (friends.empty())
    {
        cout << "\nThere are no friends to delete." << endl;
        return;
    }

    string name = getValidatedNameInput("\nEnter the name of the friend to delete: ");
    string surname = getValidatedNameInput("Enter the surname of the friend to delete: ");

    int index = findFriendIndexByNameSurname(friends, name, surname);

    if (index == -1)
    {
        cout << "Friend not found." << endl;
        return;
    }

    cout << friends[index].getName() << " " << friends[index].getSurname() << " was removed." << endl;
    friends.erase(friends.begin() + index);
    saveFile(friends);
}

/*
    Function: updateFriend

    Purpose:
    Updates an existing friend's stored information.

    How the function works:
    - asks the user which friend should be updated
    - searches for that friend by name and surname
    - asks for the new replacement values
    - validates all new data
    - checks that the updated identity will not duplicate another record
    - updates the object through setter functions
    - saves the updated database to file

    Why setters are used:
    The Friend class uses private data members, so direct access is not allowed.
    Setter functions preserve encapsulation and support object-oriented design.

    Parameters:
    - friends: vector containing all stored friend records
*/
void updateFriend(vector<Friend>& friends)
{
    if (friends.empty())
    {
        cout << "\nThere are no friends to update." << endl;
        return;
    }

    string oldName = getValidatedNameInput("\nEnter the name of the friend to update: ");
    string oldSurname = getValidatedNameInput("Enter the surname of the friend to update: ");

    int index = findFriendIndexByNameSurname(friends, oldName, oldSurname);

    if (index == -1)
    {
        cout << "Friend not found." << endl;
        return;
    }

    cout << "\nEnter the new information for this friend." << endl;

    string newName = getValidatedNameInput("New name: ");
    string newSurname = getValidatedNameInput("New surname: ");

    int duplicateIndex = findFriendIndexByNameSurname(friends, newName, newSurname);
    if (duplicateIndex != -1 && duplicateIndex != index)
    {
        cout << "Another friend with the same name and surname already exists." << endl;
        return;
    }

    int newAge = getIntInput("New age: ", 1, 120);
    double newHeight = getDoubleInput("New height in meters: ", 0.50, 2.50);
    double newWeight = getDoubleInput("New weight in kg: ", 1.0, 500.0);
    int newGrade = getIntInput("New grade: ", 0, 100);

    friends[index].setName(newName);
    friends[index].setSurname(newSurname);
    friends[index].setAge(newAge);
    friends[index].setHeight(newHeight);
    friends[index].setWeight(newWeight);
    friends[index].setGrade(newGrade);

    saveFile(friends);
    cout << "\nFriend information updated." << endl;
}

/*
    Function: showBMI

    Purpose:
    Displays the BMI value for every friend currently stored in the database.

    Why this function is separate:
    Although BMI is also shown in the listing function, this option gives
    the user a focused BMI-only output, which directly satisfies the
    assignment requirement to calculate BMI for each friend.

    Parameters:
    - friends: vector containing all stored friend records
*/
void showBMI(const vector<Friend>& friends)
{
    if (friends.empty())
    {
        cout << "\nNo friends found in the database." << endl;
        return;
    }

    cout << "\nBMI Results" << endl;
    cout << "===========" << endl;

    for (int i = 0; i < friends.size(); i++)
    {
        cout << friends[i].getName() << " " << friends[i].getSurname()
             << " -> BMI: " << fixed << setprecision(2)
             << friends[i].calculateBMI() << endl;
    }
}

/*
    Function: containsIgnoreCase

    Purpose:
    Checks whether one string contains another string without considering
    uppercase/lowercase differences.

    Why this function improves the program:
    The earlier search was case-sensitive and required exact matches.
    This function makes searching more flexible and user-friendly.
    For example:
    - searching "ali" can match "Ali"
    - searching "yil" can match "Yilmaz"

    Parameters:
    - text: the full source string
    - search: the smaller text being searched for

    Return value:
    - true if the search text exists inside the source text
    - false otherwise
*/
bool containsIgnoreCase(string text, string search)
{
    text = toLowerCase(text);
    search = toLowerCase(search);

    return text.find(search) != string::npos;
}

/*
    Function: matchesCriteria

    Purpose:
    Tests whether one Friend object satisfies all currently active
    search criteria.

    How it works:
    Each search criterion has a boolean flag such as useName or useAge.
    If a flag is active, the function compares the relevant friend field
    with the value entered by the user. If any active condition fails,
    the function returns false immediately.

    Why this function is helpful:
    It keeps the search logic organised and avoids repeating the same
    checks directly inside the main search loop.

    Parameters:
    - f: the friend record being tested
    - useName/useSurname/useAge/useHeight/useWeight/useGrade:
      indicate which filters are currently active
    - nameValue/surnameValue/ageValue/heightValue/weightValue/gradeValue:
      store the values entered by the user for matching

    Return value:
    - true if the friend satisfies all active criteria
    - false otherwise
*/
bool matchesCriteria(const Friend& f, bool useName, const string& nameValue,
                     bool useSurname, const string& surnameValue,
                     bool useAge, int ageValue,
                     bool useHeight, double heightValue,
                     bool useWeight, double weightValue,
                     bool useGrade, int gradeValue)
{
    if (useName && !containsIgnoreCase(f.getName(), nameValue))
    {
        return false;
    }

    if (useSurname && !containsIgnoreCase(f.getSurname(), surnameValue))
    {
        return false;
    }

    if (useAge && f.getAge() != ageValue)
    {
        return false;
    }

    if (useHeight && f.getHeight() != heightValue)
    {
        return false;
    }

    if (useWeight && f.getWeight() != weightValue)
    {
        return false;
    }

    if (useGrade && f.getGrade() != gradeValue)
    {
        return false;
    }

    return true;
}

/*
    Function: searchFriends

    Purpose:
    Searches the database using one or more user-selected criteria.

    Features supported:
    - search by name
    - search by surname
    - search by age
    - search by height
    - search by weight
    - search by grade
    - combine multiple criteria in one search

    Search improvements compared with the earlier version:
    - yes/no input is now validated
    - text searching is case-insensitive
    - partial matching is supported for name and surname

    Milestone 5 contribution:
    After the search is completed, the user can choose to:
    1. display the filtered results on screen
    2. save the filtered results to a file
    3. do both

    Parameters:
    - friends: vector containing all stored friend records
*/
void searchFriends(const vector<Friend>& friends)
{
    if (friends.empty())
    {
        cout << "\nNo friends found in the database." << endl;
        return;
    }

    bool useName = false;
    bool useSurname = false;
    bool useAge = false;
    bool useHeight = false;
    bool useWeight = false;
    bool useGrade = false;

    string nameValue = "";
    string surnameValue = "";
    int ageValue = 0;
    double heightValue = 0.0;
    double weightValue = 0.0;
    int gradeValue = 0;

    char answer;

    cout << "\nSEARCH FRIENDS" << endl;
    cout << "==============" << endl;
    cout << "Choose which criteria you want to use." << endl;

    answer = getYesNoInput("Search by name? (y/n): ");
    if (answer == 'y')
    {
        useName = true;
        nameValue = getValidatedNameInput("Enter name or part of name: ");
    }

    answer = getYesNoInput("Search by surname? (y/n): ");
    if (answer == 'y')
    {
        useSurname = true;
        surnameValue = getValidatedNameInput("Enter surname or part of surname: ");
    }

    answer = getYesNoInput("Search by age? (y/n): ");
    if (answer == 'y')
    {
        useAge = true;
        ageValue = getIntInput("Enter age: ", 1, 120);
    }

    answer = getYesNoInput("Search by height? (y/n): ");
    if (answer == 'y')
    {
        useHeight = true;
        heightValue = getDoubleInput("Enter height: ", 0.50, 2.50);
    }

    answer = getYesNoInput("Search by weight? (y/n): ");
    if (answer == 'y')
    {
        useWeight = true;
        weightValue = getDoubleInput("Enter weight: ", 1.0, 500.0);
    }

    answer = getYesNoInput("Search by grade? (y/n): ");
    if (answer == 'y')
    {
        useGrade = true;
        gradeValue = getIntInput("Enter grade: ", 0, 100);
    }

    if (!useName && !useSurname && !useAge && !useHeight && !useWeight && !useGrade)
    {
        cout << "\nNo search criteria selected." << endl;
        return;
    }

    vector<Friend> results;

    for (int i = 0; i < friends.size(); i++)
    {
        if (matchesCriteria(friends[i], useName, nameValue,
                            useSurname, surnameValue,
                            useAge, ageValue,
                            useHeight, heightValue,
                            useWeight, weightValue,
                            useGrade, gradeValue))
        {
            results.push_back(friends[i]);
        }
    }

    if (results.empty())
    {
        cout << "\nNo matching friends found." << endl;
        return;
    }

    cout << "\nSearch completed. " << results.size() << " matching friend(s) found." << endl;
    cout << "1. Display results on screen" << endl;
    cout << "2. Save results to file" << endl;
    cout << "3. Display and save results" << endl;

    int option = getIntInput("Choose an option: ", 1, 3);

    if (option == 1)
    {
        showFriends(results);
    }
    else if (option == 2)
    {
        saveResultsToFile(results);
    }
    else
    {
        showFriends(results);
        saveResultsToFile(results);
    }
}

/*
    Function: showMenu

    Purpose:
    Displays the main menu options available to the user.

    Why this function is useful:
    Keeping the menu output in a separate function improves readability
    and keeps the main function shorter and easier to follow.
*/
void showMenu()
{
    cout << "\n===== FRIEND DATABASE MENU =====" << endl;
    cout << "1. List all friends" << endl;
    cout << "2. Add a friend" << endl;
    cout << "3. Delete a friend" << endl;
    cout << "4. Update a friend" << endl;
    cout << "5. Show BMI of all friends" << endl;
    cout << "6. Search friends" << endl;
    cout << "7. Exit" << endl;
}

/*
    Function: main

    Purpose:
    Serves as the entry point of the program and controls the main
    execution loop.

    Main responsibilities:
    - creates the main vector used to store friend records in memory
    - loads existing data from the text file at program start
    - repeatedly shows the menu
    - reads the user's selected option
    - calls the corresponding function for the chosen operation
    - keeps running until the user selects the exit option

    Return value:
    - returns 0 when the program ends successfully
*/
int main()
{
    vector<Friend> friends;
    int choice;

    readFile(friends);

    do
    {
        showMenu();
        choice = getIntInput("Choose an option: ", 1, 7);

        if (choice == 1)
        {
            showFriends(friends);
        }
        else if (choice == 2)
        {
            addFriend(friends);
        }
        else if (choice == 3)
        {
            deleteFriend(friends);
        }
        else if (choice == 4)
        {
            updateFriend(friends);
        }
        else if (choice == 5)
        {
            showBMI(friends);
        }
        else if (choice == 6)
        {
            searchFriends(friends);
        }
        else if (choice == 7)
        {
            cout << "Program closed." << endl;
        }

    } while (choice != 7);

    return 0;
}