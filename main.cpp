#include <iostream>
#include <fstream>
#include <cstring>
using namespace std;

class Account {
private:
    int accNo;
    char name[50];
    float balance;

public:
    void createAccount() {
        cout << "\nEnter Account Number: ";
        cin >> accNo;
        cout << "Enter Name: ";
        cin.ignore();
        cin.getline(name, 50);
        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void showAccount() const {
        cout << "\nAccount No: " << accNo;
        cout << "\nName: " << name;
        cout << "\nBalance: " << balance << endl;
    }

    int getAccNo() const {
        return accNo;
    }

    void deposit(float amount) {
        balance += amount;
    }

    void withdraw(float amount) {
        if (amount <= balance)
            balance -= amount;
        else
            cout << "\nInsufficient balance!";
    }
};

// Function to write account to file
void writeAccount() {
    Account acc;
    ofstream outFile("bank.txt", ios::binary | ios::app);

    acc.createAccount();
    outFile.write(reinterpret_cast<char*>(&acc), sizeof(Account));
    outFile.close();

    cout << "\nAccount created successfully!";
}

// Function to display all accounts
void displayAll() {
    Account acc;
    ifstream inFile("bank.txt", ios::binary);

    if (!inFile) {
        cout << "\nFile not found!";
        return;
    }

    while (inFile.read(reinterpret_cast<char*>(&acc), sizeof(Account))) {
        acc.showAccount();
    }

    inFile.close();
}

// Search account
void displayAccount(int accNo) {
    Account acc;
    ifstream inFile("bank.txt", ios::binary);
    bool found = false;

    while (inFile.read(reinterpret_cast<char*>(&acc), sizeof(Account))) {
        if (acc.getAccNo() == accNo) {
            acc.showAccount();
            found = true;
        }
    }

    if (!found)
        cout << "\nAccount not found";

    inFile.close();
}

// Deposit or Withdraw
void modifyAccount(int accNo, int option) {
    Account acc;
    fstream file("bank.txt", ios::binary | ios::in | ios::out);
    bool found = false;

    while (!file.eof() && !found) {
        streampos pos = file.tellg();
        file.read(reinterpret_cast<char*>(&acc), sizeof(Account));

        if (acc.getAccNo() == accNo) {
            acc.showAccount();

            float amt;
            cout << "\nEnter amount: ";
            cin >> amt;

            if (option == 1)
                acc.deposit(amt);
            else if (option == 2)
                acc.withdraw(amt);

            file.seekp(pos);
            file.write(reinterpret_cast<char*>(&acc), sizeof(Account));

            cout << "\nTransaction successful!";
            found = true;
        }
    }

    if (!found)
        cout << "\nAccount not found";

    file.close();
}

// Main menu
int main() {
    int choice, accNo;

    do {
        cout << "\n\n===== BANK MANAGEMENT SYSTEM =====";
        cout << "\n1. Create Account";
        cout << "\n2. Deposit Money";
        cout << "\n3. Withdraw Money";
        cout << "\n4. Check Balance";
        cout << "\n5. Display All Accounts";
        cout << "\n6. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            writeAccount();
            break;
        case 2:
            cout << "\nEnter Account No: ";
            cin >> accNo;
            modifyAccount(accNo, 1);
            break;
        case 3:
            cout << "\nEnter Account No: ";
            cin >> accNo;
            modifyAccount(accNo, 2);
            break;
        case 4:
            cout << "\nEnter Account No: ";
            cin >> accNo;
            displayAccount(accNo);
            break;
        case 5:
            displayAll();
            break;
        case 6:
            cout << "\nThank you!";
            break;
        default:
            cout << "\nInvalid choice!";
        }

    } while (choice != 6);

    return 0;
}