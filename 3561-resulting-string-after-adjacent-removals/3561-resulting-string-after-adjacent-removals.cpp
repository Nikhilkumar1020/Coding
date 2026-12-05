class Solution {
    private:
    bool areConsecutive(char first, char second) {
        int diff = abs(first - second);
        return diff == 1 || diff == 25;
    }
    
    public:
    string resultingString(string s) {
        string result;
        result.reserve(s.length());
        
        for (size_t i = 0; i < s.length(); ++i) {
            if (!result.empty() && areConsecutive(result.back(), s[i])) {
                result.pop_back();
            } else {
                result.push_back(s[i]);
            }
        }
        
        return result;
    }
};