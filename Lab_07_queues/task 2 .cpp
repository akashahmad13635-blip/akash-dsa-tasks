
#include <iostream>
using namespace std;

const int SIZE = 5;

class CircularQueue {
private:
    int arr[SIZE];
    int front, rear;

public:
    CircularQueue() {
        front = rear = -1;
    }

    void enqueue(int packet) {
        if ((rear + 1) % SIZE == front) {
            cout << "Queue Overflow! Buffer is full.\n";
            return;
        }

        if (front == -1) {
            front = rear = 0;
        } else {
            rear = (rear + 1) % SIZE;
        }

        arr[rear] = packet;
        cout << "Packet " << packet << " added.\n";
    }

    void dequeue() {
        if (front == -1) {
            cout << "Queue Underflow! No packets to transmit.\n";
            return;
        }

        cout << "Transmitting packet: " << arr[front] << endl;

        if (front == rear) {
            front = rear = -1;
        } else {
            front = (front + 1) % SIZE;
        }
    }

    void display() {
        if (front == -1) {
            cout << "No packets waiting.\n";
            return;
        }

        cout << "Packets waiting: ";
        int i = front;

        while (true) {
            cout << arr[i] << " ";

            if (i == rear) {
                break;
            }

            i = (i + 1) % SIZE;
        }

        cout << endl;
    }
};

int main() {
    CircularQueue q;
    int choice, packet;

    do {
        cout << "\n--- NETWORK PACKET MANAGEMENT ---\n";
        cout << "1. Insert packet\n";
        cout << "2. Transmit packet\n";
        cout << "3. Display packets\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter packet ID: ";
            cin >> packet;
            q.enqueue(packet);
            break;

        case 2:
            q.dequeue();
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
