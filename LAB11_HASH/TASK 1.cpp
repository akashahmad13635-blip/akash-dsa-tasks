
#include <iostream>
#include <string>
using namespace std;

class Student
{
public:
    int id;
    string name;
    string department;

    Student()
    {
        id = 0;
        name = "";
        department = "";
    }

    Student(int i, string n, string d)
    {
        id = i;
        name = n;
        department = d;
    }
};

class Node
{
public:
    Student data;
    Node* next;

    Node(Student s)
    {
        data = s;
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

    void insert(Student s)
    {
        int index = hashFunction(s.id);

        Node* temp = table[index];

        while(temp != NULL)
        {
            if(temp->data.id == s.id)
            {
                cout << "Student ID already exists!\n";
                return;
            }
            temp = temp->next;
        }

        Node* newNode = new Node(s);
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Student inserted successfully!\n";
    }

    void search(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while(temp != NULL)
        {
            if(temp->data.id == id)
            {
                cout << "Student Found!\n";
                cout << "ID: " << temp->data.id << endl;
                cout << "Name: " << temp->data.name << endl;
                cout << "Department: "
                     << temp->data.department << endl;
                return;
            }
            temp = temp->next;
        }

        cout << "Student not found!\n";
    }

    void deleteStudent(int id)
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
                cout << "Student deleted successfully!\n";
                return;
            }

            previous = temp;
            temp = temp->next;
        }

        cout << "Student not found!\n";
    }

    void update(int id, string newName,
                string newDepartment)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while(temp != NULL)
        {
            if(temp->data.id == id)
            {
                temp->data.name = newName;
                temp->data.department = newDepartment;

                cout << "Student updated successfully!\n";
                return;
            }
            temp = temp->next;
        }

        cout << "Student not found!\n";
    }

    void display()
    {
        cout << "\n===== STUDENT HASH TABLE =====\n";

        for(int i = 0; i < SIZE; i++)
        {
            cout << "Index " << i << ": ";

            Node* temp = table[i];
            int count = 0;

            while(temp != NULL)
            {
                cout << "[" << temp->data.id << ", "
                     << temp->data.name << "] -> ";

                count++;
                temp = temp->next;
            }

            cout << "NULL";
            cout << " | Total Students: " << count << endl;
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
    HashTable students;

    students.insert(Student(105, "Ali", "AI"));
    students.insert(Student(115, "Ahmed", "CS"));
    students.insert(Student(125, "Usman", "DS"));
    students.insert(Student(135, "Hassan", "AI"));
    students.insert(Student(106, "Bilal", "CS"));
    students.insert(Student(116, "Danish", "DS"));
    students.insert(Student(126, "Akash", "AI"));

    students.display();

    cout << "\n--- SEARCHING ---\n";
    students.search(115);

    cout << "\n--- UPDATING ---\n";
    students.update(115, "Ahmed Khan", "AI");
    students.display();

    cout << "\n--- DELETION ---\n";
    students.deleteStudent(125);
    students.display();

    return 0;
}

