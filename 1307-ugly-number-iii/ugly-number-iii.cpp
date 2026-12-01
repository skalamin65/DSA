class Solution {
public:
    using ll = long long;

    ll gcd(ll x, ll y) {
        return y == 0 ? x : gcd(y, x % y);
    }

    ll lcm(ll x, ll y) {
        return x / gcd(x, y) * y;
    }

    int nthUglyNumber(int n, int a, int b, int c) {
        ll A = a, B = b, C = c;
        ll ab = lcm(A, B);
        ll ac = lcm(A, C);
        ll bc = lcm(B, C);
        ll abc = lcm(ab, C);

        ll lo = 1, hi = 2000000000LL;

        while (lo < hi) {
            ll mid = lo + (hi - lo) / 2;
            ll cnt = mid / A + mid / B + mid / C
                   - mid / ab - mid / ac - mid / bc
                   + mid / abc;
            if (cnt >= n) hi = mid;
            else lo = mid + 1;
        }
        return (int)lo;
    }
};