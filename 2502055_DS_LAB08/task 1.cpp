#include <iostream>
#include <string>
using namespace std;

class Node {
public:
    string name;
    Node* left;
    Node* right;

    Node(string n) {
        name = n;
        left = NULL;
        right = NULL;
    }
};

void display(Node* root) {
    if (root == NULL)
        return;

    cout << "Name: " << root->name << endl;

    cout << "Left Child: ";
    if (root->left != NULL)
        cout << root->left->name;
    else
        cout << "None";

    cout << "\nRight Child: ";
    if (root->right != NULL)
        cout << root->right->name;
    else
        cout << "None";

    cout << "\n\n";

    display(root->left);
    display(root->right);
}

int main() {
    Node* root = new Node("Grandfather");

    root->left = new Node("Father");
    root->right = new Node("Uncle");

    root->left->left = new Node("Akash");
    root->left->right = new Node("Brother");

    root->right->left = new Node("Cousin1");
    root->right->right = new Node("Cousin2");

    display(root);

    return 0;
}
