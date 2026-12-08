#include <vector>
#include <queue>

using namespace std;

class Solution {
private:
    // Helper function for Kahn's Topological Sort
    vector<int> topologicalSort(const vector<vector<int>>& adj, vector<int>& indegree, int count) {
        queue<int> q;
        for (int i = 0; i < count; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }
        
        vector<int> order;
        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            order.push_back(curr);
            
            for (int next : adj[curr]) {
                if (--indegree[next] == 0) {
                    q.push(next);
                }
            }
        }
        
        // If we couldn't visit all nodes, a cycle exists
        return (order.size() == count) ? order : vector<int>{};
    }

public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        // 1. Assign unique group IDs to items with group[i] == -1
        int total_groups = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = total_groups++;
            }
        }
        
        // 2. Build graphs for items and groups
        vector<vector<int>> item_adj(n);
        vector<int> item_indegree(n, 0);
        
        vector<vector<int>> group_adj(total_groups);
        vector<int> group_indegree(total_groups, 0);
        
        for (int curr = 0; curr < n; ++curr) {
            for (int prev : beforeItems[curr]) {
                // Item dependency: prev -> curr
                item_adj[prev].push_back(curr);
                item_indegree[curr]++;
                
                // Group dependency: group[prev] -> group[curr] (only if different groups)
                if (group[prev] != group[curr]) {
                    group_adj[group[prev]].push_back(group[curr]);
                    group_indegree[group[curr]]++;
                }
            }
        }
        
        // 3. Topologically sort both graphs
        vector<int> sorted_groups = topologicalSort(group_adj, group_indegree, total_groups);
        vector<int> sorted_items = topologicalSort(item_adj, item_indegree, n);
        
        if (sorted_groups.empty() || sorted_items.empty()) {
            return {};
        }
        
        // 4. Group the sorted items while preserving their relative topological order
        vector<vector<int>> grouped_items(total_groups);
        for (int item : sorted_items) {
            grouped_items[group[item]].push_back(item);
        }
        
        // Assemble final answer following the sorted group order
        vector<int> result;
        result.reserve(n);
        for (int grp : sorted_groups) {
            for (int item : grouped_items[grp]) {
                result.push_back(item);
            }
        }
        
        return result;
    }
};
