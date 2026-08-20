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
    static int abs_compare_offset(const std::vector<digit_t> &a, const std::vector<digit_t> &b, int offset);
    static void abs_subtract_offset(std::vector<digit_t> &a, const std::vector<digit_t> &b, int offset);
    static std::pair<int2048, int2048> abs_divide_normalized(
        std::vector<digit_t> a, const std::vector<digit_t> &b, digit_t d, int m, int n);
    static int compare_q_times_b(const std::vector<digit_t> &a, const std::vector<digit_t> &b, int j, digit_t q);
    static void subtract_q_times_b(std::vector<digit_t> &a, const std::vector<digit_t> &b, int j, digit_t q);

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

} // namespace sjtu

#endif