class Solution {
public:
    vector<vector<int>> findFarmland(vector<vector<int>>& land) {
        int rows = static_cast<int>(land.size());
        int cols = static_cast<int>(land[0].size());
        vector<vector<int>> groups;
        
        for (int r = 0; r < rows; ++r) {
            for (int c = 0; c < cols; ++c) {
                if (land[r][c] == 1) {
                    int endRow = r;
                    int endCol = c;
                    
                    while (endRow + 1 < rows && land[endRow + 1][c] == 1) {
                        endRow++;
                    }
                    while (endCol + 1 < cols && land[r][endCol + 1] == 1) {
                        endCol++;
                    }
                    
                    for (int i = r; i <= endRow; ++i) {
                        for (int j = c; j <= endCol; ++j) {
                            land[i][j] = 0;
                        }
                    }
                    
                    groups.push_back({r, c, endRow, endCol});
                }
            }
        }
        
        return groups;
    }
};