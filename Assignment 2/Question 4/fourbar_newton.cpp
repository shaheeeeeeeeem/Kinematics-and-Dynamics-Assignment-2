#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>

using namespace std;

#define PI 3.14159265358979323846

// Newton Raphson for quadratic ax^2 + bx + c = 0
double newton(double a, double b, double c, double guess)
{
    double x = guess;
    const double tol = 1e-10;
    const int max_iter = 50;

    for(int i = 0; i < max_iter; i++)
    {
        double fx = a*x*x + b*x + c;
        double dfx = 2*a*x + b;

        if(fabs(fx) < tol)
            return x;

        if(fabs(dfx) < 1e-12)
            break;

        x = x - fx/dfx;
    }

    return x; // return best estimate
}

int main()
{
    ofstream file("angles.dat");

    file << "# theta2  theta3  theta4\n";

    for(double theta2_deg = 0; theta2_deg <= 360; theta2_deg += 2)
    {
        double theta2 = theta2_deg * PI / 180.0;

        // -------- First quadratic (for theta4) --------
        double A = 0.1*cos(theta2) - 0.2375;
        double B = -2*sin(theta2);
        double C = 4.2715 - 1.9*cos(theta2);

        // -------- Second quadratic (for theta3) --------
        double D = -0.5*cos(theta2) - 2.9375;
        double E = -2*sin(theta2);
        double F = 1.5625 + 0.5*cos(theta2);

        // Initial guesses (important for continuity)
        double x_guess = 0.5;
        double y_guess = 0.5;

        double x = newton(A, B, C, x_guess);
        double y = newton(D, E, F, y_guess);

        // Recover angles
        double theta4 = 2 * atan(x);
        double theta3 = 2 * atan(y);

        // Convert to degrees
        theta4 = theta4 * 180.0 / PI;
        theta3 = theta3 * 180.0 / PI;

        file << theta2_deg << " "
             << theta3 << " "
             << theta4 << endl;
    }

    file.close();

    cout << "Data written to angles.dat\n";
    return 0;
}