class Solution {
public:
    bool isPrefixString(string s, vector<string>& words) {
        size_t sIdx = 0;
        size_t n = s.length();
        
        for (size_t i = 0; i < words.size(); ++i) {
            const string& word = words[i];
            if (word.length() > n - sIdx) {
                return false;
            }
            for (size_t j = 0; j < word.length(); ++j) {
                if (s[sIdx] != word[j]) {
                    return false;
                }
                sIdx++;
            }
            if (sIdx == n) {
                return true;
            }
        }
        
        return false;
    }
};