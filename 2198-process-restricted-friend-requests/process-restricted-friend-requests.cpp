class Solution {
    vector<int> parent;

    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }

public:
    vector<bool> friendRequests(int n, vector<vector<int>>& restrictions,
                                vector<vector<int>>& requests) {
        parent.resize(n);
        iota(parent.begin(), parent.end(), 0);

        vector<bool> result;
        for (auto& req : requests) {
            int ru = find(req[0]);
            int rv = find(req[1]);

            if (ru == rv) {
                result.push_back(true);
                continue;
            }

            bool ok = true;
            for (auto& r : restrictions) {
                int rx = find(r[0]);
                int ry = find(r[1]);
                if ((rx == ru && ry == rv) || (rx == rv && ry == ru)) {
                    ok = false;
                    break;
                }
            }

            if (ok) parent[ru] = rv;
            result.push_back(ok);
        }
        return result;
    }
};