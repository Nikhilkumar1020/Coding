class Solution {
    public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> degreeBalance;
        adj.reserve(pairs.size());
        degreeBalance.reserve(pairs.size());
        
        for (size_t i = 0; i < pairs.size(); ++i) {
            int u = pairs[i][0];
            int v = pairs[i][1];
            adj[u].push_back(v);
            degreeBalance[u]++;
            degreeBalance[v]--;
        }
        
        int startNode = pairs[0][0];
        for (unordered_map<int, int>::const_iterator it = degreeBalance.begin(); it != degreeBalance.end(); ++it) {
            if (it->second == 1) {
                startNode = it->first;
                break;
            }
        }
        
        stack<int> st;
        vector<int> path;
        path.reserve(pairs.size() + 1);
        st.push(startNode);
        
        while (!st.empty()) {
            int curr = st.top();
            if (!adj[curr].empty()) {
                int nextNode = adj[curr].back();
                adj[curr].pop_back();
                st.push(nextNode);
            } else {
                path.push_back(curr);
                st.pop();
            }
        }
        
        vector<vector<int>> result;
        result.reserve(pairs.size());
        for (int i = static_cast<int>(path.size()) - 1; i > 0; --i) {
            result.push_back({path[i], path[i - 1]});
        }
        
        return result;
    }
};