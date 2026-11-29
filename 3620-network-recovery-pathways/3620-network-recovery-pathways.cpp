class Solution {
public:
    int findMaxPathScore(vector<vector<int>>& edges,
                         vector<bool>& online, long long k) {
        int n = online.size();
        vector<vector<pair<int, int>>> graph(n);
        vector<int> indegree(n, 0);
        int maxCost = 0;

        for (const auto& edge : edges) {
            int u = edge[0], v = edge[1], cost = edge[2];

            if (!online[u] || !online[v]) continue;

            graph[u].push_back({v, cost});
            ++indegree[v];
            maxCost = max(maxCost, cost);
        }

        // Compute topological order once.
        queue<int> q;
        for (int u = 0; u < n; ++u) {
            if (indegree[u] == 0) q.push(u);
        }

        vector<int> order;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            order.push_back(u);

            for (auto [v, cost] : graph[u]) {
                if (--indegree[v] == 0) q.push(v);
            }
        }

        auto feasible = [&](int limit) -> bool {
            const long long INF = LLONG_MAX / 4;
            vector<long long> distance(n, INF);
            distance[0] = 0;

            for (int u : order) {
                if (distance[u] == INF) continue;

                for (auto [v, cost] : graph[u]) {
                    if (cost >= limit) {
                        distance[v] = min(
                            distance[v],
                            distance[u] + cost
                        );
                    }
                }
            }

            return distance[n - 1] <= k;
        };

        int left = 0, right = maxCost;
        int answer = -1;

        while (left <= right) {
            int mid = left + (right - left) / 2;

            if (feasible(mid)) {
                answer = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }

        return answer;
    }
};