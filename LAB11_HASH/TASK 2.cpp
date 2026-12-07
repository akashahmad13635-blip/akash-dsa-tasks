
#include <iostream>
#include <string>
using namespace std;

class Book
{
public:
    int id;
    string title;
    string author;

    Book()
    {
        id = 0;
        title = "";
        author = "";
    }

    Book(int i, string t, string a)
    {
        id = i;
        title = t;
        author = a;
    }
};

class Node
{
public:
    Book data;
    Node* next;

    Node(Book b)
    {
        data = b;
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

    void insert(Book b)
    {
        int index = hashFunction(b.id);
        Node* temp = table[index];

        while(temp != NULL)
        {
            if(temp->data.id == b.id)
            {
                cout << "Book ID already exists!\n";
                return;
            }
            temp = temp->next;
        }

        Node* newNode = new Node(b);
        newNode->next = table[index];
        table[index] = newNode;

        cout << "Book inserted successfully!\n";
    }

    void search(int id)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while(temp != NULL)
        {
            if(temp->data.id == id)
            {
                cout << "\nBook Found!\n";
                cout << "Book ID: " << temp->data.id << endl;
                cout << "Title: " << temp->data.title << endl;
                cout << "Author: " << temp->data.author << endl;
                return;
            }
            temp = temp->next;
        }

        cout << "Book not found!\n";
    }

    void deleteBook(int id)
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
                cout << "Book deleted successfully!\n";
                return;
            }

            previous = temp;
            temp = temp->next;
        }

        cout << "Book not found!\n";
    }

    void update(int id, string newTitle,
                string newAuthor)
    {
        int index = hashFunction(id);
        Node* temp = table[index];

        while(temp != NULL)
        {
            if(temp->data.id == id)
            {
                temp->data.title = newTitle;
                temp->data.author = newAuthor;

                cout << "Book updated successfully!\n";
                return;
            }
            temp = temp->next;
        }

        cout << "Book not found!\n";
    }

    void display()
    {
        cout << "\n===== LIBRARY HASH TABLE =====\n";

        for(int i = 0; i < SIZE; i++)
        {
            cout << "Index " << i << ": ";

            Node* temp = table[i];

            while(temp != NULL)
            {
                cout << "[" << temp->data.id << ", "
                     << temp->data.title << ", "
                     << temp->data.author << "] -> ";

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
    HashTable library;

    library.insert(Book(201, "C++ Basics", "Ali"));
    library.insert(Book(211, "Data Structures", "Ahmed"));
    library.insert(Book(221, "Algorithms", "Usman"));
    library.insert(Book(202, "Python", "Hassan"));
    library.insert(Book(212, "Database", "Bilal"));
    library.insert(Book(222, "Networking", "Danish"));
    library.insert(Book(203, "Artificial Intelligence", "Akash"));

    library.display();

    cout << "\n--- SEARCHING ---\n";
    library.search(211);

    cout << "\n--- UPDATING ---\n";
    library.update(211, "Advanced Data Structures",
                   "Mr. Ahmed");
    library.display();

    cout << "\n--- DELETION ---\n";
    library.deleteBook(221);
    library.display();

    return 0;
}

