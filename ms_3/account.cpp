#include "Account.h"
#include <iostream>
using namespace std;

int main() {
    cout << "  Default constructor  \n";
    Account a1;
    a1.Display();

    cout << "\n  Constructor with parameters  \n";
    Account a2("Petrenko", "UA123456", 10, 15000);
    a2.Display();

    cout << "\n  Copy constructor  \n";
    Account a3(a2);
    a3.Display();

    cout << "\n  User input  \n";
    Account a4;
    a4.Read();
    a4.Display();

    cout << "\nDepositing 500 UAH...\n";
    a4.deposit(500);

    cout << "Withdrawing 200 UAH...\n";
    a4.withdraw(200);

    cout << "Adding yearly interest...\n";
    a4.addInterest();

    cout << "\nUpdated account info:\n";
    a4.Display();

    cout << "\nBalance in USD: " << a4.toUSD() << " $\n";
    cout << "Balance in EUR: " << a4.toEUR() << " ˆ\n";

    return 0;
}
