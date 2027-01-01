
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <iomanip>
#include <algorithm>

using namespace std;

// Structure to store information about each rice object
struct RiceObject {
    double length;
    double width;
    string className;
};

int main() {

    // Open the CSV file
    ifstream file("RS-1041_objects.txt");

    // Check whether file opened successfully
    if (!file.is_open()) {
        cout << "Error: Unable to open CSV file!" << endl;
        return 1;
    }

    vector<RiceObject> objects;
    string line;

    // Skip the first line containing column headings
    getline(file, line);

    // Read the CSV file line by line
    while (getline(file, line)) {

        stringstream ss(line);
        string field;
        vector<string> data;

        // Separate CSV values using commas
        while (getline(ss, field, ',')) {
            data.push_back(field);
        }

        // Check that the required columns exist
        if (data.size() < 10) {
            continue;
        }

        // Create a RiceObject
        RiceObject obj;

        obj.length = stod(data[4]);
        obj.width = stod(data[5]);
        obj.className = data[9];

        // Store object in vector
        objects.push_back(obj);
    }

    file.close();
    
// Count different classes using a map

map<string, int> classCount;

// Count each object
for (const auto& obj : objects) {
    classCount[obj.className]++;
}
// Step 4: Calculate broken grain percentage

int broken = classCount["broken"];
int whole = classCount["whole"];

double brokenPercentage =
    (double)broken / (whole + broken) * 100;

cout << "\nBROKEN GRAIN PERCENTAGE\n";

cout << "Whole grains: " << whole << endl;
cout << "Broken grains: " << broken << endl;

cout << "Broken percentage: "
     << fixed << setprecision(1)
     << brokenPercentage << "%" << endl;
     
// Step 5: Calculate whole grain measurements

double shortest = 1000000;
double longest = 0;
double totalLength = 0;

int wholeCount = 0;

// Check every rice object
for (const auto& obj : objects) {

    // Consider only whole grains
    if (obj.className == "whole") {

        shortest = min(shortest, obj.length);
        longest = max(longest, obj.length);

        totalLength += obj.length;
        wholeCount++;
    }
}

// Calculate average length
double average = totalLength / wholeCount;

// Display results
cout << "\nWHOLE GRAIN MEASUREMENTS\n";

cout << "Shortest length: "
     << shortest << " mm" << endl;

cout << "Longest length: "
     << longest << " mm" << endl;

cout << "Average length: "
     << average << " mm" << endl;


// Display the counts
cout << "\nCLASS COUNTS\n";

for (const auto& item : classCount) {
    cout << item.first << " : "
         << item.second << endl;
}


    // Display stored objects
    cout << "Total objects read: " << objects.size() << endl;

    cout << "\nRice Object Details:\n";

    for (const auto& obj : objects) {
        cout << "Length: " << obj.length
             << " mm, Width: " << obj.width
             << " mm, Class: " << obj.className
             << endl;
    }

    return 0;
}
