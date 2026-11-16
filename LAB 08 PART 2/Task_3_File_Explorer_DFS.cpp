#include <iostream>
#include <string>
using namespace std;

class Node
{
public:
    string folder;
    Node* left;
    Node* right;

    Node(string name)
    {
        folder = name;
        left = NULL;
        right = NULL;
    }
};

void inOrder(Node* root)
{
    if (root == NULL)
        return;

    inOrder(root->left);
    cout << root->folder << " ";
    inOrder(root->right);
}

void preOrder(Node* root)
{
    if (root == NULL)
        return;

    cout << root->folder << " ";
    preOrder(root->left);
    preOrder(root->right);
}

void postOrder(Node* root)
{
    if (root == NULL)
        return;

    postOrder(root->left);
    postOrder(root->right);
    cout << root->folder << " ";
}

int main()
{
    Node* root = new Node("C:");

    root->left = new Node("Program Files");
    root->right = new Node("Users");

    root->left->left = new Node("Common Files");
    root->left->right = new Node("Apps");

    root->right->left = new Node("Documents");
    root->right->right = new Node("Downloads");

    cout << "In-order Traversal (Left, Root, Right):\n";
    inOrder(root);

    cout << "\n\nPre-order Traversal (Root, Left, Right):\n";
    preOrder(root);

    cout << "\n\nPost-order Traversal (Left, Right, Root):\n";
    postOrder(root);

    cout << endl;
    return 0;
}
