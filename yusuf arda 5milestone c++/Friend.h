#ifndef FRIEND_H
#define FRIEND_H

#include <string>
#include <vector>

using namespace std;

/*
    Class name: Friend

    Purpose:
    Represents one friend record in the personal database.

    Private data members:
    - name
    - surname
    - age
    - height
    - weight
    - grade

    Public member functions:
    - Constructors
    - Getters and setters
    - calculateBMI()
    - toFileString()
*/
class Friend
{
private:
    string name;
    string surname;
    int age;
    double height;
    double weight;
    int grade;

public:
    Friend();
    Friend(string name, string surname, int age, double height, double weight, int grade);

    // Getters
    string getName() const;
    string getSurname() const;
    int getAge() const;
    double getHeight() const;
    double getWeight() const;
    int getGrade() const;

    // Setters
    void setName(const string& name);
    void setSurname(const string& surname);
    void setAge(int age);
    void setHeight(double height);
    void setWeight(double weight);
    void setGrade(int grade);

    // Utility functions
    double calculateBMI() const;
    string toFileString() const;
};

vector<string> splitData(const string& line);
string toLowerCase(string text);

#endif