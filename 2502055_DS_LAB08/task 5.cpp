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

    void inorder(Node* node) {
        if (node == NULL)
            return;

        inorder(node->left);
        cout << node->data << " ";
        inorder(node->right);
    }

    void preorder(Node* node) {
        if (node == NULL)
            return;

        cout << node->data << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(Node* node) {
        if (node == NULL)
            return;

        postorder(node->left);
        postorder(node->right);
        cout << node->data << " ";
    }

public:
    BST() {
        root = NULL;
    }

    void insertValue(int value) {
        root = insert(root, value);
    }

    void displayTraversals() {
        cout << "In-order: ";
        inorder(root);

        cout << "\nPre-order: ";
        preorder(root);

        cout << "\nPost-order: ";
        postorder(root);

        cout << "\nIn-order displays IDs in ascending order."
             << endl;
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

    tree.displayTraversals();

    return 0;
}
