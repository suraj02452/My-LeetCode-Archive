#include <vector>
#include <string>
#include <numeric>
#include <unordered_map>
#include <algorithm>

using namespace std;

class DSU {
public:
    vector<int> parent;
    vector<int> rank;

    DSU(int n) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0); // Fill with 0, 1, ..., n-1
        rank.assign(n, 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // Path compression
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX != rootY) {
            // Union by rank
            if (rank[rootX] < rank[rootY]) {
                parent[rootX] = rootY;
            } else if (rank[rootX] > rank[rootY]) {
                parent[rootY] = rootX;
            } else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
        }
    }
};

class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        DSU dsu(n);

        // 1. Connect all swappable index pairs
        for (const auto& pair : pairs) {
            dsu.unite(pair[0], pair[1]);
        }

        // 2. Group indices by their connected component root
        unordered_map<int, vector<int>> components;
        for (int i = 0; i < n; ++i) {
            components[dsu.find(i)].push_back(i);
        }

        // 3. Sort characters within each component and rebuild string
        string result = s;
        for (auto& [root, indices] : components) {
            string chars = "";
            for (int idx : indices) {
                chars += s[idx];
            }
            
            sort(chars.begin(), chars.end());
            
            // indices is already sorted because we iterated i from 0 to n-1
            for (size_t i = 0; i < indices.size(); ++i) {
                result[indices[i]] = chars[i];
            }
        }

        return result;
    }
};
