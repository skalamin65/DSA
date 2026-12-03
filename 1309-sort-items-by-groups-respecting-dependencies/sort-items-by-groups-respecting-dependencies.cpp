class Solution {
public:
    vector<int> topoSort(vector<vector<int>>& graph, vector<int>& indeg, int n) {
        queue<int> q;
        for (int i = 0; i < n; i++)
            if (indeg[i] == 0) q.push(i);

        vector<int> order;
        while (!q.empty()) {
            int u = q.front(); q.pop();
            order.push_back(u);
            for (int v : graph[u]) {
                if (--indeg[v] == 0) q.push(v);
            }
        }
        return (int)order.size() == n ? order : vector<int>();
    }

    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& beforeItems) {
        for (int i = 0; i < n; i++) {
            if (group[i] == -1) group[i] = m++;
        }

        vector<vector<int>> itemGraph(n), groupGraph(m);
        vector<int> itemIndeg(n, 0), groupIndeg(m, 0);

        for (int i = 0; i < n; i++) {
            for (int b : beforeItems[i]) {
                itemGraph[b].push_back(i);
                itemIndeg[i]++;
                if (group[b] != group[i]) {
                    groupGraph[group[b]].push_back(group[i]);
                    groupIndeg[group[i]]++;
                }
            }
        }

        vector<int> itemOrder = topoSort(itemGraph, itemIndeg, n);
        if (itemOrder.empty()) return {};

        vector<int> groupOrder = topoSort(groupGraph, groupIndeg, m);
        if (groupOrder.empty()) return {};

        vector<vector<int>> groupItems(m);
        for (int item : itemOrder) groupItems[group[item]].push_back(item);

        vector<int> result;
        result.reserve(n);
        for (int g : groupOrder) {
            for (int item : groupItems[g]) result.push_back(item);
        }
        return result;
    }
};