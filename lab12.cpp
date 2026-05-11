#include <iostream>
#include <string>
#include <iomanip>
#include <cmath>
#include <climits>

double extractNumeric(const std::string& str) {
    int n = str.size();
    int i = 0;

    while (i < n) {
        if (!isdigit(str[i]) && str[i] != '.' && str[i] != '+' && str[i] != '-') {
            i++;
            continue;
        }

        int k = i;
        while (k < n && (str[k] == '+' || str[k] == '-')) k++;

        if (k >= n || (!isdigit(str[k]) && str[k] != '.')) {
            i = (k > i) ? k : i + 1;
            continue;
        }

        int start = (k > i) ? (k - 1) : k;
        int p = start;

        int sign = 1;
        if (p < n && (str[p] == '+' || str[p] == '-')) {
            if (str[p] == '-') sign = -1;
            p++;
        }

        bool hasIntDigits = false;
        long long intPart = 0;
        bool intOverflow = false;
        while (p < n && isdigit(str[p])) {
            int d = str[p] - '0';
            if (!intOverflow) {
                if (intPart > (LLONG_MAX - d) / 10)
                    intOverflow = true;
                else
                    intPart = intPart * 10 + d;
            }
            hasIntDigits = true;
            p++;
        }

        bool hasFracDigits = false;
        double fracPart = 0.0;
        if (p < n && str[p] == '.') {
            p++;
            double fracMult = 0.1;
            while (p < n && isdigit(str[p])) {
                fracPart += (str[p] - '0') * fracMult;
                fracMult *= 0.1;
                hasFracDigits = true;
                p++;
            }
        }

        if (!hasIntDigits && !hasFracDigits) {
            i = p;
            continue;
        }

        if (intOverflow) {
            if (p < n && (str[p] == 'e' || str[p] == 'E')) {
                p++;
                if (p < n && (str[p] == '+' || str[p] == '-')) p++;
                while (p < n && isdigit(str[p])) p++;
            }
            return -999999.99;
        }

        double base = sign * ((double)intPart + fracPart);
        double result = base;
        bool valid = true;

        if (p < n && (str[p] == '+' || str[p] == '-') && p + 1 < n && (isdigit(str[p + 1]) || str[p + 1] == '.')) {
            p++;
            while (p < n && (isdigit(str[p]) || str[p] == '.')) p++;
            valid = false;
        } else if (p < n && str[p] == '.') {
            p++;
            while (p < n && isdigit(str[p])) p++;
            valid = false;
        } else if (p < n && (str[p] == 'e' || str[p] == 'E')) {
            p++;

            int expSign = 1;
            if (p < n && (str[p] == '+' || str[p] == '-')) {
                if (str[p] == '-') expSign = -1;
                p++;
                if (p < n && (str[p] == '+' || str[p] == '-')) {
                    while (p < n && (str[p] == '+' || str[p] == '-')) p++;
                    while (p < n && isdigit(str[p])) p++;
                    valid = false;
                }
            }

            if (valid && (p >= n || !isdigit(str[p]))) {
                valid = false;
            }

            if (valid) {
                long long expVal = 0;
                bool expOverflow = false;
                while (p < n && isdigit(str[p])) {
                    expVal = expVal * 10 + (str[p] - '0');
                    if (expVal > 400) expOverflow = true;
                    p++;
                }

                if (p < n && str[p] == '.') {
                    p++;
                    while (p < n && isdigit(str[p])) p++;
                    valid = false;
                } else if (expOverflow) {
                    return -999999.99;
                } else {
                    double expFactor = 1.0;
                    if (expSign > 0) {
                        for (long long x = 0; x < expVal; x++) {
                            expFactor *= 10.0;
                            if (std::isinf(expFactor)) return -999999.99;
                        }
                        result = base * expFactor;
                    } else {
                        for (long long x = 0; x < expVal; x++) {
                            expFactor *= 10.0;
                            if (std::isinf(expFactor)) { expFactor = 0.0; break; }
                        }
                        result = (expFactor == 0.0) ? 0.0 : base / expFactor;
                    }

                    if (std::isinf(result) || std::isnan(result)) return -999999.99;
                }
            }
        }

        if (valid) {
            int q = p;
            bool letterSeen = false;
            while (q < n && isalpha(str[q]) && str[q] != 'e' && str[q] != 'E') {
                letterSeen = true;
                q++;
            }
            if (letterSeen && q < n && (isdigit(str[q]) || str[q] == '.')) {
                while (q < n && (isdigit(str[q]) || str[q] == '.')) q++;
                p = q;
                valid = false;
            }
        }

        if (valid) return result;

        i = (p > i) ? p : i + 1;
    }

    return -999999.99;
}

int main() {
    std::string line;
    while (true) {
        std::cout << "Enter a string (or 'END' to quit): ";
        std::getline(std::cin, line);
        if (line == "END") {
            std::cout << "Program terminated." << std::endl;
            break;
        }
        double result = extractNumeric(line);
        if (result == -999999.99) {
            std::cout << "Invalid input: no valid floating-point number found" << std::endl;
        } else {
            std::cout << "Extracted number: " << std::fixed << std::setprecision(4) << result << std::endl;
        }
        std::cout << std::endl;
    }
    return 0;
}
