#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
using namespace std;

// Global constant number of tests
const int MAX_TESTS = 5;
const int MAX_STUDENTS = 100;

// Function prototypes
int readData(ifstream& inFile, string names[], double scores[][MAX_TESTS]);
void calculateAverages(double scores[][MAX_TESTS], double averages[], int numStudents);
char getLetterGrade(double average);
void printReport(string names[], double scores[][MAX_TESTS], double averages[], int numStudents);

int main() {
    ifstream inFile("StudentGrades.txt");
    if (!inFile) {
        cout << "Error: Could not open StudentGrades.txt\n";
        return 1;
    }

    string names[MAX_STUDENTS];
    double scores[MAX_STUDENTS][MAX_TESTS];
    double averages[MAX_STUDENTS];
    int numStudents = 0;

    // Read Data, Calculate average, Print report
    numStudents = readData(inFile, names, scores);
    calculateAverages(scores, averages, numStudents);

    printReport(names, scores, averages, numStudents);

    return 0;
}

// Reads data from file into arrays
int readData(ifstream& inFile, string names[], double scores[][MAX_TESTS]) {
    int studentCount = 0;
    while (inFile >> names[studentCount]) {
        for (int i = 0; i < MAX_TESTS; i++) {
            inFile >> scores[studentCount][i];
        }
        studentCount++;
    }
    return studentCount;
}

// Calculates averages for each student
void calculateAverages(double scores[][MAX_TESTS], double averages[], int numStudents) {
    for (int i = 0; i < numStudents; i++) {
        double sum = 0;
        for (int j = 0; j < MAX_TESTS; j++) {
            sum += scores[i][j];
        }
        averages[i] = sum / MAX_TESTS;
    }
}

// Converts average score to letter grade
char getLetterGrade(double average) {
    if (average >= 90) return 'A';
    else if (average >= 80) return 'B';
    else if (average >= 70) return 'C';
    else if (average >= 60) return 'D';
    else return 'F';
}

// Prints report with names, averages, and letter grades
void printReport(string names[], double scores[][MAX_TESTS], double averages[], int numStudents) {
    cout << left << setw(15) << "Name"
        << setw(20) << "Average Score"
        << setw(15) << "Letter Grade" << endl;
    cout << string(50, '-') << endl;

    for (int i = 0; i < numStudents; i++) {
        cout << left << setw(15) << names[i]
            << setw(20) << fixed << setprecision(2) << averages[i]
            << setw(15) << getLetterGrade(averages[i]) << endl;
    }
}
