#include <bits/stdc++.h>
using namespace std;

using ull = unsigned long long;

const ull BASE = 131;

// Compute a simple 64-bit hash for a word
ull computeHash(const string &s)
{
    ull hash = 0;
    for (char c : s)
    {
        char ch = tolower(c);
        hash = hash * BASE + (ch - 'a' + 1);
    }
    return hash;
}

// Tokenize file into hashed words
vector<ull> tokenizeHash(const string &filename)
{
    ifstream file(filename);
    if (!file.is_open())
    {
        cerr << "Error: Cannot open file " << filename << "\n";
        exit(1);
    }

    vector<ull> hashes;
    string word;
    while (file >> word)
        hashes.push_back(computeHash(word));

    return hashes;
}

// Compute plagiarism percentage between two documents
double computePlagiarism(const vector<ull> &doc1, const vector<ull> &doc2)
{
    unordered_set<ull> s(doc1.begin(), doc1.end());
    unordered_set<ull> used;

    int match = 0;
    for (auto h : doc2)
    {
        if (s.count(h) && !used.count(h))
        {
            match++;
            used.insert(h);
        }
    }

    return (double)match / max(doc1.size(), doc2.size()) * 100.0;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cout << "Enter first document filename: ";
    string file1;
    cin >> file1;

    cout << "Enter second document filename: ";
    string file2;
    cin >> file2;

    auto doc1 = tokenizeHash(file1);
    auto doc2 = tokenizeHash(file2);

    cout << fixed << setprecision(2)
         << "Plagiarism Detected: " << computePlagiarism(doc1, doc2) << "%\n";

    return 0;
}