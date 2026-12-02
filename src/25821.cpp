#include <bits/stdc++.h>

using i128 = __int128;
using ll = long long;
using i64 = long long;

inline void FastIO()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
}

namespace math128
{
    i128 pow(i128 b, i128 exp, i128 mod = 0)
    {
        i128 ret = 1;
        if (mod) b %= mod;

        while (exp > 0) {
            if (exp % 2 == 1) {
                ret *= b;
                if (mod) ret %= mod;
            }

            b *= b;
            if (mod) b %= mod;

            exp /= 2;
        }

        return ret;
    }
}

namespace mr
{
    constexpr i128 bases[] {2, 325, 9375, 28178, 450775, 9780504, 1795265022};

    bool IsPrime(i128 n)
    {
        if (n == 2 || n == 3) return true;
        if (n % 2 == 0 || n <= 1) return false;

        i128 d = n - 1;
        i128 r = 0;

        while (d % 2 == 0) {
            d /= 2;
            ++r;
        }

        for (const auto &b : bases) {
            if (b % n == 0) continue;

            i128 x = math128::pow(b, d, n);
            if (x == 1 || x == -1) {
                continue;
            }

            bool is_prp = false;

            for (i128 i = 0; i < r; ++i) {
                if (x == n - 1) {
                    is_prp = true;
                    break;
                }

                x = math128::pow(x, 2, n);
            }

            if (!is_prp) return false;
        }

        return true;
    }
}


int GetLen(ll val)
{
    ll ret = 0;
    if (val == 0) {
        ++val;
    }

    while (val != 0) {
        val /= 10;
        ++ret;
    }

    return ret;
}

ll GetAns(ll a, ll b)
{
    ll ret = 0;
    // make palindromes
    int len = GetLen(a);
    ll curr = std::pow(10, (len - 1) / 2);

    while (true) {
        if (GetLen(curr) > GetLen(curr - 1)) {
            ++len;
            if (len % 2 == 0) {
                curr /= 10;
            }
        }

        ll palindrome = curr;
        ll temp = curr;
        if (len % 2) palindrome /= 10;

        int tmplen = GetLen(temp);
        for (int i = 0; i < tmplen; ++i) {
            palindrome *= 10;
            palindrome += temp % 10;
            temp /= 10;
        }

        if (palindrome > b) break;
        // std::cout << palindrome << std::endl;
        if (a <= palindrome && mr::IsPrime(palindrome)) {
            ++ret;
        }

        ++curr;
    }

    return ret;
}

int main() 
{
    FastIO();

    ll a, b;
    std::cin >> a >> b;

    std::cout << GetAns(a, b);
}