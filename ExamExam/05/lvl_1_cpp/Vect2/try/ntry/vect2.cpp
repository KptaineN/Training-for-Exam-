#include "vect2.hpp"
#include <ostream>
//#include <>


vect2::vect2() : _x(0), _y(0) {}

vect2::vect2(int x, int y) : _x(x), _y(y) {
}

vect2::vect2(const vect2 &copy) : _x(copy._x), _y(copy._y) {}

vect2::~vect2() {}

vect2   &vect2::operator=(const vect2 &other)
{
    if (this != &other)
    {
        _x = other._x;
        _y =  other._y;
    }
    return *this;
}

vect2   &vect2::operator+=(const vect2 &other)
{
    *this = *this + other;
    return *this;
}

vect2   &vect2::operator-=(const vect2 &other)
{
    *this = *this - other;
    return *this;
}

vect2   &vect2::operator*=(const int scal)
{
    *this = *this * scal;
    return *this;

}

bool vect2::operator==(const vect2 &other) const
{
    if (this->_x == other._x && this->_y == other._y)
        return true;
    return false;
}

bool vect2::operator!=(const vect2 &other) const
{
    if (*this == other)
        return false;
    return true;
}

std::ostream& operator<<(std::ostream &os, const vect2 &v)
{
    os << "{" << v._x << "," << v._y << "}";
    return os;
}

int   &vect2::operator[](int i)
{
    if (i == 0)
        return _x;
    else if (i == 1)
        return _y;
    else
        throw std::out_of_range("out of bound vect2");
}

const int& vect2::operator[](int i) const
{
        if (i == 0)
            return _x;
        else if (i == 1)
            return _y;
        else
            throw std::out_of_range("out of bound vect2");
}

vect2   operator*(const int scal, const vect2 &other)
{
    return (other * scal);
}

vect2   vect2::operator+(const vect2 &other) const
{
    int x = this->_x + other._x;
    int y = this->_y + other._y;
    return vect2(x, y);
}

vect2   vect2::operator-(const vect2 &other) const
{
    int x = this->_x - other._x;
    int y = this->_y - other._y;
    return vect2(x, y);
}

vect2   vect2::operator*(const int scal) const
{
    int x = this->_x * scal;
    int y = this->_y *  scal;
    return (vect2(x, y));
}

vect2   vect2::operator-() const
{
    return vect2(-_x, -_y);
}

vect2   vect2::operator+() const
{
    return *this;
}

vect2   vect2::operator++(int)
{
    vect2   old = *this;
    _x++;
    _y++;
    return old;
}

vect2   &vect2::operator++()
{
    _x++;
    _y++;
    return *this;
}

vect2   &vect2::operator--()
{
    _x--;
    _y--;
    return *this;
}

vect2   vect2::operator--(int)
{
    vect2 old = *this;
    _x--;
    _y--;
    return old;
}
