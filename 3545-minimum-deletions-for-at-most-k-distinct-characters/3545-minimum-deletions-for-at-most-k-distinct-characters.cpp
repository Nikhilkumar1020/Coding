class Solution {
public:
    int minDeletion(string s, int k) {
        if (k >= 26) {
            return 0;
        }
        
        int freq[26] = {0};
        for (size_t i = 0; i < s.length(); ++i) {
            freq[s[i] - 'a']++;
        }
        
        sort(freq, freq + 26);
        
        int deletions = 0;
        for (int i = 0; i < 26 - k; ++i) {
            deletions += freq[i];
        }
        
        return deletions;
    }
};