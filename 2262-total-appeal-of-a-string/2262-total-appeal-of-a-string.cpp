class Solution {
public:
    long long appealSum(string s) {
        int n = static_cast<int>(s.length());
        int lastPos[26];
        for (int i = 0; i < 26; ++i) {
            lastPos[i] = -1;
        }
        
        long long total = 0;
        long long current = 0;
        
        for (int i = 0; i < n; ++i) {
            int c = s[i] - 'a';
            current += i - lastPos[c];
            total += current;
            lastPos[c] = i;
        }
        
        return total;
    }
};