#include <iostream>
#include <vector>
#include <cmath>
#include <iomanip>
#include <random>
#include <string>
#include <fstream>

using namespace std;

struct p {
    double x, y;
};

struct c {
    p o;
    double r;
};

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
    return (double)m / n * sa;
}

int main() {
    c c1 = {{1, 1}, 1};
    c c2 = {{1.5, 2}, sqrt(5) / 2};
    c c3 = {{2, 1.5}, sqrt(5) / 2};

    double es = 0.25 * M_PI + 1.25 * asin(0.8) - 1;

    cout << fixed << setprecision(10);
    
    ofstream f("data.csv");
    f << "N;AreaWide;ErrorWide;AreaNarrow;ErrorNarrow\n";

    double rx1w = 0, ry1w = -0.5, rx2w = 3, ry2w = 3;
    double rx1n = 1, ry1n = 1, rx2n = 2, ry2n = 2;

    for (int n = 100; n <= 100000; n += 500) {
        double aw = mc(c1, c2, c3, rx1w, ry1w, rx2w, ry2w, n);
        double an = mc(c1, c2, c3, rx1n, ry1n, rx2n, ry2n, n);
        
        double ew = abs(aw - es) / es;
        double en = abs(an - es) / es;
        
        f << n << ";" << aw << ";" << ew << ";" << an << ";" << en << "\n";
    }

    f.close();

    cout << "Exact Area (S): " << es << endl;
    cout << "Experiment complete. Data saved to data.csv." << endl;

    return 0;
}