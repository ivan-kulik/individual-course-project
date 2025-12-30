#include "PolynomialCalculator.h"
#include <sstream>
#include <algorithm>


PolynomialCalculator::PolynomialCalculator(const std::string& input)
    : coefficients(parsePolynomial(input)) {}

std::vector<double> PolynomialCalculator::parsePolynomial(const std::string& input) {
    std::vector<double> result;
    std::stringstream ss(input);
    std::string token;

    while (std::getline(ss, token, ',')) {
        result.push_back(std::stod(token));
    }
    return result;
}

std::complex<double> PolynomialCalculator::evaluate(const std::complex<double>& x) const {
    std::complex<double> result = 0;
    for (double coef : coefficients)
        result = result * x + coef;
    return result;
}

double PolynomialCalculator::evaluate(double x) const {
    double result = 0;
    for (double coef : coefficients)
        result = result * x + coef;
    return result;
}

std::vector<std::complex<double>> PolynomialCalculator::findRoots() const {
    int n = coefficients.size() - 1;
    std::vector<std::complex<double>> roots(n);

    const double PI = acos(-1);
    for (int i = 0; i < n; ++i)
        roots[i] = std::polar(1.0, 2 * PI * i / n);

    for (int iter = 0; iter < 1000; ++iter) {
        for (int i = 0; i < n; ++i) {
            std::complex<double> denominator = 1.0;
            for (int j = 0; j < n; ++j)
                if (i != j)
                    denominator *= (roots[i] - roots[j]);

            roots[i] -= evaluate(roots[i]) / denominator;
        }
    }
    return roots;
}

PolynomialCalculator PolynomialCalculator::derivative() const {
    std::vector<double> d;
    int n = coefficients.size() - 1;
    for (int i = 0; i < n; ++i)
        d.push_back(coefficients[i] * (n - i));
    return PolynomialCalculator("0");
}

std::pair<double, double> PolynomialCalculator::findMinOrMaxOnSegment(const double L,const  double R) const {
    double minVal = evaluate(L);
    double maxVal = minVal;

    auto d = derivative();
    auto roots = d.findRoots();

    auto check = [&](double x) {
        double v = evaluate(x);
        minVal = std::min(minVal, v);
        maxVal = std::max(maxVal, v);
    };

    check(R);

    for (const auto& r : roots) {
        if (std::abs(r.imag()) < 1e-8) {
            double x = r.real();
            if (x >= L && x <= R)
                check(x);
        }
    }

    return {minVal, maxVal};
}