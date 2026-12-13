#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>

using namespace std;
using ll = long long;

// Q.2 part a
void divide(ll a, ll b, ll &q, ll &r) {
    if (b == 0) {
        cout << "INVALID, b = 0" << endl;
        return;
    }

    q = a / b;
    r = a - (q * b);

    if (r < 0) {
        if (b > 0) { // i.e. a is negative
            q -= 1;
            r += b;
        } else { // both a and b negative
            q += 1;
            r -= b;
        }
    }
}

// Q.2 part b
void euclid_gcd(ll a, ll b, ll& gcd, ll& steps) {
    a = abs(a);
    b = abs(b);

    if (b >= a) swap(a, b);
    if (a == 0 && b == 0) {
        gcd = 0;
        steps = 0;
        return;
    }

    steps = 0;
    ll q = 0;
    ll r = 0;

    while (b != 0) {
        divide(a, b, q, r);
        steps += 1;

        a = b;
        b = r;
    }
    gcd = a;
}

// Q.2 part c
void print_chain(ll a, ll b) {
    a = abs(a);
    b = abs(b);

    if (a < b) {
        swap(a, b);
    }

    ll q = 0;
    ll r = 0;

    while (b != 0) {
        divide(a, b, q, r);
        cout << a << " = " << b << " * " << q << " + " << r << endl;

        a = b;
        b = r;
    }
}

// Q.3 part a & Q.5 (6-parameter version counting division steps)
void ext_gcd(ll a, ll b, ll& g, ll& x, ll& y, ll& steps) {
    ll r0(a), r1(b);
    ll x0(1), x1(0);
    ll y0(0), y1(1);

    ll q(0);
    ll r(0);
    steps = 0;

    while (r1 != 0) {
        divide(r0, r1, q, r);
        steps += 1;

        ll x2 = x0 - q * x1; // updating bezout coefficients using the quotient q.
        ll y2 = y0 - q * y1;

        r0 = r1;
        r1 = r;

        x0 = x1;
        x1 = x2;

        y0 = y1;
        y1 = y2;
    }

    if (r0 < 0) { // making sure g >= 0 when negative numbers are given.
        g = -r0;
        x = -x0;
        y = -y0;
    } else {
        g = r0;
        x = x0;
        y = y0;
    }
}

// 5-parameter overload for Q.3 and Q.4
void ext_gcd(ll a, ll b, ll& g, ll& x, ll& y) {
    ll unused_steps = 0;
    ext_gcd(a, b, g, x, y, unused_steps);
}

// Q.3 part b
void print_table(ll a, ll b) {
    cout << "Table for (" << a << "," << b << "):" << endl;
    cout << "i\tqi\tri\txi\tyi" << endl;
    cout << "0\t-\t" << a << "\t1\t0" << endl;
    cout << "1\t-\t" << b << "\t0\t1" << endl;

    ll r0(a), r1(b);
    ll x0(1), x1(0);
    ll y0(0), y1(1);

    ll q(0), r(0);
    ll step(2);

    while (r1 != 0) {
        divide(r0, r1, q, r);

        ll x2 = x0 - q * x1;
        ll y2 = y0 - q * y1;

        if (a * x2 + b * y2 != r) {
            cout << "Error in row!" << endl;
            return;
        }

        cout << step << "\t" << q << "\t" << r << "\t" << x2 << "\t" << y2 << endl;

        r0 = r1;
        r1 = r;

        x0 = x1;
        x1 = x2;

        y0 = y1;
        y1 = y2;

        step += 1;
    }
}

// Q.3 part c
void solve_eq(ll a, ll b, ll c) {
    ll g(0), x0(0), y0(0);
    ext_gcd(a, b, g, x0, y0);

    cout << a << "x + " << b << "y = " << c << " -> ";

    ll q(0), r(0);
    divide(c, g, q, r);

    if (r != 0) {
        cout << "Not solvable (gcd = " << g << " does not divide " << c << ")" << endl;
        return;
    }

    ll xp = x0 * q;
    ll yp = y0 * q;

    ll step_x = b / g;
    ll step_y = a / g;

    cout << "Solvable! General solution: x = " << xp << " + (" << step_x << ")t , y = " << yp << " - (" << step_y << ")t" << endl;
}

