#ifndef DATASET_H
#define DATASET_H

#include <vector>
#include <string>

using namespace std;

struct TrafficData
{
    double hour;
    double minute;
    double date;
    double dayOfWeek;

    double carCount;
    double bikeCount;
    double busCount;
    double truckCount;

    double total;

    string trafficSituation;
};

struct DataSplit
{
    vector<TrafficData> trainData;
    vector<TrafficData> testData;
};

class Dataset
{
private:
    vector<TrafficData> data;

public:
    bool loadCSV(const string& filename);

    vector<TrafficData> getData() const;

    int size() const;

    void displayRecords(int count);

    void displayStatistics();

    void displayTrafficDistribution();

    int checkInvalidValues();

    int countDuplicates();

    DataSplit trainTestSplit(double trainRatio);
};

#endif