#include "Dataset.h"

#include <iostream>
#include <fstream>
#include <sstream>
#include <map>
#include <set>
#include <algorithm>
#include <random>
#include <iomanip>

using namespace std;


// ==========================================
// Convert Time
// Example:
// "8:30:00 AM" -> hour = 8, minute = 30
// ==========================================

void convertTime(
    const string& timeString,
    double& hour,
    double& minute
)
{
    stringstream ss(timeString);

    string timePart;
    string ampm;

    getline(ss, timePart, ' ');
    getline(ss, ampm);

    stringstream timeSS(timePart);

    string hourString;
    string minuteString;
    string secondString;

    getline(timeSS, hourString, ':');
    getline(timeSS, minuteString, ':');
    getline(timeSS, secondString, ':');

    hour = stod(hourString);
    minute = stod(minuteString);

    if (ampm == "PM" && hour != 12)
    {
        hour += 12;
    }

    if (ampm == "AM" && hour == 12)
    {
        hour = 0;
    }
}


// ==========================================
// Convert Day Name to Number
// ==========================================

int convertDay(const string& day)
{
    if (day == "Monday")
        return 0;

    if (day == "Tuesday")
        return 1;

    if (day == "Wednesday")
        return 2;

    if (day == "Thursday")
        return 3;

    if (day == "Friday")
        return 4;

    if (day == "Saturday")
        return 5;

    if (day == "Sunday")
        return 6;

    return -1;
}


// ==========================================
// Load CSV
// ==========================================

bool Dataset::loadCSV(
    const string& filename
)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        cout << "ERROR: Could not open dataset.\n";

        return false;
    }

    string line;

    // Skip CSV header
    getline(file, line);

    while (getline(file, line))
    {
        if (line.empty())
            continue;

        stringstream ss(line);

        string value;

        TrafficData record;

        try
        {
            // Time
            getline(ss, value, ',');

            convertTime(
                value,
                record.hour,
                record.minute
            );


            // Date
            getline(ss, value, ',');

            record.date =
                stod(value);


            // Day of week
            getline(ss, value, ',');

            record.dayOfWeek =
                convertDay(value);


            // Car count
            getline(ss, value, ',');

            record.carCount =
                stod(value);


            // Bike count
            getline(ss, value, ',');

            record.bikeCount =
                stod(value);


            // Bus count
            getline(ss, value, ',');

            record.busCount =
                stod(value);


            // Truck count
            getline(ss, value, ',');

            record.truckCount =
                stod(value);


            // Total
            getline(ss, value, ',');

            record.total =
                stod(value);


            // Traffic situation
            getline(ss, value, ',');

            record.trafficSituation =
                value;


            data.push_back(record);
        }
        catch (...)
        {
            cout << "Invalid record skipped.\n";
        }
    }

    file.close();

    return true;
}


// ==========================================
// Get Data
// ==========================================

vector<TrafficData> Dataset::getData() const
{
    return data;
}


// ==========================================
// Dataset Size
// ==========================================

int Dataset::size() const
{
    return static_cast<int>(
        data.size()
    );
}


// ==========================================
// Display Records
// ==========================================

void Dataset::displayRecords(
    int count
)
{
    cout << "\n========== FIRST "
         << count
         << " RECORDS ==========\n";

    for (
        int i = 0;
        i < min(
            count,
            static_cast<int>(data.size())
        );
        i++
    )
    {
        cout << "\nRecord "
             << i + 1
             << "\n";

        cout << "Hour: "
             << static_cast<int>(
                    data[i].hour
                )
             << "\n";

        cout << "Minute: "
             << static_cast<int>(
                    data[i].minute
                )
             << "\n";

        cout << "Date: "
             << static_cast<int>(
                    data[i].date
                )
             << "\n";

        cout << "Day: "
             << static_cast<int>(
                    data[i].dayOfWeek
                )
             << "\n";

        cout << "Cars: "
             << data[i].carCount
             << "\n";

        cout << "Bikes: "
             << data[i].bikeCount
             << "\n";

        cout << "Buses: "
             << data[i].busCount
             << "\n";

        cout << "Trucks: "
             << data[i].truckCount
             << "\n";

        cout << "Total: "
             << data[i].total
             << "\n";

        cout << "Traffic Situation: "
             << data[i].trafficSituation
             << "\n";
    }
}


