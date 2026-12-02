class Solution {
public:
    vector<int> parent;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]]; 
            x = parent[x];
        }
        return x;
    }

    void unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra != rb) parent[ra] = rb;
    }

    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);

        for (auto& p : pairs) unite(p[0], p[1]);

        // Group indices by their root
        unordered_map<int, vector<int>> groups;
        for (int i = 0; i < n; i++) {
            groups[find(i)].push_back(i);
        }

        for (auto& [root, indices] : groups) {
            string chars;
            for (int idx : indices) chars += s[idx];
            sort(chars.begin(), chars.end());
            for (int i = 0; i < (int)indices.size(); i++) {
                s[indices[i]] = chars[i];
            }
        }

        return s;
    }
};