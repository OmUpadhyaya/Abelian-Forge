// Every function is built from the earlier ones.
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// ------------------------------------------------------------ Q2
// Q2(a): Division algorithm
pair<ll, ll>divide(ll a, ll b)
{
assert(b != 0);

ll A = llabs(a);
ll B = llabs(b);

ll q0 = A / B;
ll r0 = A % B;

ll q, r;

    if (a >= 0) {
        q = q0;
        r = r0;
    }
    else if (r0 == 0) {
        q = q0;
        r = 0;
    }
    else {
        q = q0 + 1;
        r = B - r0;
    }

    if (a >= 0)
        q = (b > 0) ?q : -q;
    else
        q = (b > 0) ? -q : q;

    return {q, r};
}

// Q2(b): Euclidean GCD
pair<ll, int>euclid_gcd(ll a, ll b)
{
    a = llabs(a);
    b = llabs(b);

    if (a < b)
swap(a, b);

    int steps = 0;

    while (b != 0)
    {
        auto result = divide(a, b);

ll q = result.first;
ll r = result.second;
        steps++;
        a = b;
        b = r;
    }
    return {a, steps};
}
void q2_main()
{
ll test[][2] = {
        {1071, 462},
        {2024, 1357},
        {987, 610},
        {-48, 18},
        {0, 17},
        {123456789, 987654321}
    };
    for (auto &p : test)
    {
        auto ans = euclid_gcd(p[0], p[1]);
cout<< "Input: (" <<p[0] << ", " <<p[1] << ")"
<< " | GCD = " <<ans.first
<< " | Steps = " <<ans.second<<endl;
    }

    return;
}

// ------------------------------------------------------------ Q3
// Q3(a)
tuple<ll,ll,ll>ext_gcd(ll a, ll b)
{
ll A = llabs(a);
ll B = llabs(b);

ll old_r = A, r = B;
ll old_s = 1, s = 0;
ll old_t = 0, t = 1;

    while (r != 0)
    {
        auto d = divide(old_r, r);

ll q = d.first;
ll rem = d.second;

ll ns = old_s - q*s;
ll nt = old_t - q*t;

old_r = r;
        r = rem;

old_s = s;
        s = ns;

old_t = t;
        t = nt;
    }

    if (a < 0) old_s = -old_s;
    if (b < 0) old_t = -old_t;

    return {old_r, old_s, old_t};
}

// Q3(b)
void print_table(ll a, ll b)
{
ll old_r = a, r = b;
ll old_s = 1, s = 0;
ll old_t = 0, t = 1;

    int i = 1;

cout<< "\nStep\tq\tr\tx\ty\n";

    while (r != 0)
    {
        auto d = divide(old_r, r);

ll q = d.first;
ll rem = d.second;

ll ns = old_s - q*s;
ll nt = old_t - q*t;

assert(a*ns + b*nt == rem);

cout<<i<< "\t" << q << "\t"
<< rem << "\t" << ns << "\t"
<<nt<< "\n";

old_r = r;
        r = rem;

old_s = s;
        s = ns;

old_t = t;
        t = nt;

i++;
    }

cout<< "GCD = " <<old_r<<endl;
}



void solve_equation(ll a, ll b, ll c)
{
    auto [g, x, y] = ext_gcd(a, b);

cout<< "\nEquation: "
<< a << "x + " << b << "y = " << c << "\n";

    if (g == 0 || c % g != 0)
    {
cout<< "No integer solution\n";
        return;
    }

ll k = c / g;

ll x0 = x * k;
ll y0 = y * k;

cout<< "One solution: x = " << x0
<< ", y = " << y0 << "\n";

cout<< "General solution:\n";

cout<< "x = " << x0 << " + "
<< b / g << "t\n";

cout<< "y = " << y0 << " - "
<< a / g << "t\n";
}

void part_c()
{
solve_equation(240, 46, 34);
solve_equation(240, 46, 35);
solve_equation(1759, 550, 7);
}
void q3_main()
{
    // Part B
print_table(240, 46);
print_table(1759, 550);

    // Part C
cout<< "\n--- PART C ---\n";
part_c();

    return;
}
// ------------------------------------------------------------ Q4
ll mod_inverse(ll a, ll n)
{
    auto [q1, a_small] = divide(a, n);
    auto [g, x, y] = ext_gcd(a_small, n);
    if (g != 1)
    {
        return -1;
    }

    auto [q2, x_final] = divide(x, n);
    auto [q3, check] = divide(a * x_final, n);

    if (check != 1)
    {
cout<< "Verification failed!" <<endl;
    }

    return x_final;
}