// ==========================================
// Statistics
// ==========================================

void Dataset::displayStatistics()
{
    if (data.empty())
        return;

    double carSum = 0;
    double bikeSum = 0;
    double busSum = 0;
    double truckSum = 0;
    double totalSum = 0;

    for (const auto& record : data)
    {
        carSum += record.carCount;

        bikeSum += record.bikeCount;

        busSum += record.busCount;

        truckSum += record.truckCount;

        totalSum += record.total;
    }

    cout << "\n========== DATASET STATISTICS ==========\n";

    cout << fixed
         << setprecision(2);

    cout << "Total records: "
         << data.size()
         << "\n";

    cout << "Average cars: "
         << carSum / data.size()
         << "\n";

    cout << "Average bikes: "
         << bikeSum / data.size()
         << "\n";

    cout << "Average buses: "
         << busSum / data.size()
         << "\n";

    cout << "Average trucks: "
         << truckSum / data.size()
         << "\n";

    cout << "Average total vehicles: "
         << totalSum / data.size()
         << "\n";
}


// ==========================================
// Traffic Distribution
// ==========================================

void Dataset::displayTrafficDistribution()
{
    map<string, int> distribution;

    for (const auto& record : data)
    {
        distribution[
            record.trafficSituation
        ]++;
    }

    cout << "\n========== TRAFFIC DISTRIBUTION ==========\n";

    for (const auto& item : distribution)
    {
        cout << item.first
             << ": "
             << item.second
             << " records\n";
    }
}


// ==========================================
// Check Invalid Values
// ==========================================

int Dataset::checkInvalidValues()
{
    int invalid = 0;

    for (const auto& record : data)
    {
        if (
            record.hour < 0 ||
            record.hour > 23 ||

            record.minute < 0 ||
            record.minute > 59 ||

            record.date < 0 ||

            record.dayOfWeek < 0 ||

            record.carCount < 0 ||
            record.bikeCount < 0 ||
            record.busCount < 0 ||
            record.truckCount < 0 ||
            record.total < 0
        )
        {
            invalid++;
        }
    }

    return invalid;
}


// ==========================================
// Count Duplicate Records
// ==========================================

int Dataset::countDuplicates()
{
    set<string> uniqueRecords;

    int duplicates = 0;

    for (const auto& record : data)
    {
        string key =
            to_string(record.hour) + "_" +
            to_string(record.minute) + "_" +
            to_string(record.date) + "_" +
            to_string(record.dayOfWeek) + "_" +
            to_string(record.carCount) + "_" +
            to_string(record.bikeCount) + "_" +
            to_string(record.busCount) + "_" +
            to_string(record.truckCount) + "_" +
            to_string(record.total) + "_" +
            record.trafficSituation;

        if (uniqueRecords.count(key))
        {
            duplicates++;
        }
        else
        {
            uniqueRecords.insert(key);
        }
    }

    return duplicates;
}


// ==========================================
// Train/Test Split
// ==========================================

DataSplit Dataset::trainTestSplit(
    double trainRatio
)
{
    vector<TrafficData> shuffledData =
        data;

    random_device rd;

    mt19937 generator(rd());

    shuffle(
        shuffledData.begin(),
        shuffledData.end(),
        generator
    );

    int trainSize =
        static_cast<int>(
            shuffledData.size()
            * trainRatio
        );

    DataSplit split;

    split.trainData.assign(
        shuffledData.begin(),
        shuffledData.begin()
        + trainSize
    );

    split.testData.assign(
        shuffledData.begin()
        + trainSize,
        shuffledData.end()
    );

    return split;
}