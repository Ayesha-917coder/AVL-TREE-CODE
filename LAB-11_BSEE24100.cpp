#include <iostream>
using namespace std;

// AVL TREE NODE STRUCTURE
struct Node
{
    int data;
    Node* left;
    Node* right;
    int height;
};

// FUNCTION TO GET HEIGHT
int getHeight(Node* n)
{
    if (n == NULL)
        return 0;
    return n->height;
}

// FUNCTION TO GET MAX
int getMax(int a, int b)
{
    return (a > b) ? a : b;
}

// FUNCTION TO CREATE NEW NODE
Node* createNode(int value)
{
    Node* node = new Node;
    node->data = value;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    return node;
}

// RIGHT ROTATION (LL CASE)
Node* rightRotate(Node* y)
{
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = getMax(getHeight(y->left), getHeight(y->right)) + 1;
    x->height = getMax(getHeight(x->left), getHeight(x->right)) + 1;

    return x;
}

// LEFT ROTATION (RR CASE)
Node* leftRotate(Node* x)
{
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = getMax(getHeight(x->left), getHeight(x->right)) + 1;
    y->height = getMax(getHeight(y->left), getHeight(y->right)) + 1;

    return y;
}

// GET BALANCE FACTOR
int getBalance(Node* n)
{
    if (n == NULL)
        return 0;
    return getHeight(n->left) - getHeight(n->right);
}

// INSERT NODE IN AVL TREE
Node* insertAVL(Node* node, int value)
{
    if (node == NULL)
        return createNode(value);

    if (value < node->data)
        node->left = insertAVL(node->left, value);
    else if (value > node->data)
        node->right = insertAVL(node->right, value);
    else
    {
        cout << "DUPLICATE VALUES NOT ALLOWED" << endl;
        return node;
    }

    node->height = 1 + getMax(getHeight(node->left), getHeight(node->right));

    int balance = getBalance(node);

    // LL CASE
    if (balance > 1 && value < node->left->data)
        return rightRotate(node);

    // RR CASE
    if (balance < -1 && value > node->right->data)
        return leftRotate(node);

    // LR CASE
    if (balance > 1 && value > node->left->data)
    {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // RL CASE
    if (balance < -1 && value < node->right->data)
    {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// INORDER TRAVERSAL
void inorder(Node* root)
{
    if (root != NULL)
    {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

int main()
{
    Node* root = NULL;
    int choice, value;

    do
    {
        cout << "AVL TREE MENU" << endl;
        cout << "1. INSERT NODE" << endl;
        cout << "2. DISPLAY INORDER TRAVERSAL" << endl;
        cout << "3. EXIT" << endl;
        cout << "ENTER YOUR CHOICE: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            cout << "ENTER VALUE TO INSERT: ";
            cin >> value;
            root = insertAVL(root, value);
            break;

        case 2:
            if (root == NULL)
                cout << "TREE IS EMPTY" << endl;
            else
            {
                cout << "INORDER TRAVERSAL: ";
                inorder(root);
                cout << endl;
            }
            break;

        case 3:
            cout << "EXITING PROGRAM..." << endl;
            break;

        default:
            cout << "INVALID CHOICE" << endl;
        }

    } while (choice != 3);

    return 0;
}
