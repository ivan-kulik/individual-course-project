#pragma once
#include <complex>
#include <vector>
#include <string>


class PolynomialCalculator {
public:
    PolynomialCalculator(const std::string& input);
    ~PolynomialCalculator() = default;

    std::vector<std::complex<double>> findRoots() const;
    std::pair<double, double> findMinOrMaxOnSegment(double L, double R) const;

private:
    std::vector<double> coefficients;

    static std::vector<double> parsePolynomial(const std::string& input);
    std::complex<double> evaluate(const std::complex<double>& x) const;
    double evaluate(double x) const;

    PolynomialCalculator derivative() const;
};
