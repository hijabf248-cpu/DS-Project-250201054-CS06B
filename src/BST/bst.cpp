#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>
#include <windows.h>
#include <psapi.h>

using namespace std;

// Calculate peak RAM usage
double getPeakRAM()
{
    PROCESS_MEMORY_COUNTERS pmc;

    if (GetProcessMemoryInfo(GetCurrentProcess(),
        &pmc, sizeof(pmc)))
    {
        return pmc.PeakWorkingSetSize / (1024.0 * 1024.0);
    }

    return 0;
}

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

int loadDataset(Node*& root, int limit, int &lastID)
{
    ifstream file("water_quality_data.csv");

    if (!file.is_open())
    {
        cout << "Error opening dataset!" << endl;
        return -1;
    }

    string line;
    getline(file, line); // Skip header

    int count = 0;

    while (count < limit && getline(file, line))
    {
        stringstream ss(line);

        string id, ph, turbidity, temp, status;

        getline(ss, id, ',');
        getline(ss, ph, ',');
        getline(ss, turbidity, ',');
        getline(ss, temp, ',');
        getline(ss, status, ',');

        root = insert(root, stoi(id), stof(ph), stof(temp));

        lastID = stoi(id);
        count++;
    }

    file.close();
    return count;
}

// Delete sensor by ID
Node* deleteReading(Node* root, int id)
{
    if (root == NULL)
        return root;

    if (id < root->sensorID)
        root->left = deleteReading(root->left, id);

    else if (id > root->sensorID)
        root->right = deleteReading(root->right, id);

    else
    {
        if (root->left == NULL)
        {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        else if (root->right == NULL)
        {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = root->right;

        while (temp->left != NULL)
            temp = temp->left;

        root->sensorID = temp->sensorID;
        root->pH = temp->pH;
        root->temperature = temp->temperature;

        root->right = deleteReading(root->right, temp->sensorID);
    }

    return root;
}

// Mixed operations benchmark
double mixedBenchmark(Node*& root)
{
    int cycles = 3334;
    int found = 0;

    auto start = chrono::steady_clock::now();

    for (int i = 0; i < cycles; i++)
    {
        int id = 100001 + i;

        root = insert(root, id, 7.0, 25.0);

        if (search(root, id) != NULL)
            found++;

        root = deleteReading(root, id);
    }

    auto end = chrono::steady_clock::now();

    chrono::duration<double, milli> duration = end - start;

    cout << "Total Mixed Operations: "
         << cycles * 3 << endl;

    cout << "Successful Searches: " << found << endl;

    cout << "Mixed Operations Time: "
         << duration.count() << " ms" << endl;
    return duration.count();
}

// Testing BST
int main()
{
    int sizes[4] = {10000, 25000, 50000, 100000};

    ofstream file("benchmark/bst_results.csv");
    file << "Records,LoadingTime,AvgSearchTime,MixedTime,PeakRAM\n";

    for (int j = 0; j < 4; j++)
    {
        Node* root = NULL;
        int lastID = 0;

        auto start = chrono::steady_clock::now();

        int count = loadDataset(root, sizes[j], lastID);

        auto end = chrono::steady_clock::now();

        if (count == -1)
        {
            clearTree(root);
            return 1;
        }

        chrono::duration<double, milli> duration = end - start;

        cout << "\n-------------------------\n";
        cout << "Total records loaded: " << count << endl;
        cout << "Loading Time: "
             << duration.count() << " ms" << endl;

        int repeat = 1000;
        Node* volatile result = NULL;

        auto searchStart = chrono::steady_clock::now();

        for (int i = 0; i < repeat; i++)
        {
            result = search(root, lastID);
        }

        auto searchEnd = chrono::steady_clock::now();

        chrono::duration<double, milli> searchTime =
            searchEnd - searchStart;

        cout << "Total Searches: " << repeat << endl;

        cout << "Total Search Time: "
             << searchTime.count() << " ms" << endl;

        cout << "Average Search Time: "
             << searchTime.count() / repeat << " ms" << endl;

        double mixedTime = mixedBenchmark(root);

    double peakRAM = getPeakRAM();

    cout << "Peak RAM usage: " << peakRAM << "MB" << endl;

    file << count << "," << duration.count() << "," << searchTime.count() / repeat << ","
     << mixedTime << "," << peakRAM << "\n";

    clearTree(root);
    }
    
    file.close();
    return 0;
}