#include <iostream>
#include <utility>
#include <array>
#include <cassert>
#include <random>
#include <vector>
#include <ctime>
#include <cstdlib>

using namespace std;

//this is Q2 
pair<long long ,long long> divide(long long a,long long b){
    int sign_a = a<0?-1:1 ,sign_b = b/abs(b);
    a = abs(a);b=abs(b);
    long long r = 0,q=0;
    pair<long long,long long> answer;
    //I have implemented the shift subtract method for getting the quotient and remainder it is O(log n), I saw
    //a few other methods as well, most notably the magic number thing which basically takes a precomputed reciprocal and 
    //includes bit shifts similar to the below method but it is O(1) in TC after the particular "magic" number is computed and
    //it is pretty fast like it is faster(even if marginally for modern CPU's) but it is mainly used when we divide by the same
    //number repeatedly
    for(int i=62;i>=0;i--){
        r <<= 1;
        r |= (a>>i & 1u);

        if(r>=b){
            r -= b;
            q |= 1LL<<i;
        }
    }
    if (sign_a < 0 && r != 0){
        q = q + 1;
        r = b - r;
    }

    answer.first = sign_a * sign_b *q;
    answer.second = r;

    return answer;
}

pair<long long,long long> euclid_gcd(long long a,long long b){
    //the function returns (0,0) for the input (0,0)
    a = abs(a);b=abs(b);
    int steps=0;
    if(b>a){
        swap(a,b);
    }
    while(b){
        long long r = divide(a,b).second;
        a = b;
        b =r;
        steps++;
    }
    pair<long long,long long> answer;
    answer.first = a;answer.second = steps;

    return answer;
}

pair<long long,long long> euclid_gcd_print(long long a,long long b){
    //prints every division a = b*q + r
    a = abs(a);b=abs(b);
    int steps=0;
    if(b>a){
        swap(a,b);
    }
    while(b){
        pair<long long,long long> qr = divide(a,b);
        cout << a << "=" << b<<"*"<<qr.first<<"+"<<qr.second<<'\n';
        a = b;
        b = qr.second;
        steps++;
    }
    pair<long long,long long> answer;
    answer.first = a;answer.second = steps;

    return answer;
}

//lcm(a,b) = |ab|/gcd(a,b), the division is done first so the product cannot overflow
long long lcm_of(long long a,long long b){
    if(a==0 || b==0){return 0;}
    long long g = euclid_gcd(a,b).first;
    return divide(abs(a),g).first * abs(b);
}

//this is Q3
array<long long,3> ext_gcd(long long a,long long b){
    long long g = euclid_gcd(a,b).first;

    long long old_rem = abs(a);long long rem = abs(b);
    long long old_x = 1;long long x=0;
    long long old_y = 0;long long y=1;

    while(rem){
        long long q = divide(old_rem,rem).first;

        long long temp = old_rem - q*rem;
        old_rem = rem;
        rem = temp;

        temp = old_y - q*y;
        old_y = y;
        y = temp;

        temp = old_x - q*x;
        old_x = x;
        x = temp;
    }

    if(a<0){old_x = -old_x;}
    if(b<0){old_y = -old_y;}

    array<long long,3> answer;
    answer[0] = g;answer[1] = old_x;answer[2] =old_y;

    return answer;

}

void ext_gcd_table(long long a,long long b){
    long long old_rem = abs(a);long long rem = abs(b);
    long long old_x = 1;long long x=0;
    long long old_y = 0;long long y=1;

    cout<<"step q r x y\n";
    int step=0;
    while(rem){
        long long q = divide(old_rem,rem).first;

        long long temp = old_rem - q*rem;
        old_rem = rem;
        rem = temp;

        temp = old_y - q*y;
        old_y = y;
        y = temp;

        temp = old_x - q*x;
        old_x = x;
        x = temp;

        assert(abs(a)*x + abs(b)*y == rem);

        step++;
        cout<<step<<" "<<q<<" "<<rem<<" "<<x<<" "<<y<<"\n";
    }
}

void solve(long long a,long long b, long long c){
    auto [g,x,y] = ext_gcd(a,b);
    if(g==0){
        //a = b = 0, so the equation is just 0 = c
        if(c==0){cout<<"Every pair (x,y) is a solution\n";}
        else{cout<<"No solution\n";}
        return;
    }
    if(divide(c,g).second){
        cout<<"No solution\n";
        return;
    }

    long long k = divide(c,g).first;
    long long x0 = x*k,y0 = y*k;

    //These are the general solutions:
    cout<<"x = "<<x0<<" + ("<<divide(b,g).first<<")t"<<"\n";
    cout<<"y = "<<y0<<" - ("<<divide(a,g).first<<")t"<<"\n";
}

