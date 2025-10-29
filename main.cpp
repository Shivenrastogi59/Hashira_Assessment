#include <iostream>
#include <fstream>
#include <string>
#include <map>
#include <vector>
#include <cmath>
#include <regex>
using namespace std;

// Convert base-N string to base-10 integer
long long baseToDecimal(const string &value, int base) {
    long long result = 0;
    for (char c : value) {
        int digit;
        if (isdigit(c)) digit = c - '0';
        else digit = tolower(c) - 'a' + 10;
        result = result * base + digit;
    }
    return result;
}

int main() {
    string filename;
    cout << "Enter JSON file name (with .json extension): ";
    cin >> filename;

    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error: Could not open file '" << filename << "'\n";
        return 1;
    }

    // Read entire file into a single string
    string jsonData((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();

    // Clean JSON (remove spaces/newlines)
    string compact;
    for (char c : jsonData)
        if (!isspace(c) && c != '\n' && c != '\r' && c != '\t')
            compact += c;

    // Extract n and k
    regex nkPattern("\\{\"keys\":\\{\"n\":(\\d+),\"k\":(\\d+)\\}");
    smatch nkMatch;
    int n = 0, k = 0;
    if (regex_search(compact, nkMatch, nkPattern)) {
        n = stoi(nkMatch[1]);
        k = stoi(nkMatch[2]);
    }
    int degree = k - 1;
    cout << "n = " << n << ", k = " << k << ", degree = " << degree << "\n";

    // Extract roots (pattern)
    regex rootPattern("\"(\\d+)\":\\{\"base\":\"(\\d+)\",\"value\":\"([0-9a-zA-Z]+)\"\\}");
    map<int, pair<int, string>> roots;
    for (sregex_iterator it(compact.begin(), compact.end(), rootPattern), end; it != end; ++it) {
        int index = stoi((*it)[1]);
        int base = stoi((*it)[2]);
        string value = (*it)[3];
        roots[index] = {base, value};
    }

    // Decode first k roots
    vector<long long> yValues;
    vector<int> xValues;
    int count = 0;
    for (auto &r : roots) {
        if (count >= k) break;
        long long y = baseToDecimal(r.second.second, r.second.first);
        yValues.push_back(y);
        xValues.push_back(r.first);
        count++;
    }

    cout << "\nDecoded (x, y) values:\n";
    for (int i = 0; i < yValues.size(); ++i)
        cout << "x" << xValues[i] << ", y = " << yValues[i] << "\n";

    // Solve for quadratic polynomial (k=3)
    if (degree == 2) {
        double x1 = xValues[0], x2 = xValues[1], x3 = xValues[2];
        double y1 = yValues[0], y2 = yValues[1], y3 = yValues[2];

        double denom = (x1 - x2) * (x1 - x3) * (x2 - x3);
        double a = (x3*(y2 - y1) + x2*(y1 - y3) + x1*(y3 - y2)) / denom;
        double b = (x3*x3*(y1 - y2) + x2*x2*(y3 - y1) + x1*x1*(y2 - y3)) / denom;
        double c = (x2*x3*(x2 - x3)*y1 + x3*x1*(x3 - x1)*y2 + x1*x2*(x1 - x2)*y3) / denom;

        cout << "\nPolynomial coefficients:\n";
        cout << "a = " << a << "\n";
        cout << "b = " << b << "\n";
        cout << "c = " << c << "\n";
        cout << "\nConstant term (c) = " << c << "\n";
    } else {
        cout << "\nCurrently supports only quadratic (k=3) case.\n";
    }

    return 0;
}
