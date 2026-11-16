#include <iostream>
#include <queue>
#include <string>
using namespace std;

class Node
{
public:
    string category;
    Node* left;
    Node* right;

    Node(string value)
    {
        category = value;
        left = NULL;
        right = NULL;
    }
};

void BFS(Node* root)
{
    if (root == NULL)
        return;

    queue<Node*> q;
    q.push(root);

    while (!q.empty())
    {
        Node* current = q.front();
        q.pop();

        cout << current->category << " ";

        if (current->left != NULL)
            q.push(current->left);

        if (current->right != NULL)
            q.push(current->right);
    }
}

int main()
{
    Node* root = new Node("Shopping");

    root->left = new Node("Electronics");
    root->right = new Node("Clothing");

    root->left->left = new Node("Mobiles");
    root->left->right = new Node("Laptops");

    root->right->left = new Node("Men");
    root->right->right = new Node("Women");

    cout << "Product Categories using BFS:\n";
    BFS(root);

    cout << endl;
    return 0;
}
