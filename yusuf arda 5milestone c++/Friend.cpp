#include "Friend.h"
#include <sstream>
#include <stdexcept>
#include <cctype>

using namespace std;

/*
    Default constructor.
    Creates an empty friend object with safe default values.
*/
Friend::Friend()
{
    name = "";
    surname = "";
    age = 0;
    height = 0.0;
    weight = 0.0;
    grade = 0;
}

/*
    Parameterized constructor.

    Parameters:
    - name: friend's first name
    - surname: friend's surname
    - age: friend's age
    - height: friend's height in metres
    - weight: friend's weight in kilograms
    - grade: friend's grade/mark
*/
Friend::Friend(string name, string surname, int age, double height, double weight, int grade)
{
    this->name = name;
    this->surname = surname;
    this->age = age;
    this->height = height;
    this->weight = weight;
    this->grade = grade;
}

// Getters
string Friend::getName() const
{
    return name;
}

string Friend::getSurname() const
{
    return surname;
}

int Friend::getAge() const
{
    return age;
}

double Friend::getHeight() const
{
    return height;
}

double Friend::getWeight() const
{
    return weight;
}

int Friend::getGrade() const
{
    return grade;
}

// Setters
void Friend::setName(const string& name)
{
    this->name = name;
}

void Friend::setSurname(const string& surname)
{
    this->surname = surname;
}

void Friend::setAge(int age)
{
    this->age = age;
}

void Friend::setHeight(double height)
{
    this->height = height;
}

void Friend::setWeight(double weight)
{
    this->weight = weight;
}

void Friend::setGrade(int grade)
{
    this->grade = grade;
}

/*
    Calculates BMI for the current friend object.

    Return value:
    - BMI value if height is valid
    - 0 if height is zero or negative
*/
double Friend::calculateBMI() const
{
    if (height <= 0)
    {
        return 0;
    }

    return weight / (height * height);
}

/*
    Converts a friend object into a file-friendly string.

    Return value:
    A single line in this format:
    name|surname|age|height|weight|grade
*/
string Friend::toFileString() const
{
    return name + "|" + surname + "|" +
           to_string(age) + "|" +
           to_string(height) + "|" +
           to_string(weight) + "|" +
           to_string(grade);
}

/*
    Splits a line of text using the '|' separator.

    Parameters:
    - line: one line read from the file

    Return value:
    A vector containing each separated field
*/
vector<string> splitData(const string& line)
{
    vector<string> parts;
    string current = "";

    for (int i = 0; i < line.length(); i++)
    {
        if (line[i] == '|')
        {
            parts.push_back(current);
            current = "";
        }
        else
        {
            current += line[i];
        }
    }

    parts.push_back(current);
    return parts;
}

/*
    Converts a string to lowercase.

    Parameters:
    - text: original text

    Return value:
    Lowercase version of the text
*/
string toLowerCase(string text)
{
    for (int i = 0; i < text.length(); i++)
    {
        text[i] = tolower(text[i]);
    }
    return text;
}