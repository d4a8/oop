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
};

cpx operator+(cpx a, cpx b)
{
    cpx c(a);
    c.re += b.re;
    c.im += b.im;
    return c;
}

cpx operator-(cpx a, cpx b)
{
    cpx c(a);
    c.re -= b.re;
    c.im -= b.im;
    return c;
}

cpx operator*(cpx a, cpx b)
{
    cpx c;
    c.re = a.re * b.re - a.im * b.im;
    c.im = a.re * b.im + a.im * b.re;
    return c;
}

cpx operator/(cpx a, cpx b)
{
    cpx c;
    c.re = (a.re * b.re + a.im * b.im) / (b.re * b.re + b.im * b.im);
    c.im = (a.im * b.re - a.re * b.im) / (b.re * b.re + b.im * b.im);
    return c;
}

float operator~(cpx a) {return sqrt(a.im * a.im + a.re * a.re);}

int main()
{
    float re, im;

    cout << "Enter first complex number (re im): ";
    cin >> re >> im;
    cpx x(re, im);

    cout << "Enter second complex number (re im): ";
    cin >> re >> im;
    cpx y(re, im);

    cout << "\nSum: ";
    (x + y).print();

    cout << "Difference: ";
    (x - y).print();

    cout << "Product: ";
    (x * y).print();

    if (y.re != 0 || y.im != 0)
    {
        cout << "Divison: ";
        (x / y).print();
    }
    else
        cout << "Division by zero is not allowed!\n";

    cout << "Module of first number: " << ~x << '\n';

    return 0;
}