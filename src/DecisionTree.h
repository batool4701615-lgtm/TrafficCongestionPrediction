#ifndef DECISIONTREE_H
#define DECISIONTREE_H

#include "Dataset.h"

#include <vector>
#include <string>

using namespace std;

class DecisionTree
{
private:

    struct Node
    {
        bool isLeaf;

        string prediction;

        int featureIndex;

        double threshold;

        Node* left;
        Node* right;

        Node()
        {
            isLeaf = true;

            prediction = "";

            featureIndex = -1;

            threshold = 0;

            left = nullptr;

            right = nullptr;
        }
    };


    Node* root;

    int maxDepth;

    int minSamples;


    vector<double> getFeatures(
        const TrafficData& data
    ) const;


    string majorityClass(
        const vector<TrafficData>& data
    ) const;


    double giniImpurity(
        const vector<TrafficData>& data
    ) const;


    double calculateGiniGain(
        const vector<TrafficData>& parent,
        const vector<TrafficData>& left,
        const vector<TrafficData>& right
    ) const;


    Node* buildTree(
        const vector<TrafficData>& data,
        int depth
    );


    void deleteTree(
        Node* node
    );


public:

    DecisionTree(
        int maxDepth = 10,
        int minSamples = 2
    );


    ~DecisionTree();


    // Prevent accidental copying
    DecisionTree(
        const DecisionTree&
    ) = delete;


    DecisionTree& operator=(
        const DecisionTree&
    ) = delete;


    // Allow moving
    DecisionTree(
        DecisionTree&& other
    ) noexcept;


    DecisionTree& operator=(
        DecisionTree&& other
    ) noexcept;


    void train(
        const vector<TrafficData>& data
    );


    string predict(
        const TrafficData& data
    ) const;
};

#endif