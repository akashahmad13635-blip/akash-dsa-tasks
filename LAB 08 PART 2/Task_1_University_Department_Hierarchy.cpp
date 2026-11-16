#include <iostream>
#include <string>
using namespace std;

class Node
{
public:
    string name;
    Node* left;
    Node* right;

    Node(string memberName)
    {
        name = memberName;
        left = NULL;
        right = NULL;
    }
};

void displayHierarchy(Node* root)
{
    if (root == NULL)
    {
        return;
    }

    cout << "Member: " << root->name << endl;

    cout << "Left Child: ";
    if (root->left != NULL)
        cout << root->left->name;
    else
        cout << "None";

    cout << endl;

    cout << "Right Child: ";
    if (root->right != NULL)
        cout << root->right->name;
    else
        cout << "None";

    cout << "\n\n";

    displayHierarchy(root->left);
    displayHierarchy(root->right);
}

int main()
{
    // Create the root node (Head of Department)
    Node* root = new Node("HOD");

    // Create coordinator nodes
    root->left = new Node("BS AI Coordinator");
    root->right = new Node("BS DS Coordinator");

    // Create faculty members
    root->left->left = new Node("AI Faculty 1");
    root->left->right = new Node("AI Faculty 2");

    root->right->left = new Node("DS Faculty 1");
    root->right->right = new Node("DS Faculty 2");

    cout << "UNIVERSITY DEPARTMENT HIERARCHY\n\n";

    displayHierarchy(root);

    return 0;
}