// Printing helper for Question 4(b)

void test_inverse(ll a, ll n)
{
ll x = mod_inverse(a, n);

    if (x == -1)
    {
        auto [g, s, t] = ext_gcd(a, n);
cout<< "inverse of " << a << " mod " << n << ": none   (gcd = " << g << ")" <<endl;
    }
    else
    {
        auto [q, check] = divide(a * x, n);
cout<< "inverse of " << a << " mod " << n << ": " << x
<< "   check: (" << a << " * " << x << ") mod " << n << " = " << check <<endl;
    }
}

void q4_main()
{
//4(b)

test_inverse(7, 40);
test_inverse(17, 3120);
test_inverse(-5, 13);
test_inverse(6, 9);
test_inverse(35, 1001);
test_inverse(123456, 1000003);


cout<<endl;

//4(d)

    int count = 0;

    for (ll a = 1; a < 36; a++)
    {
ll x = mod_inverse(a, 36);

        if (x != -1)
        {
            count = count + 1;
cout<< a << " -> " << x <<endl;
        }
    }

    // phi(36) from the formula:  36 * (1 - 1/2) * (1 - 1/3)

    int phi = 36;
    phi = phi - phi / 2;     
    phi = phi - phi / 3;     

cout<<endl;
cout<< "count = " << count <<",  phi(36) = " << phi <<endl;

    if (count == phi)
    {
cout<< "They match." <<endl;
    }
    else
    {
cout<< "They do NOT match." <<endl;
    }

    return;
}

// ------------------------------------------------------------ Q5
// ADDED: used in Q5 but missing from the original file
pair<ll, ll>euclid_steps(ll a, ll b)
{
    a = llabs(a);
    b = llabs(b);

    if (a < b)
    {
        swap(a, b);
    }

    ll steps = 0;

    while (b != 0)
    {
        auto [q, r] = divide(a, b);

        a = b;
        b = r;
        steps = steps + 1;
    }

    return {a, steps};
}

pair<ll, ll>mod_pow(ll base, ll exponent, ll n)
{
    auto [q0, result] = divide(1, n);
    auto [q1, b]      = divide(base, n);

ll count = 0;

    while (exponent > 0)
    {
        auto [half, bit] = divide(exponent, 2);

        if (bit == 1)
        {
            auto [q2, product] = divide(result * b, n);
            result = product;
            count = count + 1;
        }

        exponent = half;

        if (exponent > 0)
        {
            auto [q3, square] = divide(b * b, n);
            b = square;
            count = count + 1;
        }
    }

    return {result, count};
}


// Question 5(b): inverse by Fermat's Little Theorem

pair<ll, ll>inv_fermat(ll a, ll p)
{
    auto [result, count] = mod_pow(a, p - 2, p);

    return {result, count};
}


// Helpers for part (e)
bool is_composite(ll n)
{
ll d = 2;

    while (d * d <= n)
    {
        auto [q, r] = divide(n, d);

        if (r == 0)
        {
            return true;
        }

        d = d + 1;
    }

    return false;
}


ll phi_by_counting(ll n)
{
ll count = 0;

    for (ll k = 1; k <= n; k++)
    {
        auto [g, steps] = euclid_steps(k, n);

        if (g == 1)
        {
            count = count + 1;
        }
    }

    return count;
}


string true_false(bool value)
{
    if (value)
    {
        return "True";
    }

    return "False";
}


