#include <bits/stdc++.h>
using namespace std;

// Complex number type for roots
typedef complex<double> cd;

// Function to evaluate polynomial at x
cd poly_eval(const vector<double> &coeffs, cd x) {
    cd res = 0;
    int n = coeffs.size();
    for (int i = 0; i < n; i++) {
        res += coeffs[i] * pow(x, n - 1 - i);
    }
    return res;
}

// Durand-Kerner method to find all roots
vector<cd> find_roots(const vector<double> &coeffs) {
    int n = coeffs.size() - 1; // degree of polynomial
    vector<cd> roots(n);

    // initial guesses (roots of unity * random factor)
    double angle = 2 * M_PI / n;
    for (int i = 0; i < n; i++) {
        roots[i] = polar(1.0, i * angle);
    }

    bool converged = false;
    int max_iter = 1000;
    double eps = 1e-9;

    for (int iter = 0; iter < max_iter && !converged; iter++) {
        converged = true;
        for (int i = 0; i < n; i++) {
            cd prod = 1;
            for (int j = 0; j < n; j++) {
                if (i != j) prod *= (roots[i] - roots[j]);
            }
            cd delta = poly_eval(coeffs, roots[i]) / prod;
            roots[i] -= delta;
            if (abs(delta) > eps) converged = false;
        }
    }
    return roots;
}

int main() {
    // Example input polynomial: -1713x^6 - 169x^3 - 72x^2 - 111
    // JSON was already parsed manually here for demo
    vector<pair<int, double>> terms = {
        {6, -1713},
        {3, -169},
        {2, -72},
        {0, -111}
    };

    // Find degree
    int max_base = 0;
    for (auto &t : terms) max_base = max(max_base, t.first);

    // Construct coefficient vector (highest power first)
    vector<double> coeffs(max_base + 1, 0);
    for (auto &t : terms) {
        coeffs[max_base - t.first] = t.second;
    }

    // Find roots
    vector<cd> roots = find_roots(coeffs);

    // Print roots in JSON format
    cout << "[\n";
    for (int i = 0; i < roots.size(); i++) {
        cout << "  { \"base\": \"" << i << "\", \"value\": \""
             << roots[i].real();
        if (abs(roots[i].imag()) > 1e-6) {
            cout << " + " << roots[i].imag() << "i";
        }
        cout << "\" }";
        if (i != roots.size() - 1) cout << ",";
        cout << "\n";
    }
    cout << "]\n";

    return 0;
}
