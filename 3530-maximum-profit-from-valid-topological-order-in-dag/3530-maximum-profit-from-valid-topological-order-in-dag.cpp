class Solution {
public:
    int maxProfit(int n, vector<vector<int>>& edges, vector<int>& score) {
        vector<int> prereq(n, 0);
        for (const auto& edge : edges) {
            prereq[edge[1]] |= (1 << edge[0]);
        }
        
        int totalMasks = 1 << n;
        int fullMask = totalMasks - 1;
        vector<int> dp(totalMasks, -1);
        dp[0] = 0;
        
        for (int mask = 0; mask < fullMask; ++mask) {
            int current = dp[mask];
            if (current == -1) {
                continue;
            }
            
            int pos = __builtin_popcount(mask) + 1;
            int remaining = fullMask ^ mask;
            
            while (remaining > 0) {
                int bit = remaining & -remaining;
                remaining ^= bit;
                int v = __builtin_ctz(bit);
                
                if ((mask & prereq[v]) == prereq[v]) {
                    int nextMask = mask | bit;
                    int candidate = current + score[v] * pos;
                    if (candidate > dp[nextMask]) {
                        dp[nextMask] = candidate;
                    }
                }
            }
        }
        
        return dp[fullMask];
    }
};