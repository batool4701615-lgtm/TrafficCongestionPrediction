#include <iostream>
#include <iomanip>
#include <map>
#include <vector>
#include <string>

#include "Dataset.h"
#include "DecisionTree.h"
#include "RandomForest.h"

using namespace std;


// =====================================================
// TRAFFIC CLASSES
// =====================================================

vector<string> classes =
{
    "low",
    "normal",
    "high",
    "heavy"
};


// =====================================================
// DISPLAY CONFUSION MATRIX
// =====================================================

void displayConfusionMatrix(
    const vector<vector<int>>& matrix
)
{
    cout << "\n";
    cout << "========================================\n";
    cout << "          CONFUSION MATRIX\n";
    cout << "========================================\n";

    cout << "\nRows = Actual";
    cout << "\nColumns = Predicted\n\n";

    cout << setw(12) << "";

    for (const auto& className : classes)
    {
        cout << setw(10)
             << className;
    }

    cout << "\n";

    for (int i = 0; i < 4; i++)
    {
        cout << setw(12)
             << classes[i];

        for (int j = 0; j < 4; j++)
        {
            cout << setw(10)
                 << matrix[i][j];
        }

        cout << "\n";
    }
}


// =====================================================
// PRECISION / RECALL / F1
// =====================================================

void displayMetrics(
    const vector<vector<int>>& matrix
)
{
    cout << "\n";
    cout << "========================================\n";
    cout << "       PRECISION / RECALL / F1\n";
    cout << "========================================\n\n";

    cout << left
         << setw(12) << "Class"
         << setw(15) << "Precision"
         << setw(15) << "Recall"
         << setw(15) << "F1 Score"
         << "\n";

    cout << string(57, '-')
         << "\n";

    double macroPrecision = 0.0;
    double macroRecall = 0.0;
    double macroF1 = 0.0;

    for (int i = 0; i < 4; i++)
    {
        int truePositive =
            matrix[i][i];

        int falsePositive = 0;
        int falseNegative = 0;

        for (int row = 0; row < 4; row++)
        {
            if (row != i)
            {
                falsePositive +=
                    matrix[row][i];
            }
        }

        for (int column = 0; column < 4; column++)
        {
            if (column != i)
            {
                falseNegative +=
                    matrix[i][column];
            }
        }

        double precision = 0.0;
        double recall = 0.0;
        double f1 = 0.0;

        if (
            truePositive +
            falsePositive > 0
        )
        {
            precision =
                static_cast<double>(
                    truePositive
                )
                /
                (
                    truePositive +
                    falsePositive
                );
        }

        if (
            truePositive +
            falseNegative > 0
        )
        {
            recall =
                static_cast<double>(
                    truePositive
                )
                /
                (
                    truePositive +
                    falseNegative
                );
        }

        if (
            precision + recall > 0
        )
        {
            f1 =
                2.0 *
                precision *
                recall
                /
                (
                    precision +
                    recall
                );
        }

        macroPrecision += precision;
        macroRecall += recall;
        macroF1 += f1;

        cout << left
             << setw(12)
             << classes[i]
             << setw(15)
             << fixed
             << setprecision(4)
             << precision
             << setw(15)
             << recall
             << setw(15)
             << f1
             << "\n";
    }

    macroPrecision /= 4.0;
    macroRecall /= 4.0;
    macroF1 /= 4.0;

    cout << "\n";

    cout << "Macro Precision: "
         << macroPrecision
         << "\n";

    cout << "Macro Recall:    "
         << macroRecall
         << "\n";

    cout << "Macro F1 Score:  "
         << macroF1
         << "\n";
}


// =====================================================
// GET USER TRAFFIC INPUT
// =====================================================

