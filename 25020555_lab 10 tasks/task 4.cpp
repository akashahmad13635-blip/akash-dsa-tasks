#include <iostream>
#include <string>
using namespace std;

class OrderHashTable
{
private:
    static const int SIZE = 10;
    int orderID[SIZE];
    string customerName[SIZE];
    string productName[SIZE];

public:
    OrderHashTable()
    {
        for (int i = 0; i < SIZE; i++)
        {
            orderID[i] = -1; // -1 means empty
            customerName[i] = "";
            productName[i] = "";
        }
    }

    int hashFunction(int id)
    {
        return id % SIZE;
    }

    void insert(int id, string customer, string product)
    {
        int index = hashFunction(id);

        for (int i = 0; i < SIZE; i++)
        {
            int newIndex = (index + i) % SIZE;

            if (orderID[newIndex] == -1)
            {
                orderID[newIndex] = id;
                customerName[newIndex] = customer;
                productName[newIndex] = product;

                cout << "Order " << id << " inserted at index "
                     << newIndex << endl;
                return;
            }
            else
            {
                cout << "Collision at index " << newIndex << endl;
            }
        }

        cout << "Hash table is full. Cannot insert order " << id << endl;
    }

    void display()
    {
        cout << "\nONLINE SHOPPING ORDER RECORDS\n";
        cout << "Index\tOrder ID\tCustomer Name\tProduct Name\n";

        for (int i = 0; i < SIZE; i++)
        {
            cout << i << "\t";

            if (orderID[i] == -1)
            {
                cout << "Empty\n";
            }
            else
            {
                cout << orderID[i] << "\t\t"
                     << customerName[i] << "\t\t"
                     << productName[i] << endl;
            }
        }
    }
};

int main()
{
    OrderHashTable shopping;

    shopping.insert(501, "Ali", "Laptop");
    shopping.insert(511, "Ahmed", "Mobile");
    shopping.insert(521, "Sara", "Headphones");
    shopping.insert(506, "Bilal", "Keyboard");
    shopping.insert(516, "Ayesha", "Mouse");
    shopping.insert(526, "Hassan", "Monitor");
    shopping.insert(508, "Fatima", "Printer");
    shopping.insert(518, "Usman", "Tablet");

    shopping.display();

    return 0;
}
