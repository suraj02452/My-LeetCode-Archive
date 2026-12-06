#include <vector>
#include <unordered_map>
#include <stack>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> graph;
        unordered_map<int, int> in_deg, out_deg;
        
        // 1. Build the adjacency list and track in/out degrees
        for (const auto& pair : pairs) {
            int u = pair[0];
            int v = pair[1];
            graph[u].push_back(v);
            out_deg[u]++;
            in_deg[v]++;
        }
        
        // 2. Find the valid starting node
        int start_node = pairs[0][0];
        for (const auto& [node, out] : out_deg) {
            if (out - in_deg[node] == 1) {
                start_node = node;
                break;
            }
        }
        
        // 3. Hierholzer's Algorithm (Iterative DFS)
        stack<int> st;
        st.push(start_node);
        vector<int> path;
        
        while (!st.empty()) {
            int curr = st.top();
            if (!graph[curr].empty()) {
                int next_node = graph[curr].back();
                graph[curr].pop_back();
                st.push(next_node);
            } else {
                path.push_back(curr);
                st.pop();
            }
        }
        
        // 4. Reverse path and reconstruct the pairs
        reverse(path.begin(), path.end());
        
        vector<vector<int>> result;
        result.reserve(pairs.size());
        for (size_t i = 0; i < path.size() - 1; ++i) {
            result.push_back({path[i], path[i + 1]});
        }
        
        return result;
    }
};