TrafficData getUserTraffic()
{
    TrafficData traffic;

    cout << "\n========================================\n";
    cout << "       ENTER TRAFFIC INFORMATION\n";
    cout << "========================================\n";

    cout << "\nEnter hour (0-23): ";
    cin >> traffic.hour;

    while (
        traffic.hour < 0 ||
        traffic.hour > 23
    )
    {
        cout << "Invalid hour. Enter 0-23: ";
        cin >> traffic.hour;
    }


    cout << "Enter minute (0-59): ";
    cin >> traffic.minute;

    while (
        traffic.minute < 0 ||
        traffic.minute > 59
    )
    {
        cout << "Invalid minute. Enter 0-59: ";
        cin >> traffic.minute;
    }


    cout << "Enter date: ";
    cin >> traffic.date;


    cout << "\nDay of week:\n";
    cout << "0 = Monday\n";
    cout << "1 = Tuesday\n";
    cout << "2 = Wednesday\n";
    cout << "3 = Thursday\n";
    cout << "4 = Friday\n";
    cout << "5 = Saturday\n";
    cout << "6 = Sunday\n";

    cout << "Enter day number: ";
    cin >> traffic.dayOfWeek;

    while (
        traffic.dayOfWeek < 0 ||
        traffic.dayOfWeek > 6
    )
    {
        cout << "Invalid day. Enter 0-6: ";
        cin >> traffic.dayOfWeek;
    }


    cout << "\nEnter number of cars: ";
    cin >> traffic.carCount;

    while (traffic.carCount < 0)
    {
        cout << "Invalid value. Enter again: ";
        cin >> traffic.carCount;
    }


    cout << "Enter number of bikes: ";
    cin >> traffic.bikeCount;

    while (traffic.bikeCount < 0)
    {
        cout << "Invalid value. Enter again: ";
        cin >> traffic.bikeCount;
    }


    cout << "Enter number of buses: ";
    cin >> traffic.busCount;

    while (traffic.busCount < 0)
    {
        cout << "Invalid value. Enter again: ";
        cin >> traffic.busCount;
    }


    cout << "Enter number of trucks: ";
    cin >> traffic.truckCount;

    while (traffic.truckCount < 0)
    {
        cout << "Invalid value. Enter again: ";
        cin >> traffic.truckCount;
    }


    // Calculate total
    traffic.total =
        traffic.carCount +
        traffic.bikeCount +
        traffic.busCount +
        traffic.truckCount;


    return traffic;
}


// =====================================================
// DISPLAY PREDICTION
// =====================================================

void displayPrediction(
    const TrafficData& traffic,
    const string& prediction
)
{
    cout << "\n";
    cout << "========================================\n";
    cout << "          TRAFFIC PREDICTION\n";
    cout << "========================================\n";

    cout << "\nTime: "
         << static_cast<int>(
                traffic.hour
            )
         << ":"
         << setw(2)
         << setfill('0')
         << static_cast<int>(
                traffic.minute
            )
         << setfill(' ')
         << "\n";

    cout << "Date: "
         << static_cast<int>(
                traffic.date
            )
         << "\n";

    cout << "Cars: "
         << traffic.carCount
         << "\n";

    cout << "Bikes: "
         << traffic.bikeCount
         << "\n";

    cout << "Buses: "
         << traffic.busCount
         << "\n";

    cout << "Trucks: "
         << traffic.truckCount
         << "\n";

    cout << "Total vehicles: "
         << traffic.total
         << "\n";


    cout << "\nPredicted Traffic Level: "
         << prediction
         << "\n";


    if (prediction == "low")
    {
        cout << "Traffic condition is LOW.\n";
    }
    else if (prediction == "normal")
    {
        cout << "Traffic condition is NORMAL.\n";
    }
    else if (prediction == "high")
    {
        cout << "Traffic condition is HIGH.\n";
    }
    else if (prediction == "heavy")
    {
        cout << "Traffic condition is HEAVY.\n";
        cout << "Consider alternative routes if available.\n";
    }

    cout << "\n========================================\n";
}


// =====================================================
// MAIN
// =====================================================

