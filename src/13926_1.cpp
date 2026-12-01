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
        while (exp != 0) {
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

    inline i128 abs(i128 v) { return v >= 0 ? v : -v; }
}

namespace mr 
{
    constexpr i128 bases[] = {2, 325, 9375, 28178, 450775, 9780504, 1795265022};
    bool IsPrime(i128 n) 
    {
        if (n < 2) return false;
        if (n == 2 || n == 3) return true;
        if (n % 2 == 0) return false;

        i128 r = 0;
        i128 d = n - 1;

        while (d % 2 == 0) {
            ++r;
            d /= 2;
        }

        for (const auto& b : bases) {
            i128 x = math128::pow(b, d, n);
            if (x == n - 1) continue;

            bool is_prp = false;

            for (int i = 1; i < r; ++i) {
                x = math128::pow(x, 2, n);
                if (x == 1) {
                    is_prp = true;
                    break;
                }
            }

            if (!is_prp) return false;
        }

        return true;
    }
}

namespace rand64
{
    std::random_device rd;                  // 비결정적 시드 생성기
    std::mt19937 gen(rd());                 // 메르센 트위스터 엔진 초기화
    std::uniform_int_distribution<ll> dist(1, 100); // 1 이상 100 이하 균등 정수 분포

    ll Rand() { return dist(gen); }
    ll Rand(ll min, ll max)
    { 
        decltype(dist) d(min, max);
        return d(gen);
    }
}

namespace rho 
{
    std::vector<i128> GetPrimes(i128 n)
    {
        // unique 사용하여 중복값 지우기
        std::vector<i128> ret;
        std::queue<i128> q;

        q.emplace(n);

        // 인수분해하기
        while (!q.empty()) {
            i128 v = q.front(); q.pop();
            if (mr::IsPrime(v)) {
                ret.push_back(v);
                continue;
            }

            i128 x = rand64::Rand(2, v - 1);
            i128 y = x;
            i128 r = rand64::Rand(1, v - 1);
            i128 g = 1;

            auto f = [&](i128 _x) {
                return (_x * _x + r) % v;
            };

            while (g == 1) {
                x = f(x);
                y = f(f(y));

                g = std::gcd(static_cast<ll>(math128::abs(x - y)), static_cast<ll>(v));
            }

            // 인수를 찾지 못함 (다시 시도)
            if (g == v) {
                q.push(v);
                continue;
            }

            // 인수를 찾았으며, 소수임 (=소인수)
            if (mr::IsPrime(g)) {
                ret.push_back(g);
                continue;
            }

            // 인수를 찾았으나 소수가 아님
            q.push(g);
            q.push(v / g);
        }


        std::ranges::sort(ret);
        ret.erase(std::unique(ret.begin(), ret.end()), ret.end());

        return ret;
    }
}



i128 EulerPhi(i128 n) 
{
    auto primes = rho::GetPrimes(n);
    // std::cout << primes.size() << std::endl;

    // p(n) = n * (1 - (1 / p1)) * (1 - (1 / p2)) * ...
    for (const auto &p : primes) {
        n = n - (n / p);
    }

    return n;
}

int main() 
{
    FastIO();

    ll n;
    std::cin >> n;

    std::cout << static_cast<ll>(EulerPhi(n));
}