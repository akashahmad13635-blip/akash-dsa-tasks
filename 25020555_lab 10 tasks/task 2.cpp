#include <iostream>
#include <string>
using namespace std;

class BookHashTable
{
private:
    static const int SIZE = 10;
    int bookID[SIZE];
    string bookTitle[SIZE];
    string authorName[SIZE];

public:
    BookHashTable()
    {
        for (int i = 0; i < SIZE; i++)
        {
            bookID[i] = -1; // -1 means empty
            bookTitle[i] = "";
            authorName[i] = "";
        }
    }

    int hashFunction(int id)
    {
        return id % SIZE;
    }

    void insert(int id, string title, string author)
    {
        int index = hashFunction(id);

        for (int i = 0; i < SIZE; i++)
        {
            int newIndex = (index + i) % SIZE;

            if (bookID[newIndex] == -1)
            {
                bookID[newIndex] = id;
                bookTitle[newIndex] = title;
                authorName[newIndex] = author;

                cout << title << " inserted at index "
                     << newIndex << endl;
                return;
            }
            else
            {
                cout << "Collision at index " << newIndex << endl;
            }
        }

        cout << "Hash table is full. Cannot insert " << title << endl;
    }

    void display()
    {
        cout << "\nLIBRARY BOOK RECORDS\n";
        cout << "Index\tBook ID\t\tBook Title\t\tAuthor Name\n";

        for (int i = 0; i < SIZE; i++)
        {
            cout << i << "\t";

            if (bookID[i] == -1)
            {
                cout << "Empty\n";
            }
            else
            {
                cout << bookID[i] << "\t\t"
                     << bookTitle[i] << "\t\t"
                     << authorName[i] << endl;
            }
        }
    }
};

int main()
{
    BookHashTable library;

    library.insert(301, "Data Structures", "Mark Allen");
    library.insert(311, "C++ Programming", "Bjarne");
    library.insert(321, "Database Systems", "Elmasri");
    library.insert(305, "Computer Networks", "Tanenbaum");
    library.insert(315, "Operating Systems", "Galvin");
    library.insert(308, "Artificial Intelligence", "Russell");

    library.display();

    return 0;
}
