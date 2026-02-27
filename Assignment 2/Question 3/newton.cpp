#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>

using namespace std;

double f(double x) {
    return pow(x,5) - 0.5*pow(x,4) - 9.25*pow(x,3)
           + 7.625*pow(x,2) + 9.75*x - 5.625;
}

double df(double x) {
    return 5*pow(x,4) - 2*pow(x,3)
           - 27.75*pow(x,2) + 15.25*x + 9.75;
}

void newton(double x0) {

    double x = x0;
    const double tol = 1e-8;
    const int max_iter = 100;
    bool converged = false;

    cout << "\n====================================\n";
    cout << "Initial Guess: " << x0 << endl;
    cout << "Iter\t x\t\t f(x)\n";
    cout << "------------------------------------\n";

    for(int i = 0; i < max_iter; i++) {

        double fx = f(x);
        double dfx = df(x);

        cout << i << "\t"
             << fixed << setprecision(10)
             << x << "\t"
             << fx << endl;

        if (fabs(fx) < tol) {
            cout << "Converged to root: " << x << endl;
            converged = true;
            break;
        }

        if (fabs(dfx) < 1e-12) {
            cout << "Derivative too small. Stopping.\n";
            break;
        }

        x = x - fx/dfx;
    }

    if (!converged) {
        cout << "Method did not converge within "
             << max_iter << " iterations.\n";
    }
}

int main() {

    // Generate data file for gnuplot
    ofstream file("data.dat");

    for(double x = -5; x <= 5; x += 0.01) {
        file << x << " " << f(x) << endl;
    }

    file.close();
    cout << "Data file 'data.dat' generated.\n";

    // Initial guesses based on graph
    newton(-3);
    newton(-2);
    newton(-0.5);
    newton(1);
    newton(3);

    return 0;
}