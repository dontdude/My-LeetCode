class Solution {
    long long longLCM(long long x, long long y) {
        return lcm(x, y);
    }
    bool isPossibleAnswer(long long ugly, int n, int a, int b, int c, long long lcm_ab, long long lcm_bc, long long lcm_ac, long long lcm_abc) {
        long long factors = 0;
        factors += ugly / a;
        factors += ugly / b;
        factors += ugly / c;
        factors -= ugly / lcm_ab;
        factors -= ugly / lcm_bc;
        factors -= ugly / lcm_ac;
        factors += ugly / lcm_abc;

        return factors >= n;
    }
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long l = 1, r = 2 * 1e9;
        long long lcm_ab = longLCM(a, b);
        long long lcm_bc = longLCM(b, c);
        long long lcm_ac = longLCM(a, c);
        long long lcm_abc = longLCM(a, longLCM(b, c));

        while(l < r) {
            long long m = l + (r - l) / 2;

            if(isPossibleAnswer(m, n, a, b, c, lcm_ab, lcm_bc, lcm_ac, lcm_abc)) {
                r = m;
            } else {
                l = m + 1;
            }
        }

        return l;
    }
};