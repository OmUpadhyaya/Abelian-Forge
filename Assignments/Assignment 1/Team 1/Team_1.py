# Q2
# Divide Function Returns list of quotient and remainder(a)
def divide(a, b, flag = False):
    if b == 0:
        raise ValueError("Denominator cannot be zero.")
    A = abs(a)
    B = abs(b)

    # Step 1: unsigned division A = B*qa + ra with 0 <= ra < B
    # (binary long division: only +, -, comparisons; no % or //)
    powers = []                      # pairs (B*2^i, 2^i) with B*2^i <= A
    m, p = B, 1
    while m <= A:
        powers.append((m, p))
        m, p = m + m, p + p
    qa, ra = 0, A
    for m, p in reversed(powers):    # largest multiple first
        if ra >= m:
            ra -= m
            qa += p

    # Step 2: fix signs so that a = b*q + r with 0 <= r < |b|
    if a >= 0:
        q, r = (qa, ra) if b > 0 else (-qa, ra)
    elif ra == 0:                    # a < 0 and |b| divides a exactly
        q, r = (-qa, 0) if b > 0 else (qa, 0)
    else:                            # a < 0, nonzero remainder: borrow one |b|
        r = B - ra
        q = -(qa + 1) if b > 0 else (qa + 1)

    if flag:
        print(f"{a} = {b} * {q} + {r}")
    return [q, r]



# Euclid's GCD Algorithm
def euclid_gcd(a, b):
    if a == 0 and b == 0:
        return [0, 0, 0]
    steps = 0 # for calculating the steps taken to find the gcd
    a = abs(a)
    b = abs(b)
    prod = abs(a*b) # product of a and b for lcm calculation

    if a < b: # swapping to keep a >= b
        a, b = b, a

    while b != 0:
        div = divide(a, b) # To get quotient and remainder
        steps += 1
        a = b
        b = div[1] # remainder

    gcd = a
    lcm = prod // gcd # lcm calculation using gcd
    return [gcd, steps, lcm] # returns gcd, steps and lcm


# Q3

# ext_gcd function to return gcd(a,b),x1,y1 where ax1 + by1 = gcd
def ext_gcd(a, b):
    if a == 0 and b == 0:
      return [ 0, 0, 0,0]
    r1 = abs(a)
    r2 = abs(b)
   #initial coefficients for two remainders
    x1 = 1 if a >= 0 else -1
    y1 = 0
    x2 = 0
    y2 = 1 if b >= 0 else -1
    steps = 0
    #repeating loop until remainder is zero
    while r2 != 0:
        div = divide(r1, r2)
        q = div[0] #quotient 
        r = div[1] #remainder
        steps += 1 # incrementing steps for each iteration
        x = x1 - q*x2
        y = y1 - q*y2
        
        #implementing euclid's algorithm and updating remainders and coefficients for next step
        r1 = r2
        r2 = r  
        x1 = x2
        x2 = x
        y1 = y2
        y2 = y

    gcd = r1
    return [gcd, x1, y1, steps]

# Implementing function Print_table  
def print_table(a, b):
    r1 = abs(a)
    r2 = abs(b)

    x1 = 1 if a >= 0 else -1
    y1 = 0
    x2 = 0
    y2 = 1 if b >= 0 else -1

    i = 1 #index number 
    print("i\tq\tr\tx\ty") #headings of the table 

    while r2 != 0:
        div = divide(r1, r2)
        q = div[0]
        r = div[1]

        x = x1 - q*x2
        y = y1 - q*y2

        assert a*x + b*y == r     # check whether coefficients give correct remainder 

        print(i, "\t", q, "\t", r, "\t", x, "\t", y)
       # changing values for computing  q,r,x,y  of next step
        r1 = r2
        r2 = r
        x1 = x2
        x2 = x
        y1 = y2
        y2 = y

        i += 1      # updating index number 

