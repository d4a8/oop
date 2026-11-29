#include <iostream>
#include <cmath>
using namespace std;

class cpx
{
public:
    float re;
    float im;

    cpx(float re = .0f, float im = .0f) : im(im), re(re) {}
    ~cpx() {}
    cpx(const cpx& orig) : re(orig.re), im(orig.im) {}

    void print()
    {
        cout << this->re << ((this->im >= 0) ? "+" : "") << this->im << "i\n";
    }

    cpx &operator+=(cpx const &x)
    {
        this->re = this->re + x.re;
        this->im = this->im + x.im;
        return *this;
    }

    cpx& operator-=(cpx const &x)
    {
        this -> re = this -> re - x.re;
        this -> im = this -> im - x.im;
        return *this;
    }

    cpx& operator*=(cpx const &x)
    {
        cpx a(this -> re, this -> im);
        this -> re = a.re * x.re - a.im * x.im;
        this -> im = a.re * x.im + a.im * x.re;
        return *this;
    }

    cpx& operator/=(cpx const &x)
    {
        cpx a(this -> re, this -> im);
        this -> re = (a.re * x.re + a.im * x.im) / (x.re * x.re + x.im * x.im);
        this -> im = (a.im * x.re - a.re * x.im) / (x.re * x.re + x.im * x.im);
        return *this;
    }

    cpx& operator++()
    {
        this -> re = this -> re + 1;
        this -> im = this -> im + 1;
        return *this;
    }

    cpx operator++(int)
    {
        cpx a(this -> re, this -> im);
        this -> re = this -> re + 1;
        this -> im = this -> im + 1;
        return a;
    }

    cpx& operator--()
    {
        this -> re = this -> re - 1;
        this -> im = this -> im - 1;
        return *this;
    }

    cpx operator--(int)
    {
        cpx a(this -> re, this -> im);
        this -> re = this -> re - 1;
        this -> im = this -> im - 1;
        return a;
    }

};

cpx operator+(cpx const &a, cpx const &b)
{
    cpx c(a);
    c.re += b.re;
    c.im += b.im;
    return c;
}

cpx operator-(cpx const &a, cpx const &b)
{
    cpx c(a);
    c.re -= b.re;
    c.im -= b.im;
    return c;
}

cpx operator*(cpx const &a, cpx const &b)
{
    cpx c;
    c.re = a.re * b.re - a.im * b.im;
    c.im = a.re * b.im + a.im * b.re;
    return c;
}

cpx operator/(cpx const &a, cpx const &b)
{
    cpx c;
    c.re = (a.re * b.re + a.im * b.im) / (b.re * b.re + b.im * b.im);
    c.im = (a.im * b.re - a.re * b.im) / (b.re * b.re + b.im * b.im);
    return c;
}

float operator~(cpx const &a) {return sqrt(a.im * a.im + a.re * a.re);}

bool operator==(cpx const &a, cpx const &b)
{
    if (a.re == b.re && a.im == b.im) return true;
    return false;
}

bool operator!=(cpx const &a, cpx const &b)
{
    if (a.re == b.re && a.im == b.im) return false;
    return true;
}

ostream& operator<<(ostream& out, cpx const &x)
{
    if (x.re != 0 && x.im != 0) out << x.re << ((x.im > 0)? "+" : "") << x.im << "i";
    else if (x.re == 0 && x.im != 0) out << x.im << "i";
    else out << x.re;
    return out;
}

istream& operator>>(istream& in, cpx& x)
{
    in >> x.re >> x.im;
    return in;
}



int main()
{
    cpx x, y;

    cout << "Enter first complex number (re im): ";
    cin >> x;

    cout << "Enter second complex number (re im): ";
    cin >> y;

    cout << "\nx = " << x << "\ny = " << y << '\n';

    cout << "\nArithmetic operators:\n";
    cout << "x + y = " << x + y << '\n';
    cout << "x - y = " << x - y << '\n';
    cout << "x * y = " << x * y << '\n';
    cout << "x / y = " << x / y << '\n';

    cout << "\nCompound assignment operators:\n";

    cpx a = x;
    a += y;
    cout << "x += y: " << a << '\n';

    a = x;
    a -= y;
    cout << "x -= y: " << a << '\n';

    a = x;
    a *= y;
    cout << "x *= y: " << a << '\n';

    a = x;
    a /= y;
    cout << "x /= y: " << a << '\n';

    cout << "\nComparison operators:\n";
    cout << "x == y: " << (x == y) << '\n';
    cout << "x != y: " << (x != y) << '\n';

    cout << "\nIncrement operators:\n";

    a = x;
    cout << "++x: " << ++a << '\n';

    a = x;
    cout << "x++: " << a++ << '\n';
    cout << "After x++: " << a << '\n';

    cout << "\nDecrement operators:\n";

    a = x;
    cout << "--x: " << --a << '\n';

    a = x;
    cout << "x--: " << a-- << '\n';
    cout << "After x--: " << a << '\n';

    cout << "\nModule of x: " << ~x << '\n';

    return 0;
}