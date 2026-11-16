#include <iostream>
using namespace std;

class Node
{
public:
    int token;
    Node* left;
    Node* right;
    int height;

    Node(int value)
    {
        token = value;
        left = NULL;
        right = NULL;
        height = 1;
    }
};

int getHeight(Node* node)
{
    if (node == NULL)
        return 0;

    return node->height;
}

int getBalance(Node* node)
{
    if (node == NULL)
        return 0;

    return getHeight(node->left) - getHeight(node->right);
}

int maxValue(int a, int b)
{
    return (a > b) ? a : b;
}

Node* rightRotate(Node* y)
{
    Node* x = y->left;
    Node* temp = x->right;

    x->right = y;
    y->left = temp;

    y->height = 1 + maxValue(getHeight(y->left),
                             getHeight(y->right));
    x->height = 1 + maxValue(getHeight(x->left),
                             getHeight(x->right));

    return x;
}

Node* leftRotate(Node* x)
{
    Node* y = x->right;
    Node* temp = y->left;

    y->left = x;
    x->right = temp;

    x->height = 1 + maxValue(getHeight(x->left),
                             getHeight(x->right));
    y->height = 1 + maxValue(getHeight(y->left),
                             getHeight(y->right));

    return y;
}

Node* insertNode(Node* root, int value)
{
    // Insert according to Binary Search Tree rules
    if (root == NULL)
        return new Node(value);

    if (value < root->token)
        root->left = insertNode(root->left, value);
    else if (value > root->token)
        root->right = insertNode(root->right, value);
    else
        return root;

    // Update height
    root->height = 1 + maxValue(getHeight(root->left),
                                getHeight(root->right));

    // Calculate balance factor
    int balance = getBalance(root);

    // LL Case
    if (balance > 1 && value < root->left->token)
        return rightRotate(root);

    // RR Case
    if (balance < -1 && value > root->right->token)
        return leftRotate(root);

    // LR Case
    if (balance > 1 && value > root->left->token)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // RL Case
    if (balance < -1 && value < root->right->token)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

void inOrder(Node* root)
{
    if (root == NULL)
        return;

    inOrder(root->left);
    cout << root->token << " ";
    inOrder(root->right);
}

void displayTree(Node* root, int space = 0)
{
    if (root == NULL)
        return;

    space += 5;

    displayTree(root->right, space);

    cout << endl;
    for (int i = 5; i < space; i++)
        cout << " ";

    cout << root->token
         << " (H:" << root->height
         << ", BF:" << getBalance(root) << ")";

    displayTree(root->left, space);
}

int main()
{
    Node* root = NULL;

    int tokens[] = {15, 25, 35, 45, 55, 65, 75};

    for (int i = 0; i < 7; i++)
        root = insertNode(root, tokens[i]);

    cout << "Appointment Tokens (In-order Traversal):\n";
    inOrder(root);

    cout << "\n\nFinal Balanced AVL Tree:\n";
    displayTree(root);

    cout << endl;
    return 0;
}
