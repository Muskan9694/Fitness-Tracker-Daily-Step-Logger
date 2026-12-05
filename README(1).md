# Fitness Tracker – Daily Step Logger (P171)

## Project details
- **Language:** C++
- **Subject:** Object-Oriented Programming
- **Assigned concept:** Constructors and Destructors
- **Project ID:** P171

## Description
The Fitness Tracker Daily Step Logger is a console-based C++ application. It stores a user's name and daily step goal, records step counts for up to seven days, and displays a weekly activity report.

## OOP concepts demonstrated
1. **Default constructor:** initializes a tracker with the default profile and a 5,000-step goal.
2. **Parameterized constructor:** initializes the user's name and selected daily goal.
3. **Copy constructor:** creates another tracker with a separate copy of the step array (deep copy).
4. **Inheritance:** `FitnessTracker` derives from `UserProfile`.
5. **Base-class constructor calls:** derived constructors initialize the `UserProfile` base class.
6. **Destructor:** `FitnessTracker` releases its dynamically allocated step array using `delete[]`.
7. **Object life cycle:** constructor and destructor messages show when objects are created and destroyed.

## How to compile and run

### Using g++
```bash
g++ FitnessTracker.cpp -o FitnessTracker
./FitnessTracker
```

On Windows:
```bash
g++ FitnessTracker.cpp -o FitnessTracker.exe
FitnessTracker.exe
```

You can also open `FitnessTracker.cpp` in Code::Blocks, Dev-C++, or Visual Studio Code with a C++ compiler installed.

## How to use
1. Enter the user's name.
2. Enter a positive daily step goal.
3. Choose **1** to add a day's steps (up to seven days).
4. Choose **2** to display the report.
5. Choose **3** to demonstrate copying the tracker.
6. Choose **4** to exit.

## Expected learning outcome
The project demonstrates safe object initialization, constructor overloading, copy construction, inheritance, dynamic memory allocation, deep copying, and memory release through destructors.
