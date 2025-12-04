// banking_manager.cpp
// Stable interactive Banking Transaction Manager with Fraud Detection
// Includes runtime view/set of fraud threshold
// Authors: Juhaer Ahnaf, Mst. Sifat Aktari

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// -----------------------------
// Data structures & types
// -----------------------------
struct Account {
    int accNo;
    string name;
    double balance;
    Account *left, *right;
    Account(int no, const string& nm, double bal)
        : accNo(no), name(nm), balance(bal), left(nullptr), right(nullptr) {}
};

enum TxType { DEPOSIT, WITHDRAW };

struct Transaction {
    TxType type;
    int accNo;
    double amount;
    double prevBalance;
    ll seq;
    Transaction() = default;
    Transaction(TxType t, int a, double amt, double prev, ll s)
        : type(t), accNo(a), amount(amt), prevBalance(prev), seq(s) {}
};

struct FraudRecord {
    TxType type;
    int accNo;
    double amount;
    ll seq;
    FraudRecord(TxType t, int a, double amt, ll s)
        : type(t), accNo(a), amount(amt), seq(s) {}
};

// -----------------------------
// Robust input helpers
// -----------------------------
int readInt(const string &prompt) {
    while (true) {
        cout << prompt << flush;
        string line;
        getline(cin, line);
        stringstream ss(line);
        int value;
        if (ss >> value) return value;
        cout << "Invalid input. Please enter a valid integer.\n";
    }
}

double readDouble(const string &prompt) {
    while (true) {
        cout << prompt << flush;
        string line;
        getline(cin, line);
        stringstream ss(line);
        double value;
        if (ss >> value) return value;
        cout << "Invalid input. Please enter a valid number.\n";
    }
}

string readLine(const string &prompt) {
    cout << prompt << flush;
    string s;
    getline(cin, s);
    return s;
}

// -----------------------------
// BST functions
// -----------------------------
Account* insertAccount(Account* root, int accNo, const string& name, double balance, bool &inserted) {
    if (!root) {
        inserted = true;
        return new Account(accNo, name, balance);
    }
    if (accNo == root->accNo) {
        inserted = false;
        return root;
    }
    if (accNo < root->accNo)
        root->left = insertAccount(root->left, accNo, name, balance, inserted);
    else
        root->right = insertAccount(root->right, accNo, name, balance, inserted);
    return root;
}

Account* findAccountIter(Account* root, int accNo) {
    while (root) {
        if (accNo == root->accNo) return root;
        root = (accNo < root->accNo) ? root->left : root->right;
    }
    return nullptr;
}

void inorderPrint(Account* root) {
    if (!root) return;
    inorderPrint(root->left);
    cout << "Account No: " << root->accNo
         << " | Name: " << root->name
         << " | Balance: " << fixed << setprecision(2) << root->balance << "\n";
    inorderPrint(root->right);
}

void freeBST(Account* root) {
    if (!root) return;
    freeBST(root->left);
    freeBST(root->right);
    delete root;
}

// -----------------------------
// Manager class (with threshold access)
// -----------------------------
class BankManager {
private:
    Account* root;
    stack<Transaction> txStack;
    queue<FraudRecord> fraudQ;
    double fraudThreshold;
    ll seqCounter;

public:
    BankManager(double threshold = 100000.0) {
        root = nullptr;
        fraudThreshold = threshold;
        seqCounter = 1;
    }

    ~BankManager() { freeBST(root); }

    bool addAccount(int accNo, const string &name, double initBalance) {
        bool inserted = false;
        root = insertAccount(root, accNo, name, initBalance, inserted);
        return inserted;
    }

    bool deposit(int accNo, double amount) {
        Account* acc = findAccountIter(root, accNo);
        if (!acc) return false;
        double prev = acc->balance;
        acc->balance += amount;
        txStack.push(Transaction(DEPOSIT, accNo, amount, prev, seqCounter++));
        if (amount >= fraudThreshold)
            fraudQ.push(FraudRecord(DEPOSIT, accNo, amount, seqCounter - 1));
        return true;
    }

    bool withdraw(int accNo, double amount) {
        Account* acc = findAccountIter(root, accNo);
        if (!acc || acc->balance < amount) return false;
        double prev = acc->balance;
        acc->balance -= amount;
        txStack.push(Transaction(WITHDRAW, accNo, amount, prev, seqCounter++));
        if (amount >= fraudThreshold)
            fraudQ.push(FraudRecord(WITHDRAW, accNo, amount, seqCounter - 1));
        return true;
    }

