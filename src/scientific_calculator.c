/*
 * Function-Based Scientific Calculator
 * Course: 26GE005 - Problem Solving Using C
 * Concepts: Functions, Recursion, and the math.h library
 * Compile: gcc scientific_calculator.c -o scientific_calculator -lm
 * Run:     ./scientific_calculator
 */

#include <errno.h>
#include <limits.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PI 3.14159265358979323846
#define INPUT_SIZE 100

/* Function prototypes */
void clearRestOfLine(void);
double readNumber(const char *prompt);
int readChoice(void);

double add(double a, double b);
double subtract(double a, double b);
double multiply(double a, double b);
int divide(double a, double b, double *result);
double powerValue(double base, double exponent);
int squareRootValue(double value, double *result);
unsigned long long factorial(int n);
double sineValue(double degrees);
double cosineValue(double degrees);
int tangentValue(double degrees, double *result);
int naturalLogValue(double value, double *result);

void printResult(double value);
void displayMenu(void);
void performCalculation(int choice);

void clearRestOfLine(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* discard remaining characters on the line */
    }
}

double readNumber(const char *prompt) {
    char line[INPUT_SIZE];
    char *end;
    double value;

    while (1) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\nInput ended. Exiting.\n");
            exit(EXIT_SUCCESS);
        }

        if (strchr(line, '\n') == NULL && !feof(stdin)) {
            clearRestOfLine();
            printf("Input too long. Please enter a shorter number.\n");
            continue;
        }

        errno = 0;
        value = strtod(line, &end);

        while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r') {
            end++;
        }

        if (end == line || *end != '\0' || errno == ERANGE || !isfinite(value)) {
            printf("Invalid number. Please enter a finite numeric value.\n");
        } else {
            return value;
        }
    }
}

int readChoice(void) {
    char line[INPUT_SIZE];
    char *end;
    long choice;

    printf("Enter your choice: ");
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 12;
    }

    if (strchr(line, '\n') == NULL && !feof(stdin)) {
        clearRestOfLine();
        return -1;
    }

    errno = 0;
    choice = strtol(line, &end, 10);

    while (*end == ' ' || *end == '\t' || *end == '\n' || *end == '\r') {
        end++;
    }

    if (end == line || *end != '\0' || errno == ERANGE) {
        return -1;
    }

    if (choice < INT_MIN || choice > INT_MAX) {
        return -1;
    }

    return (int)choice;
}

double add(double a, double b) {
    return a + b;
}

double subtract(double a, double b) {
    return a - b;
}

double multiply(double a, double b) {
    return a * b;
}

int divide(double a, double b, double *result) {
    if (b == 0.0) {
        return 0;
    }
    *result = a / b;
    return 1;
}

double powerValue(double base, double exponent) {
    return pow(base, exponent);
}

int squareRootValue(double value, double *result) {
    if (value < 0.0) {
        return 0;
    }
    *result = sqrt(value);
    return 1;
}

/* Recursive factorial: n! = n * (n - 1)!, with 0! = 1 */
unsigned long long factorial(int n) {
    if (n <= 1) {
        return 1ULL;
    }
    return (unsigned long long)n * factorial(n - 1);
}

/* Trigonometric functions accept degrees and convert them to radians */
double sineValue(double degrees) {
    return sin(degrees * PI / 180.0);
}

double cosineValue(double degrees) {
    return cos(degrees * PI / 180.0);
}

int tangentValue(double degrees, double *result) {
    double reduced = fmod(degrees, 180.0);
    if (fabs(fabs(reduced) - 90.0) < 1e-9) {
        return 0; /* tangent is undefined at 90 + 180k degrees */
    }
    *result = tan(reduced * PI / 180.0);
    return 1;
}

int naturalLogValue(double value, double *result) {
    if (value <= 0.0) {
        return 0;
    }
    *result = log(value);
    return 1;
}

void printResult(double value) {
    if (fabs(value) < 1e-12) {
        value = 0.0;
    }
    printf("Result: %.6f\n", value);
}

void displayMenu(void) {
    printf("\n=== SCIENTIFIC CALCULATOR ===\n");
    printf("1.  Addition (+)\n");
    printf("2.  Subtraction (-)\n");
    printf("3.  Multiplication (*)\n");
    printf("4.  Division (/)\n");
    printf("5.  Power (x^y)\n");
    printf("6.  Square root\n");
    printf("7.  Factorial (recursion)\n");
    printf("8.  Sine (degrees)\n");
    printf("9.  Cosine (degrees)\n");
    printf("10. Tangent (degrees)\n");
    printf("11. Natural logarithm (ln)\n");
    printf("12. Exit\n\n");
}

void performCalculation(int choice) {
    double a, b, result;

    switch (choice) {
        case 1:
            a = readNumber("Enter first number: ");
            b = readNumber("Enter second number: ");
            printResult(add(a, b));
            break;

        case 2:
            a = readNumber("Enter first number: ");
            b = readNumber("Enter second number: ");
            printResult(subtract(a, b));
            break;

        case 3:
            a = readNumber("Enter first number: ");
            b = readNumber("Enter second number: ");
            printResult(multiply(a, b));
            break;

        case 4:
            a = readNumber("Enter numerator: ");
            b = readNumber("Enter denominator: ");
            if (divide(a, b, &result)) {
                printResult(result);
            } else {
                printf("Error: division by zero is not allowed.\n");
            }
            break;

        case 5:
            a = readNumber("Enter base: ");
            b = readNumber("Enter exponent: ");
            result = powerValue(a, b);
            if (isnan(result)) {
                printf("Error: result is not a real number.\n");
            } else if (!isfinite(result)) {
                printf("Error: the result is outside the supported numeric range.\n");
            } else {
                printResult(result);
            }
            break;

        case 6:
            a = readNumber("Enter a number: ");
            if (squareRootValue(a, &result)) {
                printResult(result);
            } else {
                printf("Error: square root of a negative number is not real.\n");
            }
            break;

        case 7: {
            double input = readNumber("Enter a non-negative integer (0 to 20): ");
            if (input < 0.0 || input > 20.0 || floor(input) != input) {
                printf("Error: enter a whole number from 0 to 20.\n");
            } else {
                int n = (int)input;
                printf("%d! = %llu\n", n, factorial(n));
            }
            break;
        }

        case 8:
            a = readNumber("Enter angle in degrees: ");
            printResult(sineValue(a));
            break;

        case 9:
            a = readNumber("Enter angle in degrees: ");
            printResult(cosineValue(a));
            break;

        case 10:
            a = readNumber("Enter angle in degrees: ");
            if (tangentValue(a, &result)) {
                printResult(result);
            } else {
                printf("Error: tangent is undefined for this angle.\n");
            }
            break;

        case 11:
            a = readNumber("Enter a positive number: ");
            if (naturalLogValue(a, &result)) {
                printResult(result);
            } else {
                printf("Error: natural logarithm is defined only for positive numbers.\n");
            }
            break;

        default:
            printf("Invalid choice. Please select a number from 1 to 12.\n");
            break;
    }
}

int main(void) {
    int choice;

    do {
        displayMenu();
        choice = readChoice();

        if (choice >= 1 && choice <= 11) {
            performCalculation(choice);
        } else if (choice == 12) {
            printf("Thank you for using the Scientific Calculator.\n");
        } else {
            printf("Invalid choice. Please select a number from 1 to 12.\n");
        }
    } while (choice != 12);

    return 0;
}
