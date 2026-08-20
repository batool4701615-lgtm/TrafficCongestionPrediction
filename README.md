# Traffic Congestion Prediction System

Machine-learning based traffic congestion prediction project in C++.

## Dataset

The project uses `data/TrafficTwoMonth.csv`.

Features in the dataset:

- Time
- Date
- Day of the week
- CarCount
- BikeCount
- BusCount
- TruckCount
- Total

Target:

- Traffic Situation

## Current stage

This starter version:
1. Loads the CSV dataset.
2. Converts time into hour/minute.
3. Converts day names into numeric values.
4. Checks invalid records.
5. Counts duplicate records.
6. Displays basic statistics.
7. Displays traffic-class distribution.
8. Performs an 80/20 train-test split.

## Compile

From the project root:

```powershell
g++ src/main.cpp src/Dataset.cpp -o traffic
```

## Run

```powershell
.\traffic.exe
```

## Next stages

- Implement Decision Tree
- Implement Random Forest
- Train the ML model
- Calculate accuracy
- Add confusion matrix, precision, recall and F1-score
- Add interactive traffic prediction
