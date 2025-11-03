#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <string>
using namespace std;

class Expense {
    string category;
    string description;
    double amount;
    string date;

public:
    Expense() {}
    Expense(string c, string d, double a, string dt)
        : category(c), description(d), amount(a), date(dt) {}

    void display() const {
        cout << left << setw(12) << category
             << setw(20) << description
             << setw(10) << amount
             << setw(12) << date << endl;
    }

    string getCategory() const { return category; }
    double getAmount() const { return amount; }

    // Save to file
    void save(ofstream &fout) const {
        fout << category << "|" << description << "|" << amount << "|" << date << "\n";
    }

    // Load from file
    static Expense load(const string &line) {
        string c, d, dt;
        double a;
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);

        c = line.substr(0, p1);
        d = line.substr(p1 + 1, p2 - p1 - 1);
        a = stod(line.substr(p2 + 1, p3 - p2 - 1));
        dt = line.substr(p3 + 1);

        return Expense(c, d, a, dt);
    }
};

class ExpenseTracker {
    vector<Expense> expenses;
    string filename;

public:
    ExpenseTracker(string fname) : filename(fname) {
        loadFromFile();
    }

    void addExpense() {
        string c, d, dt;
        double a;
        cout << "Enter category: ";
        getline(cin, c);
        cout << "Enter description: ";
        getline(cin, d);
        cout << "Enter amount: ";
        cin >> a;
        cin.ignore();
        cout << "Enter date (DD/MM/YYYY): ";
        getline(cin, dt);

        expenses.push_back(Expense(c, d, a, dt));
        saveToFile();
        cout << "Expense added successfully!\n";
    }

    void displayExpenses() const {
        cout << left << setw(12) << "Category"
             << setw(20) << "Description"
             << setw(10) << "Amount"
             << setw(12) << "Date" << endl;
        cout << "------------------------------------------------------\n";
        for (const auto &e : expenses) {
            e.display();
        }
    }

    void totalExpenses() const {
        double total = 0;
        for (const auto &e : expenses) total += e.getAmount();
        cout << "Total Expenses: " << total << endl;
    }

    void categoryWiseTotal() const {
        cout << "\nCategory-wise Totals:\n";
        for (size_t i = 0; i < expenses.size(); i++) {
            string cat = expenses[i].getCategory();
            double sum = 0;
            for (size_t j = 0; j < expenses.size(); j++) {
                if (expenses[j].getCategory() == cat) sum += expenses[j].getAmount();
            }
            cout << cat << " : " << sum << endl;
        }
    }

    void saveToFile() const {
        ofstream fout(filename);
        for (const auto &e : expenses) e.save(fout);
    }

    void loadFromFile() {
        ifstream fin(filename);
        string line;
        while (getline(fin, line)) {
            if (!line.empty()) expenses.push_back(Expense::load(line));
        }
    }
};

int main() {
    ExpenseTracker tracker("expenses.dat");
    int choice;
    do {
        cout << "\n===== Expense Tracker =====\n";
        cout << "1. Add Expense\n";
        cout << "2. Display All Expenses\n";
        cout << "3. Show Total Expenses\n";
        cout << "4. Show Category-wise Totals\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1: tracker.addExpense(); break;
            case 2: tracker.displayExpenses(); break;
            case 3: tracker.totalExpenses(); break;
            case 4: tracker.categoryWiseTotal(); break;
            case 5: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n";
        }
    } while (choice != 5);

    return 0;
}