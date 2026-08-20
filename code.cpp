#pragma once
#ifndef SJTU_BIGINTEGER
#define SJTU_BIGINTEGER

#include <complex>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>

namespace sjtu {

using digit_t = long long;
constexpr digit_t BASE = 1000000000;
constexpr int BASE_DIGITS = 9;

class int2048 {
    std::vector<digit_t> digits;  // LSB first (index 0 = least significant digit)
    bool negative;

    void trim();
    int abs_compare(const int2048 &other) const;
    
    static int2048 abs_add(const int2048 &a, const int2048 &b);
    static int2048 abs_subtract(const int2048 &a, const int2048 &b);  // |a| >= |b|
    static int2048 abs_multiply(const int2048 &a, const int2048 &b);
    static std::pair<int2048, int2048> abs_divide(const int2048 &dividend, const int2048 &divisor);
    
    static void fft(std::vector<std::complex<long double>> & a, bool invert);
    static int2048 abs_multiply_fft(const int2048 &a, const int2048 &b);
    
    // Helper: multiply by single digit (0 <= d < BASE)
    static int2048 multiply_by_digit(const int2048 &a, digit_t d);
    // Helper: multiply by BASE^power (shift left by power digits)
    static int2048 shift_left(const int2048 &a, int power);

public:
    int2048();
    int2048(long long);
    int2048(const std::string &);
    int2048(const int2048 &);
    ~int2048() = default;

    bool is_zero() const;
    
    void read(const std::string &);
    void print();

    int2048 &add(const int2048 &);
    friend int2048 add(int2048, const int2048 &);

    int2048 &minus(const int2048 &);
    friend int2048 minus(int2048, const int2048 &);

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

    while (start < s.size() && s[start] == '0') {
        start++;
    }

    if (start == s.size()) {
        digits.push_back(0);
        negative = false;
        return;
    }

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
    result.digits.clear();
    result.negative = false;
    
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
    result.digits.clear();
    result.negative = false;
    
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

void int2048::fft(std::vector<std::complex<long double>> & a, bool invert) {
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
        long double ang = 2 * acosl(-1.0L) / len * (invert ? -1 : 1);
        std::complex<long double> wlen(cosl(ang), sinl(ang));
        for (int i = 0; i < n; i += len) {
            std::complex<long double> w(1);
            for (int j = 0; j < len / 2; j++) {
                std::complex<long double> u = a[i+j], v = a[i+j+len/2] * w;
                a[i+j] = u + v;
                a[i+j+len/2] = u - v;
                w *= wlen;
            }
        }
    }
    if (invert) {
        for (std::complex<long double> & x : a)
            x /= n;
    }
}

int2048 int2048::abs_multiply_fft(const int2048 &a, const int2048 &b) {
    std::vector<long long> fa(a.digits.begin(), a.digits.end());
    std::vector<long long> fb(b.digits.begin(), b.digits.end());
    
    std::vector<std::complex<long double>> ca(fa.begin(), fa.end()), cb(fb.begin(), fb.end());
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
        long long val = carry + (long long)(ca[i].real() + 0.5L);
        result.digits[i] = val % BASE;
        carry = val / BASE;
    }
    
    result.trim();
    return result;
}

int2048 int2048::abs_multiply(const int2048 &a, const int2048 &b) {
    // Only use FFT for very large numbers to avoid precision issues
    if (a.digits.size() > 2000 && b.digits.size() > 2000) {
        return abs_multiply_fft(a, b);
    }
    
    int2048 result;
    result.negative = false;
    result.digits.resize(a.digits.size() + b.digits.size(), 0);
    
    for (size_t i = 0; i < a.digits.size(); ++i) {
        __int128 carry = 0;
        for (size_t j = 0; j < b.digits.size() || carry; ++j) {
            __int128 product = result.digits[i + j];
            if (j < b.digits.size()) product += (__int128)a.digits[i] * b.digits[j];
            product += carry;
            result.digits[i + j] = (digit_t)(product % BASE);
            carry = product / BASE;
        }
    }
    
    result.trim();
    return result;
}

int2048 int2048::multiply_by_digit(const int2048 &a, digit_t d) {
    if (d == 0) {
        return int2048(0);
    }
    
    int2048 result;
    result.digits.clear();
    result.negative = false;
    
    __int128 carry = 0;
    for (size_t i = 0; i < a.digits.size() || carry; ++i) {
        __int128 val = carry;
        if (i < a.digits.size()) val += (__int128)a.digits[i] * d;
        result.digits.push_back((digit_t)(val % BASE));
        carry = val / BASE;
    }
    
    result.trim();
    return result;
}

