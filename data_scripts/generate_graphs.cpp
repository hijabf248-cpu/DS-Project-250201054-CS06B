#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <iomanip>
#include <cmath>
using namespace std;

string names[3] = {"Linked List", "BST", "AVL"};
string files[3] = {
    "benchmark/linked_list_results.csv",
    "benchmark/bst_results.csv",
    "benchmark/avl_results.csv"
};

string colors[3] = {"blue", "red", "green"};

double graphData[3][4][5];
int sizes[4] = {10000, 25000, 50000, 100000};

int main()
{
    // Read CSV files
    for(int i = 0; i < 3; i++)
    {
        ifstream file(files[i]);

        if(!file.is_open())
        {
            cout << "File not found: " << files[i];
            return 1;
        }

        string line, value;
        getline(file, line);

        for(int j = 0; j < 4; j++)
        {
            getline(file, line);
            stringstream ss(line);

            for(int k = 0; k < 5; k++)
            {
                getline(ss, value, ',');
                graphData[i][j][k] = stod(value);
            }
        }

        file.close();
    }

    string titles[4] = {
        "LoadingTime", "AvgSearchTime",
        "MixedTime", "PeakRAM"
    };

    string units[4] = {
        "Time (ms)", "Time (ms)",
        "Time (ms)", "RAM (MB)"
    };

    // Generate four SVG graphs
    for(int m = 0; m < 4; m++)
    {
        double maximum = 0;

        for(int i = 0; i < 3; i++)
        {
            for(int j = 0; j < 4; j++)
            {
                if(graphData[i][j][m+1] > maximum)
                    maximum = graphData[i][j][m+1];
            }
        }

        if(maximum == 0)
            maximum = 1;

        maximum = maximum * 1.1;

        ofstream out("benchmark/" + titles[m] + ".svg");

        out << "<svg xmlns='http://www.w3.org/2000/svg'"
            << " width='800' height='500'>";

        out << "<rect width='800' height='500' fill='white'/>";

        out << "<g font-family='Arial' font-size='14'>";

        out << "<text x='400' y='30' text-anchor='middle'"
            << " font-size='22'>" << titles[m]
            << " Comparison</text>";

        // Draw axes
        out << "<path d='M100 60 V390 H730'"
            << " fill='none' stroke='black'/>";

        // Y axis values
        for(int j = 0; j <= 5; j++)
        {
            double y = 390 - j * 66;

            out << "<text x='90' y='" << y
                << "' text-anchor='end'>"
                << setprecision(4) << maximum*j/5
                << "</text>";

            out << "<line x1='100' y1='" << y
                << "' x2='730' y2='" << y
                << "' stroke='lightgray'/>";
        }

        // X axis values
        for(int j = 0; j < 4; j++)
        {
            int x = 120 + j * 190;

            out << "<text x='" << x
                << "' y='415' text-anchor='middle'>"
                << sizes[j] << "</text>";
        }

        out << "<text x='400' y='440'"
            << " text-anchor='middle'>Number of Records</text>";

        out << "<text x='15' y='55'>"
            << units[m] << "</text>";

        // Draw lines for three data structures
        for(int i = 0; i < 3; i++)
        {
            out << "<polyline fill='none' stroke='"
                << colors[i] << "' stroke-width='3' points='";

            for(int j = 0; j < 4; j++)
            {
                int x = 120 + j * 190;
                double y = 390 -
                    (graphData[i][j][m+1] / maximum) * 330;

                out << x << "," << y << " ";
            }

            out << "'/>";

            // Draw points
            for(int j = 0; j < 4; j++)
            {
                int x = 120 + j * 190;
                double y = 390 -
                    (graphData[i][j][m+1] / maximum) * 330;

                out << "<circle cx='" << x
                    << "' cy='" << y
                    << "' r='4' fill='" << colors[i]
                    << "'/>";
            }

            // Legend
            out << "<text x='" << 180+i*180
                << "' y='475' fill='" << colors[i]
                << "'>" << names[i] << "</text>";
        }

        out << "</g></svg>";
        out.close();

        cout << titles[m] << " graph created." << endl;
    }

    return 0;
}