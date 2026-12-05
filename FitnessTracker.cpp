#include <iostream>
#include <string>
#include <limits>
using namespace std;

// Base class: stores the user's profile.
class UserProfile {
protected:
    string name;

public:
    // Default constructor
    UserProfile() : name("Guest") {
        cout << "UserProfile default constructor called." << endl;
    }

    // Parameterized constructor
    UserProfile(const string& userName) : name(userName) {
        cout << "UserProfile parameterized constructor called." << endl;
    }

    // Copy constructor
    UserProfile(const UserProfile& other) : name(other.name) {
        cout << "UserProfile copy constructor called." << endl;
    }

    // Virtual destructor
    virtual ~UserProfile() {
        cout << "UserProfile destructor called." << endl;
    }
};

// Derived class: manages the fitness tracker's weekly step records.
class FitnessTracker : public UserProfile {
private:
    int dailyGoal;
    int* steps;       // Dynamically allocated array for up to 7 days
    int count;

public:
    // Default constructor
    FitnessTracker()
        : UserProfile(), dailyGoal(5000), steps(new int[7]{}), count(0) {
        cout << "FitnessTracker default constructor called." << endl;
    }

    // Parameterized constructor
    FitnessTracker(const string& userName, int goal)
        : UserProfile(userName),
          dailyGoal(goal > 0 ? goal : 5000),
          steps(new int[7]{}),
          count(0) {
        cout << "FitnessTracker parameterized constructor called." << endl;
    }

    // Copy constructor: performs a deep copy of the dynamic array.
    FitnessTracker(const FitnessTracker& other)
        : UserProfile(other),
          dailyGoal(other.dailyGoal),
          steps(new int[7]{}),
          count(other.count) {
        for (int i = 0; i < count; ++i) {
            steps[i] = other.steps[i];
        }
        cout << "FitnessTracker copy constructor called." << endl;
    }

    // Add step count for one day.
    void addSteps() {
        if (count >= 7) {
            cout << "All 7 days have already been recorded." << endl;
            return;
        }

        int value;
        cout << "Enter steps for Day " << count + 1 << ": ";
        if (!(cin >> value) || value < 0) {
            cout << "Please enter a valid non-negative number." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        steps[count] = value;
        ++count;
        cout << "Step count saved." << endl;
    }

    // Display weekly report.
    void displayReport() const {
        int total = 0;
        int daysGoalAchieved = 0;

        cout << "\n========== FITNESS REPORT ==========\n";
        cout << "User name       : " << name << '\n';
        cout << "Daily step goal : " << dailyGoal << '\n';

        if (count == 0) {
            cout << "No daily step records have been added yet.\n";
        }

        for (int i = 0; i < count; ++i) {
            cout << "Day " << i + 1 << "           : " << steps[i] << " steps";
            if (steps[i] >= dailyGoal) {
                cout << " (Goal achieved)";
                ++daysGoalAchieved;
            } else {
                cout << " (Goal not achieved)";
            }
            cout << '\n';
            total += steps[i];
        }

        cout << "------------------------------------\n";
        cout << "Total steps     : " << total << '\n';

        if (count > 0) {
            cout << "Average per day : " << total / count << '\n';
            cout << "Days goal met   : " << daysGoalAchieved
                 << " out of " << count << '\n';
        }

        cout << "====================================\n";
    }

    // Destructor: releases dynamically allocated memory.
    ~FitnessTracker() override {
        delete[] steps;
        steps = nullptr;
        cout << "FitnessTracker destructor called; step memory released."
             << endl;
    }
};

int main() {
    cout << "===== FITNESS TRACKER: DAILY STEP LOGGER =====\n\n";

    // Demonstrates the default constructor.
    cout << "--- Creating a default tracker ---\n";
    FitnessTracker defaultTracker;

    string userName;
    int goal;

    cout << "\nEnter user name: ";
    getline(cin, userName);
    if (userName.empty()) {
        userName = "Guest";
    }

    cout << "Enter daily step goal: ";
    while (!(cin >> goal) || goal <= 0) {
        cout << "Please enter a positive step goal: ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    // Demonstrates the parameterized constructor.
    cout << "\n--- Creating your tracker ---\n";
    FitnessTracker user(userName, goal);

    int choice;
    do {
        cout << "\n------------- MENU -------------\n";
        cout << "1. Add daily steps\n";
        cout << "2. Display fitness report\n";
        cout << "3. Copy tracker and display copied report\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
        case 1:
            user.addSteps();
            break;

        case 2:
            user.displayReport();
            break;

        case 3: {
            // Demonstrates the copy constructor and deep copying.
            cout << "\n--- Creating a copy of the tracker ---\n";
            FitnessTracker copiedUser(user);
            cout << "\nCopied tracker's report:\n";
            copiedUser.displayReport();
            cout << "Copied tracker will now be destroyed when this option ends.\n";
            break;
        }

        case 4:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Please choose an option from 1 to 4.\n";
        }
    } while (choice != 4);

    cout << "\nMain function is ending. Remaining objects will be destroyed.\n";
    return 0;
}