    bool undoLastTransaction() {
        if (txStack.empty()) return false;
        Transaction tx = txStack.top(); txStack.pop();
        Account* acc = findAccountIter(root, tx.accNo);
        if (!acc) return false;
        acc->balance = tx.prevBalance;
        return true;
    }

    void showAllAccounts() {
        if (!root) {
            cout << "No accounts found.\n";
            return;
        }
        cout << "\n--- All Accounts ---\n";
        inorderPrint(root);
        cout << "---------------------\n";
    }

    void showFraudQueue() {
        if (fraudQ.empty()) {
            cout << "Fraud queue is empty.\n";
            return;
        }
        cout << "\n--- Fraud Records ---\n";
        queue<FraudRecord> q = fraudQ;
        int idx = 1;
        while (!q.empty()) {
            FraudRecord f = q.front(); q.pop();
            cout << idx++ << ") Account: " << f.accNo
                 << " | Type: " << (f.type == DEPOSIT ? "Deposit" : "Withdraw")
                 << " | Amount: " << fixed << setprecision(2) << f.amount
                 << " | Seq: " << f.seq << "\n";
        }
        cout << "----------------------\n";
    }

    void showLastTransaction() {
        if (txStack.empty()) {
            cout << "No transactions available.\n";
            return;
        }
        Transaction t = txStack.top();
        cout << "Last Transaction → Acc: " << t.accNo
             << " | Type: " << (t.type == DEPOSIT ? "Deposit" : "Withdraw")
             << " | Amount: " << fixed << setprecision(2) << t.amount << "\n";
    }

    double getThreshold() const { return fraudThreshold; }
    void setThreshold(double t) { fraudThreshold = t; }
};

// -----------------------------
// MAIN PROGRAM (MENU FIRST)
// -----------------------------
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "=============================================\n";
    cout << "   Banking Transaction Manager (Project 3)   \n";
    cout << "   Authors: Juhaer Ahnaf & Mst. Sifat Aktari\n";
    cout << "=============================================\n";

    BankManager manager; // default fraud threshold = 100000

    while (true) {
        cout << "\n========== MENU ==========\n";
        cout << "1) Add Account\n";
        cout << "2) Deposit\n";
        cout << "3) Withdraw\n";
        cout << "4) Undo Last Transaction\n";
        cout << "5) Show All Accounts\n";
        cout << "6) Show Fraud Queue\n";
        cout << "7) Show Last Transaction\n";
        cout << "8) View / Set Fraud Threshold\n";
        cout << "9) Exit\n";
        cout << "==========================\n";

        int choice = readInt("Choose (1-9): ");

        if (choice == 1) {
            int acc = readInt("Account number: ");
            string name = readLine("Account holder name: ");
            double bal = readDouble("Initial balance: ");
            if (manager.addAccount(acc, name, bal))
                cout << "Account added.\n";
            else
                cout << "Account already exists.\n";
        }
        else if (choice == 2) {
            int acc = readInt("Deposit -> Account number: ");
            double amt = readDouble("Amount: ");
            if (manager.deposit(acc, amt)) {
                cout << "Deposit successful.\n";
                if (amt >= manager.getThreshold()) cout << "[!] Suspicious transaction recorded.\n";

            } else cout << "Deposit failed.\n";
        }
        else if (choice == 3) {
            int acc = readInt("Withdraw -> Account number: ");
            double amt = readDouble("Amount: ");
            if (manager.withdraw(acc, amt)) {
                cout << "Withdrawal successful.\n";
                if (amt >= manager.getThreshold()) cout << "[!] Suspicious transaction recorded.\n";
;
            } else cout << "Withdrawal failed.\n";
        }
        else if (choice == 4) {
            if (manager.undoLastTransaction())
                cout << "Undo complete.\n";
            else
                cout << "Undo failed.\n";
        }
        else if (choice == 5) manager.showAllAccounts();
        else if (choice == 6) manager.showFraudQueue();
        else if (choice == 7) manager.showLastTransaction();
        else if (choice == 8) {
            cout << "Current fraud threshold: " << fixed << setprecision(2) << manager.getThreshold() << "\n";
            double t = readDouble("Enter new fraud threshold (or same to keep): ");
            manager.setThreshold(t);
            cout << "Fraud threshold updated to " << fixed << setprecision(2) << manager.getThreshold() << "\n";
        }
        else if (choice == 9) {
            cout << "Goodbye!\n";
            break;
        }
        else cout << "Invalid choice.\n";
    }

    return 0;
}
