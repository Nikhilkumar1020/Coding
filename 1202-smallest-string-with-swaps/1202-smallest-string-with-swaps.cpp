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
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.length();
        parent.resize(n);
        rank.assign(n, 0);

        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }

        for (size_t i = 0; i < pairs.size(); ++i) {
            unite(pairs[i][0], pairs[i][1]);
        }

        vector<vector<int>> components(n);
        for (int i = 0; i < n; ++i) {
            components[find(i)].push_back(i);
        }

        for (int i = 0; i < n; ++i) {
            if (components[i].empty()) {
                continue;
            }

            string chars;
            chars.reserve(components[i].size());
            for (size_t j = 0; j < components[i].size(); ++j) {
                chars.push_back(s[components[i][j]]);
            }

            sort(chars.begin(), chars.end());

            for (size_t j = 0; j < components[i].size(); ++j) {
                s[components[i][j]] = chars[j];
            }
        }

        return s;
    }
};