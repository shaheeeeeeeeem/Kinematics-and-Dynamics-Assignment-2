#include <iostream>
#include <fstream>
#include <cmath>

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

    return x;
}

int main()
{
    // Link lengths
    double a = 20;
    double b = 30;
    double c = 50;
    double d = 45;

    // Alpha = 42 degrees
    double alpha_deg = 42;
    double alpha = alpha_deg * PI / 180.0;

    // Equal side length of triangle (law of sines)
    double L = (b * sin(alpha)) / sin(2 * alpha);

    ofstream file("coupler.dat");

    // Initial guesses (important for continuity)
    double x_guess = 0.5;
    double y_guess = 0.5;

    for(double theta2_deg = 0; theta2_deg <= 360; theta2_deg += 2)
    {
        double theta2 = theta2_deg * PI / 180.0;

        // -------- Half-angle quadratic coefficients --------

        double D = -0.5*cos(theta2) - 2.9375;
        double E = -2*sin(theta2);
        double F = 1.5625 + 0.5*cos(theta2);

        double y = newton(D, E, F, y_guess);

        // Update guesses for smooth branch following
        y_guess = y;

        double theta3 = 2 * atan(y);

        // ---- Coordinates ----
        // Fixed pivot O2 = (0,0)
        // Crank end A:
        double Ax = a * cos(theta2);
        double Ay = a * sin(theta2);

        // Coupler point P (vertex of isosceles triangle)
        double Px = Ax + L * cos(theta3 + alpha);
        double Py = Ay + L * sin(theta3 + alpha);

        file << Px << " " << Py << endl;
    }

    file.close();

    cout << "Coupler curve data written to coupler.dat\n";
    return 0;
}