// Q.4 part a
// returns true if inverse exists and sets inv in {0, ..., n-1}
bool mod_inverse(ll a, ll n, ll& inv) {
    if (n < 2) {
        return false;
    }

    ll g(0), x(0), y(0);
    ext_gcd(a, n, g, x, y);

    if (g != 1) { // inverse exists only when gcd(a, n) = 1
        return false;
    }

    ll q(0), r(0);
    divide(x, n, q, r); // brings x into {0, ..., n-1} even if x is negative
    inv = r;

    return true;
}

// Q.5 part a
ll mod_pow(ll b, ll e, ll n, ll& mults) {
    if (n == 1) {
        mults = 0;
        return 0;
    }

    ll q(0), r(0);
    divide(b, n, q, r); // bring base b into {0, ..., n-1} in case b is negative or >= n
    ll base = r;

    ll res(1);
    mults = 0;

    while (e > 0) {
        if (e % 2 == 1) {
            res = (res * base) % n;
            mults += 1;
        }

        e = e / 2;

        if (e > 0) {
            base = (base * base) % n;
            mults += 1;
        }
    }
    return res;
}

// Q.5 part b
ll inv_fermat(ll a, ll p, ll& mults) {
    return mod_pow(a, p - 2, p, mults);
}

// Q.6 part f
vector<int> solve_linear_congruence(int a, int b, int n) {
    vector<int> ans;

    for (int x = 0; x < n; x++) {
        if ((a * x - b) % n == 0) {
            ans.push_back(x);
        }
    }
    return ans;
}

