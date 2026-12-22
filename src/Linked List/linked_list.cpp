#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <chrono>
#include <windows.h>
#include <psapi.h>

using namespace std;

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

int loadDataset(int limit, int &lastID)
{
    ifstream file("water_quality_data.csv");

    if (!file.is_open())
    {
        cout << "Error opening dataset!" << endl;
        return -1;
    }

    string line;
    getline(file, line);

    int count = 0;

    while (count < limit && getline(file, line))
    {
        stringstream ss(line);
        string value;

        getline(ss, value, ',');
        int id = stoi(value);

        getline(ss, value, ',');
        float ph = stof(value);

        getline(ss, value, ',');

        getline(ss, value, ',');
        float temp = stof(value);

        insertReading(id, ph, temp);

        lastID = id;
        count++;
    }

    file.close();
    return count;
}

// Delete sensor by ID
void deleteReading(int id)
{
    Node* temp = head;
    Node* prev = NULL;

    while (temp != NULL)
    {
        if (temp->sensorID == id)
        {
            if (prev == NULL)
                head = temp->next;
            else
                prev->next = temp->next;

            if (temp == tail)
                tail = prev;

            delete temp;
            return;
        }

        prev = temp;
        temp = temp->next;
    }
}

// Mixed operations benchmark
double mixedBenchmark()
{
    int cycles = 3334;
    int found = 0;

    auto start = chrono::steady_clock::now();

    for (int i = 0; i < cycles; i++)
    {
        int id = 100001 + i;

        insertReading(id, 7.0, 25.0);

        if (findSensor(id) != NULL)
            found++;

        deleteReading(id);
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

// Testing Linked List
int main()
{
    int sizes[4] = {10000, 25000, 50000, 100000};

    ofstream file("benchmark/linked_list_results.csv");
    file << "Records,LoadingTime,AvgSearchTime,MixedTime,PeakRAM\n";

    for (int j = 0; j < 4; j++)
    {
        int lastID = 0;

        auto start = chrono::high_resolution_clock::now();

        int count = loadDataset(sizes[j], lastID);

        auto end = chrono::high_resolution_clock::now();

        if (count == -1)
        {
            return 1;
        }

        chrono::duration<double, milli> duration = end - start;

        cout << "\n-------------------------\n";
        cout << "Total records loaded: " << count << endl;

        cout << "Loading Time: "
             << duration.count() << " ms" << endl;

        int repeat = 1000;
        Node* volatile result = NULL;

        auto searchStart = chrono::high_resolution_clock::now();

        for (int i = 0; i < repeat; i++)
        {
            result = findSensor(lastID);
        }

        auto searchEnd = chrono::high_resolution_clock::now();

        chrono::duration<double, milli> searchTime =
            searchEnd - searchStart;

        cout << "Total Searches: " << repeat << endl;

        cout << "Total Search Time: "
             << searchTime.count() << " ms" << endl;

        cout << "Average Search Time: "
             << searchTime.count() / repeat << " ms" << endl;

       double mixedTime = mixedBenchmark();

double peakRAM = getPeakRAM();

    cout << "Peak RAM usage: " << peakRAM << "MB" << endl;

     file << count << "," << duration.count() << "," << searchTime.count() / repeat << ","
     << mixedTime << "," << peakRAM << "\n";

     clearList();
    }
    file.close();
    return 0;
}