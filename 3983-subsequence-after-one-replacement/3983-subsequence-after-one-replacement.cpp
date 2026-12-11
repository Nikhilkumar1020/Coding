class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = static_cast<int>(s.length());
        int m = static_cast<int>(t.length());
        
        if (n > m) {
            return false;
        }
        
        int exactMatch = 0;
        int oneChangeMatch = 0;
        
        for (int i = 0; i < m; ++i) {
            char current = t[i];
            int nextWithChange = oneChangeMatch;
            
            if (oneChangeMatch < n && s[oneChangeMatch] == current) {
                nextWithChange++;
            }
            if (exactMatch + 1 > nextWithChange) {
                nextWithChange = exactMatch + 1;
            }
            oneChangeMatch = nextWithChange;
            
            if (oneChangeMatch >= n) {
                return true;
            }
            
            if (exactMatch < n && s[exactMatch] == current) {
                exactMatch++;
            }
        }
        
        return oneChangeMatch >= n;
    }
};