int main()
{
    cout << "========================================\n";
    cout << "   TRAFFIC CONGESTION PREDICTION SYSTEM\n";
    cout << "========================================\n";


    // =================================================
    // LOAD DATASET
    // =================================================

    Dataset dataset;

    if (
        !dataset.loadCSV(
            "data/TrafficTwoMonth.csv"
        )
    )
    {
        return 1;
    }


    cout << "\nDataset loaded successfully!\n";

    cout << "Total records: "
         << dataset.size()
         << "\n";


    // =================================================
    // DATASET INFORMATION
    // =================================================

    dataset.displayRecords(5);

    dataset.displayStatistics();

    dataset.displayTrafficDistribution();


    cout << "\nInvalid records: "
         << dataset.checkInvalidValues()
         << "\n";

    cout << "Duplicate records: "
         << dataset.countDuplicates()
         << "\n";


    // =================================================
    // TRAIN / TEST SPLIT
    // =================================================

    DataSplit split =
        dataset.trainTestSplit(
            0.80
        );


    cout << "\n========== DATA SPLIT ==========\n";

    cout << "Training records: "
         << split.trainData.size()
         << "\n";

    cout << "Testing records: "
         << split.testData.size()
         << "\n";


    // =================================================
    // DECISION TREE
    // =================================================

    cout << "\n========================================\n";
    cout << "          DECISION TREE\n";
    cout << "========================================\n";


    DecisionTree tree(
        10,
        2
    );


    cout << "\nTraining Decision Tree...\n";

    tree.train(
        split.trainData
    );

    cout << "Decision Tree training completed!\n";


    int treeCorrect = 0;


    for (
        const auto& record :
        split.testData
    )
    {
        string prediction =
            tree.predict(record);

        if (
            prediction ==
            record.trafficSituation
        )
        {
            treeCorrect++;
        }
    }


    double treeAccuracy =
        (
            static_cast<double>(
                treeCorrect
            )
            /
            split.testData.size()
        )
        * 100.0;


    cout << "\n========== DECISION TREE EVALUATION ==========\n";

    cout << fixed
         << setprecision(2);

    cout << "Correct predictions: "
         << treeCorrect
         << "\n";

    cout << "Total test records: "
         << split.testData.size()
         << "\n";

    cout << "Decision Tree Accuracy: "
         << treeAccuracy
         << "%\n";


    // =================================================
    // RANDOM FOREST
    // =================================================

    cout << "\n========================================\n";
    cout << "          RANDOM FOREST\n";
    cout << "========================================\n";


    RandomForest forest(
        10,
        10,
        2
    );


    forest.train(
        split.trainData
    );


    // =================================================
    // RANDOM FOREST ACCURACY
    // =================================================

    double forestAccuracy =
        forest.calculateAccuracy(
            split.testData
        );


    cout << "\n========== RANDOM FOREST EVALUATION ==========\n";

    cout << "Random Forest Accuracy: "
         << forestAccuracy
         << "%\n";


    // =================================================
    // MODEL COMPARISON
    // =================================================

    cout << "\n========================================\n";
    cout << "             MODEL COMPARISON\n";
    cout << "========================================\n";


    cout << "\nDecision Tree : "
         << treeAccuracy
         << "%\n";

    cout << "Random Forest : "
         << forestAccuracy
         << "%\n";


    if (
        forestAccuracy >
        treeAccuracy
    )
    {
        cout << "\nRandom Forest performed better.\n";
    }
    else if (
        treeAccuracy >
        forestAccuracy
    )
    {
        cout << "\nDecision Tree performed better.\n";
    }
    else
    {
        cout << "\nBoth models have the same accuracy.\n";
    }


    // =================================================
    // CONFUSION MATRIX
    // =================================================

    vector<vector<int>>
        confusionMatrix(
            4,
            vector<int>(4, 0)
        );


    for (
        const auto& record :
        split.testData
    )
    {
        string actual =
            record.trafficSituation;

        string predicted =
            forest.predict(record);


        int actualIndex = -1;
        int predictedIndex = -1;


        for (int i = 0; i < 4; i++)
        {
            if (classes[i] == actual)
            {
                actualIndex = i;
            }

            if (classes[i] == predicted)
            {
                predictedIndex = i;
            }
        }


        if (
            actualIndex != -1 &&
            predictedIndex != -1
        )
        {
            confusionMatrix[
                actualIndex
            ][
                predictedIndex
            ]++;
        }
    }


    displayConfusionMatrix(
        confusionMatrix
    );


    // =================================================
    // PRECISION / RECALL / F1
    // =================================================

    displayMetrics(
        confusionMatrix
    );


    // =================================================
    // INTERACTIVE PREDICTION
    // =================================================

    char choice;


    do
    {
        TrafficData newTraffic =
            getUserTraffic();


        string prediction =
            forest.predict(
                newTraffic
            );


        displayPrediction(
            newTraffic,
            prediction
        );


        cout << "\nDo you want to make another prediction? (y/n): ";
        cin >> choice;

    }
    while (
        choice == 'y' ||
        choice == 'Y'
    );


    // =================================================
    // END
    // =================================================

    cout << "\n========================================\n";
    cout << "       SYSTEM TERMINATED\n";
    cout << "========================================\n";


    return 0;
}