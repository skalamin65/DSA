#include <vector>
#include <stack>
using namespace std;

class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = nums.size();
        return sumContribution(nums, n, true) - sumContribution(nums, n, false);
    }

private:
    long long sumContribution(const vector<int>& nums, int n, bool isMax) {
        vector<int> left(n), right(n);
        stack<int> st;

        for (int i = 0; i < n; i++) {
            while (!st.empty() && (isMax ? nums[st.top()] <= nums[i]
                                         : nums[st.top()] >= nums[i])) {
                st.pop();
            }
            left[i] = st.empty() ? -1 : st.top();
            st.push(i);
        }

        while (!st.empty()) st.pop();

        for (int i = n - 1; i >= 0; i--) {
            while (!st.empty() && (isMax ? nums[st.top()] < nums[i]
                                         : nums[st.top()] > nums[i])) {
                st.pop();
            }
            right[i] = st.empty() ? n : st.top();
            st.push(i);
        }

        long long total = 0;
        for (int i = 0; i < n; i++) {
            total += (long long)nums[i] * (i - left[i]) * (right[i] - i);
        }
        return total;
    }
};