#pragma once
#ifndef SJTU_BIGINTEGER
#define SJTU_BIGINTEGER

// Integer 1:
// Implement a signed big integer class that only needs to support simple addition and subtraction

// Integer 2:
// Implement a signed big integer class that supports addition, subtraction, multiplication, and division, and overload related operators

// Do not use any header files other than the following
#include <complex>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

// Do not use "using namespace std;"

namespace sjtu {

using digit_t = long long;
constexpr digit_t BASE = 1000000000;
constexpr int BASE_DIGITS = 9;

class int2048 {
    std::vector<digit_t> digits;  // Stores digits in reverse order (LSB first)
    bool negative;                 // true if number is negative

    void trim();
    int abs_compare(const int2048 &other) const;
    
    static int2048 abs_add(const int2048 &a, const int2048 &b);
    static int2048 abs_subtract(const int2048 &a, const int2048 &b);
    static int2048 abs_multiply(const int2048 &a, const int2048 &b);
    static std::pair<int2048, int2048> abs_divide(const int2048 &dividend, const int2048 &divisor);
    
    static void fft(std::vector<std::complex<double>> & a, bool invert);
    static int2048 abs_multiply_fft(const int2048 &a, const int2048 &b);
    static int2048 abs_multiply_simple(const int2048 &a, const int2048 &b);
    
    static std::pair<int2048, digit_t> abs_divide_single(const int2048 &a, digit_t b);
    static int compare_q_times_b(const std::vector<digit_t> &a, const std::vector<digit_t> &b, int j, digit_t q);
    static void subtract_q_times_b(std::vector<digit_t> &a, const std::vector<digit_t> &b, int j, digit_t q);
    static std::pair<int2048, int2048> abs_divide_normalized(
        std::vector<digit_t> a, const std::vector<digit_t> &b, digit_t d, int m, int n);

public:
    // Constructors
    int2048();
    int2048(long long);
    int2048(const std::string &);
    int2048(const int2048 &);
    ~int2048() = default;

    bool is_zero() const;

    // The parameter types of the following functions are for reference only, you can choose to use constant references or not
    // If needed, you can add other required functions yourself
    // ===================================
    // Integer1
    // ===================================

    // Read a big integer
    void read(const std::string &);
    // Output the stored big integer, no need for newline
    void print();

    // Add a big integer
    int2048 &add(const int2048 &);
    // Return the sum of two big integers
    friend int2048 add(int2048, const int2048 &);

    // Subtract a big integer
    int2048 &minus(const int2048 &);
    // Return the difference of two big integers
    friend int2048 minus(int2048, const int2048 &);

    // ===================================
    // Integer2
    // ===================================

    int2048 operator+() const;
    int2048 operator-() const;

    int2048 &operator=(const int2048 &);

    int2048 &operator+=(const int2048 &);
    friend int2048 operator+(int2048, const int2048 &);

    int2048 &operator-=(const int2048 &);
    friend int2048 operator-(int2048, const int2048 &);

    int2048 &operator*=(const int2048 &);
    friend int2048 operator*(int2048, const int2048 &);

    int2048 &operator/=(const int2048 &);
    friend int2048 operator/(int2048, const int2048 &);

    int2048 &operator%=(const int2048 &);
    friend int2048 operator%(int2048, const int2048 &);

    friend std::istream &operator>>(std::istream &, int2048 &);
    friend std::ostream &operator<<(std::ostream &, const int2048 &);

