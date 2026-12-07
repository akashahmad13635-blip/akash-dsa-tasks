
#include <iostream>
#include <string>
using namespace std;

class Employee
{
public:
    int id;
    string name;
    double salary;

    Employee()
    {
        id = 0;
        name = "";
        salary = 0;
    }

    Employee(int i, string n, double s)
    {
        id = i;
        name = n;
        salary = s;
    }
};

class Node
{
public:
    Employee data;
    Node* next;

    Node(Employee e)
    {
        data = e;
        next = NULL;
    }
};

class HashTable
{
private:
    static const int SIZE = 10;
    Node* table[SIZE];

    int hashFunction(int id)
    {
        return id % SIZE;
    }

public:
    HashTable()
    {
        for(int i = 0; i < SIZE; i++)
            table[i] = NULL;
    }

    void insert(Employee e)
    {
        int index = hashFunction(e.id);
        Node* temp = table[index];

        while(temp != NULL)
        {
            if(temp->data.id == e.id)
            {
                cout << "Employee ID already exists!\n";
                return;
            }
            temp = temp->next;
        }

        Node* newNode = new Node(e);
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Employee inserted successfully!\n";
    }

    void search(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while(temp != NULL)
        {
            if(temp->data.id == id)
            {
                cout << "\nEmployee Found!\n";
                cout << "ID: " << temp->data.id << endl;
                cout << "Name: " << temp->data.name << endl;
                cout << "Salary: " << temp->data.salary << endl;
                return;
            }
            temp = temp->next;
        }

        cout << "Employee not found!\n";
    }

    void deleteEmployee(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];
        Node* previous = NULL;

        while(temp != NULL)
        {
            if(temp->data.id == id)
            {
                if(previous == NULL)
                    table[index] = temp->next;
                else
                    previous->next = temp->next;

                delete temp;
                cout << "Employee deleted successfully!\n";
                return;
            }

            previous = temp;
            temp = temp->next;
        }

        cout << "Employee not found!\n";
    }

    void update(int id, string newName,
                double newSalary)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while(temp != NULL)
        {
            if(temp->data.id == id)
            {
                temp->data.name = newName;
                temp->data.salary = newSalary;

                cout << "Employee updated successfully!\n";
                return;
            }
            temp = temp->next;
        }

        cout << "Employee not found!\n";
    }

    void display()
    {
        cout << "\n===== EMPLOYEE HASH TABLE =====\n";

        for(int i = 0; i < SIZE; i++)
        {
            cout << "Index " << i << ": ";

            Node* temp = table[i];

            while(temp != NULL)
            {
                cout << "[ID: " << temp->data.id
                     << ", Name: " << temp->data.name
                     << ", Salary: " << temp->data.salary
                     << "] -> ";

                temp = temp->next;
            }

            cout << "NULL\n";
        }
    }

    ~HashTable()
    {
        for(int i = 0; i < SIZE; i++)
        {
            Node* temp = table[i];

            while(temp != NULL)
            {
                Node* nextNode = temp->next;
                delete temp;
                temp = nextNode;
            }
        }
    }
};

int main()
{
    HashTable employees;

    employees.insert(Employee(301, "Ali", 50000));
    employees.insert(Employee(311, "Ahmed", 60000));
    employees.insert(Employee(321, "Usman", 55000));
    employees.insert(Employee(302, "Hassan", 70000));
    employees.insert(Employee(312, "Bilal", 65000));
    employees.insert(Employee(322, "Danish", 75000));

    employees.display();

    cout << "\n--- SEARCHING ---\n";
    employees.search(311);

    cout << "\n--- UPDATING ---\n";
    employees.update(311, "Ahmed Khan", 85000);
    employees.display();

    cout << "\n--- DELETION ---\n";
    employees.deleteEmployee(321);
    employees.display();

    return 0;
}

