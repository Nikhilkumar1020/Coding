class Solution {
    private:
    int countUpright(vector<vector<int>> dp) {
        int rows = static_cast<int>(dp.size());
        int cols = static_cast<int>(dp[0].size());
        int total = 0;
        
        for (int r = rows - 2; r >= 0; --r) {
            for (int c = 1; c < cols - 1; ++c) {
                if (dp[r][c] == 1) {
                    int minBelow = min(dp[r + 1][c - 1], min(dp[r + 1][c], dp[r + 1][c + 1]));
                    dp[r][c] = 1 + minBelow;
                    total += dp[r][c] - 1;
                }
            }
        }
        
        return total;
    }
    
    public:
    int countPyramids(vector<vector<int>>& grid) {
        int uprightCount = countUpright(grid);
        reverse(grid.begin(), grid.end());
        int inverseCount = countUpright(grid);
        
        return uprightCount + inverseCount;
    }
};