    friend bool operator==(const int2048 &, const int2048 &);
    friend bool operator!=(const int2048 &, const int2048 &);
    friend bool operator<(const int2048 &, const int2048 &);
    friend bool operator>(const int2048 &, const int2048 &);
    friend bool operator<=(const int2048 &, const int2048 &);
    friend bool operator>=(const int2048 &, const int2048 &);
};

void int2048::trim() {
    while (digits.size() > 1 && digits.back() == 0) {
        digits.pop_back();
    }
    if (is_zero()) {
        negative = false;
    }
}

bool int2048::is_zero() const {
    return digits.size() == 1 && digits[0] == 0;
}

int int2048::abs_compare(const int2048 &other) const {
    if (digits.size() != other.digits.size()) {
        return digits.size() > other.digits.size() ? 1 : -1;
    }
    for (int i = digits.size() - 1; i >= 0; --i) {
        if (digits[i] != other.digits[i]) {
            return digits[i] > other.digits[i] ? 1 : -1;
        }
    }
    return 0;
}

int2048::int2048() : negative(false) {
    digits.push_back(0);
}

int2048::int2048(long long n) {
    if (n < 0) {
        negative = true;
        n = -n;
    } else {
        negative = false;
    }
    if (n == 0) {
        digits.push_back(0);
    } else {
        while (n > 0) {
            digits.push_back(n % BASE);
            n /= BASE;
        }
    }
    trim();
}

int2048::int2048(const std::string &s) {
    read(s);
}

int2048::int2048(const int2048 &other) 
    : digits(other.digits), negative(other.negative) {}

int2048 &int2048::operator=(const int2048 &other) {
    if (this != &other) {
        digits = other.digits;
        negative = other.negative;
    }
    return *this;
}

void int2048::read(const std::string &s) {
    digits.clear();
    negative = false;
    
    if (s.empty()) {
        digits.push_back(0);
        return;
    }

    size_t start = 0;
    if (s[0] == '-') {
        negative = true;
        start = 1;
    } else if (s[0] == '+') {
        start = 1;
    }

    // Skip leading zeros
    while (start < s.size() && s[start] == '0') {
        start++;
    }

    if (start == s.size()) {
        digits.push_back(0);
        negative = false;  // -0 is 0
        return;
    }

    // Read digits from the end, BASE_DIGITS at a time
    for (int i = s.size(); i > (int)start; i -= BASE_DIGITS) {
        int begin = std::max((int)start, i - BASE_DIGITS);
        std::string num_str = s.substr(begin, i - begin);
        digits.push_back(std::stoll(num_str));
    }
    
    trim();
}

void int2048::print() {
    if (negative && !is_zero()) {
        std::cout << '-';
    }
    if (digits.empty()) {
        std::cout << '0';
        return;
    }
    std::cout << digits.back();
    char prev_fill = std::cout.fill('0');
    for (int i = digits.size() - 2; i >= 0; --i) {
        std::cout.width(BASE_DIGITS);
        std::cout << digits[i];
    }
    std::cout.fill(prev_fill);
}

int2048 int2048::abs_add(const int2048 &a, const int2048 &b) {
    int2048 result;
    result.negative = false;
    result.digits.clear();
    
    digit_t carry = 0;
    size_t max_len = std::max(a.digits.size(), b.digits.size());
    for (size_t i = 0; i < max_len || carry; ++i) {
        digit_t sum = carry;
        if (i < a.digits.size()) sum += a.digits[i];
        if (i < b.digits.size()) sum += b.digits[i];
        result.digits.push_back(sum % BASE);
        carry = sum / BASE;
    }
    result.trim();
    return result;
}

int2048 int2048::abs_subtract(const int2048 &a, const int2048 &b) {
    int2048 result;
    result.negative = false;
    result.digits.clear();
    
    digit_t borrow = 0;
    for (size_t i = 0; i < a.digits.size(); ++i) {
        digit_t val = a.digits[i] - borrow;
        if (i < b.digits.size()) val -= b.digits[i];
        if (val < 0) {
            val += BASE;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result.digits.push_back(val);
    }
    result.trim();
    return result;
}

void int2048::fft(std::vector<std::complex<double>> & a, bool invert) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1)
            j ^= bit;
        j ^= bit;
        if (i < j)
            std::swap(a[i], a[j]);
    }

    for (int len = 2; len <= n; len <<= 1) {
        double ang = 2 * M_PI / len * (invert ? -1 : 1);
        std::complex<double> wlen(cos(ang), sin(ang));
        for (int i = 0; i < n; i += len) {
            std::complex<double> w(1);
            for (int j = 0; j < len / 2; j++) {
                std::complex<double> u = a[i+j], v = a[i+j+len/2] * w;
                a[i+j] = u + v;
                a[i+j+len/2] = u - v;
                w *= wlen;
            }
        }
    }
    if (invert) {
        for (std::complex<double> & x : a)
            x /= n;
    }
}

int2048 int2048::abs_multiply_fft(const int2048 &a, const int2048 &b) {
    std::vector<long long> fa(a.digits.begin(), a.digits.end());
    std::vector<long long> fb(b.digits.begin(), b.digits.end());
    
    std::vector<std::complex<double>> ca(fa.begin(), fa.end()), cb(fb.begin(), fb.end());
    int n = 1;
    while (n < (int)(a.digits.size() + b.digits.size())) 
        n <<= 1;
    ca.resize(n);
    cb.resize(n);

    fft(ca, false);
    fft(cb, false);
    for (int i = 0; i < n; i++)
        ca[i] *= cb[i];
    fft(ca, true);

    int2048 result;
    result.negative = false;
    result.digits.resize(n);
    
    long long carry = 0;
    for (int i = 0; i < n; i++) {
        long long val = carry + (long long)(ca[i].real() + 0.5);
        result.digits[i] = val % BASE;
        carry = val / BASE;
    }
    
    result.trim();
    return result;
}

