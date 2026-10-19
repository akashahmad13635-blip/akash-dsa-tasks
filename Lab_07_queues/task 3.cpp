
#include <iostream>
using namespace std;

const int SIZE = 5;

struct Patient {
    int id;
    int priority;
};

class PriorityQueue {
private:
    Patient arr[SIZE];
    int count;

public:
    PriorityQueue() {
        count = 0;
    }

    void enqueue(int id, int priority) {
        if (count == SIZE) {
            cout << "Queue Overflow! No space for new patients.\n";
            return;
        }

        arr[count].id = id;
        arr[count].priority = priority;
        count++;

        cout << "Patient P" << id << " added with priority "
             << priority << ".\n";
    }

    void treatPatient() {
        if (count == 0) {
            cout << "Queue Underflow! No patients waiting.\n";
            return;
        }

        int highest = 0;

        for (int i = 1; i < count; i++) {
            if (arr[i].priority < arr[highest].priority) {
                highest = i;
            }
        }

        cout << "Treating patient P" << arr[highest].id
             << " with priority "
             << arr[highest].priority << ".\n";

        for (int i = highest; i < count - 1; i++) {
            arr[i] = arr[i + 1];
        }

        count--;
    }

    void display() {
        if (count == 0) {
            cout << "No patients waiting.\n";
            return;
        }

        cout << "\nWaiting patients:\n";

        for (int i = 0; i < count; i++) {
            cout << "Patient P" << arr[i].id
                 << " | Priority: " << arr[i].priority
                 << endl;
        }
    }
};

int main() {
    PriorityQueue q;
    int choice, id, priority;

    do {
        cout << "\n--- HOSPITAL EMERGENCY DEPARTMENT ---\n";
        cout << "1. Add patient\n";
        cout << "2. Treat highest-priority patient\n";
        cout << "3. Display waiting patients\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter patient ID (e.g. 102): ";
            cin >> id;

            cout << "Enter priority (1 = highest): ";
            cin >> priority;

            if (priority < 1) {
                cout << "Priority must be 1 or greater.\n";
            } else {
                q.enqueue(id, priority);
            }
            break;

        case 2:
            q.treatPatient();
            break;

        case 3:
            q.display();
            break;

        case 4:
            cout << "Program ended.\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 4);

    return 0;
}
