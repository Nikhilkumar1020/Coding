class Solution {
    private:
    struct Point {
        long long x;
        long long y;
    };
    
    bool isRedundant(const Point& a, const Point& b, const Point& c) {
        __int128 lhs = static_cast<__int128>(b.y - a.y) * (c.x - b.x);
        __int128 rhs = static_cast<__int128>(c.y - b.y) * (b.x - a.x);
        return lhs >= rhs;
    }
    
    long long evalPoint(const Point& p, long long slope) {
        return p.y - slope * p.x;
    }
    
    public:
    long long minimumCost(vector<int>& nums, vector<int>& cost, int k) {
        int n = static_cast<int>(nums.size());
        vector<long long> prefNums(n + 1, 0);
        vector<long long> prefCost(n + 1, 0);
        
        for (int i = 0; i < n; ++i) {
            prefNums[i + 1] = prefNums[i] + nums[i];
            prefCost[i + 1] = prefCost[i] + cost[i];
        }
        
        long long kPenalty = static_cast<long long>(k) * prefCost[n];
        
        vector<Point> hull;
        hull.reserve(n + 1);
        hull.push_back({0, 0});
        
        int head = 0;
        long long dp = 0;
        
        for (int r = 1; r <= n; ++r) {
            long long slope = prefNums[r] + k;
            
            while (head + 1 < static_cast<int>(hull.size()) &&
            evalPoint(hull[head + 1], slope) <= evalPoint(hull[head], slope)) {
                head++;
            }

            dp = prefNums[r] * prefCost[r] + kPenalty + evalPoint(hull[head], slope);
            
            Point nextPoint = {prefCost[r], dp};
            if (nextPoint.x == hull.back().x) {
                if (nextPoint.y < hull.back().y) {
                    hull.pop_back();
                } else {
                    continue;
                }
            }
            
            while (static_cast<int>(hull.size()) - head >= 2 &&
            isRedundant(hull[hull.size() - 2], hull.back(), nextPoint)) {
                hull.pop_back();
            }
            hull.push_back(nextPoint);
        }
        
        return dp;
    }
};