int2048 int2048::abs_multiply_simple(const int2048 &a, const int2048 &b) {
    int2048 result;
    result.negative = false;
    result.digits.resize(a.digits.size() + b.digits.size(), 0);
    
    for (size_t i = 0; i < a.digits.size(); ++i) {
        digit_t carry = 0;
        for (size_t j = 0; j < b.digits.size() || carry; ++j) {
            digit_t product = result.digits[i + j];
            if (j < b.digits.size()) product += a.digits[i] * b.digits[j];
            product += carry;
            result.digits[i + j] = product % BASE;
            carry = product / BASE;
        }
    }
    
    result.trim();
    return result;
}

int2048 int2048::abs_multiply(const int2048 &a, const int2048 &b) {
    // Use FFT for larger numbers to get O(n log n) complexity
    if (a.digits.size() > 100 && b.digits.size() > 100) {
        return abs_multiply_fft(a, b);
    }
    return abs_multiply_simple(a, b);
}

std::pair<int2048, digit_t> int2048::abs_divide_single(const int2048 &a, digit_t b) {
    int2048 quotient;
    quotient.negative = false;
    quotient.digits.resize(a.digits.size());
    
    digit_t carry = 0;
    for (int i = a.digits.size() - 1; i >= 0; --i) {
        __int128 current = (__int128)carry * BASE + a.digits[i];
        quotient.digits[i] = (digit_t)(current / b);
        carry = (digit_t)(current % b);
    }
    
    quotient.trim();
    return {quotient, carry};
}

int int2048::compare_q_times_b(const std::vector<digit_t> &a, const std::vector<digit_t> &b, int j, digit_t q) {
    int n = b.size();
    std::vector<digit_t> product;
    __int128 carry = 0;
    
    for (int i = 0; i < n || carry; ++i) {
        __int128 p = carry;
        if (i < n) p += (__int128)q * b[i];
        product.push_back((digit_t)(p % BASE));
        carry = p / BASE;
    }
    
    while (product.size() > 1 && product.back() == 0)
        product.pop_back();
    
    // Compare product with a[j:...]
    int a_relevant = a.size() - j;
    int p_size = product.size();
    
    if (a_relevant > p_size) return 1;
    if (a_relevant < p_size) return -1;
    
    for (int i = p_size - 1; i >= 0; --i) {
        digit_t a_digit = (j + i < (int)a.size()) ? a[j + i] : 0;
        if (a_digit != product[i]) {
            return a_digit > product[i] ? 1 : -1;
        }
    }
    return 0;
}

void int2048::subtract_q_times_b(std::vector<digit_t> &a, const std::vector<digit_t> &b, int j, digit_t q) {
    int n = b.size();
    __int128 borrow = 0;
    
    for (int i = 0; i < n || borrow; ++i) {
        __int128 val = (j + i < (int)a.size() ? a[j + i] : 0) - borrow;
        borrow = 0;
        if (i < n) val -= (__int128)q * b[i];
        
        if (val < 0) {
            val += BASE;
            borrow = 1;
        }
        
        while (j + i >= (int)a.size())
            a.push_back(0);
        a[j + i] = (digit_t)(val % BASE);
        borrow += val / BASE;
    }
}