void q5_main()
{
//5(a)

ll tests[4][3] = { {2, 10, 1000}, {7, 128, 13}, {5, 117, 19}, {3, 1018, 1000000007} };

    for (int i = 0; i< 4; i++)
    {
ll b = tests[i][0];
ll e = tests[i][1];
ll n = tests[i][2];

        auto [result, count] = mod_pow(b, e, n);
cout<< b << "^" << e << " mod " << n << " = " << result <<endl;
    }


cout<<endl;

//5(c)
    bool all_agree = true;

    for (ll a = 1; a <= 100; a++)
    {
        auto [fermat_value, count] = inv_fermat(a, 101);
ll euclid_value = mod_inverse(a, 101);

        if (fermat_value != euclid_value)
        {
all_agree = false;
        }
    }

cout<< "p = 101, a = 1..100: all agree = " <<true_false(all_agree) <<endl;


srand(2026);

all_agree = true;

    for (int i = 0; i< 1000; i++)
    {
ll a = 1 + rand() % 1000002;

        auto [fermat_value, count] = inv_fermat(a, 1000003);
ll euclid_value = mod_inverse(a, 1000003);

        if (fermat_value != euclid_value)
        {
all_agree = false;
        }
    }

cout<< "p = 1000003, 1000 random a: all agree = " <<true_false(all_agree) <<endl;


cout<<endl;
//5(d)

ll p = 1000000007;
ll a = 123456789;

    auto [fermat_value, multiplications] = inv_fermat(a, p);
ll euclid_value = mod_inverse(a, p);
    auto [g, division_steps] = euclid_steps(a, p);

cout<< "Fermat:  inverse " <<fermat_value<< ", modular multiplications = " << multiplications <<endl;
cout<< "ext_gcd: inverse " <<euclid_value<< ", division steps = " <<division_steps<<endl;
cout<< "agree: " <<true_false(fermat_value == euclid_value) <<endl;


cout<<endl;

//5(e)

    int shown = 0;
ll n = 4;

    while (n < 40 && shown < 6)
    {
        if (is_composite(n))
        {
            for (ll a2 = 2; a2 < n; a2++)
            {
ll inverse = mod_inverse(a2, n);

                if (inverse == -1)
                {
                    continue;
                }

                auto [power, count] = mod_pow(a2, n - 2, n);

                if (power != inverse)
                {
cout<< "n = " << n << ", a = " << a2 << ": a^(n-2) mod n = " << power
<< ", true inverse = " << inverse <<endl;
                    shown = shown + 1;
                    break;
                }
            }
        }

        n = n + 1;
    }


    // test the replacement exponent  phi(n) - 1
    bool works_for_all = true;

    for (ll m = 2; m < 200; m++)
    {
ll phi = phi_by_counting(m);

        for (ll a3 = 1; a3 < m; a3++)
        {
            auto [g2, steps] = euclid_steps(a3, m);

            if (g2 == 1)
            {
                auto [power, count] = mod_pow(a3, phi - 1, m);

                if (power != mod_inverse(a3, m))
                {
works_for_all = false;
                }
            }
        }
    }

cout<< "a^(phi(n)-1) mod n equals the inverse for all n < 200, all units a: "
<<true_false(works_for_all) <<endl;

    return;
}


// ------------------------------------------------------------ Q6
vector<ll>solve_linear_congruence(ll a, ll b, ll n)
{
    auto [g, u, v] = ext_gcd(a, n);

    auto [q, r] = divide(b, g);

    vector<ll> solutions;

    if (r != 0)
    {
        return solutions;
    }

    auto [step, rest] = divide(n, g);

    auto [q2, x0] = divide(u * q, step);

    for (ll k = 0; k < g; k++)
    {
solutions.push_back(x0 + k * step);
    }

    return solutions;
}
tuple<bool, ll, ll>crt_pair(ll b1, ll n1, ll b2, ll n2)
{
    auto [g, u, v] = ext_gcd(n1, n2);

ll difference = b2 - b1;

    auto [q, r] = divide(difference, g);

    if (r != 0)
    {
        return {false, 0, 0};
    }

    auto [L_part, rest] = divide(n1, g);
ll L = L_part * n2;

    // x = b1 + n1*s  and we need  n1*s = b2 - b1 (mod n2)
    vector<ll> solutions = solve_linear_congruence(n1, difference, n2);
ll s = solutions[0];

    auto [q2, x] = divide(b1 + n1 * s, L);

    return {true, x, L};
}

// Printing helpers

string list_to_string(vector<ll> values)
{
    string text = "[";

    for (size_t i = 0; i<values.size(); i++)
    {
        if (i> 0)
        {
            text = text + ", ";
        }

        text = text + to_string(values[i]);
    }

    text = text + "]";

    return text;
}

