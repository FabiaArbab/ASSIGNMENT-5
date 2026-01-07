#include <iostream>
#include <vector>
#include <fstream>
#include <iomanip>
#include <windows.h>


using namespace std;

void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

struct Employee {
    int id;
    string name;
    float monthlySalary;
};

int main() {
    vector<Employee> employees;
    int n;
    float threshold;

    setColor(13);
    cout << "Enter number of employees: ";
    setColor(7);
    cin >> n;


    for (int i = 0; i < n; i++) {
        Employee e;
        setColor(13);
        cout << "Enter details for employee " << i + 1 << endl;
        setColor(7);


        setColor(14);
        cout << "Employee ID: ";
        setColor(7);
        cin >> e.id;

        setColor(14);
        cout << "Employee Name: ";
        setColor(7);
        cin.ignore();
        getline(cin, e.name);

        setColor(14);
        cout << "Monthly Salary: ";
        setColor(7);

        cin >> e.monthlySalary;

        employees.push_back(e);
    }

    setColor(13);
    cout << "Enter yearly salary threshold: "<<endl;
    setColor(7);
    cin >> threshold;


    ofstream outFile("C:\\Users\\Administrator\\CLionProjects\\ASSIGNMENT-5\\high_salary.txt");

    if (!outFile) {
        setColor(4);
        cout << "Error: Unable to open file for writing!" << endl;
        setColor(7);
        return 1;
    }

    for (const auto& e : employees) {
        float yearlySalary = e.monthlySalary * 12;

        if (yearlySalary > threshold) {
            outFile << e.id << " "
                    << e.name << " "
                    << fixed << setprecision(2)
                    << yearlySalary << endl;
        }
    }

    outFile.close();
    setColor(12);
    cout << "High salary employees saved to file successfully." << endl;
    setColor(7);

    ifstream inFile("C:\\Users\\Administrator\\CLionProjects\\ASSIGNMENT-5\\high_salary.txt");

    if (!inFile) {

        setColor(4);
        cout << "Error: Unable to open file for reading!" << endl;
        setColor(7);

        return 1;
    }


    setColor(14);
    cout << "============================================="<<endl;
    cout << "   EMPLOYEE SALARY MANAGEMENT SYSTEM  "<<endl;
    cout << "============================================="<<endl;
    setColor(7);

    int id;
    string name;
    float yearlySalary;

    while (inFile >> id >> name >> yearlySalary) {
        setColor(2);
        cout << "..............................."<<endl;
        cout << " | " << " ID: " << id << " | "
             << " Name: " << name << " | "
             << " Yearly Salary: " << yearlySalary << " | " << endl;
        cout << "..............................."<<endl;
        setColor(7);
    }

    inFile.close();


    setColor(10);
    cout << "Program Executed Successfully!"<<endl;
    setColor(7);

    return 0;
}