std::pair<int2048, int2048> int2048::abs_divide_normalized(
    std::vector<digit_t> a, const std::vector<digit_t> &b, digit_t d, int m, int n) {
    
    int2048 quotient;
    quotient.negative = false;
    quotient.digits.resize(m + 1, 0);
    
    // Ensure a has enough space
    while ((int)a.size() < m + n + 1)
        a.push_back(0);
    
    for (int j = m; j >= 0; --j) {
        // Estimate q using highest 2 digits
        __int128 ah = 0;
        if (j + n < (int)a.size()) ah = a[j + n];
        ah = ah * BASE + a[j + n - 1];
        digit_t bh = b.back();
        
        __int128 q = ah / bh;
        if (q >= BASE) q = BASE - 1;
        
        // Adjust q downward if it's too large
        while (q > 0) {
            int cmp = compare_q_times_b(a, b, j, (digit_t)q);
            if (cmp >= 0) break;  // q*b <= a[j:], q is good
            q--;
        }
        
        quotient.digits[j] = (digit_t)q;
        
        if (q > 0) {
            // Subtract q*b from a starting at j
            std::vector<digit_t> temp;
            __int128 borrow = 0;
            
            for (int i = 0; i < n + 2 || borrow; ++i) {
                __int128 val = (j + i < (int)a.size() ? a[j + i] : 0) - borrow;
                borrow = 0;
                if (i < n) val -= q * b[i];
                
                if (val < 0) {
                    val += BASE;
                    borrow = 1;
                }
                
                if (j + i < (int)a.size())
                    a[j + i] = (digit_t)(val % BASE);
                else
                    a.push_back((digit_t)(val % BASE));
                borrow += val / BASE;
            }
        }
    }
    
    quotient.trim();
    
    // Compute remainder from a
    int2048 remainder;
    remainder.negative = false;
    remainder.digits = a;
    remainder.trim();
    
    // Denormalize remainder if we multiplied by d
    if (d > 1) {
        auto [new_rem, _] = abs_divide_single(remainder, d);
        remainder = new_rem;
    }
    
    return {quotient, remainder};
}

std::pair<int2048, int2048> int2048::abs_divide(const int2048 &dividend, const int2048 &divisor) {
    int cmp = dividend.abs_compare(divisor);
    if (cmp < 0) {
        int2048 zero(0);
        return {zero, dividend};
    }
    if (cmp == 0) {
        int2048 zero(0);
        int2048 one(1);
        return {one, zero};
    }

    // Optimize: if divisor is small, use simple division
    if (divisor.digits.size() == 1) {
        auto [quotient, remainder_digit] = abs_divide_single(dividend, divisor.digits[0]);
        int2048 remainder(remainder_digit);
        return {quotient, remainder};
    }

    int n = divisor.digits.size();
    int m = dividend.digits.size() - n;

    std::vector<digit_t> a = dividend.digits;
    const std::vector<digit_t> &b = divisor.digits;

    // Normalize - ensure divisor's highest digit >= BASE/2
    digit_t d = BASE / (b.back() + 1);
    if (d > 1) {
        // Multiply a and b by d
        digit_t carry = 0;
        for (size_t i = 0; i < a.size() || carry; ++i) {
            if (i >= a.size()) a.push_back(0);
            __int128 val = (__int128)a[i] * d + carry;
            a[i] = (digit_t)(val % BASE);
            carry = (digit_t)(val / BASE);
        }
        
        std::vector<digit_t> b_normalized = b;
        carry = 0;
        for (size_t i = 0; i < b_normalized.size() || carry; ++i) {
            if (i >= b_normalized.size()) b_normalized.push_back(0);
            __int128 val = (__int128)b_normalized[i] * d + carry;
            b_normalized[i] = (digit_t)(val % BASE);
            carry = (digit_t)(val / BASE);
        }
        return abs_divide_normalized(a, b_normalized, d, m, n);
    }

    return abs_divide_normalized(a, b, 1, m, n);
}

// Add
int2048 &int2048::add(const int2048 &other) {
    if (negative == other.negative) {
        int2048 result = abs_add(*this, other);
        result.negative = negative;
        *this = result;
    } else {
        int cmp = abs_compare(other);
        if (cmp == 0) {
            *this = int2048(0);
        } else if (cmp > 0) {
            int2048 result = abs_subtract(*this, other);
            result.negative = negative;
            *this = result;
        } else {
            int2048 result = abs_subtract(other, *this);
            result.negative = other.negative;
            *this = result;
        }
    }
    return *this;
}

int2048 add(int2048 a, const int2048 &b) {
    a.add(b);
    return a;
}

int2048 &int2048::minus(const int2048 &other) {
    if (negative != other.negative) {
        int2048 result = abs_add(*this, other);
        result.negative = negative;
        *this = result;
    } else {
        int cmp = abs_compare(other);
        if (cmp == 0) {
            *this = int2048(0);
        } else if (cmp > 0) {
            int2048 result = abs_subtract(*this, other);
            result.negative = negative;
            *this = result;
        } else {
            int2048 result = abs_subtract(other, *this);
            result.negative = !negative;
            *this = result;
        }
    }
    return *this;
}

