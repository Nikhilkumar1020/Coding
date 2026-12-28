class Solution {
public:
    int minLights(vector<int>& lights) {
        int n = static_cast<int>(lights.size());
        vector<int> far(n, -1);
        
        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int l = max(0, i - lights[i]);
                int r = min(n - 1, i + lights[i]);
                if (r > far[l]) {
                    far[l] = r;
                }
            }
        }
        
        int added = 0;
        int reach = -1;
        for (int i = 0; i < n; ++i) {
            if (far[i] > reach) {
                reach = far[i];
            }
            if (reach < i) {
                added++;
                reach = i + 2;
            }
        }
        
        return added;
    }
};