int2048 int2048::shift_left(const int2048 &a, int power) {
    if (power <= 0 || a.is_zero()) {
        return a;
    }
    
    int2048 result = a;
    result.digits.insert(result.digits.begin(), power, 0);
    return result;
}

std::pair<int2048, int2048> int2048::abs_divide(const int2048 &dividend, const int2048 &divisor) {
    int cmp = dividend.abs_compare(divisor);
    if (cmp < 0) {
        return {int2048(0), dividend};
    }
    if (cmp == 0) {
        return {int2048(1), int2048(0)};
    }

    int n = divisor.digits.size();
    int m = dividend.digits.size() - n;

    // Single-digit divisor optimization
    if (n == 1) {
        int2048 quotient;
        quotient.negative = false;
        quotient.digits.resize(dividend.digits.size(), 0);
        
        __int128 carry = 0;
        for (int i = dividend.digits.size() - 1; i >= 0; --i) {
            __int128 current = carry * BASE + dividend.digits[i];
            quotient.digits[i] = (digit_t)(current / divisor.digits[0]);
            carry = current % divisor.digits[0];
        }
        
        quotient.trim();
        int2048 remainder((long long)carry);
        return {quotient, remainder};
    }

    int2048 quotient;
    quotient.negative = false;
    quotient.digits.resize(m + 1, 0);
    
    int2048 remainder = dividend;

    // Main division loop - process from most significant to least
    for (int j = m; j >= 0; --j) {
        // Estimate q using top 1-2 digits of remainder and top digit of divisor
        int rem_digits = remainder.digits.size();
        int needed_digits = n + j;
        
        digit_t q = 0;
        
        if (rem_digits > needed_digits) {
            // We have extra digit - use top 2 digits of remainder
            __int128 r_high = remainder.digits[needed_digits];
            r_high = r_high * BASE + remainder.digits[needed_digits - 1];
            __int128 d_high = divisor.digits.back();
            q = (digit_t)(r_high / d_high);
            if (q >= BASE) q = BASE - 1;
        } else if (rem_digits == needed_digits) {
            // Same number of digits - use top digit
            __int128 r_high = remainder.digits[needed_digits - 1];
            __int128 d_high = divisor.digits.back();
            q = (digit_t)(r_high / d_high);
            if (q >= BASE) q = BASE - 1;
        } else {
            q = 0;
        }
        
        // Use binary search to find the correct q
        // Find the largest q where divisor*q*BASE^j <= remainder
        if (q > 0) {
            // First check if our estimate is too high
            int2048 test_product = shift_left(multiply_by_digit(divisor, q), j);
            int cmp2 = remainder.abs_compare(test_product);
            
            // If estimate is too low, try to find a better upper bound
            if (cmp2 >= 0) {
                // q is OK or too small, try to find the maximum
                digit_t q_low = q;
                digit_t q_high = q;
                while (true) {
                    digit_t next_q = q_high * 2;
                    if (next_q >= BASE) break;
                    int2048 next_product = shift_left(multiply_by_digit(divisor, next_q), j);
                    int cmp3 = remainder.abs_compare(next_product);
                    if (cmp3 >= 0) {
                        q_high = next_q;
                    } else {
                        break;
                    }
                }
                
                // Binary search between q_low and q_high
                digit_t best_q = q_low;
                while (q_low <= q_high) {
                    digit_t q_mid = q_low + (q_high - q_low) / 2;
                    int2048 mid_product = shift_left(multiply_by_digit(divisor, q_mid), j);
                    int cmp3 = remainder.abs_compare(mid_product);
                    if (cmp3 >= 0) {
                        best_q = q_mid;
                        q_low = q_mid + 1;
                    } else {
                        q_high = q_mid - 1;
                    }
                }
                q = best_q;
            } else {
                // q is too high, search downward
                digit_t q_low = 0;
                digit_t q_high = q - 1;
                digit_t best_q = 0;
                while (q_low <= q_high) {
                    digit_t q_mid = q_low + (q_high - q_low) / 2;
                    int2048 mid_product = shift_left(multiply_by_digit(divisor, q_mid), j);
                    int cmp3 = remainder.abs_compare(mid_product);
                    if (cmp3 >= 0) {
                        best_q = q_mid;
                        q_low = q_mid + 1;
                    } else {
                        q_high = q_mid - 1;
                    }
                }
                q = best_q;
            }
        }
        
        if (q > 0) {
            int2048 product = shift_left(multiply_by_digit(divisor, q), j);
            remainder = abs_subtract(remainder, product);
        }
        
        quotient.digits[j] = q;
    }

    quotient.trim();
    remainder.trim();
    return {quotient, remainder};
}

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
    
    auto [quotient, remainder] = abs_divide(*this, other);
    
    // For floor division: if signs differ and remainder != 0, decrement quotient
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
        return a.negative;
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