#include <iostream>
using namespace std;

class BankAccount{
private:
    int accountNumber;
    double balance;

public:
    BankAccount(int num, double bal){
        accountNumber = num;
        balance = bal;
    }

    ~BankAccount(){
        cout << "Account " << accountNumber << " closed." << endl;
    }

    void deposit(double amount){
        if(amount <= 0){
            cout << "Invalid deposit amount!" << endl;
            return;
        }
        balance += amount;
        cout << amount << " TL deposited." << endl;
    }

    void withdraw(double amount){
        if(amount <= 0){
            cout << "Invalid withdraw amount!" << endl;
            return;
        }
        if(amount > balance){
            cout << "Insufficient balance!" << endl;
            return;
        }
        balance -= amount;
        cout << amount << " TL withdrawn." << endl;
    }

    void display(){
        cout << "Account: " << accountNumber
             << " | Balance: " << balance << " TL" << endl;
    }

    friend void transfer(BankAccount&, BankAccount&, double);
};

void transfer(BankAccount& sender, BankAccount& receiver, double amount){
    if(amount <= 0){
        cout << "Invalid transfer amount!" << endl;
        return;
    }
    if(amount > sender.balance){
        cout << "Transfer failed! Not enough balance." << endl;
        return;
    }

    sender.balance -= amount;
    receiver.balance += amount;

    cout << amount << " TL transferred successfully." << endl;
}

int main(){
    BankAccount acc1(12, 500);
    BankAccount acc2(77, 700);

    cout << "\nInitial State:\n";
    acc1.display();
    acc2.display();

    cout << "\nTransactions:\n";
    acc1.deposit(50);
    acc2.withdraw(200);

    cout << "\nAfter Transactions:\n";
    acc1.display();
    acc2.display();

    cout << "\nTransfer:\n";
    transfer(acc1, acc2, 100);

    cout << "\nFinal State:\n";
    acc1.display();
    acc2.display();

    return 0;
}