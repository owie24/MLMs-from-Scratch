#include <iostream>
#include "include/csv.hpp"
#include <unordered_map>
#include <vector>

using namespace std;
using namespace csv;

/**
 * Formulas:
 * r = (sum((x - x̄)(y - ȳ))/sqrt(sum((x - x̄)^2) * sum((y - ȳ)^2))
 * S_x = sqrt(sum((x - x̄)^2)/(n - 1))
 * S_y = sqrt(sum((y - ȳ)^2)/(n - 1))
 * 
 * y = a + bx
 * b = r * (S_y/S_x)
 * a = ȳ - b * x̄
 * 
 * SLR: y = a + bx
 * Correlation = r
 */
void slr(vector<pair<double, double>>& points, int yColumn) {
    double xAvg = 0.0, yAvg = 0.0;
    double xSqureSum = 0.0, ySquareSum = 0.0;
    double xySum = 0.0;

    if (yColumn != 0 && yColumn != 1) {
        cout << "Y-column is either 0 or 1 for SLR\n";
        return;
    }

    if (points.size() < 2) {
        cout << "Not enough data points\n";
        return;
    }

    for (const auto& pair : points) {
        if (yColumn == 1) {
            xAvg += pair.first;
            yAvg += pair.second;
        }
        else {
            xAvg += pair.second;
            yAvg += pair.first;
        }
    }

    xAvg /= points.size();
    yAvg /= points.size();

    for (const auto& pair : points) {
        if (yColumn == 1) {
            xSqureSum += pow(pair.first - xAvg, 2);
            ySquareSum += pow(pair.second - yAvg, 2);

            xySum += (pair.first - xAvg) * (pair.second - yAvg);
        }
        else {
            xSqureSum += pow(pair.second - xAvg, 2);
            ySquareSum += pow(pair.first - yAvg, 2);

            xySum += (pair.second - xAvg) * (pair.first - yAvg);
        }
    }

    if (xSqureSum < 1e-9 || ySquareSum < 1e-9) {
        cout << "Datapoints don't have enough variance to draw any conclusion\n";
        return;
    }

    double r = xySum / sqrt(xSqureSum * ySquareSum);
    double Sy = sqrt(ySquareSum / (points.size() - 1));
    double Sx = sqrt(xSqureSum / (points.size() - 1));

    double b = r * Sy / Sx;
    double a = yAvg - (b * xAvg);

    cout << "The SLR equation of the dataset is y = " << a << " + " << b << "x\n" << "Correlation: " << r << endl;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cout << "Please provide a dataset\n";
        return -1;
    }

    string path = argv[1];
    unordered_map<string, string> argMap;

    for (int i = 2; i < argc; i++) {
        if (argv[i][0] == '-') {
            i++;
            if (i < argc)
                argMap.insert({argv[i-1], argv[i]});
        }
    }

    CSVFormat format;
    bool indexCol = false;
    int yColumn = 1;

    try {
        if (auto it = argMap.find("-no-header"); it != argMap.end() && stoi(it->second) > 0)
            format.no_header();
    }
    catch(...) {
        cout << "Invalud -no-header value, either 0 or 1\n";
        return -1;
    }

    try {
        if (auto it = argMap.find("-index-column"); it != argMap.end() && stoi(it->second) > 0)
            indexCol = true;
    }
    catch(...) {
        cout << "Invalud -index_column value, either 0 or 1\n";
        return -1;
    }

    try {
        if (auto it = argMap.find("-y-column"); it != argMap.end())
            yColumn = stoi(it->second);
    }
    catch(...) {
        cout << "Invalud -y_column value, has to be 0 or greater\n";
        return -1;
    }

    try {
        CSVReader reader(argv[1]);
        vector<pair<double, double>> points;

        for (const auto& row : reader) {
            auto it = row.begin();
            if (indexCol)
                it++;

            points.push_back({it++->get<double>(), it->get<double>()});
        }

        slr(points, yColumn);

    }
    catch (...) {
        cout << "Error parsing csv file\n";
        return -1;
    }
    
}