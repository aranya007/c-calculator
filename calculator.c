#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>

char s[500];
int i = 0;
int err = 0;

double expression();

void space() {
    while (isspace((unsigned char)s[i])) i++;
}

double factor() {
    space();
    double x = 0;

    if (s[i] == '(') {
        i++;
        x = expression();
        space();
        if (s[i] == ')') {
            i++;
        } else {
            err = 1; // Missing closing parenthesis
        }
    }
    else if (s[i] == '-') {
        i++;
        x = -factor();
    }
    else if (s[i] == '+') {
        i++;
        x = factor();
    }
    else {
        char *end;
        x = strtod(s + i, &end);
        if (end == s + i) {
            err = 1; // No valid number found
        }
        i = end - s;
    }

    return x;
}

double power() {
    double x = factor();
    space();

    if (s[i] == '^') {
        i++;
        x = pow(x, power());
    }

    return x;
}

double term() {
    double x = power();

    while (!err) {
        space();

        if (s[i] == '*') {
            i++;
            x *= power();
        }
        else if (s[i] == '/') {
            i++;
            double y = power();
            if (y == 0) {
                err = 2; // Division by zero
                return 0;
            }
            x /= y;
        }
        else if (s[i] == '%') {
            i++;
            double y = power();
            if (y == 0) {
                err = 2; // Modulo by zero
                return 0;
            }
            x = fmod(x, y);
        }
        else break;
    }

    return x;
}

double expression() {
    double x = term();

    while (!err) {
        space();

        if (s[i] == '+') {
            i++;
            x += term();
        }
        else if (s[i] == '-') {
            i++;
            x -= term();
        }
        else break;
    }

    return x;
}

int main() {
    while (1) {
        i = 0;
        err = 0;

        printf("\nEnter calculation (q to quit): ");
        if (!fgets(s, sizeof(s), stdin))
            break;

        space();
        if (s[i] == 'q' || s[i] == 'Q')
            break;

        if (s[i] == '\0')
            continue;

        double result = expression();
        space();

        if (s[i] != '\0' && err == 0) {
            err = 1; // Unexpected trailing characters
        }

        if (err == 1) {
            printf("Error: Invalid syntax\n");
        } else if (err == 2) {
            printf("Error: Division by zero\n");
        } else {
            printf("Result = %.4lf\n", result);
        }
    }

    return 0;
}
