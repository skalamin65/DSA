class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int m = s.size(), n = t.size();
        const int INF = 1e9;

        vector<int> pre(m + 1, INF);
        pre[0] = 0;
        int j = 0;
        for (int i = 0; i < m; i++) {
            while (j < n && t[j] != s[i]) j++;
            if (j == n) break;
            j++;
            pre[i + 1] = j;
        }

        vector<int> suf(m + 1, -1);
        suf[m] = n;
        j = n - 1;
        for (int i = m - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) j--;
            if (j < 0) break;
            suf[i] = j;
            j--;
        }

        for (int i = 0; i < m; i++) {
            if (pre[i] < INF && suf[i + 1] != -1 && pre[i] < suf[i + 1]) {
                return true;
            }
        }
        return false;
    }
};