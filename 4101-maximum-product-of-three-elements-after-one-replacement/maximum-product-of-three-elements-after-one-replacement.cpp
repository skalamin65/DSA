class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long m1 = 0, m2 = 0; 
        for (int v : nums) {
            long long a = abs(v);
            if (a > m1) {
                m2 = m1;
                m1 = a;
            } else if (a > m2) {
                m2 = a;
            }
        }
        return 100000LL * m1 * m2;
    }
};