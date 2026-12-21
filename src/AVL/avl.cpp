#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>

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

int loadDataset(Node*& root)
{
    ifstream file("water_quality_data.csv");

    if (!file.is_open())
    {
        cout << "Error opening dataset!" << endl;
        return -1;
    }

    string line;
    int count = 0;

    // Skip CSV header
    getline(file, line);

    while (getline(file, line))
    {
        stringstream ss(line);

        string id, ph, turbidity, temp, status;

        getline(ss, id, ',');
        getline(ss, ph, ',');
        getline(ss, turbidity, ',');
        getline(ss, temp, ',');
        getline(ss, status, ',');

        root = insert(root, stoi(id), stof(ph), stof(temp));

        count++;
    }

    file.close();

    return count;
}

int main()
{
    Node* root = NULL;

    auto start = chrono::steady_clock::now();

    int count = loadDataset(root);

    auto end = chrono::steady_clock::now();

    chrono::duration<double, milli> duration = end - start;

    if (count == -1)
    {
        return 1;
    }

    cout << "Total records processed: " << count << endl;

    cout << "Loading Time: "
         << duration.count() << " milliseconds" << endl;

    // Search time calculation
    int repeat = 1000;
    Node* result = NULL;

    auto searchStart = chrono::steady_clock::now();

    for (int i = 0; i < repeat; i++)
    {
        result = search(root, 103);
    }

    auto searchEnd = chrono::steady_clock::now();

    chrono::duration<double, milli> searchTime =
        searchEnd - searchStart;

    cout << "Total Searches: " << repeat << endl;

    cout << "Total Search Time: "
         << searchTime.count() << " milliseconds" << endl;

    cout << "Average Search Time: "
         << searchTime.count() / repeat
         << " milliseconds" << endl;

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