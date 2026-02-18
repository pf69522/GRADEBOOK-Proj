#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

const int NUM_TESTS = 3;     // Global constant for number of test scores
const int MAX_STUDENTS = 100;

// Function Prototypes
int readData(string names[], double scores[][NUM_TESTS]);
void calculateAverages(double scores[][NUM_TESTS], double averages[], int count);
char getLetterGrade(double average);
void printReport(string names[], double averages[], int count);

int main()
{
    string names[MAX_STUDENTS];
    double scores[MAX_STUDENTS][NUM_TESTS];
    double averages[MAX_STUDENTS];

    int studentCount = readData(names, scores);

    calculateAverages(scores, averages, studentCount);

    printReport(names, averages, studentCount);

    return 0;
}

// Function to read student data from file
int readData(string names[], double scores[][NUM_TESTS])
{
    ifstream infile("grades.txt");

    if (!infile)
    {
        cout << "Error opening file!" << endl;
        return 0;
    }

    int count = 0;

    while (infile >> names[count])
    {
        for (int i = 0; i < NUM_TESTS; i++)
        {
            infile >> scores[count][i];
        }
        count++;
    }

    infile.close();
    return count;
}

// Function to calculate averages
void calculateAverages(double scores[][NUM_TESTS], double averages[], int count)
{
    for (int i = 0; i < count; i++)
    {
        double total = 0;

        for (int j = 0; j < NUM_TESTS; j++)
        {
            total += scores[i][j];
        }

        averages[i] = total / NUM_TESTS;
    }
}

// Function to assign letter grade
char getLetterGrade(double average)
{
    if (average >= 90)
        return 'A';
    else if (average >= 80)
        return 'B';
    else if (average >= 70)
        return 'C';
    else if (average >= 60)
        return 'D';
    else
        return 'F';
}

// Function to print formatted report
void printReport(string names[], double averages[], int count)
{
    cout << left << setw(20) << "Student Name"
        << setw(15) << "Average"
        << setw(10) << "Grade" << endl;

    cout << "--------------------------------------------" << endl;

    for (int i = 0; i < count; i++)
    {
        cout << left << setw(20) << names[i]
            << setw(15) << fixed << setprecision(2) << averages[i]
            << setw(10) << getLetterGrade(averages[i]) << endl;
    }
}