class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        int pos = 0;
        int n = s.size();

        for (const string& w : words) {
            if (pos + w.size() > n || s.compare(pos, w.size(), w) != 0) {
                return false;
            }
            pos += w.size();

            if (pos == n) {
                return true;
            }
        }

        return false;
    }
};