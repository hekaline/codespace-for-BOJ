#include <bits/stdc++.h>

int n, q;
struct Node {
    int 
};

void input() 
{
    std::cin >> n;
}

inline void FastIO()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
}

int main() 
{
    FastIO();
    input();
}

// gcd(a, b, c, d) = gcd(a, b, gcd(c, d))
// = gcd(a, gcd(b, gcd(c, d)))
// = gcd(a, gcd(b, gcd(c, d - c)))
// = gcd()
// 12 24 6 3
// diff: 12 12 18 3