void q6_main()
{
//6(a),(b),(c),(f)

ll tests[3][3] = { {14, 30, 100}, {12, 7, 18}, {35, 14, 91} };

    for (int i = 0; i< 3; i++)
    {
ll a = tests[i][0];
ll b = tests[i][1];
ll n = tests[i][2];

        vector<ll> solutions = solve_linear_congruence(a, b, n);
cout<< a << "x = " << b << " (mod " << n << "): " <<list_to_string(solutions) <<endl;
    }


cout<<endl;

//6(d)

    vector<ll>first  =solve_linear_congruence(3, 2, 7);
    vector<ll> second = solve_linear_congruence(5, 1, 12);

cout<< "3x = 2 (mod 7)  -> " <<list_to_string(first) <<endl;
cout<< "5x = 1 (mod 12) -> " <<list_to_string(second) <<endl;

    auto [solvable, x, L] = crt_pair(first[0], 7, second[0], 12);

    if (solvable)
    {
cout<< "system solution: x = " << x << " (mod " << L << ")" <<endl;
    }
    else
    {
cout<< "system has NO solution" <<endl;
    }

    // brute-force check
    vector<ll> check;
    for (ll t = 0; t < 84; t++)
    {
        auto [q1, r1] = divide(3 * t, 7);
        auto [q2, r2] = divide(5 * t, 12);

        if (r1 == 2 && r2 == 1)
        {
check.push_back(t);
        }
    }
cout<< "brute force over 0..83: " <<list_to_string(check) <<endl;


cout<<endl;

    //6(e)

ll systems[2][4] = { {7, 12, 19, 30}, {7, 12, 20, 30} };

    for (int i = 0; i< 2; i++)
    {
ll b1 = systems[i][0];
ll n1 = systems[i][1];
ll b2 = systems[i][2];
ll n2 = systems[i][3];

        auto [g, u, v] = ext_gcd(n1, n2);
        auto [ok, sol, period] = crt_pair(b1, n1, b2, n2);

cout<< "x = " << b1 << " (mod " << n1 << "), x = " << b2 << " (mod " << n2
<< "):  gcd = " << g << ", b2 - b1 = " << b2 - b1 <<endl;

        if (ok)
        {
cout<< "    solvable: x = " << sol << " (mod " << period << ")" <<endl;
        }
        else
        {
cout<< "    gcd does not divide b2 - b1  ->  NO solution" <<endl;
        }
}

    return;
}

// ------------------------------------------------------------ Q8

void q8_main()
{

ll p = 13;
ll q = 19;

// (a)
ll n   = p * q;
ll phi = (p - 1) * (q - 1);
cout<< "(a) n = " << n << ", phi(n) = " << phi <<endl;

// (b)
ll e = 5;
    auto [g, u, v] = ext_gcd(e, phi);
cout<< "(b) e = " << e << ": gcd(e, phi) = " << g <<"  ->  valid choice: " <<true_false(g == 1) <<endl;

    // (c)
ll d = mod_inverse(e, phi);
    auto [k, rem] = divide(e * d, phi);
cout<< "(c) d = " << d << ":  e*d = " << e * d << " = " << k << "*" << phi << " + " << rem <<endl;

// (d)
ll m = 8;
    auto [c, count1] = mod_pow(m, e, n);
cout<< "(d) encrypt: " << m << "^" << e << " mod " << n << " = " << c <<endl;

// (e)
    auto [recovered, count2] = mod_pow(c, d, n);
cout<< "(e) decrypt: " << c << "^" << d << " mod " << n << " = " << recovered <<endl;

    if (recovered == m)
    {
cout<< "    message recovered correctly" <<endl;
    }
    else
    {
cout<< "    ERROR: message NOT recovered" <<endl;
    }

    // extra check for (f): every message 0..n-1 survives encrypt then decrypt
ll good = 0;

    for (ll message = 0; message < n; message++)
    {
        auto [cipher, c1] = mod_pow(message, e, n);
        auto [back, c2]   = mod_pow(cipher, d, n);

        if (back == message)
        {
            good = good + 1;
        }
    }

cout<< "(f) check: " << good << " out of " << n << " messages are recovered after encrypt + decrypt" <<endl;

    return;
}


// ------------------------------------------------------------ Single main
int main()
{
    cout << "===== Q2 =====" << endl;
    q2_main();

    cout << endl << "===== Q3 =====" << endl;
    q3_main();

    cout << endl << "===== Q4 =====" << endl;
    q4_main();

    cout << endl << "===== Q5 =====" << endl;
    q5_main();

    cout << endl << "===== Q6 =====" << endl;
    q6_main();

    cout << endl << "===== Q8 =====" << endl;
    q8_main();

    return 0;
}
