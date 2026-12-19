#include <iostream>
using namespace std;

// Node structure
struct Node
{
    int sensorID;
    float pH;
    float temperature;
    Node* left;
    Node* right;
};

// Create a new node
Node* createNode(int id, float ph, float temp)
{
    Node* newNode = new Node;

    newNode->sensorID = id;
    newNode->pH = ph;
    newNode->temperature = temp;
    newNode->left = NULL;
    newNode->right = NULL;

    return newNode;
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

// Search sensor by ID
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

// Testing BST
int main()
{
    Node* root = NULL;

    root = insert(root, 103, 8.9, 26.5);
    root = insert(root, 101, 7.2, 25.5);
    root = insert(root, 105, 6.8, 27.0);
    root = insert(root, 102, 5.8, 28.0);
    root = insert(root, 104, 7.5, 24.0);

    cout << "\n--- BST Sensor Data ---\n";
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

    clearTree(root);

    return 0;
}