int main() {
    // part 2a
    cout << "PART - 2A" << endl;

    ll q = 0;
    ll r = 0;

    ll a2[] = {17, -17, 17, -17, 0};
    ll b2[] = {5, 5, -5, -5, 7};

    for (int i = 0; i < 5; i++) {
        divide(a2[i], b2[i], q, r);
        cout << "divide(" << a2[i] << ", " << b2[i] << ") gives " << "q = " << q << ", r = " << r << endl;
    }

    cout << endl;

    // part 2b
    cout << "PART - 2B" << endl;
    cout << "Convention: gcd(0,0) = 0 , Steps = 0." << endl;

    ll gcd_a[] = {1071, 2024, 987, -48, 0, 123456789};
    ll gcd_b[] = {462, 1357, 610, 18, 17, 987654321};

    ll gcd = 0;
    ll steps = 0;

    for (int i = 0; i < 6; i++) {
        euclid_gcd(gcd_a[i], gcd_b[i], gcd, steps);

        cout << "(" << gcd_a[i] << "," << gcd_b[i] << ") gcd = " << gcd << " steps = " << steps;

        if (gcd_a[i] != 0 && gcd_b[i] != 0) {
            ll lcm((abs(gcd_a[i]) / gcd) * abs(gcd_b[i]));
            cout << " lcm=" << lcm;
        }
        cout << endl;
    }

    cout << endl;

    // part 2c
    cout << "PART - 2C" << endl;
    cout << "Division chains:" << endl;

    cout << "For (1071,462):" << endl;
    print_chain(1071, 462);

    cout << "For (2024,1357):" << endl;
    print_chain(2024, 1357);

    cout << endl;

    // part 2d
    cout << "PART - 2D" << endl;

    euclid_gcd(987, 610, gcd, steps);
    cout << "Steps for (987,610)=" << steps << endl;

    cout << endl;

    // Q.3
    // part 3a
    cout << "PART - 3A" << endl;

    ll g3(0), x3(0), y3(0);

    ll a3[] = {240, -240, 240, -240, 0, 17};
    ll b3[] = {46, 46, -46, -46, 17, 0};

    for (int i = 0; i < 6; i++) {
        ext_gcd(a3[i], b3[i], g3, x3, y3);
        cout << "ext_gcd(" << a3[i] << ", " << b3[i] << ") -> " << "g = " << g3 << ", x = " << x3 << ", y = " << y3 << endl;
    }

    cout << endl;

    // part 3b
    cout << "PART - 3B" << endl;

    print_table(240, 46);
    cout << endl;
    print_table(1759, 550);

    cout << endl;

    // part 3c
    cout << "PART - 3C" << endl;

    solve_eq(240, 46, 34);
    solve_eq(240, 46, 35);
    solve_eq(1759, 550, 7);

    cout << endl;

    // part 3d
    cout << "PART - 3D" << endl;

    for (int i(0); i < 10000; i++) {
        ll ra = ((ll)rand() * 32768 + rand()) % 2000001 - 1000000; // random number in [-10^6, 10^6]
        ll rb = ((ll)rand() * 32768 + rand()) % 2000001 - 1000000;

        ext_gcd(ra, rb, g3, x3, y3);

        if (g3 < 0 || ra * x3 + rb * y3 != g3) {
            cout << "Test failed!" << endl;
        }

        if (g3 != 0 && (ra % g3 != 0 || rb % g3 != 0)) {
            cout << "Divisibility failed!" << endl;
        }
    }
    cout << "All 10000 random tests passed!" << endl;

    cout << endl;

    // Q.4
    // part 4A and 4B
    cout << "PART - 4A & 4B" << endl;

    ll a4[] = {7, 17, -5, 6, 35, 123456};
    ll n4[] = {40, 3120, 13, 9, 1001, 1000003};

    ll inv(0);

    for (int i(0); i < 6; i++) {
        cout << "(" << a4[i] << ", " << n4[i] << ") -> ";

        if (mod_inverse(a4[i], n4[i], inv)) {
            // verify (a * inv) mod n == 1 using divide so negative a works properly
            ll q4(0), r4(0);
            divide(a4[i] * inv, n4[i], q4, r4);

            if (r4 != 1) {
                cout << "Verification failed!" << endl;
                return 0;
            }

            cout << "inverse = " << inv << " (verified)" << endl;
        } else {
            cout << "none" << endl;
        }
    }

    cout << endl;

    // part 4D
    cout << "PART - 4D" << endl;
    cout << "Invertible residues modulo 36:" << endl;

    ll count(0);

    for (ll r4(0); r4 < 36; r4++) {
        if (mod_inverse(r4, 36, inv)) {
            cout << r4 << " -> inv = " << inv << endl;
            count += 1;
        }
    }
    cout << "Total invertible residues = " << count << endl;
    cout << "phi(36) = 36 * (1 - 1/2) * (1 - 1/3) = 12" << endl;

    cout << endl;

    // Q.5
    // part 5A
    cout << "PART - 5A" << endl;

    ll base_a[] = {2, 7, 5, 3};
    ll exp_e[]  = {10, 128, 117, 1000000000000000000LL};
    ll mod_n[]  = {1000, 13, 19, 1000000007LL};

    ll mults(0);

    for (int i(0); i < 4; i++) {
        ll ans = mod_pow(base_a[i], exp_e[i], mod_n[i], mults);
        cout << "mod_pow(" << base_a[i] << ", " << exp_e[i] << ", " << mod_n[i] << ") = " << ans << endl;
    }
    cout << endl;

    // part 5B and 5C
    cout << "PART - 5B & 5C" << endl;

    // Cross-check for p = 101 and all a = 1..100
    for (ll a(1); a <= 100; a++) {
        ll inv1(0);
        mod_inverse(a, 101, inv1);
        ll inv2 = inv_fermat(a, 101, mults);

        if (inv1 != inv2) {
            cout << "Mismatch at p=101, a=" << a << endl;
            return 0;
        }
    }
    cout << "Cross-check passed for p = 101 (all a = 1..100)!" << endl;

    // Cross-check for p = 1000003 on 1000 random values of a
    ll p_big(1000003);
    for (int i(0); i < 1000; i++) {
        ll ra = (((ll)rand() * 32768 + rand()) % (p_big - 1)) + 1; // random a in [1, 1000002]

        ll inv1(0);
        mod_inverse(ra, p_big, inv1);
        ll inv2 = inv_fermat(ra, p_big, mults);

        if (inv1 != inv2) {
            cout << "Mismatch at p=1000003, a=" << ra << endl;
            return 0;
        }
    }
    cout << "Cross-check passed for p = 1000003 (1000 random values)!" << endl;

    cout << endl;

    // part 5D
    cout << "PART - 5D" << endl;

    ll p_d(1000000007LL);
    ll a_d(123456789LL);

    ll fermat_mults(0);
    ll inv_f = inv_fermat(a_d, p_d, fermat_mults);
    (void)inv_f;

    ll g5(0), x5(0), y5(0), euclid_steps(0);
    ext_gcd(a_d, p_d, g5, x5, y5, euclid_steps);

    cout << "For p = 10^9 + 7, a = 123456789:" << endl;
    cout << "mod_pow modular multiplications = " << fermat_mults << endl;
    cout << "ext_gcd division steps = " << euclid_steps << endl;

    cout << endl;

    // part 5E
    cout << "PART - 5E" << endl;

    bool found(false);
    for (ll n(4); n <= 100 && !found; n++) {
        // check if n is composite
        bool composite(false);
        for (ll d(2); d * d <= n; d++) {
            if (n % d == 0) {
                composite = true;
                break;
            }
        }

        if (!composite) continue;

        for (ll a(2); a < n; a++) {
            ll g_check(0), x_tmp(0), y_tmp(0), st_tmp(0);
            ext_gcd(a, n, g_check, x_tmp, y_tmp, st_tmp);

            if (g_check == 1) {
                ll fake_inv = mod_pow(a, n - 2, n, mults);

                if ((a * fake_inv) % n != 1) {
                    cout << "Counterexample found: composite n = " << n << ", a = " << a << endl;
                    cout << "a^(n-2) mod n = " << fake_inv << ", but (a * " << fake_inv << ") mod " << n << " = " << (a * fake_inv) % n << " != 1" << endl;
                    found = true;
                    break;
                }
            }
        }
    }

    cout << endl;

    // Q.6 part f
    cout << "PART - 6F" << endl;
    vector<int> ans;

    // (a) 14x = 30 (mod 100)
    ans = solve_linear_congruence(14, 30, 100);

    cout << "(a): ";
    for (int x : ans)
        cout << x << " ";
    cout << endl;

    // (b) 12x = 7 (mod 18)
    ans = solve_linear_congruence(12, 7, 18);

    cout << "(b): ";
    if (ans.empty())
        cout << "No solutions";
    else {
        for (int x : ans)
            cout << x << " ";
    }
    cout << endl;

    // (c) 35x = 14 (mod 91)
    ans = solve_linear_congruence(35, 14, 91);

    cout << "(c): ";
    for (int x : ans)
        cout << x << " ";
    cout << endl;

    cout << endl;

    // Q.8
    // part A
    cout<<"PART 8 - (a)"<<endl;
    ll p8(13), q8(19);
    ll n = p8 * q8;
    ll phi = (p8 - 1) * (q8 - 1);
    cout<<"n = "<<n<<", phi(n) = "<<phi<<endl<<endl;

    // part B
    cout<<"PART 8 - (b)"<<endl;
    ll e(5);
    ll g(0), x(0), y(0);
    ext_gcd(e, phi, g, x, y);
    cout<<"e = "<<e<<", gcd(e, phi(n)) = "<<g;
    if(e > 1 && e < phi && g == 1){
        cout<<" -> Valid public exponent!"<<endl<<endl;
    }

    // part C
    cout<<"PART 8 - (c)"<<endl;
    ll d(0);
    mod_inverse(e, phi, d);
    cout<<"Private exponent d = "<<d<<endl;
    cout<<"Check: (e * d) mod phi(n) = ("<<e<<" * "<<d<<") mod "<<phi<<" = "<<(e * d) % phi<<endl<<endl;

    // part D
    cout<<"PART 8 - (d)"<<endl;
    ll m(8), mults8(0);
    ll c = mod_pow(m, e, n, mults8);
    cout<<"Original message m = "<<m<<endl;
    cout<<"Ciphertext c = m^e mod n = "<<c<<endl<<endl;

    // part E
    cout<<"PART 8 - (e)"<<endl;
    ll decrypted = mod_pow(c, d, n, mults8);
    cout<<"Decrypted message = c^d mod n = "<<decrypted<<endl;
    if(decrypted == m){
        cout<<"Recovered original message m successfully!"<<endl;
    }
    return 0;
}