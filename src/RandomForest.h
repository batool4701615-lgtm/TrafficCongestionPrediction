#ifndef RANDOMFOREST_H
#define RANDOMFOREST_H

#include "DecisionTree.h"

#include <vector>
#include <string>

using namespace std;

class RandomForest
{
private:

    vector<DecisionTree> trees;

    int numberOfTrees;

    int maxDepth;

    int minSamples;


public:

    RandomForest(
        int numberOfTrees = 10,
        int maxDepth = 10,
        int minSamples = 2
    );


    void train(
        const vector<TrafficData>& trainingData
    );


    string predict(
        const TrafficData& data
    ) const;


    double calculateAccuracy(
        const vector<TrafficData>& testData
    ) const;
};

#endif