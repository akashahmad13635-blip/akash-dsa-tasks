
#include <iostream>
using namespace std;

const int SIZE = 5;

class Deque {
private:
    int arr[SIZE];
    int front, count;

public:
    Deque() {
        front = 0;
        count = 0;
    }

    void insertFront(int id) {
        if (count == SIZE) {
            cout << "Deque Overflow! No space available.\n";
            return;
        }

        front = (front - 1 + SIZE) % SIZE;
        arr[front] = id;
        count++;

        cout << "Passenger request " << id
             << " added at front.\n";
    }

    void insertRear(int id) {
        if (count == SIZE) {
            cout << "Deque Overflow! No space available.\n";
            return;
        }

        int rear = (front + count) % SIZE;
        arr[rear] = id;
        count++;

        cout << "Passenger request " << id
             << " added at rear.\n";
    }

    void deleteFront() {
        if (count == 0) {
            cout << "Deque Underflow! Deque is empty.\n";
            return;
        }

        cout << "Removed from front: " << arr[front] << endl;

        front = (front + 1) % SIZE;
        count--;
    }

    void deleteRear() {
        if (count == 0) {
            cout << "Deque Underflow! Deque is empty.\n";
            return;
        }

        int rear = (front + count - 1) % SIZE;

        cout << "Removed from rear: " << arr[rear] << endl;
        count--;
    }

    void display() {
        if (count == 0) {
            cout << "No passenger requests waiting.\n";
            return;
        }

        cout << "Front -> ";

        for (int i = 0; i < count; i++) {
            cout << arr[(front + i) % SIZE] << " ";
        }

        cout << "<- Rear\n";
    }
};

int main() {
    Deque d;
    int choice, id;

    do {
        cout << "\n--- TRAIN STATION DEQUE ---\n";
        cout << "1. Insert at front\n";
        cout << "2. Insert at rear\n";
        cout << "3. Remove from front\n";
        cout << "4. Remove from rear\n";
        cout << "5. Display requests\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter passenger request ID: ";
            cin >> id;
            d.insertFront(id);
            break;

        case 2:
            cout << "Enter passenger request ID: ";
            cin >> id;
            d.insertRear(id);
            break;

        case 3:
            d.deleteFront();
            break;

        case 4:
            d.deleteRear();
            break;

        case 5:
            d.display();
            break;

        case 6:
            cout << "Program ended.\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    return 0;
}
