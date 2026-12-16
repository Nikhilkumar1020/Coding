class Solution {
public:
    int longestSubarray(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 2) {
            return n;
        }
        
        vector<int> left(n, 1);
        for (int i = 1; i < n; ++i) {
            if (nums[i] >= nums[i - 1]) {
                left[i] = left[i - 1] + 1;
            }
        }
        
        vector<int> right(n, 1);
        for (int i = n - 2; i >= 0; --i) {
            if (nums[i] <= nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }
        
        int maxLen = 1;
        for (int i = 0; i < n; ++i) {
            if (left[i] > maxLen) {
                maxLen = left[i];
            }
            if (i > 0 && left[i - 1] + 1 > maxLen) {
                maxLen = left[i - 1] + 1;
            }
            if (i + 1 < n && right[i + 1] + 1 > maxLen) {
                maxLen = right[i + 1] + 1;
            }
            if (i > 0 && i + 1 < n && nums[i - 1] <= nums[i + 1]) {
                int merged = left[i - 1] + 1 + right[i + 1];
                if (merged > maxLen) {
                    maxLen = merged;
                }
            }
        }
        
        return maxLen;
    }
};