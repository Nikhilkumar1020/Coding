class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        long long firstMax = 0;
        long long secondMax = 0;
        
        for (size_t i = 0; i < nums.size(); ++i) {
            long long absVal = nums[i] < 0 ? -static_cast<long long>(nums[i]) : static_cast<long long>(nums[i]);
            if (absVal >= firstMax) {
                secondMax = firstMax;
                firstMax = absVal;
            } else if (absVal > secondMax) {
                secondMax = absVal;
            }
        }
        
        return firstMax * secondMax * 100000LL;
    }
};