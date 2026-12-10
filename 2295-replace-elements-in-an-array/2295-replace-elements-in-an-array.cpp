class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> valueToIndex;
        valueToIndex.reserve(nums.size());
        
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            valueToIndex[nums[i]] = i;
        }
        
        for (size_t i = 0; i < operations.size(); ++i) {
            int oldVal = operations[i][0];
            int newVal = operations[i][1];
            
            int idx = valueToIndex[oldVal];
            nums[idx] = newVal;
            
            valueToIndex.erase(oldVal);
            valueToIndex[newVal] = idx;
        }
        
        return nums;
    }
};