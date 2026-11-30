#include <iostream>
#include <string>
using namespace std;

class RegistrationHashTable
{
private:
    static const int SIZE = 10;
    int registrationID[SIZE];
    string studentName[SIZE];
    string courseCode[SIZE];

public:
    RegistrationHashTable()
    {
        for (int i = 0; i < SIZE; i++)
        {
            registrationID[i] = -1; // -1 means empty
            studentName[i] = "";
            courseCode[i] = "";
        }
    }

    int hashFunction(int id)
    {
        return id % SIZE;
    }

    void insert(int id, string name, string course)
    {
        int index = hashFunction(id);

        for (int i = 0; i < SIZE; i++)
        {
            int newIndex = (index + i) % SIZE;

            if (registrationID[newIndex] == -1)
            {
                registrationID[newIndex] = id;
                studentName[newIndex] = name;
                courseCode[newIndex] = course;

                cout << name << " inserted at index "
                     << newIndex << endl;
                return;
            }
            else
            {
                cout << "Collision at index " << newIndex << endl;
            }
        }

        cout << "Hash table is full. Cannot insert " << name << endl;
    }

    void display()
    {
        cout << "\nUNIVERSITY COURSE REGISTRATION RECORDS\n";
        cout << "Index\tRegistration ID\tStudent Name\tCourse Code\n";

        for (int i = 0; i < SIZE; i++)
        {
            cout << i << "\t";

            if (registrationID[i] == -1)
            {
                cout << "Empty\n";
            }
            else
            {
                cout << registrationID[i] << "\t\t"
                     << studentName[i] << "\t\t"
                     << courseCode[i] << endl;
            }
        }
    }
};

int main()
{
    RegistrationHashTable university;

    university.insert(401, "Usman", "CS101");
    university.insert(411, "Fatima", "AI201");
    university.insert(421, "Hamza", "SE301");
    university.insert(406, "Zain", "CS102");
    university.insert(416, "Maryam", "AI202");
    university.insert(426, "Hassan", "SE302");
    university.insert(408, "Ayesha", "CS103");

    university.display();

    return 0;
}
