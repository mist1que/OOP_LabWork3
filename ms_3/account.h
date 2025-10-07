/*
    Task: Laboratory Work
    Topic: Classes and Objects in C++
    Variant: 12

    Class field description:
    - owner          : account owner’s surname (string)
    - accountNumber  : account number (string)
    - interest       : annual interest rate (% per year, double)
    - balance        : current balance in UAH (double, >= 0)

    Class methods:
    - Init(...)           : initialize account with validation
    - Read()              : input data from keyboard
    - Display()           : display account information
    - toString()          : convert account data to a formatted string
    - changeOwner(...)    : change account owner
    - deposit(...)        : add money to balance
    - withdraw(...)       : withdraw money from balance
    - addInterest()       : apply annual interest rate
    - toUSD() / toEUR()   : convert balance to USD / EUR
    - amountToWords()     : return balance written in words

    Additional:
    - Implemented three constructors:
        1. Default constructor
        2. Parameterized constructor (initialize all fields)
        3. Copy constructor
*/

#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <cmath>
using namespace std;

class Account {
private:
    string owner;
    string accountNumber;
    double interest;
    double balance;

public:
    // Default constructor
    Account() {
        owner = "Unknown";
        accountNumber = "000000";
        interest = 0.0;
        balance = 0.0;
    }

    // Parameterized constructor
    Account(const string& o, const string& acc, double perc, double bal) {
        if (!Init(o, acc, perc, bal)) {
            cout << "Warning: invalid account data, using default values.\n";
            owner = "Unknown";
            accountNumber = "000000";
            interest = 0.0;
            balance = 0.0;
        }
    }

    // Copy constructor
    Account(const Account& other) {
        owner = other.owner;
        accountNumber = other.accountNumber;
        interest = other.interest;
        balance = other.balance;
    }

    // Method Init
    bool Init(const string& o, const string& acc, double perc, double bal) {
        if (perc >= 0 && bal >= 0) {
            owner = o;
            accountNumber = acc;
            interest = perc;
            balance = bal;
            return true;
        }
        return false;
    }

    // Method Read
    void Read() {
        string o, acc;
        double perc, bal;
        bool ok;
        do {
            cout << "Enter owner surname: ";
            cin >> o;
            cout << "Enter account number: ";
            cin >> acc;
            cout << "Enter annual interest rate (%): ";
            cin >> perc;
            cout << "Enter balance (UAH): ";
            cin >> bal;
            ok = Init(o, acc, perc, bal);
            if (!ok) cout << "Error: invalid values. Try again.\n";
        } while (!ok);
    }

    // Method Display
    void Display() const {
        cout << toString();
    }

    // Method toString
    string toString() const {
        ostringstream oss;
        oss << "Owner: " << owner << "\n"
            << "Account number: " << accountNumber << "\n"
            << "Interest rate: " << interest << "%\n"
            << "Balance: " << balance << " UAH\n"
            << "Amount in words: " << amountToWords() << "\n";
        return oss.str();
    }

    // Change owner
    void changeOwner(const string& newOwner) {
        owner = newOwner;
    }

    // Deposit money
    void deposit(double amount) {
        if (amount > 0) balance += amount;
        else cout << "Error: deposit must be positive.\n";
    }

    // Withdraw money
    void withdraw(double amount) {
        if (amount > 0 && amount <= balance)
            balance -= amount;
        else
            cout << "Error: insufficient funds or invalid amount.\n";
    }

    // Add interest
    void addInterest() {
        balance += balance * (interest / 100.0);
    }

    // Convert to USD
    double toUSD() const {
        const double rate = 42.0;
        return balance / rate;
    }

    // Convert to EUR
    double toEUR() const {
        const double rate = 45.0;
        return balance / rate;
    }

    // Convert amount to words
    string amountToWords() const {
        int n = static_cast<int>(round(balance));
        string ones[] = { "zero","one","two","three","four","five","six","seven","eight","nine","ten",
            "eleven","twelve","thirteen","fourteen","fifteen","sixteen","seventeen","eighteen","nineteen" };
        string tens[] = { "","","twenty","thirty","forty","fifty","sixty","seventy","eighty","ninety" };

        if (n < 20) return ones[n];
        else if (n < 100) {
            int t = n / 10, o = n % 10;
            return tens[t] + (o ? "-" + ones[o] : "");
        }
        else if (n < 1000) {
            int h = n / 100, rest = n % 100;
            return ones[h] + " hundred" + (rest ? " " + amountToWordsRest(rest) : "");
        }
        else {
            return "many hryvnias";
        }
    }

private:
    // Helper for numbers after hundreds
    string amountToWordsRest(int n) const {
        string ones[] = { "zero","one","two","three","four","five","six","seven","eight","nine","ten",
            "eleven","twelve","thirteen","fourteen","fifteen","sixteen","seventeen","eighteen","nineteen" };
        string tens[] = { "","","twenty","thirty","forty","fifty","sixty","seventy","eighty","ninety" };
        if (n < 20) return ones[n];
        else {
            int t = n / 10, o = n % 10;
            return tens[t] + (o ? "-" + ones[o] : "");
        }
    }
};