int2048 minus(int2048 a, const int2048 &b) {
    a.minus(b);
    return a;
}

int2048 int2048::operator+() const {
    return *this;
}

int2048 int2048::operator-() const {
    int2048 result = *this;
    if (!result.is_zero()) {
        result.negative = !result.negative;
    }
    return result;
}

int2048 &int2048::operator+=(const int2048 &other) {
    return add(other);
}

int2048 operator+(int2048 a, const int2048 &b) {
    return add(a, b);
}

int2048 &int2048::operator-=(const int2048 &other) {
    return minus(other);
}

int2048 operator-(int2048 a, const int2048 &b) {
    return minus(a, b);
}

int2048 &int2048::operator*=(const int2048 &other) {
    if (is_zero() || other.is_zero()) {
        *this = int2048(0);
        return *this;
    }
    bool new_negative = negative != other.negative;
    int2048 result = abs_multiply(*this, other);
    result.negative = new_negative;
    result.trim();
    *this = result;
    return *this;
}

int2048 operator*(int2048 a, const int2048 &b) {
    a *= b;
    return a;
}

int2048 &int2048::operator/=(const int2048 &other) {
    if (is_zero()) {
        return *this;
    }

    bool signs_differ = negative != other.negative;
    
    // Compute absolute division
    auto [quotient, remainder] = abs_divide(*this, other);
    
    // For floor division:
    // When signs differ and there's a non-zero remainder, we need to subtract 1
    // Examples:
    //   -10 / 3: |10| / |3| = 3 rem 1, signs differ, non-zero rem, so -(3 + 1) = -4
    //   10 / -3: same logic = -4
    //   -10 / -3: |10| / |3| = 3 rem 1, signs same, so 3
    
    if (signs_differ && !remainder.is_zero()) {
        quotient = abs_add(quotient, int2048(1));
        quotient.negative = true;
    } else {
        quotient.negative = signs_differ;
    }
    
    quotient.trim();
    *this = quotient;
    return *this;
}

int2048 operator/(int2048 a, const int2048 &b) {
    a /= b;
    return a;
}

int2048 &int2048::operator%=(const int2048 &other) {
    // x % y = x - (x / y) * y
    int2048 div = *this / other;
    int2048 result = *this - div * other;
    *this = result;
    return *this;
}

int2048 operator%(int2048 a, const int2048 &b) {
    a %= b;
    return a;
}

std::istream &operator>>(std::istream &is, int2048 &num) {
    std::string s;
    is >> s;
    num.read(s);
    return is;
}

std::ostream &operator<<(std::ostream &os, const int2048 &num) {
    if (num.negative && !num.is_zero()) {
        os << '-';
    }
    if (num.digits.empty()) {
        os << '0';
        return os;
    }
    os << num.digits.back();
    char prev_fill = os.fill('0');
    for (int i = num.digits.size() - 2; i >= 0; --i) {
        os.width(BASE_DIGITS);
        os << num.digits[i];
    }
    os.fill(prev_fill);
    return os;
}

bool operator==(const int2048 &a, const int2048 &b) {
    if (a.is_zero() && b.is_zero()) return true;
    if (a.negative != b.negative) return false;
    if (a.digits.size() != b.digits.size()) return false;
    for (size_t i = 0; i < a.digits.size(); ++i) {
        if (a.digits[i] != b.digits[i]) return false;
    }
    return true;
}

bool operator!=(const int2048 &a, const int2048 &b) {
    return !(a == b);
}

bool operator<(const int2048 &a, const int2048 &b) {
    if (a.negative != b.negative) {
        return a.negative;  // negative is always less than positive
    }
    if (a.is_zero() && b.is_zero()) return false;
    if (a.digits.size() != b.digits.size()) {
        if (a.negative) {
            return a.digits.size() > b.digits.size();
        } else {
            return a.digits.size() < b.digits.size();
        }
    }
    for (int i = a.digits.size() - 1; i >= 0; --i) {
        if (a.digits[i] != b.digits[i]) {
            if (a.negative) {
                return a.digits[i] > b.digits[i];
            } else {
                return a.digits[i] < b.digits[i];
            }
        }
    }
    return false;
}

bool operator>(const int2048 &a, const int2048 &b) {
    return b < a;
}

bool operator<=(const int2048 &a, const int2048 &b) {
    return !(b < a);
}

bool operator>=(const int2048 &a, const int2048 &b) {
    return !(a < b);
}

} // namespace sjtu

#endif