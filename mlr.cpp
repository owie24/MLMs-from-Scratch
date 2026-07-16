#include "include/matrix.hpp"
#include "include/csv.hpp"

using namespace std;
using namespace csv;

void mlr(vector<vector<double>>& points, int yColumn, vector<string> headers) {
    if (points.empty() || points.size() <= points.begin()->size() || points.size() < 3) {
        cout << "Invalid dataset\n";
        return;
    }

    Matrix X(points.size(), points.begin()->size());
    Matrix Y(points.size(), 1);

    for (int r = 0; r < points.size(); r++)
        X[r][0] = 1.0;

    for (int r = 0; r < points.size(); r++) {
        int refC = 0;
        for (int c = 1; c < points.begin()->size(); c++) {
            if (refC == yColumn)
                refC++;

            X[r][c] = points[r][refC++];
        }
    }

    for (int r = 0; r < points.size(); r++)
        Y[r][0] = points[r][yColumn];

    Matrix xTrans = X.Transpose();
    Matrix B = ((xTrans * X).Inverse()) * xTrans * Y;

    Matrix yHat = X * B;

    double yAvg = 0.0;
    for (int r = 0; r < points.size(); r++)
        yAvg += Y[r][0];

    yAvg /= points.size();

    double ssRes = 0.0;
    double ssTot = 0.0;
    for (int r = 0; r < points.size(); r++) {
        ssRes += pow(Y[r][0] - yHat[r][0], 2);
        ssTot += pow(Y[r][0] - yAvg, 2);
    }

    double r = 1.0 - (ssRes / ssTot);

    cout << "Equation: " << headers[yColumn] << " = " << B[0][0];
    int refC = 0;
    for (int r = 1; r < B.NumberOfRows(); r++) {
        if (refC == yColumn)
            refC++;

        cout << " + " << B[r][0] << "(" << headers[refC++] << ")";
    }

    cout << "\nR^2 = " << r << endl;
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
    int yColumn = 0;

    try {
        if (auto it = argMap.find("-no-header"); it != argMap.end() && stoi(it->second) > 0)
            format.no_header();
    }
    catch(...) {
        cout << "Invalid -no-header value, either 0 or 1\n";
        return -1;
    }

    try {
        if (auto it = argMap.find("-index-column"); it != argMap.end() && stoi(it->second) > 0)
            indexCol = true;
    }
    catch(...) {
        cout << "Invalid -index_column value, either 0 or 1\n";
        return -1;
    }

    try {
        if (auto it = argMap.find("-y-column"); it != argMap.end())
            yColumn = stoi(it->second);
    }
    catch(...) {
        cout << "Invalid -y_column value, has to be 0 or greater\n";
        return -1;
    }

    try {
        CSVReader reader(argv[1]);
        vector<vector<double>> set;
        int numCols = reader.get_col_names().size();
        if (indexCol)
            numCols--;

        for (const auto& row : reader) {
            auto it = row.begin();
            if (indexCol)
                it++;

            vector<double> points;
            bool skip = false;
            for (; it != row.end(); it++) {
                if (it->is_null()) {
                    skip = true;
                    break;
                }
                else if (it->is_str()) {
                    string val = it->get<string>();
                    for (char &c : val)
                        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
                    if (val == "yes" || val == "true") {
                        points.push_back(1.0);
                    }
                    else if (val == "no" || val == "false") {
                        points.push_back(0.0);
                    }
                    else {
                        skip = true;
                        break;
                    }
                }
                else {
                    points.push_back(it->get<double>());
                }
                
            }

            if (skip || points.size() < numCols)
                continue;

            set.push_back(points);
        }

        mlr(set, yColumn, reader.get_col_names());

    }
    catch (const std::exception& e) {
    // This catches standard exceptions (like std::runtime_error, std::out_of_range, etc.)
    std::cout << "Error parsing csv file\n";
    std::cout << "Details: " << e.what() << "\n";
} 
catch (...) {
    // This catches anything else (like raw ints, strings, or custom non-standard classes)
    std::cout << "Error parsing csv file\n";
    std::cout << "Details: Unknown exception occurred.\n";
}
}