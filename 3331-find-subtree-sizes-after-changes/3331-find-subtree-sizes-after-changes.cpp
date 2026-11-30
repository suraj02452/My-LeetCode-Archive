class Solution {
public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        int n = parent.size();
        vector<vector<int>> adj(n);
        for (int i = 1; i < n; ++i) {
            adj[parent[i]].push_back(i);
        }

        vector<int> newParent = parent;
        vector<int> lastSeen(26, -1);

        auto dfsFindParents = [&](auto& self, int u) -> void {
            int c = s[u] - 'a';
            if (lastSeen[c] != -1) {
                newParent[u] = lastSeen[c];
            }
            int prev = lastSeen[c];
            lastSeen[c] = u;

            for (int v : adj[u]) {
                self(self, v);
            }

            lastSeen[c] = prev;
        };

        dfsFindParents(dfsFindParents, 0);

        vector<vector<int>> newAdj(n);
        for (int i = 1; i < n; ++i) {
            newAdj[newParent[i]].push_back(i);
        }

        vector<int> ans(n, 0);
        auto dfsSizes = [&](auto& self, int u) -> int {
            int size = 1;
            for (int v : newAdj[u]) {
                size += self(self, v);
            }
            return ans[u] = size;
        };

        dfsSizes(dfsSizes, 0);
        return ans;
    }
};