int test(){

    //mt19937 is a pseudo-random number generator fun-fact the 19937 is based on the fact that it's period length is
    //2^19937 -1, which is the 24th Mersenne Prime.
    mt19937 gen(time(NULL));
    uniform_int_distribution<int> dist(-1000000,1000000);
    int failures=0;

    for(int i=0;i<10000;i++){
        int a = dist(gen);
        int b = dist(gen);

        auto [g,x,y] = ext_gcd(a,b);

        int check = (a*x + b*y == g);

        if(g!=0){check = check && divide(abs(a),g).second==0 && divide(abs(b),g).second ==0;}
        else{
            check = check && a==0 && b==0;
        }

        if(!check){
            cout<<"These cases have failed: "<<a<<" "<<b<<"\n";
            failures++;
        }
    }
    return failures;
}

//this is Q4

long long mod_inverse(long long a,long long n){
    auto [g,x,y] = ext_gcd(a,n);

    if(g!=1){
        return -1;
    }

    long long inv = divide(x,n).second;
    assert(divide(a*inv,n).second == divide(1,n).second);   //check a*inv = 1 mod n
    return inv;
}

/*
When we run ext_gcd(a,n) we get three values g,x,y where we x and y are the solutions of the equations ax + ny = g
the program returns no inverse exists if g>1 (basically if g which is the gcd(a,n) is >1 and we have ax≡1 mod n, then
there must be some k for which ax - nk = 1 and since g divides both a and n, g must clearly divide ax - nk hence it also
divides 1 which is not possible since g>1. Hence g>1 is not possible if an inverse if so exist so g=1 is a must condition 
for the existence of modular inverse) and for g = 1 we get the values x and y for which ax + ny = 1, 
doing modulo n we get ax≡1 mod n. Hence the returned value of x is a valid solutiond. 

Now to prove it's uniqueness:
say ax≡1 mod n and ay≡1 mod n and x and y belong to {0,1,2,... n-1}

x≡x*1 => x≡x*ay => x≡y*ax => x≡ y mod n;
hence x-y = nk for some k, and since x and y are both <n. |x-y| < n follows. Hence |x-y| = 0 is the only possibility hence x = y
*/

void part_d(){
    int count =0 ;
    for(int a=0;a<36;a++){
        int inv = mod_inverse(a,36);
        if(inv != -1){
            cout<< a<<" "<<inv<<"\n";
            count++;
        }
    }
    cout<<count<<" phi(36) = 36*(1-1/3)*(1-1/2) = 12 \n";
}

//this is Q5


long long mul_count = 0;   //counts the modular multiplications done by mod_pow

long long mod_pow(long long b, long long e, long long n){
    if(!e){return divide(1,n).second;}

    pair<long long,long long> half_e = divide(e,2);
    long long half = mod_pow(b,half_e.first,n);

    long long answer = divide(half*half,n).second;
    mul_count++;

    if(half_e.second){
        answer = divide(answer * divide(b,n).second, n).second;
        mul_count++;
    }

    return answer;
}

long long inv_fermat(long long a,long long p){
    if(!divide(a,p).second){
        return -1;
    }
    
    return mod_pow(a,p-2,p);
}

void counterexample(){
    /*
    By Euler's theorem, if gcd(a, n) = 1 then a^phi(n) ≡ 1 (mod n). So a · a^(phi(n)−1) ≡ 1 (mod n), which
    means a^(phi(n)−1) is the inverse of a. When n = p is prime, phi(p) = p − 1, so the exponent becomes 
    p − 2, matching Fermat.
    */
    for(int n=4;n<=10000;n++){
        int flag=0;
        for(int i=2;i<n;i++){
            if(!divide(n,i).second){
                flag=1;
                break;
            }
        }
        if(!flag){continue;}
        
        for(int a=2;a<n;a++){

            if(euclid_gcd(a,n).first != 1){continue;}

            long long x = mod_pow(a,n-2,n);

            if (divide(a * x, n).second != 1){
                cout << "n = " << n << ", a = " << a << ", x = " << x << "\n";
                return;
            }
        }

    }
}

void check_fermat_101(){
    int bad=0;
    for(int a=1;a<=100;a++){
        if(inv_fermat(a,101) != mod_inverse(a,101)){
            cout<<"mismatch at a = "<<a<<"\n";
            bad++;
        }
    }
    cout<<"p = 101: "<<100-bad<<" of 100 values agree\n";
}

void check_fermat_big(){
    long long p = 1000003;
    mt19937 gen(time(NULL));
    uniform_int_distribution<int> dist(1,1000002);
    int bad=0;
    for(int i=0;i<1000;i++){
        long long a = dist(gen);
        if(inv_fermat(a,p) != mod_inverse(a,p)){
            cout<<"mismatch at a = "<<a<<"\n";
            bad++;
        }
    }
    cout<<"p = 1000003: "<<1000-bad<<" of 1000 random values agree\n";
}

void count_work(){
    long long p = 1000000007, a = 123456789;

    mul_count = 0;
    long long inv1 = mod_pow(a,p-2,p);
    cout<<"mod_pow (Fermat): inverse = "<<inv1<<", modular multiplications = "<<mul_count<<"\n";

    long long inv2 = mod_inverse(a,p);
    cout<<"ext_gcd: inverse = "<<inv2<<", division steps = "<<euclid_gcd(a,p).second<<"\n";
}

