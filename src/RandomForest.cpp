#include "RandomForest.h"

#include <map>
#include <random>
#include <iostream>

using namespace std;


// ==========================================
// Constructor
// ==========================================

RandomForest::RandomForest(
    int numberOfTrees,
    int maxDepth,
    int minSamples
)
{
    this->numberOfTrees =
        numberOfTrees;

    this->maxDepth =
        maxDepth;

    this->minSamples =
        minSamples;
}


// ==========================================
// Train Random Forest
// ==========================================

void RandomForest::train(
    const vector<TrafficData>& trainingData
)
{
    trees.clear();


    if (trainingData.empty())
        return;


    random_device rd;

    mt19937 generator(rd());


    cout << "\nBuilding "
         << numberOfTrees
         << " Decision Trees...\n";


    for (
        int i = 0;
        i < numberOfTrees;
        i++
    )
    {
        vector<TrafficData>
            sample;


        uniform_int_distribution<int>
            distribution(
                0,
                static_cast<int>(
                    trainingData.size()
                ) - 1
            );


        // Bootstrap sampling
        for (
            size_t j = 0;
            j < trainingData.size();
            j++
        )
        {
            int randomIndex =
                distribution(
                    generator
                );


            sample.push_back(
                trainingData[
                    randomIndex
                ]
            );
        }


        DecisionTree tree(
            maxDepth,
            minSamples
        );


        tree.train(
            sample
        );


        trees.push_back(
            std::move(tree)
        );


        cout << "Tree "
             << i + 1
             << "/"
             << numberOfTrees
             << " trained.\n";
    }


    cout << "\nRandom Forest training completed!\n";
}


// ==========================================
// Predict
// ==========================================

string RandomForest::predict(
    const TrafficData& data
) const
{
    if (trees.empty())
        return "Unknown";


    map<string, int> votes;


    for (
        const auto& tree :
        trees
    )
    {
        string prediction =
            tree.predict(data);


        votes[prediction]++;
    }


    string bestPrediction =
        "Unknown";


    int bestVotes = 0;


    for (
        const auto& vote :
        votes
    )
    {
        if (
            vote.second >
            bestVotes
        )
        {
            bestVotes =
                vote.second;

            bestPrediction =
                vote.first;
        }
    }


    return bestPrediction;
}


// ==========================================
// Accuracy
// ==========================================

double RandomForest::calculateAccuracy(
    const vector<TrafficData>& testData
) const
{
    if (testData.empty())
        return 0.0;


    int correct = 0;


    for (
        const auto& record :
        testData
    )
    {
        string prediction =
            predict(record);


        if (
            prediction ==
            record.trafficSituation
        )
        {
            correct++;
        }
    }


    return (
        static_cast<double>(
            correct
        )
        /
        testData.size()
    )
    * 100.0;
}