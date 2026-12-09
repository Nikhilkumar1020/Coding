class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        int n = static_cast<int>(s.length());
        int m = static_cast<int>(sub.length());
        
        bool canMap[128][128] = {false};
        for (int c = 0; c < 128; ++c) {
            canMap[c][c] = true;
        }
        
        for (size_t i = 0; i < mappings.size(); ++i) {
            unsigned char fromChar = static_cast<unsigned char>(mappings[i][0]);
            unsigned char toChar = static_cast<unsigned char>(mappings[i][1]);
            canMap[fromChar][toChar] = true;
        }
        
        for (int i = 0; i <= n - m; ++i) {
            bool matched = true;
            for (int j = 0; j < m; ++j) {
                unsigned char subChar = static_cast<unsigned char>(sub[j]);
                unsigned char sChar = static_cast<unsigned char>(s[i + j]);
                if (!canMap[subChar][sChar]) {
                    matched = false;
                    break;
                }
            }
            if (matched) {
                return true;
            }
        }
        
        return false;
    }
};