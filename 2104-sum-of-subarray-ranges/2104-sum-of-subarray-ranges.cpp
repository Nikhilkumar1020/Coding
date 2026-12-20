class Solution {
public:
    long long subArrayRanges(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        long long total = 0;
        
        vector<int> st;
        st.reserve(n);
        
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.back()] <= nums[i])) {
                int mid = st.back();
                st.pop_back();
                int left = st.empty() ? -1 : st.back();
                long long count = static_cast<long long>(mid - left) * (i - mid);
                total += count * nums[mid];
            }
            if (i < n) {
                st.push_back(i);
            }
        }
        
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[st.back()] >= nums[i])) {
                int mid = st.back();
                st.pop_back();
                int left = st.empty() ? -1 : st.back();
                long long count = static_cast<long long>(mid - left) * (i - mid);
                total -= count * nums[mid];
            }
            if (i < n) {
                st.push_back(i);
            }
        }
        
        return total;
    }
};