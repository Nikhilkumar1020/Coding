class Solution {
    public:
    int longestArithmetic(vector<int>& nums) {
        int n = static_cast<int>(nums.size());
        if (n <= 3) {
            return n;
        }
        
        vector<int> left(n, 1);
        left[1] = 2;
        for (int i = 2; i < n; ++i) {
            long long currDiff = static_cast<long long>(nums[i]) - static_cast<long long>(nums[i - 1]);
            long long prevDiff = static_cast<long long>(nums[i - 1]) - static_cast<long long>(nums[i - 2]);
            if (currDiff == prevDiff) {
                left[i] = left[i - 1] + 1;
            } else {
                left[i] = 2;
            }
        }
        
        vector<int> right(n, 1);
        right[n - 2] = 2;
        for (int i = n - 3; i >= 0; --i) {
            long long currDiff = static_cast<long long>(nums[i + 1]) - static_cast<long long>(nums[i]);
            long long nextDiff = static_cast<long long>(nums[i + 2]) - static_cast<long long>(nums[i + 1]);
            if (currDiff == nextDiff) {
                right[i] = right[i + 1] + 1;
            } else {
                right[i] = 2;
            }
        }
        
        int maxLen = 2;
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
            if (i > 0 && i + 1 < n) {
                long long gap = static_cast<long long>(nums[i + 1]) - static_cast<long long>(nums[i - 1]);
                if (gap % 2 == 0) {
                    long long d = gap / 2;
                    int leftCount = 1;
                    int rightCount = 1;
                    
                    if (i - 1 >= 1 && static_cast<long long>(nums[i - 1]) - static_cast<long long>(nums[i - 2]) == d) {
                        leftCount = left[i - 1];
                    }
                    if (i + 1 <= n - 2 && static_cast<long long>(nums[i + 2]) - static_cast<long long>(nums[i + 1]) == d) {
                        rightCount = right[i + 1];
                    }
                    
                    int merged = leftCount + 1 + rightCount;
                    if (merged > maxLen) {
                        maxLen = merged;
                    }
                }
            }
        }
        
        return maxLen;
    }
};