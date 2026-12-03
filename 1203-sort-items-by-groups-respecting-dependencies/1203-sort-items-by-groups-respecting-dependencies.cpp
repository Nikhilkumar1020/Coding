class Solution {
    private:
    vector<int> topologicalSort(const vector<vector<int>>& graph, vector<int>& indegree) {
        int totalNodes = graph.size();
        queue<int> q;
        for (int i = 0; i < totalNodes; ++i) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }

        vector<int> order;
        order.reserve(totalNodes);

        while (!q.empty()) {
            int curr = q.front();
            q.pop();
            order.push_back(curr);

            for (size_t i = 0; i < graph[curr].size(); ++i) {
                int next = graph[curr][i];
                indegree[next]--;
                if (indegree[next] == 0) {
                    q.push(next);
                }
            }
        }

        if (static_cast<int>(order.size()) != totalNodes) {
            return vector<int>();
        }
        return order;
    }

    public:
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        int groupId = m;
        for (int i = 0; i < n; ++i) {
            if (group[i] == -1) {
                group[i] = groupId;
                groupId++;
            }
        }

        vector<vector<int>> itemGraph(n);
        vector<int> itemIndegree(n, 0);

        vector<vector<int>> groupGraph(groupId);
        vector<int> groupIndegree(groupId, 0);

        for (int curr = 0; curr < n; ++curr) {
            for (size_t i = 0; i < beforeItems[curr].size(); ++i) {
                int prev = beforeItems[curr][i];
                itemGraph[prev].push_back(curr);
                itemIndegree[curr]++;

                if (group[prev] != group[curr]) {
                    groupGraph[group[prev]].push_back(group[curr]);
                    groupIndegree[group[curr]]++;
                }
            }
        }

        vector<int> itemOrder = topologicalSort(itemGraph, itemIndegree);
        vector<int> groupOrder = topologicalSort(groupGraph, groupIndegree);

        if (itemOrder.empty() || groupOrder.empty()) {
            return vector<int>();
        }

        vector<vector<int>> orderedGroups(groupId);
        for (size_t i = 0; i < itemOrder.size(); ++i) {
            int item = itemOrder[i];
            orderedGroups[group[item]].push_back(item);
        }

        vector<int> result;
        result.reserve(n);
        for (size_t i = 0; i < groupOrder.size(); ++i) {
            int g = groupOrder[i];
            for (size_t j = 0; j < orderedGroups[g].size(); ++j) {
                result.push_back(orderedGroups[g][j]);
            }
        }

        return result;
    }
};