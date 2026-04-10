#include "Bigint.hpp"
#include <algorithm>
#include <climits>
#include "sstream"

static int to_int_limit(const Bigint &nb)
{
    const std::string &s = nb.get_value();
    long value = 0;
    size_t i = 0;

    while (i < s.size())
    {
        value = (value * 10) + (s[i] - '0');
        if (value > INT_MAX)
            return INT_MAX;
        i++;
    }
    return static_cast<int>(value);
}

Bigint::Bigint() : max_value("0")
{}

Bigint::Bigint(unsigned int nb)
{
    std::ostringstream buffer;
    buffer << nb;
    max_value = buffer.str();
}

std::ostream &operator<<(std::ostream &os, const Bigint &nb)
{
    os << nb.get_value();
    return os;
}

Bigint::Bigint(const std::string &num) : max_value(num)
{
    trim();
    check_digit();
}

const std::string &Bigint::get_value() const
{
    return max_value;
}

 void Bigint::trim()
{
    size_t pos = max_value.find_first_not_of("0");

    if (pos == std::string::npos)
        max_value = "0";
    else
        max_value = max_value.substr(pos);
}

void Bigint::check_digit()
{
    if (max_value.empty())
        max_value = "0";
    size_t i = 0;
    while (i < max_value.size())
    {
        if (!std::isdigit(static_cast<unsigned char>(max_value[i])))
        {
            max_value = "0";
            return;
        }
        i++;
    }
}

Bigint::Bigint(const Bigint &copy)
{
    *this = copy;
}

Bigint::~Bigint() {}

Bigint &Bigint::operator=(const Bigint &other)
{
    if (this != &other)
        max_value = other.max_value;
    return *this;
}

Bigint &Bigint::operator+=(const Bigint &other)
{
    *this = *this + other;
    return *this;
}

bool operator==(const Bigint &str1, const Bigint &str2)
{
    if(str1.get_value() == str2.get_value())
        return true;
    return false;
}

bool operator!=(const Bigint &str1, const Bigint &str2)
{
    if (str1 == str2)
        return false;
    return true;
}

int compare_str(const std::string &s1, const std::string &s2)
{
    if (s1.size() < s2.size())
        return -1;
    if (s1.size() > s2.size())
        return 1;
    if (s1 == s2)
        return 0;
    if (s1 < s2)
        return -1;
    if (s1 > s2)
        return 1;
    return 0;
}

bool operator>(const Bigint &s1, const Bigint &s2)
{
    int cmp = compare_str(s1.get_value(), s2.get_value());
    if (cmp > 0)
        return true;
    return false;
}

bool operator>=(const Bigint &s1, const Bigint &s2)
{
    int cmp = compare_str(s1.get_value(), s2.get_value());
    if (cmp >= 0)
        return true;
    return false;
}

bool operator<=(const Bigint &s1, const Bigint &s2)
{
    int cmp = compare_str(s1.get_value(), s2.get_value());
    if (cmp <= 0)
        return true;
    return false;
}

bool operator<(const Bigint &s1, const Bigint &s2)
{
    int cmp = compare_str(s1.get_value(), s2.get_value());
    if (cmp < 0)
        return true;
    return false;
}

Bigint operator+(const Bigint &s1, const Bigint &s2)
{
    const std::string &v1 = s1.get_value();
    const std::string &v2 = s2.get_value();

    std::string resu;

    int i = (int)v1.size() - 1;
    int j = (int)v2.size() - 1;
    int carry = 0;

    while(i >= 0 || j >= 0 || carry > 0)
    {
        int digit_s1 = 0;
        if (i >= 0)
            digit_s1 = v1[i] - '0';
        int digit_s2 = 0;
        if (j >= 0)
            digit_s2 = v2[j] - '0';
        int sum = digit_s1 + digit_s2 + carry;
        int out_digit = sum % 10;
        carry = sum / 10;

        resu.push_back(char('0' + out_digit));
        i--;
        j--;
    }
    std::reverse(resu.begin(), resu.end());
    return Bigint(resu);
}
/**
Bigint operator+(const Bigint &s1, const Bigint &s2)
{
    const std::string &v1 = s1.get_value();
    const std::string &v2 = s2.get_value();

    std::string resu;

    int i = (int)v1.size() - 1;
    int j = (int)v2.size() - 1;
    int carry = 0;

    while(i >= 0 || j >= 0 || carry > 0)
    {
        int digit_s1 = 0;
        if (i >= 0)
            digit_s1 = v1[i] - '0';
        int digit_s2 = 0;
        if (j >= 0)
            digit_s2 = v2[j] - '0';
        int sum = digit_s1 + digit_s2 + carry;
        int out_digit = sum % 10;
        carry = sum / 10;

        resu.push_back(char('0' + out_digit));
        i--;
        j--;
    }
    std::reverse(resu.begin(), resu.end());
    return Bigint(resu);
}
*/
Bigint operator<<(const Bigint &nb, int k)
{
    std::string resu = nb.get_value();

    if (k <= 0)
        return nb;
    if (resu == "0")
        return nb;

    resu.append(k, '0');

    return Bigint(resu);
}

Bigint operator>>(const Bigint &nb, int k)
{
    std::string resu = nb.get_value();

    if (k <= 0)
        return nb;
    
    int size = resu.size();
    if (k >= size)
        return (Bigint("0"));

    resu.erase(size - k);

    return Bigint(resu);
}

Bigint operator<<(const Bigint &nb, const Bigint &k)
{
    return nb << to_int_limit(k);
}

Bigint operator>>(const Bigint &nb, const Bigint &k)
{
    return nb >> to_int_limit(k);
}

Bigint &Bigint::operator<<=(int k)
{
    *this = *this << k;
    return *this;
}

Bigint &Bigint::operator>>=(int k)
{
    *this = *this >> k;
    return *this;
}

Bigint &Bigint::operator<<=(const Bigint &k)
{
    *this = *this << to_int_limit(k);
    return *this;
}

Bigint &Bigint::operator>>=(const Bigint &k)
{
    *this = *this >> to_int_limit(k);
    return *this;
}

Bigint &Bigint::operator++()
{
    *this = *this + Bigint(1);
    return *this;
}

Bigint Bigint::operator++(int)
{
    Bigint old = *this;
    *this = *this + Bigint(1);
    return old;
}