//this is Q6(f)

vector<long long> solve_linear_congruence(long long a,long long b,long long n){
    vector<long long> solutions;

    long long g = euclid_gcd(a,n).first;
    if(divide(b,g).second != 0){return solutions;}   //g doesn't divide b

    //divide everything by g, now gcd(a1,n1) = 1
    long long a1 = divide(a,g).first;
    long long b1 = divide(b,g).first;
    long long n1 = divide(n,g).first;

    long long inv = mod_inverse(a1,n1);
    long long x0 = divide(inv * divide(b1,n1).second, n1).second;

    //x0, x0+n1, x0+2*n1, ... g solutions mod n
    for(long long k=0;k<g;k++){
        solutions.push_back(x0 + k*n1);
    }
    return solutions;
}

void print_congruence(long long a,long long b,long long n){
    vector<long long> s = solve_linear_congruence(a,b,n);
    cout<<a<<"x = "<<b<<" mod "<<n<<" : ";
    if(s.empty()){cout<<"none\n";return;}
    for(long long v : s){
        cout<<v<<" ";
        assert(divide(a*v - b, n).second == 0);
    }
    cout<<"\n";
}

//this is Q8

void rsa(){
    long long p=13,q=19;
    long long n=p*q;
    long long phi=(p-1)*(q-1);
    cout<<"n = "<<n<<" phi = "<<phi<<"\n";

    long long e=5;
    cout<<"gcd(e,phi) = "<<euclid_gcd(e,phi).first<<"\n";

    long long d = mod_inverse(e,phi);
    cout<<"d = "<<d<<"\n";
    cout<<"e*d = "<<e*d<<", "<<e*d<<" mod "<<phi<<" = "<<divide(e*d,phi).second<<"\n";

    long long m=8;
    long long c=mod_pow(m,e,n);
    cout<<"cipher = "<<c<<"\n";

    long long m2=mod_pow(c,d,n);
    cout<<"decrypted = "<<m2<<"\n";
    assert(m2==m);
}

int main(){

    cout<<"Q2(a) divide\n";
    auto pd = [](long long a,long long b){
        pair<long long,long long> r = divide(a,b);
        cout<<a<<" = "<<b<<"*"<<r.first<<" + "<<r.second<<"\n";
    };
    pd(17,5); pd(-17,5); pd(17,-5); pd(-17,-5); pd(0,7);

    cout<<"\nQ2(b),(c) gcd, steps, lcm\n";
    long long pairs[6][2] = {{1071,462},{2024,1357},{987,610},{-48,18},{0,17},{123456789,987654321}};
    for(int i=0;i<6;i++){
        long long a = pairs[i][0], b = pairs[i][1];
        pair<long long,long long> r = euclid_gcd(a,b);
        cout<<"gcd("<<a<<","<<b<<") = "<<r.first<<", steps = "<<r.second;
        if(a!=0 && b!=0){cout<<", lcm = "<<lcm_of(a,b);}
        cout<<"\n";
    }
    cout<<"\n";
    euclid_gcd_print(1071,462);
    cout<<"\n";
    euclid_gcd_print(2024,1357);

    cout<<"\nQ3(b) tables\n";
    ext_gcd_table(240,46);
    cout<<"\n";
    ext_gcd_table(1759,550);

    cout<<"\nQ3(c) equations\n";
    solve(240,46,34);
    cout<<"\n";
    solve(240,46,35);
    cout<<"\n";
    solve(1759,550,7);

    cout<<"\nQ3(d) random test\n";
    cout<<"failures: "<<test()<<"\n";

    cout<<"\nQ4(b) modular inverses\n";
    long long inv_tests[6][2] = {{7,40},{17,3120},{-5,13},{6,9},{35,1001},{123456,1000003}};
    for(int i=0;i<6;i++){
        long long a = inv_tests[i][0], n = inv_tests[i][1];
        long long r = mod_inverse(a,n);
        cout<<"inverse of "<<a<<" mod "<<n<<": ";
        r!=-1 ? cout<<r<<"\n" : cout<<"none\n";
    }

    cout<<"\nQ4(d) units mod 36\n";
    part_d();

    cout<<"\nQ5(a) mod_pow\n";
    cout<< mod_pow(2,10,1000)<<"\n";
    cout<< mod_pow(7,128,13)<<"\n";
    cout<< mod_pow(5,117,19)<<"\n";
    cout<< mod_pow(3,(long long)1e18,(long long)1e9 + 7)<<"\n";

    cout<<"\nQ5(c) Fermat vs ext_gcd\n";
    check_fermat_101();
    check_fermat_big();

    cout<<"\nQ5(d) work for p = 10^9+7, a = 123456789\n";
    count_work();

    cout<<"\nQ5(e) counterexample\n";
    counterexample();

    cout<<"\nQ6(f)\n";
    print_congruence(14,30,100);
    print_congruence(12,7,18);
    print_congruence(35,14,91);

    cout<<"\nQ8 RSA\n";
    rsa();

    return 0;
}
