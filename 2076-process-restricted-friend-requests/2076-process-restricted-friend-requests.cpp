class Solution {
    private:
    vector<int> parent;
    vector<int> rank;

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    }

    void unite(int x, int y) {
        int rx = find(x);
        int ry = find(y);
        if (rx != ry) {
            if (rank[rx] < rank[ry]) {
                parent[rx] = ry;
            } else if (rank[rx] > rank[ry]) {
                parent[ry] = rx;
            } else {
                parent[ry] = rx;
                rank[rx]++;
            }
        }
    }

    public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions, vector<vector<int>>& requests) {
        parent.resize(n);
        rank.assign(n, 0);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }

        vector<bool> ans;
        ans.reserve(requests.size());

        for (size_t i = 0; i < requests.size(); ++i) {
            int ru = find(requests[i][0]);
            int rv = find(requests[i][1]);

            if (ru == rv) {
                ans.push_back(true);
                continue;
            }

            bool valid = true;
            for (size_t j = 0; j < restrictions.size(); ++j) {
                int rx = find(restrictions[j][0]);
                int ry = find(restrictions[j][1]);
                if ((rx == ru && ry == rv) || (rx == rv && ry == ru)) {
                    valid = false;
                    break;
                }
            }

            if (valid) {
                unite(ru, rv);
                ans.push_back(true);
            } else {
                ans.push_back(false);
            }
        }

        return ans;
    }
};