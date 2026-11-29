class Solution {
    vector<int> parent, size;

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

public:
    vector<bool> friendRequests(
        int n,
        vector<vector<int>>& restrictions,
        vector<vector<int>>& requests
    ) {
        parent.resize(n);
        size.assign(n, 1);
        iota(parent.begin(), parent.end(), 0);

        vector<bool> result;

        for (const auto& request : requests) {
            int a = find(request[0]);
            int b = find(request[1]);
            bool allowed = true;

            if (a != b) {
                for (const auto& restriction : restrictions) {
                    int x = find(restriction[0]);
                    int y = find(restriction[1]);

                    if ((x == a && y == b) ||
                        (x == b && y == a)) {
                        allowed = false;
                        break;
                    }
                }

                if (allowed) {
                    if (size[a] < size[b]) {
                        swap(a, b);
                    }

                    parent[b] = a;
                    size[a] += size[b];
                }
            }

            result.push_back(allowed);
        }

        return result;
    }
};