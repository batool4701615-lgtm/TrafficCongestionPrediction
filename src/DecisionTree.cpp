#include "DecisionTree.h"

#include <iostream>
#include <map>
#include <algorithm>

using namespace std;


// ==========================================
// Constructor
// ==========================================

DecisionTree::DecisionTree(
    int maxDepth,
    int minSamples
)
{
    root = nullptr;

    this->maxDepth = maxDepth;

    this->minSamples = minSamples;
}


// ==========================================
// Move Constructor
// ==========================================

DecisionTree::DecisionTree(
    DecisionTree&& other
) noexcept
{
    root = other.root;

    maxDepth = other.maxDepth;

    minSamples = other.minSamples;

    other.root = nullptr;
}


// ==========================================
// Move Assignment
// ==========================================

DecisionTree& DecisionTree::operator=(
    DecisionTree&& other
) noexcept
{
    if (this != &other)
    {
        deleteTree(root);

        root = other.root;

        maxDepth =
            other.maxDepth;

        minSamples =
            other.minSamples;

        other.root = nullptr;
    }

    return *this;
}


// ==========================================
// Destructor
// ==========================================

DecisionTree::~DecisionTree()
{
    deleteTree(root);
}


// ==========================================
// Get Features
// ==========================================

vector<double> DecisionTree::getFeatures(
    const TrafficData& data
) const
{
    return {

        data.hour,

        data.minute,

        data.date,

        data.dayOfWeek,

        data.carCount,

        data.bikeCount,

        data.busCount,

        data.truckCount

    };
}


// ==========================================
// Majority Class
// ==========================================

string DecisionTree::majorityClass(
    const vector<TrafficData>& data
) const
{
    map<string, int> counts;

    for (const auto& record : data)
    {
        counts[
            record.trafficSituation
        ]++;
    }

    string bestClass = "";

    int bestCount = 0;

    for (const auto& item : counts)
    {
        if (item.second > bestCount)
        {
            bestCount =
                item.second;

            bestClass =
                item.first;
        }
    }

    return bestClass;
}


// ==========================================
// Gini Impurity
// ==========================================

double DecisionTree::giniImpurity(
    const vector<TrafficData>& data
) const
{
    if (data.empty())
        return 0.0;

    map<string, int> counts;

    for (const auto& record : data)
    {
        counts[
            record.trafficSituation
        ]++;
    }

    double impurity = 1.0;

    double total =
        static_cast<double>(
            data.size()
        );

    for (const auto& item : counts)
    {
        double probability =
            item.second / total;

        impurity -=
            probability
            * probability;
    }

    return impurity;
}


// ==========================================
// Gini Gain
// ==========================================

double DecisionTree::calculateGiniGain(
    const vector<TrafficData>& parent,
    const vector<TrafficData>& left,
    const vector<TrafficData>& right
) const
{
    if (
        left.empty() ||
        right.empty()
    )
    {
        return 0.0;
    }

    double parentGini =
        giniImpurity(parent);

    double leftWeight =
        static_cast<double>(
            left.size()
        )
        / parent.size();

    double rightWeight =
        static_cast<double>(
            right.size()
        )
        / parent.size();

    double childGini =
        leftWeight
        * giniImpurity(left)

        +

        rightWeight
        * giniImpurity(right);

    return parentGini - childGini;
}


// ==========================================
// Build Tree
// ==========================================

DecisionTree::Node*
DecisionTree::buildTree(
    const vector<TrafficData>& data,
    int depth
)
{
    Node* node =
        new Node();


    if (data.empty())
    {
        return node;
    }


    // Store majority class
    // in case this becomes a leaf
    node->prediction =
        majorityClass(data);


    // Stop conditions
    if (
        depth >= maxDepth ||

        data.size() <=
        static_cast<size_t>(
            minSamples
        ) ||

        giniImpurity(data) == 0
    )
    {
        node->isLeaf = true;

        return node;
    }


    double bestGain = 0.0;

    int bestFeature = -1;

    double bestThreshold = 0.0;


    vector<TrafficData>
        bestLeft;

    vector<TrafficData>
        bestRight;


    // We use 8 features
    const int featureCount = 8;


    for (
        int feature = 0;
        feature < featureCount;
        feature++
    )
    {
        vector<double> values;


        for (
            const auto& record :
            data
        )
        {
            vector<double> features =
                getFeatures(record);

            values.push_back(
                features[feature]
            );
        }


        sort(
            values.begin(),
            values.end()
        );


        values.erase(
            unique(
                values.begin(),
                values.end()
            ),
            values.end()
        );


        for (
            size_t i = 0;
            i + 1 < values.size();
            i++
        )
        {
            double threshold =
                (
                    values[i]
                    +
                    values[i + 1]
                )
                / 2.0;


            vector<TrafficData>
                left;

            vector<TrafficData>
                right;


            for (
                const auto& record :
                data
            )
            {
                vector<double>
                    features =
                    getFeatures(record);


                if (
                    features[feature]
                    <= threshold
                )
                {
                    left.push_back(
                        record
                    );
                }
                else
                {
                    right.push_back(
                        record
                    );
                }
            }


            if (
                left.empty() ||
                right.empty()
            )
            {
                continue;
            }


            double gain =
                calculateGiniGain(
                    data,
                    left,
                    right
                );


            if (gain > bestGain)
            {
                bestGain = gain;

                bestFeature =
                    feature;

                bestThreshold =
                    threshold;

                bestLeft =
                    left;

                bestRight =
                    right;
            }
        }
    }


    // No useful split
    if (bestFeature == -1)
    {
        node->isLeaf = true;

        return node;
    }


    node->isLeaf = false;

    node->featureIndex =
        bestFeature;

    node->threshold =
        bestThreshold;


    node->left =
        buildTree(
            bestLeft,
            depth + 1
        );


    node->right =
        buildTree(
            bestRight,
            depth + 1
        );


    return node;
}


// ==========================================
// Train
// ==========================================

void DecisionTree::train(
    const vector<TrafficData>& data
)
{
    deleteTree(root);

    root = nullptr;


    if (data.empty())
        return;


    root =
        buildTree(
            data,
            0
        );
}


// ==========================================
// Predict
// ==========================================

string DecisionTree::predict(
    const TrafficData& data
) const
{
    if (root == nullptr)
        return "Unknown";


    Node* current =
        root;


    vector<double> features =
        getFeatures(data);


    while (
        current != nullptr &&
        !current->isLeaf
    )
    {
        if (
            features[
                current->featureIndex
            ]
            <=
            current->threshold
        )
        {
            current =
                current->left;
        }
        else
        {
            current =
                current->right;
        }
    }


    if (current == nullptr)
        return "Unknown";


    return current->prediction;
}


// ==========================================
// Delete Tree
// ==========================================

void DecisionTree::deleteTree(
    Node* node
)
{
    if (node == nullptr)
        return;


    deleteTree(
        node->left
    );


    deleteTree(
        node->right
    );


    delete node;
}