class Solution {
    private:
    static const int MAX_VAL = 1000;
    int n;
    int m;
    vector<bitset<2000>> visited;
    
    bool isDigit(char c) const {
        return c >= '0' && c <= '9';
    }
    
    bool dfs(int i, int j, int diff, const string& s1, const string& s2) {
        if (i == n && j == m) {
            return diff == 0;
        }
        
        int idx = i * (m + 1) + j;
        int offsetDiff = diff + MAX_VAL;
        if (visited[idx].test(offsetDiff)) {
            return false;
        }
        visited[idx].set(offsetDiff);
        
        if (diff == 0) {
            if (i == n || j == m) {
                return false;
            }
            if (isDigit(s1[i])) {
                int val = 0;
                for (int k = i; k < n && k < i + 3 && isDigit(s1[k]); ++k) {
                    val = val * 10 + (s1[k] - '0');
                    if (dfs(k + 1, j, val, s1, s2)) {
                        return true;
                    }
                }
                return false;
            }
            if (isDigit(s2[j])) {
                int val = 0;
                for (int k = j; k < m && k < j + 3 && isDigit(s2[k]); ++k) {
                    val = val * 10 + (s2[k] - '0');
                    if (dfs(i, k + 1, -val, s1, s2)) {
                        return true;
                    }
                }
                return false;
            }
            if (s1[i] == s2[j]) {
                return dfs(i + 1, j + 1, 0, s1, s2);
            }
            return false;
        }
        
        if (diff > 0) {
            if (j == m) {
                return false;
            }
            if (isDigit(s2[j])) {
                int val = 0;
                for (int k = j; k < m && k < j + 3 && isDigit(s2[k]); ++k) {
                    val = val * 10 + (s2[k] - '0');
                    if (dfs(i, k + 1, diff - val, s1, s2)) {
                        return true;
                    }
                }
                return false;
            }
            return dfs(i, j + 1, diff - 1, s1, s2);
        }
        
        if (i == n) {
            return false;
        }
        if (isDigit(s1[i])) {
            int val = 0;
            for (int k = i; k < n && k < i + 3 && isDigit(s1[k]); ++k) {
                val = val * 10 + (s1[k] - '0');
                if (dfs(k + 1, j, diff + val, s1, s2)) {
                    return true;
                }
            }
            return false;
        }
        return dfs(i + 1, j, diff + 1, s1, s2);
    }
    
    public:
    bool possiblyEquals(string s1, string s2) {
        n = static_cast<int>(s1.length());
        m = static_cast<int>(s2.length());
        visited.assign((n + 1) * (m + 1), bitset<2000>());
        return dfs(0, 0, 0, s1, s2);
    }
};