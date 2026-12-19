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
}

// Testing Linked List
int main()
{
    insertReading(101, 7.2, 25.5);
    insertReading(102, 5.8, 28.0);
    insertReading(103, 8.9, 26.5);
    insertReading(104, 7.5, 24.0);
    insertReading(105, 6.8, 27.0);

    displayReadings();

    searchReading(103);

    clearList();

    return 0;
}