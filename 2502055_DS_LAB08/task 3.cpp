#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = NULL;
        right = NULL;
    }
};

class BST {
private:
    Node* root;

    Node* insert(Node* node, int value) {
        if (node == NULL)
            return new Node(value);

        if (value < node->data)
            node->left = insert(node->left, value);
        else if (value > node->data)
            node->right = insert(node->right, value);

        return node;
    }

public:
    BST() {
        root = NULL;
    }

    void insertValue(int value) {
        root = insert(root, value);
    }

    bool search(int value, int& comparisons) {
        Node* current = root;

        while (current != NULL) {
            comparisons++;

            if (current->data == value)
                return true;
            else if (value < current->data)
                current = current->left;
            else
                current = current->right;
        }

        return false;
    }
};

int main() {
    BST tree;

    tree.insertValue(40);
    tree.insertValue(20);
    tree.insertValue(60);
    tree.insertValue(10);
    tree.insertValue(30);
    tree.insertValue(50);
    tree.insertValue(70);

    int id;
    int comparisons = 0;

    cout << "Enter Book ID to search: ";
    cin >> id;

    if (tree.search(id, comparisons))
        cout << "Book Found" << endl;
    else
        cout << "Book Not Found" << endl;

    cout << "Number of comparisons: "
         << comparisons << endl;

    return 0;
}
