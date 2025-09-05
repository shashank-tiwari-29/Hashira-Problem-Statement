#include <bits/stdc++.h>
using namespace std;

// Convert string in given base (up to base 36) to decimal
long long toDecimal(const string &val, int base) {
    long long num = 0;
    for (char c : val) {
        int digit;
        if (isdigit(c)) digit = c - '0';
        else if (isalpha(c)) digit = tolower(c) - 'a' + 10;
        else continue;
        if (digit >= base) {
            cerr << "Invalid digit '" << c << "' for base " << base << "\n";
            exit(1);
        }
        num = num * base + digit;
    }
    return num;
}

// Lagrange interpolation at x=0
long double reconstruct(const vector<pair<long long,long long>> &shares) {
    long double secret = 0.0;
    int k = shares.size();

    for (int i = 0; i < k; i++) {
        long double xi = shares[i].first;
        long double yi = shares[i].second;
        long double li = 1.0;

        for (int j = 0; j < k; j++) {
            if (i != j) {
                long double xj = shares[j].first;
                li *= (0 - xj) / (xi - xj);
            }
        }
        secret += yi * li;
    }
    return secret;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Simple JSON-like parsing (not a full parser)
    string line, all;
    while (getline(cin, line)) all += line;

    // Extract n and k
    int n = 0, k = 0;
    {
        size_t posn = all.find("\"n\"");
        if (posn != string::npos) {
            n = stoi(all.substr(all.find(":", posn) + 1));
        }
        size_t posk = all.find("\"k\"");
        if (posk != string::npos) {
            k = stoi(all.substr(all.find(":", posk) + 1));
        }
    }

    // Extract shares
    map<int, pair<int,string>> input;
    regex re("\"(\\d+)\"\\s*:\\s*\\{[^}]*\"base\"\\s*:\\s*\"?(\\d+)\"?,\\s*\"value\"\\s*:\\s*\"([^\"]+)\"");
    smatch m;
    string s = all;
    while (regex_search(s, m, re)) {
        int x = stoi(m[1].str());
        int base = stoi(m[2].str());
        string val = m[3].str();
        input[x] = {base, val};
        s = m.suffix();
    }

    // Convert to decimal shares
    vector<pair<long long,long long>> shares;
    cout << "Shares decoded:\n";
    for (auto &p : input) {
        long long y = toDecimal(p.second.second, p.second.first);
        shares.push_back({p.first, y});
        cout << "(" << p.first << "," << y << ")\n";
    }

    // If not enough shares
    if ((int)shares.size() < k) {
        cerr << "Not enough shares provided!\n";
        return 1;
    }

    // Generate all k-subsets
    set<long long> secrets;
    vector<int> mask(shares.size(), 0);
    fill(mask.begin(), mask.begin() + k, 1);

    do {
        vector<pair<long long,long long>> subset;
        for (int i = 0; i < shares.size(); i++) {
            if (mask[i]) subset.push_back(shares[i]);
        }
        long double val = reconstruct(subset);
        long long rounded = llround(val);
        secrets.insert(rounded);
    } while (prev_permutation(mask.begin(), mask.end()));

    cout << "\nRecovered secrets from all " << secrets.size() 
         << " distinct values:\n";
    for (auto s : secrets) cout << s << "\n";

    if (secrets.size() == 1)
        cout << "✅ All subsets consistent. Secret = " << *secrets.begin() << "\n";
    else
        cout << "⚠️ Inconsistent! Multiple possible secrets found.\n";

    return 0;
}