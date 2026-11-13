// Problem 5. Write a C + + program to create Student class with appropriate
//            constructor and destructor. Also show what happen when you try to
//            appent to access private data members from outside of the class.

#include <iostream>
#include <string>
using namespace std;

class Student
{
private:
    int rollNo;
    string name;
    float marks;

public:
    // Constructor
    Student(int r, string n, float m)
    {
        rollNo = r;
        name = n;
        marks = m;

        cout << "Constructor called" << endl;
    }

    // Member function
    void display()
    {
        cout << "Roll Number: " << rollNo << endl;
        cout << "Name: " << name << endl;
        cout << "Marks: " << marks << endl;
    }

    // Destructor
    ~Student()
    {
        cout << "Destructor called" << endl;
    }
};

int main()
{
    Student s1(101, "Rahul", 85.5);

    s1.display();

    // This statement would produce a compilation error:
    // cout << s1.marks;

    return 0;
}