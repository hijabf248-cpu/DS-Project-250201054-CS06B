#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <algorithm>
#include <random>

using namespace std;

int main()
{
    srand(time(0));

    ofstream file("water_quality_data.csv");

    if (!file)
    {
        cout << "Error opening file!" << endl;
        return 1;
    }

    file << "SensorID,pH,Turbidity,Temperature,Status\n";
    file << fixed << setprecision(2);
    
    int ids[100000];
    for(int i = 0; i<100000; i++)
    {
        ids[i] = i + 1;
    }
    mt19937 rng(42);
    shuffle(ids, ids+100000, rng);

    for (int i = 0; i < 100000; i++)
    {
        double ph = 5.0 + (rand() % 401) / 100.0;
        double turbidity = (rand() % 2001) / 100.0;
        double temperature = 15.0 + (rand() % 1601) / 100.0;

        string status = "Normal";

        if (ph < 6.5 || ph > 8.5 || turbidity > 5.0)
        {
            status = "Alert";
        }

        file << ids[i] << ","
             << ph << ","
             << turbidity << ","
             << temperature << ","
             << status << "\n";
    }

    file.close();

    cout << "Dataset generated successfully!" << endl;
    cout << "Total records: 100000" << endl;

    return 0;
}