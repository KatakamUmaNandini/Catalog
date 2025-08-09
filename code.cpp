#include <bits/stdc++.h>
#include <boost/multiprecision/cpp_int.hpp>
#include <nlohmann/json.hpp>
using namespace std;
using namespace boost::multiprecision;
using json = nlohmann::json;

// Convert string from base (2–36) to big integer
cpp_int baseToDecimal(const string &value, int base) {
    cpp_int result = 0;
    for (char ch : value) {
        int digit;
        if (isdigit(ch))
            digit = ch - '0';
        else if (isalpha(ch))
            digit = tolower(ch) - 'a' + 10;
        else
            throw invalid_argument("Invalid character in number");
        result = result * base + digit;
    }
    return result;
}

// Lagrange interpolation to find f(0) (constant term)
cpp_int findConstantTerm(const vector<pair<cpp_int, cpp_int>> &points) {
    int k = points.size();
    cpp_int ans = 0;

    for (int i = 0; i < k; i++) {
        cpp_int xi = points[i].first;
        cpp_int yi = points[i].second;

        cpp_int num = 1, den = 1;
        for (int j = 0; j < k; j++) {
            if (i != j) {
                num *= -points[j].first;      // (0 - xj)
                den *= (xi - points[j].first);
            }
        }
        ans += yi * num / den;
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Read JSON from file
    ifstream in("input.json");
    if (!in) {
        cerr << "Error: Cannot open file\n";
        return 1;
    }

    json j;
    in >> j;

    int n = j["keys"]["n"];
    int k = j["keys"]["k"];

    vector<pair<cpp_int, cpp_int>> points;

    for (auto &[key, val] : j.items()) {
        if (key == "keys") continue;

        int idx = stoi(key);
        int base = stoi(val["base"].get<string>());
        string value = val["value"];

        cpp_int decoded = baseToDecimal(value, base);
        points.push_back({idx, decoded});
    }

    sort(points.begin(), points.end());

    // Take first k points for interpolation
    vector<pair<cpp_int, cpp_int>> subset(points.begin(), points.begin() + k);

    cpp_int constantTerm = findConstantTerm(subset);

    cout << constantTerm << "\n";

    return 0;
}