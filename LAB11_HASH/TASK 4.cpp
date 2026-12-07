
#include <iostream>
#include <string>
using namespace std;

class Patient
{
public:
    int id;
    string name;
    int age;
    string doctor;

    Patient()
    {
        id = 0;
        name = "";
        age = 0;
        doctor = "";
    }

    Patient(int i, string n, int a, string d)
    {
        id = i;
        name = n;
        age = a;
        doctor = d;
    }
};

class Node
{
public:
    Patient data;
    Node* next;

    Node(Patient p)
    {
        data = p;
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

    void insert(Patient p)
    {
        int index = hashFunction(p.id);
        Node* temp = table[index];

        while(temp != NULL)
        {
            if(temp->data.id == p.id)
            {
                cout << "Patient ID already exists!\n";
                return;
            }
            temp = temp->next;
        }

        Node* newNode = new Node(p);
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Patient inserted successfully!\n";
    }

    void search(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while(temp != NULL)
        {
            if(temp->data.id == id)
            {
                cout << "\nPatient Found!\n";
                cout << "Patient ID: " << temp->data.id << endl;
                cout << "Name: " << temp->data.name << endl;
                cout << "Age: " << temp->data.age << endl;
                cout << "Doctor: " << temp->data.doctor << endl;
                return;
            }
            temp = temp->next;
        }

        cout << "Patient not found!\n";
    }

    void deletePatient(int id)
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
                cout << "Patient deleted successfully!\n";
                return;
            }

            previous = temp;
            temp = temp->next;
        }

        cout << "Patient not found!\n";
    }

    void update(int id, string newName,
                int newAge, string newDoctor)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while(temp != NULL)
        {
            if(temp->data.id == id)
            {
                temp->data.name = newName;
                temp->data.age = newAge;
                temp->data.doctor = newDoctor;

                cout << "Patient updated successfully!\n";
                return;
            }
            temp = temp->next;
        }

        cout << "Patient not found!\n";
    }

    void display()
    {
        cout << "\n===== HOSPITAL HASH TABLE =====\n";

        for(int i = 0; i < SIZE; i++)
        {
            cout << "Index " << i << ": ";

            Node* temp = table[i];

            while(temp != NULL)
            {
                cout << "[ID: " << temp->data.id
                     << ", Name: " << temp->data.name
                     << ", Age: " << temp->data.age
                     << ", Doctor: " << temp->data.doctor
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
    HashTable hospital;

    hospital.insert(Patient(401, "Ali", 25, "Dr. Ahmed"));
    hospital.insert(Patient(411, "Usman", 30, "Dr. Bilal"));
    hospital.insert(Patient(421, "Hassan", 35, "Dr. Khan"));
    hospital.insert(Patient(402, "Bilal", 28, "Dr. Ali"));
    hospital.insert(Patient(412, "Danish", 40, "Dr. Ahmed"));
    hospital.insert(Patient(422, "Ahmad", 32, "Dr. Usman"));
    hospital.insert(Patient(403, "Akash", 22, "Dr. Hassan"));

    hospital.display();

    cout << "\n--- SEARCHING ---\n";
    hospital.search(411);

    cout << "\n--- UPDATING ---\n";
    hospital.update(411, "Usman Khan", 31, "Dr. Ali");
    hospital.display();

    cout << "\n--- DELETION ---\n";
    hospital.deletePatient(421);
    hospital.display();

    return 0;
}

