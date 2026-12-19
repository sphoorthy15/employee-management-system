#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

using namespace std;

struct Employee {
    int id;
    string name;
    string department;
    double salary;
};

int findEmployeeIndex(const vector<Employee>& employees, int id) {
    for (int i = 0; i < static_cast<int>(employees.size()); i++) {
        if (employees[i].id == id) {
            return i;
        }
    }
    return -1;
}

void addEmployee(vector<Employee>& employees) {
    Employee employee;

    cout << "\nEnter employee ID: ";
    cin >> employee.id;

    if (findEmployeeIndex(employees, employee.id) != -1) {
        cout << "An employee with that ID already exists.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter employee name: ";
    getline(cin, employee.name);

    cout << "Enter department: ";
    getline(cin, employee.department);

    cout << "Enter salary: $";
    cin >> employee.salary;

    employees.push_back(employee);

    cout << "Employee added successfully.\n";
}

void displayEmployees(const vector<Employee>& employees) {
    if (employees.empty()) {
        cout << "\nNo employees found.\n";
        return;
    }

    cout << "\n"
         << left
         << setw(10) << "ID"
         << setw(25) << "Name"
         << setw(20) << "Department"
         << "Salary\n";

    cout << string(70, '-') << '\n';

    for (const Employee& employee : employees) {
        cout << left
             << setw(10) << employee.id
             << setw(25) << employee.name
             << setw(20) << employee.department
             << "$" << fixed << setprecision(2)
             << employee.salary << '\n';
    }
}

void searchEmployee(const vector<Employee>& employees) {
    int id;

    cout << "\nEnter employee ID to search: ";
    cin >> id;

    int index = findEmployeeIndex(employees, id);

    if (index == -1) {
        cout << "Employee not found.\n";
        return;
    }

    const Employee& employee = employees[index];

    cout << "\nEmployee found:\n";
    cout << "ID: " << employee.id << '\n';
    cout << "Name: " << employee.name << '\n';
    cout << "Department: " << employee.department << '\n';
    cout << "Salary: $" << fixed << setprecision(2)
         << employee.salary << '\n';
}

void updateEmployee(vector<Employee>& employees) {
    int id;

    cout << "\nEnter employee ID to update: ";
    cin >> id;

    int index = findEmployeeIndex(employees, id);

    if (index == -1) {
        cout << "Employee not found.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "Enter new name: ";
    getline(cin, employees[index].name);

    cout << "Enter new department: ";
    getline(cin, employees[index].department);

    cout << "Enter new salary: $";
    cin >> employees[index].salary;

    cout << "Employee updated successfully.\n";
}

void deleteEmployee(vector<Employee>& employees) {
    int id;

    cout << "\nEnter employee ID to delete: ";
    cin >> id;

    int index = findEmployeeIndex(employees, id);

    if (index == -1) {
        cout << "Employee not found.\n";
        return;
    }

    employees.erase(employees.begin() + index);

    cout << "Employee deleted successfully.\n";
}

void sortEmployees(vector<Employee>& employees) {
    if (employees.empty()) {
        cout << "\nNo employees to sort.\n";
        return;
    }

    sort(employees.begin(), employees.end(),
         [](const Employee& first, const Employee& second) {
             return first.id < second.id;
         });

    cout << "\nEmployees sorted by ID.\n";
}

void showMenu() {
    cout << "\n========== Employee Management System ==========\n";
    cout << "1. Add Employee\n";
    cout << "2. Display All Employees\n";
    cout << "3. Search Employee\n";
    cout << "4. Update Employee\n";
    cout << "5. Delete Employee\n";
    cout << "6. Sort Employees by ID\n";
    cout << "7. Exit\n";
    cout << "================================================\n";
    cout << "Enter your choice: ";
}

int main() {
    vector<Employee> employees;
    int choice;

    cout << "Welcome to the Employee Management System!\n";

    do {
        showMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                addEmployee(employees);
                break;

            case 2:
                displayEmployees(employees);
                break;

            case 3:
                searchEmployee(employees);
                break;

            case 4:
                updateEmployee(employees);
                break;

            case 5:
                deleteEmployee(employees);
                break;

            case 6:
                sortEmployees(employees);
                break;

            case 7:
                cout << "\nGoodbye!\n";
                break;

            default:
                cout << "\nInvalid choice. Please choose 1-7.\n";
        }

    } while (choice != 7);

    return 0;
}
