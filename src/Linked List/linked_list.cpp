#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>

using namespace std;

// Node structure
struct Node
{
    int sensorID;
    float pH;
    float temperature;
    Node* next;
};

Node* head = NULL;
Node* tail = NULL;
// Insert sensor reading
void insertReading(int id, float ph, float temp)
{
    Node* newNode = new Node;

    newNode->sensorID = id;
    newNode->pH = ph;
    newNode->temperature = temp;
    newNode->next = NULL;

    if (head == NULL)
    {
        head = newNode;
        tail = newNode;
    }
    else
    {
        tail->next = newNode;
        tail = newNode;
    }
}

// Display all sensor readings
void displayReadings()
{
    Node* temp = head;

    cout << "\n--- Linked List Sensor Data ---\n";

    while (temp != NULL)
    {
        cout << "Sensor ID: " << temp->sensorID << endl;
        cout << "pH Value: " << temp->pH << endl;
        cout << "Temperature: " << temp->temperature << endl;

        if (temp->pH < 6.5 || temp->pH > 8.5)
        {
            cout << "Alert: Unusual pH reading!\n";
        }
        else
        {
            cout << "Status: Within demo safe range\n";
        }

        cout << "-------------------------\n";

        temp = temp->next;
    }
}

// Search sensor by ID
void searchReading(int id)
{
    Node* temp = head;

    while (temp != NULL)
    {
        if (temp->sensorID == id)
        {
            cout << "\nSensor Found!\n";
            cout << "Sensor ID: " << temp->sensorID << endl;
            cout << "pH Value: " << temp->pH << endl;
            cout << "Temperature: " << temp->temperature << endl;
            return;
        }

        temp = temp->next;
    }

    cout << "\nSensor Not Found!\n";
}

// Find sensor for benchmarking
Node* findSensor(int id)
{
    Node* temp = head;

    while (temp != NULL)
    {
        if (temp->sensorID == id)
        {
            return temp;
        }

        temp = temp->next;
    }

    return NULL;
}

// Release memory
void clearList()
{
    Node* temp;

    while (head != NULL)
    {
        temp = head;
        head = head->next;
        delete temp;
    }
    tail = NULL;
}

int loadDataset()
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

    while (getline(file, line))
    {
        stringstream ss(line);
        string value;

        getline(ss, value, ',');
        int id = stoi(value);

        getline(ss, value, ',');
        float ph = stof(value);

        getline(ss, value, ','); // Skip turbidity

        getline(ss, value, ',');
        float temp = stof(value);

        insertReading(id, ph, temp);
        count++;
    }

    file.close();
    return count;
}

// Testing Linked List
int main()
{
    auto start = chrono::high_resolution_clock::now();

    int count = loadDataset();

    auto end = chrono::high_resolution_clock::now();

    if (count == -1)
    {
        return 1;
    }

    chrono::duration<double, milli> duration = end - start;

    cout << "Total records loaded: " << count << endl;

    cout << "Loading Time: "
         << duration.count()
         << " milliseconds" << endl;

    // Search time calculation
    int repeat = 1000;
    Node* result = NULL;

    auto searchStart = chrono::high_resolution_clock::now();

    for (int i = 0; i < repeat; i++)
    {
        result = findSensor(103);
    }

    auto searchEnd = chrono::high_resolution_clock::now();

    chrono::duration<double, milli> searchTime =
        searchEnd - searchStart;

    cout << "Total Searches: " << repeat << endl;

    cout << "Total Search Time: "
         << searchTime.count()
         << " milliseconds" << endl;

    cout << "Average Search Time: "
         << searchTime.count() / repeat
         << " milliseconds" << endl;

    searchReading(103);

    clearList();

    return 0;
}