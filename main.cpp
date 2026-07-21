/*
    Banking System (Console-based) - C++
    ------------------------------------
    Features:
    - Object-oriented design (encapsulated BankAccount class)
    - Dynamic storage using std::vector (no fixed account limit)
    - File handling: accounts persist between program runs (accounts.txt)
    - Deposit, withdraw, transfer between accounts
    - Exception handling for invalid input
*/

#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <limits>
using namespace std;

class BankAccount {
private:
    int accountNo;
    string name;
    double balance;

public:
    BankAccount(int accNo = 0, string holderName = "", double initialBalance = 0.0) {
        accountNo = accNo;
        name = holderName;
        balance = initialBalance;
    }

    void deposit(double amount) {
        if (amount <= 0)
            throw invalid_argument("Deposit amount must be greater than zero.");
        balance += amount;
    }

    void withdraw(double amount) {
        if (amount <= 0)
            throw invalid_argument("Withdrawal amount must be greater than zero.");
        if (amount > balance)
            throw runtime_error("Insufficient balance.");
        balance -= amount;
    }

    void display() const {
        cout << "\nAccount Number: " << accountNo
             << "\nHolder's Name : " << name
             << "\nBalance       : " << balance << "\n";
    }

    int getAccountNo() const { return accountNo; }
    string getName() const { return name; }
    double getBalance() const { return balance; }

    // Serialize one account as a single line: accNo|name|balance
    string toFileLine() const {
        ostringstream oss;
        oss << accountNo << "|" << name << "|" << balance;
        return oss.str();
    }

    static BankAccount fromFileLine(const string& line) {
        stringstream ss(line);
        string accNoStr, name, balanceStr;
        getline(ss, accNoStr, '|');
        getline(ss, name, '|');
        getline(ss, balanceStr, '|');
        return BankAccount(stoi(accNoStr), name, stod(balanceStr));
    }
};

const string DATA_FILE = "accounts.txt";

void loadAccounts(vector<BankAccount>& accounts) {
    ifstream file(DATA_FILE);
    if (!file) return; // no file yet, first run

    string line;
    while (getline(file, line)) {
        if (!line.empty())
            accounts.push_back(BankAccount::fromFileLine(line));
    }
    file.close();
}

void saveAccounts(const vector<BankAccount>& accounts) {
    ofstream file(DATA_FILE);
    for (const auto& acc : accounts)
        file << acc.toFileLine() << "\n";
    file.close();
}

int findAccountIndex(const vector<BankAccount>& accounts, int accNo) {
    for (size_t i = 0; i < accounts.size(); i++) {
        if (accounts[i].getAccountNo() == accNo)
            return static_cast<int>(i);
    }
    return -1;
}

double readAmount(const string& prompt) {
    double amount;
    cout << prompt;
    while (!(cin >> amount)) {
        cout << "Invalid input. Please enter a number: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    return amount;
}

int main() {
    vector<BankAccount> accounts;
    loadAccounts(accounts);

    int choice;
    do {
        cout << "\n------ Bank Menu ------\n";
        cout << "1. Open Account\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Transfer Funds\n";
        cout << "5. Display One Account\n";
        cout << "6. Display All Accounts\n";
        cout << "7. Delete Account\n";
        cout << "8. Save & Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        try {
            if (choice == 1) {
                int accNo;
                string holderName;
                cout << "Enter Account No: ";
                cin >> accNo;

                if (findAccountIndex(accounts, accNo) != -1)
                    throw runtime_error("An account with this number already exists.");

                cout << "Enter Holder's Name: ";
                cin.ignore();
                getline(cin, holderName);

                double initialBalance = readAmount("Enter Initial Balance: ");
                accounts.push_back(BankAccount(accNo, holderName, initialBalance));
                cout << "Account opened successfully.\n";
            }
            else if (choice == 2 || choice == 3) {
                int accNo;
                cout << "Enter Account No: ";
                cin >> accNo;
                int idx = findAccountIndex(accounts, accNo);
                if (idx == -1) throw runtime_error("Account not found.");

                double amount = readAmount(choice == 2 ? "Enter amount to deposit: " : "Enter amount to withdraw: ");
                if (choice == 2) {
                    accounts[idx].deposit(amount);
                    cout << "Deposit successful.\n";
                } else {
                    accounts[idx].withdraw(amount);
                    cout << "Withdrawal successful.\n";
                }
            }
            else if (choice == 4) {
                int fromAcc, toAcc;
                cout << "Enter Account No to transfer FROM: ";
                cin >> fromAcc;
                cout << "Enter Account No to transfer TO: ";
                cin >> toAcc;

                int fromIdx = findAccountIndex(accounts, fromAcc);
                int toIdx = findAccountIndex(accounts, toAcc);
                if (fromIdx == -1 || toIdx == -1)
                    throw runtime_error("One or both accounts not found.");

                double amount = readAmount("Enter amount to transfer: ");
                accounts[fromIdx].withdraw(amount);
                accounts[toIdx].deposit(amount);
                cout << "Transfer successful.\n";
            }
            else if (choice == 5) {
                int accNo;
                cout << "Enter Account No: ";
                cin >> accNo;
                int idx = findAccountIndex(accounts, accNo);
                if (idx == -1) throw runtime_error("Account not found.");
                accounts[idx].display();
            }
            else if (choice == 6) {
                if (accounts.empty()) {
                    cout << "No accounts to display.\n";
                } else {
                    for (const auto& acc : accounts)
                        acc.display();
                }
            }
            else if (choice == 7) {
                int accNo;
                cout << "Enter Account No to delete: ";
                cin >> accNo;
                int idx = findAccountIndex(accounts, accNo);
                if (idx == -1) throw runtime_error("Account not found.");
                accounts.erase(accounts.begin() + idx);
                cout << "Account deleted.\n";
            }
            else if (choice == 8) {
                saveAccounts(accounts);
                cout << "Data saved. Goodbye!\n";
            }
            else {
                cout << "Invalid choice.\n";
            }
        }
        catch (const exception& e) {
            cout << "Error: " << e.what() << "\n";
        }

    } while (choice != 8);

    return 0;
}
