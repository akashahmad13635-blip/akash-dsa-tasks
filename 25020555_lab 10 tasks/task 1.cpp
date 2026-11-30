#include <iostream>
#include <string>
using namespace std;

class PatientHashTable
{
private:
    static const int SIZE = 10;
    int patientID[SIZE];
    string patientName[SIZE];
    string disease[SIZE];

public:
    PatientHashTable()
    {
        for (int i = 0; i < SIZE; i++)
        {
            patientID[i] = -1; // -1 means empty
            patientName[i] = "";
            disease[i] = "";
        }
    }

    int hashFunction(int id)
    {
        return id % SIZE;
    }

    void insert(int id, string name, string patientDisease)
    {
        int index = hashFunction(id);

        for (int i = 0; i < SIZE; i++)
        {
            int newIndex = (index + i) % SIZE;

            if (patientID[newIndex] == -1)
            {
                patientID[newIndex] = id;
                patientName[newIndex] = name;
                disease[newIndex] = patientDisease;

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
        cout << "\nHOSPITAL PATIENT RECORDS\n";
        cout << "Index\tPatient ID\tPatient Name\tDisease\n";

        for (int i = 0; i < SIZE; i++)
        {
            cout << i << "\t";

            if (patientID[i] == -1)
            {
                cout << "Empty\n";
            }
            else
            {
                cout << patientID[i] << "\t\t"
                     << patientName[i] << "\t\t"
                     << disease[i] << endl;
            }
        }
    }
};

int main()
{
    PatientHashTable hospital;

    hospital.insert(201, "Ahmed", "Fever");
    hospital.insert(211, "Sara", "Flu");
    hospital.insert(221, "Ali", "Diabetes");
    hospital.insert(205, "Hassan", "Allergy");
    hospital.insert(215, "Ayesha", "Asthma");
    hospital.insert(208, "Bilal", "Fever");

    hospital.display();

    return 0;
}
