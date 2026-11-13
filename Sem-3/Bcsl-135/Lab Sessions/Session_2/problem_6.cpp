// Problem 6. Write a program in C + + to calculate the simple interest and compound
//            interest for a given time period, given rate and for given principal amount
//            using concept of class and member function.

#include <iostream>
#include <cmath>
using namespace std;

class Interest
{
private:
    double principal;
    double rate;
    double time;

public:
    // Function to accept input
    void getData()
    {
        cout << "Enter principal amount: ";
        cin >> principal;

        cout << "Enter annual rate of interest: ";
        cin >> rate;

        cout << "Enter time in years: ";
        cin >> time;
    }

    // Function to calculate simple interest
    double simpleInterest()
    {
        return (principal * rate * time) / 100;
    }

    // Function to calculate compound interest
    double compoundInterest()
    {
        double amount = principal *
                        pow(1 + rate / 100, time);

        return amount - principal;
    }

    // Function to display results
    void display()
    {
        cout << "Simple Interest = "
             << simpleInterest() << endl;

        cout << "Compound Interest = "
             << compoundInterest() << endl;
    }
};

int main()
{
    Interest obj;

    obj.getData();
    obj.display();

    return 0;
}