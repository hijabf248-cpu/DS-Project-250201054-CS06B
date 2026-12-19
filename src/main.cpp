#include <iostream>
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
    }
    else
    {
        Node* tempNode = head;

        while (tempNode->next != NULL)
        {
            tempNode = tempNode->next;
        }

        tempNode->next = newNode;
    }

    cout << "Sensor reading inserted successfully!\n";
}

// Display all readings
void displayReadings()
{
    if (head == NULL)
    {
        cout << "No sensor readings available.\n";
        return;
    }

    Node* tempNode = head;

    cout << "\n--- AquaTrack Sensor Data ---\n";

    while (tempNode != NULL)
    {
        cout << "Sensor ID: " << tempNode->sensorID << endl;
        cout << "pH Value: " << tempNode->pH << endl;
        cout << "Temperature: " << tempNode->temperature << endl;

        if (tempNode->pH < 6.5 || tempNode->pH > 8.5)
        {
            cout << "Alert: Unusual pH reading!\n";
        }
        else
        {
            cout << "Status: Within demo safe range\n";
        }

        cout << "----------------------\n";

        tempNode = tempNode->next;
    }
}

// Search sensor reading
void searchReading(int id)
{
    Node* tempNode = head;

    while (tempNode != NULL)
    {
        if (tempNode->sensorID == id)
        {
            cout << "Sensor Found!\n";
            cout << "pH: " << tempNode->pH << endl;
            cout << "Temperature: " << tempNode->temperature << endl;
            return;
        }

        tempNode = tempNode->next;
    }

    cout << "Sensor not found!\n";
}

// Delete sensor reading
void deleteReading(int id)
{
    if (head == NULL)
    {
        cout << "List is empty!\n";
        return;
    }

    if (head->sensorID == id)
    {
        Node* tempNode = head;
        head = head->next;
        delete tempNode;

        cout << "Reading deleted successfully!\n";
        return;
    }

    Node* current = head;
    Node* previous = NULL;

    while (current != NULL && current->sensorID != id)
    {
        previous = current;
        current = current->next;
    }

    if (current == NULL)
    {
        cout << "Sensor not found!\n";
    }
    else
    {
        previous->next = current->next;
        delete current;

        cout << "Reading deleted successfully!\n";
    }
}

// pH range query
void rangeQuery(float minPH, float maxPH)
{
    Node* tempNode = head;
    int found = 0;

    cout << "\n--- pH Range Query Results ---\n";

    while (tempNode != NULL)
    {
        if (tempNode->pH >= minPH &&
            tempNode->pH <= maxPH)
        {
            cout << "Sensor ID: " << tempNode->sensorID << endl;
            cout << "pH: " << tempNode->pH << endl;
            cout << "Temperature: " << tempNode->temperature << endl;

            found = 1;
        }

        tempNode = tempNode->next;
    }

    if (found == 0)
    {
        cout << "No readings found in this range.\n";
    }
}

int main()
{
    // Sample sensor dataset
    insertReading(101, 7.2, 25.5);
    insertReading(102, 5.8, 28.0);
    insertReading(103, 8.9, 26.5);
    insertReading(104, 7.5, 24.0);
    insertReading(105, 6.2, 29.0);

    displayReadings();

    cout << "\nSearching Sensor 103:\n";
    searchReading(103);

    cout << "\nSearching pH Range 6.0 to 8.0:\n";
    rangeQuery(6.0, 8.0);

    cout << "\nDeleting Sensor 102:\n";
    deleteReading(102);

    cout << "\nUpdated Sensor Data:\n";
    displayReadings();

    return 0;
}