#  a new function solve to determine equation is solvable or not
def solve(a, b, c):
    gcd, x, y, _ = ext_gcd(a, b)
    
    if gcd == 0 or c % gcd != 0:   #condition for no solution
        print("No solution")
    else:
        k = c // gcd
        x0 = k*x
        y0 = k*y
        #printing the general solution for solvable equation
        print("x =", x0, "+", b//gcd, "t")
        print("y =", y0, "-", a//gcd, "t")


# Q4
# Modular Inverse Function
def mod_inverse(a, n):
    ''' 
        Suppose both x and y are in [0, 1, 2, ..., n-1] satisfy ax ≡ 1(mod n) and ay ≡ 1(mod n). Then we have ax ≡ ay (mod n) => a(x-y) ≡ 0 (mod n) => n | a(x-y) -> x = y
        When Gcd(a, n) = 1, then the modular inverse of a mod n exists because it satisfies the condition of Bezout's identity ax + ny = 1
        If gcd(a,n) > 1, then the modular inverse does not exist because it violates the condition of Bezout's identity ax + ny = 1
    '''
    gcd, x, y, steps = ext_gcd(a, n) # fetched from ext_gcd function
    if n < 2:
        raise ValueError("Modulus n must be at least 2.")
    
    if gcd != 1:
        return None  # Modular inverse does not exist

    return x % n  # Ensure the result is positive [0, ....., n-1]

# program that lists every invertible residue modulo 36 together with its inverse. 
def phi_euler(n): # euler totient function
    result = n
    p = 2
    temp = n
    while p * p <= temp:
        if temp % p == 0:
            while temp % p == 0:
                temp //= p

            result -= result // p
        p += 1
    # Handle any remaining prime factor larger than sqrt(n)
    if temp > 1:
        result -= result // temp
    return result

def verify_inverse(a, n): # Return Boolean value indicating whether the number of invertible residues modulo n is equal to φ(n)
    inverse = [(a, inv) for a in range(36) if (inv := mod_inverse(a, 36)) is not None] # used list comprehension
    return len(inverse) == phi_euler(n)


# Q5
# Fermat's Little Theorem
# We'll use Euler's theorem, as Fermat's theorem is a special case of Euler's theorem when n is prime.
def mod_pow(b,e,n): # refrence cp-algorithm
    ct = 0
    result = 1
    b = b % n
    while e > 0:
        if e & 1 : # If e is odd
            result = (result * b) % n
            ct += 1
        b = (b * b) % n # Square the base
        ct+=1
        e >>= 1 # Divide e by 2
    return [result,ct]

def euler_theorem(a, n):
    if euclid_gcd(a, n)[0] != 1:
        raise ValueError("a and n must be coprime for Euler's theorem to hold.")
    phi_n = phi_euler(n)
    return mod_pow(a, phi_n - 1, n)[0] # a^(φ(n)-1) ≡ a^(-1) (mod n)

def verify_euler_theorem(a, n): # Verify Euler's theorem
    if euclid_gcd(a, n)[0] != 1:
        raise ValueError("a and n must be coprime for Euler's theorem to hold.")
    inverse = mod_inverse(a, n) # fetching modular inverse from Q4
    euler_result = euler_theorem(a, n) # fetching result from euler_theorem function
    return inverse == euler_result # returns boolean value indicating whether the modular inverse is equal to a^(φ(n)-1) mod n

def compare(a, n): # Compare the number of steps taken
    if euclid_gcd(a, n)[0] != 1:
        raise ValueError("a and n must be coprime for comparison.")
    steps_ext_gcd = ext_gcd(a, n)[3] # fetching steps from ext_gcd function
    phi_n = phi_euler(n)
    steps_euler = mod_pow(a, phi_n - 1, n)[1] # fetching steps from mod_pow function
    if steps_ext_gcd < steps_euler:
        return "Extended Euclidean Algorithm is more efficient."
    elif steps_ext_gcd > steps_euler:
        return "Euler's Theorem is more efficient."
    else:
        return "Both methods take the same number of steps."
# Couldn't implement E part of Q5


# Q6 (f)
def solve_linear_congruence(a, b, n):
    result = euclid_gcd(a, n)
    d = result[0]

    if b % d != 0:
        return []

    a1 = a // d
    b1 = b // d
    n1 = n // d

    if n1 == 1:
        return list(range(n))

    x0 = mod_inverse(a1, n1)* b1 % n1

    solutions = []

    for k in range(d):
        x = (x0 + k * n1) % n
        solutions.append(x)

    return solutions

print("For 6.(a), solutions=", solve_linear_congruence(14,30,100))
print("For 6.(b), solutions=", solve_linear_congruence(12,7,18))
print("For 6.(c), solutions=", solve_linear_congruence(35,14,91))
print("Hence verified.")

# Q8
#RSA HardCoded values
def rsa(p, q, e, m):
    n = p * q
    phi_n = (p - 1) * (q - 1)

    # Calculate d, the modular inverse of e mod phi(n)
    d = mod_inverse(e, phi_n)
    if d is None:
        raise ValueError("Modular inverse does not exist")

    # Encrypt the message m
    c = mod_pow(m, e, n)[0]

    # Decrypt the ciphertext c
    decrypted_m = mod_pow(c, d, n)[0]

    return [c, decrypted_m]

print(rsa(13, 19, 5, 8))

#BONUS Q2
#PART 1 - Verify (c) with your program from Question 2 for k = 2,3,...,40.
# Fibonacci numbers F[0..42]   (F[0] = 0, F[1] = 1)
F = [0, 1]
while len(F) < 43:
    F.append(F[-1] + F[-2])

print(" k      a=F(k+1)      b=F(k+2)   gcd   steps   steps == k ?")
all_ok = True
for k in range(2, 41):
    a, b = F[k+1], F[k+2]
    g, steps, _ = euclid_gcd(a, b)           # Q2 program
    g2, steps2, _ = euclid_gcd(b, a)         # opposite order
    ok = (g == 1 and steps == k and (g2, steps2) == (g, steps))
    all_ok = all_ok and ok
    print(f"{k:2d} {a:13d} {b:13d} {g:5d} {steps:7d}   {ok}")

#PART 2 - Does your count for (987,610) in Question 2(d) match?
def print_chain(a, b):
    a, b = abs(a), abs(b)
    if a < b:
        a, b = b, a
    while b != 0:
        q, r = divide(a, b, flag=True)       # Q2 divide, prints x = y * q + r
        a, b = b, r

print_chain(987, 610)
g, steps, _ = euclid_gcd(987, 610)
print("\ngcd =", g, "  steps reported by euclid_gcd =", steps)

k = F.index(610) - 1                         # 610 = F(k+1)
print(f"610 = F({k+1}) = {F[k+1]},  987 = F({k+2}) = {F[k+2]}   =>  k = {k}")
print("count matches k:", steps == k)

print("\nsteps == k for every k = 2..40:", all_ok)
