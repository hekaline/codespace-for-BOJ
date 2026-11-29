#include <bits/stdc++.h>

using i128 = __int128;

inline void FastIO()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
}


inline i128 mod128(i128 a, i128 b) { return a % b; }
inline i128 mul128(i128 a, i128 b, i128 mod = 0) 
{ return mod ? mod128(mod128(a, mod) * mod128(b, mod), mod) : a * b; }
inline i128 div128(i128 a, i128 b) { return a / b; }
i128 pow128(i128 b, i128 e, i128 mod = 0)
{
    if (mod) {
        b = mod128(b, mod);
    }

    i128 ret = 1;
    while (e > 0) {
        if (e % 2 == 1) {
            ret *= b;
            if (mod) {
                ret = mod128(ret, mod);
            }
        }
        b *= b;
        if (mod) {
            b = mod128(b, mod);
        }

        e /= 2;
    }

    return ret;
}


namespace miller_rabin
{
    long long bases[] = { 2, 325, 9375, 28178, 450775, 9780504, 1795265022 };

    bool is_prime(i128 n)
    { 
        // n is even
        if (n % 2 == 0) {
            return n == 2;
        }

        // d * 2^s == n - 1
        i128 d = n - 1;
        i128 s = 0;

        while (d % 2 == 0) {
            d /= 2;
            s = s + 1;
        }

        for (const auto& b : bases) {
            i128 x = pow128(b, d, n);

            if (x == 1) {
                // it is a probable prime
                continue;
            }
                
            bool is_prp = false; // is a probable prime?
            for (int i = 0; i < s; ++i) {
                if (x == n - 1) {
                    is_prp = true;
                    break;
                }

                x = mul128(x, x, n);
            }

            if (!is_prp) return false;
        }

        return true;
    }
}

std::vector<long long> get_prime(long long n)
{
    std::vector<long long> ret;

    // do sth
    // ret.push_back(p)

    return ret;
}

long long euler_phi(long long n)
{

}

int main() 
{
    FastIO();

    long long n;
    std::cin >> n;

    std::cout << euler_phi(n);
}