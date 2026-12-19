#include <iostream>
using namespace std;

struct Node
{
    int sensorID;
    float pH;
    float temperature;
    int height;
    Node* left;
    Node* right;
};

int getHeight(Node* node)
{
    if (node == NULL)
        return 0;

    return node->height;
}

int maxHeight(int a, int b)
{
    return (a > b) ? a : b;
}

Node* createNode(int id, float ph, float temp)
{
    Node* newNode = new Node;

    newNode->sensorID = id;
    newNode->pH = ph;
    newNode->temperature = temp;
    newNode->height = 1;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
}

// Right rotation
Node* rightRotate(Node* y)
{
    Node* x = y->left;
    Node* temp = x->right;

    x->right = y;
    y->left = temp;

    y->height = 1 + maxHeight(getHeight(y->left),
                              getHeight(y->right));

    x->height = 1 + maxHeight(getHeight(x->left),
                              getHeight(x->right));

    return x;
}

// Left rotation
Node* leftRotate(Node* x)
{
    Node* y = x->right;
    Node* temp = y->left;

    y->left = x;
    x->right = temp;

    x->height = 1 + maxHeight(getHeight(x->left),
                              getHeight(x->right));

    y->height = 1 + maxHeight(getHeight(y->left),
                              getHeight(y->right));

    return y;
}

// Calculate balance factor
int getBalance(Node* node)
{
    if (node == NULL)
        return 0;

    return getHeight(node->left) - getHeight(node->right);
}

// Insert sensor reading
Node* insert(Node* root, int id, float ph, float temp)
{
    if (root == NULL)
        return createNode(id, ph, temp);

    if (id < root->sensorID)
        root->left = insert(root->left, id, ph, temp);

    else if (id > root->sensorID)
        root->right = insert(root->right, id, ph, temp);

    else
        return root;

    root->height = 1 + maxHeight(getHeight(root->left),
                                 getHeight(root->right));

    int balance = getBalance(root);

    // Left Left case
    if (balance > 1 && id < root->left->sensorID)
        return rightRotate(root);

    // Right Right case
    if (balance < -1 && id > root->right->sensorID)
        return leftRotate(root);

    // Left Right case
    if (balance > 1 && id > root->left->sensorID)
    {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    // Right Left case
    if (balance < -1 && id < root->right->sensorID)
    {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}

// Display sensor reading
void displayNode(Node* root)
{
    cout << "Sensor ID: " << root->sensorID << endl;
    cout << "pH Value: " << root->pH << endl;
    cout << "Temperature: " << root->temperature << endl;

    if (root->pH < 6.5 || root->pH > 8.5)
        cout << "Alert: Unusual pH reading!\n";
    else
        cout << "Status: Within demo safe range\n";

    cout << "-------------------------\n";
}

// Inorder traversal
void inorder(Node* root)
{
    if (root == NULL)
        return;

    inorder(root->left);
    displayNode(root);
    inorder(root->right);
}

// Search sensor
Node* search(Node* root, int id)
{
    if (root == NULL || root->sensorID == id)
        return root;

    if (id < root->sensorID)
        return search(root->left, id);

    return search(root->right, id);
}

// Release memory
void clearTree(Node* root)
{
    if (root == NULL)
        return;

    clearTree(root->left);
    clearTree(root->right);
    delete root;
}

int main()
{
    Node* root = NULL;

    root = insert(root, 103, 8.9, 26.5);
    root = insert(root, 101, 7.2, 25.5);
    root = insert(root, 105, 6.8, 27.0);
    root = insert(root, 102, 5.8, 28.0);
    root = insert(root, 104, 7.5, 24.0);

    cout << "\n--- AVL Tree Sensor Data ---\n";
    inorder(root);

    Node* result = search(root, 103);

    if (result != NULL)
    {
        cout << "\nSensor Found!\n";
        displayNode(result);
    }
    else
    {
        cout << "\nSensor Not Found!\n";
    }

    cout << "Tree Height: " << getHeight(root) << endl;

    clearTree(root);

    return 0;
}