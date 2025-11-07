#include <iostream>
#include <fstream>
#include <string>
#include <vector>
using namespace std;

// Base Class - Account
class Account {
protected:
    int accNo;
    string name;
    string type;
    double balance;

public:
    Account() {
        accNo = 0;
        name = "";
        type = "Savings";
        balance = 0.0;
    }

    void inputData() {
        cout << "Enter Account Number: ";
        cin >> accNo;
        cin.ignore();
        cout << "Enter Account Holder Name: ";
        getline(cin, name);
        cout << "Enter Account Type (Savings/Current): ";
        getline(cin, type);
        cout << "Enter Initial Balance: ";
        cin >> balance;
    }

    void showData() const {
        cout << "\nAccount No: " << accNo
             << "\nName: " << name
             << "\nType: " << type
             << "\nBalance: " << balance << "\n";
    }

    int getAccNo() const { return accNo; }
    double getBalance() const { return balance; }
    void setBalance(double b) { balance = b; }

    string toCSV() const {
        return to_string(accNo) + "," + name + "," + type + "," + to_string(balance);
    }

    static Account fromCSV(const string &line) {
        Account a;
        int p1 = line.find(','), p2 = line.find(',', p1 + 1), p3 = line.find(',', p2 + 1);
        a.accNo = stoi(line.substr(0, p1));
        a.name = line.substr(p1 + 1, p2 - p1 - 1);
        a.type = line.substr(p2 + 1, p3 - p2 - 1);
        a.balance = stod(line.substr(p3 + 1));
        return a;
    }

    bool operator==(const Account &other) const {
        return accNo == other.accNo;
    }
};

// Derived class - Bank (Inheritance)
class Bank : public Account {
public:
    void addAccount();
    void displayAll();
    void searchAccount();
    void deposit();
    void withdraw();
    void deleteAccount();
};

// Function Overloading Example
void showMessage() {
    cout << "\n--- Welcome to Simple Bank Management ---\n";
}
void showMessage(const string &user) {
    cout << "Hello " << user << "! Manage your accounts easily.\n";
}

// Template Example
template <class T>
T add(T a, T b) {
    return a + b;
}

const string filename = "bankdata.txt";

// Helper functions
vector<Account> readAll() {
    vector<Account> v;
    ifstream fin(filename);
    string line;
    while (getline(fin, line)) {
        if (!line.empty()) v.push_back(Account::fromCSV(line));
    }
    fin.close();
    return v;
}

void writeAll(const vector<Account> &v) {
    ofstream fout(filename);
    for (auto &a : v) fout << a.toCSV() << "\n";
    fout.close();
}

// Add new account
void Bank::addAccount() {
    Account a;
    a.inputData();
    ofstream fout(filename, ios::app);
    fout << a.toCSV() << "\n";
    fout.close();
    cout << "\nAccount added successfully!\n";
}

// Display all accounts
void Bank::displayAll() {
    vector<Account> v = readAll();
    if (v.empty()) cout << "\nNo accounts found!\n";
    else for (auto &a : v) a.showData();
}

// Search account by number
void Bank::searchAccount() {
    int id; cout << "\nEnter Account No to search: "; cin >> id;
    vector<Account> v = readAll();
    bool found = false;
    for (auto &a : v) {
        if (a.getAccNo() == id) {
            cout << "\nAccount Found:\n";
            a.showData();
            found = true;
        }
    }
    if (!found) cout << "\nAccount not found.\n";
}

// Deposit money
void Bank::deposit() {
    int id; double amt;
    cout << "\nEnter Account No: "; cin >> id;
    cout << "Enter Amount to Deposit: "; cin >> amt;
    vector<Account> v = readAll();
    bool found = false;
    for (auto &a : v) {
        if (a.getAccNo() == id) {
            a.setBalance(add(a.getBalance(), amt)); // Template use
            found = true;
            break;
        }
    }
    if (found) { writeAll(v); cout << "\nDeposit successful!\n"; }
    else cout << "\nAccount not found.\n";
}

// Withdraw money
void Bank::withdraw() {
    int id; double amt;
    cout << "\nEnter Account No: "; cin >> id;
    cout << "Enter Amount to Withdraw: "; cin >> amt;
    vector<Account> v = readAll();
    bool found = false;
    for (auto &a : v) {
        if (a.getAccNo() == id) {
            if (a.getBalance() >= amt) {
                a.setBalance(a.getBalance() - amt);
                found = true;
            } else {
                cout << "\nInsufficient balance!\n";
                return;
            }
        }
    }
    if (found) { writeAll(v); cout << "\nWithdrawal successful!\n"; }
    else cout << "\nAccount not found.\n";
}

// Delete account
void Bank::deleteAccount() {
    int id; cout << "\nEnter Account No to delete: "; cin >> id;
    vector<Account> v = readAll(), newV;
    bool found = false;
    for (auto &a : v) {
        if (a.getAccNo() == id) found = true;
        else newV.push_back(a);
    }
    if (found) { writeAll(newV); cout << "\nAccount deleted successfully!\n"; }
    else cout << "\nAccount not found.\n";
}

// Main Function
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Bank bank;
    int choice;

    showMessage();
    showMessage("Student");

    do {
        cout << "\n-";
        cout << "\n1. Add Account";
        cout << "\n2. Display All Accounts";
        cout << "\n3. Search Account";
        cout << "\n4. Deposit Money";
        cout << "\n5. Withdraw Money";
        cout << "\n6. Delete Account";
        cout << "\n7. Template Example";
        cout << "\n8. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;

        if (cin.fail()) {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\nInvalid input! Please enter a valid number.\n";
    continue;
}

        switch (choice) {
            case 1: bank.addAccount(); break;
            case 2: bank.displayAll(); break;
            case 3: bank.searchAccount(); break;
            case 4: bank.deposit(); break;
            case 5: bank.withdraw(); break;
            case 6: bank.deleteAccount(); break;
            case 7:
                cout << "\nadd(5,3) = " << add(5,3);
                cout << "\nadd(2.5,1.5) = " << add(2.5,1.5) << "\n";
                break;
            case 8:
                cout << "\nExiting... Thank you!\n";
                break;
            default:
                cout << "\nInvalid choice! Try again.\n";
        }
    } while (choice != 8);

    return 0;
}
