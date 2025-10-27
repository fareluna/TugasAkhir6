#include <iostream>
using namespace std;

const int SIZE = 10;

struct Employee {
    int id;
    string name;
    string position;
    Employee* next;
};

void initTable(Employee* table[]) {
    for (int i = 0; i < SIZE; i++) table[i] = nullptr;
}

int hashFunction(int id) { 
    return (id % SIZE + SIZE) % SIZE;
}

void addEmployee(Employee* table[], int id, string name, string position) {
    int index = hashFunction(id);
    Employee* current = table[index];
    
    while (current != nullptr) {
        if (current->id == id) {
            current->name = name;
            current->position = position;
            cout << "Update: ID " << id << endl;
            return;
        }
        current = current->next;
    }

    Employee* newEmp = new Employee{id, name, position, table[index]};
    table[index] = newEmp;
    cout << "Added: " << name << " (ID:" << id << ")" << endl;
}

void findEmployee(Employee* table[], int id) {
    int index = hashFunction(id);
    Employee* current = table[index];
    
    while (current != nullptr) {
        if (current->id == id) {
            cout << "Found: " << current->name << " - " << current->position << endl;
            return;
        }
        current = current->next;
    }
    cout << "ID " << id << " not found" << endl;
}

void displayEmployees(Employee* table[]) {
    cout << "\n=== ALL EMPLOYEES ===" << endl;
    for (int i = 0; i < SIZE; i++) {
        cout << i+1 << ": ";
        Employee* current = table[i];
        while (current != nullptr) {
            cout << "[" << current->id << ":" << current->name << "] -> ";
            current = current->next;
        }
        cout << "NULL" << endl;
    }
}

int main() {
    Employee* employeeTable[SIZE];
    initTable(employeeTable);

    cout << "\n=== EMPLOYEE SYSTEM ===" << endl;
    
    addEmployee(employeeTable, 215, "Dokja", "Manager");
    addEmployee(employeeTable, 118, "Cale", "Developer");
    addEmployee(employeeTable, 320, "Yoojin", "Designer");
    addEmployee(employeeTable, 215, "Dokja", "Senior Manager");
    
    displayEmployees(employeeTable);
    
    cout << endl;
    
    findEmployee(employeeTable, 118);
    findEmployee(employeeTable, 999);

    return 0;
}