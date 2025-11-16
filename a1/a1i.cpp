#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <random>
#include <algorithm>

using namespace std;

struct p {
    double x, y;
};

struct c {
    p o;
    double r;
};

istream& operator>>(istream& is, c& cr) {
    is >> cr.o.x >> cr.o.y >> cr.r;
    return is;
}

double d(p a, p b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    return dx * dx + dy * dy;
}

bool iff(p pt, c cr) {
    return d(pt, cr.o) <= cr.r * cr.r;
}

double mc(c c1, c c2, c c3, double x1, double y1, double x2, double y2, int n) {
    static std::mt19937 g(std::random_device{}());
    std::uniform_real_distribution<> dx(x1, x2);
    std::uniform_real_distribution<> dy(y1, y2);

    int m = 0;
    for (int k = 0; k < n; ++k) {
        p pt = {dx(g), dy(g)};
        if (iff(pt, c1) && iff(pt, c2) && iff(pt, c3)) {
            m++;
        }
    }

    double sa = (x2 - x1) * (y2 - y1);

    if (n == 0 || sa == 0.0) {
        return 0.0;
    }

    return (double)m / n * sa;
}

int main() {
    cout << fixed << setprecision(20);

    c c1, c2, c3;
    cin >> c1 >> c2 >> c3;

    int n = 1000000;

    double x1 = min({c1.o.x - c1.r, c2.o.x - c2.r, c3.o.x - c3.r});
    double y1 = min({c1.o.y - c1.r, c2.o.y - c2.r, c3.o.y - c3.r});
    double x2 = max({c1.o.x + c1.r, c2.o.x + c2.r, c3.o.x + c3.r});
    double y2 = max({c1.o.y + c1.r, c2.o.y + c2.r, c3.o.y + c3.r});

    double a = mc(c1, c2, c3, x1, y1, x2, y2, n);

    cout << a << endl;

    return 0;
}