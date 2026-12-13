class Solution {
public:
    string replaceDigits(string s) {
        for (size_t i = 1; i < s.length(); i += 2) {
            int offset = s[i] - '0';
            s[i] = static_cast<char>(s[i - 1] + offset);
        }
        
        return s;
    }
};