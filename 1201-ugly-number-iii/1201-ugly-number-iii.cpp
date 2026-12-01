class Solution {
    private:
    long long computeGcd(long long x, long long y) {
        while (y != 0) {
            long long temp = x % y;
            x = y;
            y = temp;
        }
        return x;
    }

    long long computeLcm(long long x, long long y) {
        return (x / computeGcd(x, y)) * y;
    }

    public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long la = a;
        long long lb = b;
        long long lc = c;

        long long ab = computeLcm(la, lb);
        long long bc = computeLcm(lb, lc);
        long long ac = computeLcm(la, lc);
        long long abc = computeLcm(ab, lc);

        long long left = 1;
        long long right = 2000000000;

        while (left < right) {
            long long mid = left + (right - left) / 2;
            long long count = (mid / la) + (mid / lb) + (mid / lc)
            - (mid / ab) - (mid / bc) - (mid / ac)
            + (mid / abc);

            if (count < n) {
                left = mid + 1;
            } else {
                right = mid;
            }
        }

        return static_cast<int>(left);
    }
};