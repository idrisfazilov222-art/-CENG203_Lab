#include "Recursion.h"
#include <iostream>
#include <cctype>                       // isdigit
#include <stdexcept>                    // std::invalid_argument
using namespace std;

// ============================ Q1 / Q2 ============================

void countdown(int n)
{
    cout << "Entering countdown(" << n << "), stack level " << n << endl;
    if (n <= 0) {
        cout << "Base case reached!" << endl;
        return;                         // base case: no further call
    }
    cout << n << " ";                   // work BEFORE the recursive call
    countdown(n - 1);                   // recursive call: one level deeper
    cout << "Exiting countdown(" << n << ")" << endl;   // work AFTER
}

#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4717)         // Q2: the crash is the point of this function
#endif
void buggyCountdown(int n)
{
    cout << n << " ";
    buggyCountdown(n - 1);              // no base case: never stops
}
#ifdef _MSC_VER
#pragma warning(pop)
#endif

void fixedCountdown(int n)
{
    if (n <= 0)                         // base case FIRST
        return;
    cout << n << " ";
    fixedCountdown(n - 1);
}

// ============================ Q3 / Q4 ============================

void tailPrint(int n)
{
    if (n <= 0)
        return;
    cout << n << " ";                   // work before the call
    tailPrint(n - 1);                   // the call is the LAST action
}

void nonTailPrint(int n)
{
    if (n <= 0)
        return;
    nonTailPrint(n - 1);                // the call first ...
    cout << n << " ";                   // ... work after it returns
}

int tailSum(int n, int accumulator)
{
    if (n <= 0)
        return accumulator;
    return tailSum(n - 1, accumulator + n);
}

int nonTailSum(int n)
{
    if (n <= 0)
        return 0;
    return n + nonTailSum(n - 1);       // + is pending after the call
}

// ============================ Q5 ============================

long long factorial(int n)
{
    if (n < 0)
        throw invalid_argument("Factorial of negative number is undefined");
    if (n == 0 || n == 1)
        return 1;
    return n * factorial(n - 1);
}

long long factorialTail(int n, long long acc)
{
    if (n < 0)
        throw invalid_argument("Factorial of negative number is undefined");
    if (n <= 1)
        return acc;
    return factorialTail(n - 1, acc * n);
}

// ============================ Q6 ============================

double power(double base, int exponent, int& calls)
{
    calls++;                            // keep this line: it counts the calls
    if (exponent == 0)
        return 1.0;
    if (exponent == 1)
        return base;
    if (exponent < 0)
        return 1.0 / power(base, -exponent, calls);
    return base * power(base, exponent - 1, calls);
}

double fastPower(double base, int exponent, int& calls)
{
    calls++;
    if (exponent == 0)                  // the only base case
        return 1.0;
    if (exponent < 0)
        return 1.0 / fastPower(base, -exponent, calls);

    double half = fastPower(base, exponent / 2, calls);     // ONCE
    if (exponent % 2 == 0)
        return half * half;
    return half * half * base;
}

// ============================ Q7 ============================

bool isEven(int n)
{
    if (n < 0)
        n = -n;
    if (n == 0)
        return true;
    return isOdd(n - 1);
}

bool isOdd(int n)
{
    if (n < 0)
        n = -n;
    if (n == 0)
        return false;
    return isEven(n - 1);
}

// ============================ Q9 ============================

void parseExpression(const string& expr, int& index)
{
    cout << "Entering parseExpression at index " << index << endl;
    while (index < (int)expr.length() && expr[index] != ')') {
        if (isdigit((unsigned char)expr[index])) {
            parseOperand(expr, index);
        }
        else if (expr[index] == '+' || expr[index] == '*' ||
                 expr[index] == '-') {
            cout << "Operator: " << expr[index] << endl;
            index++;
        }
        else if (expr[index] == '(') {
            parseOperand(expr, index);  // indirect recursion
        }
        else {
            index++;                    // skip spaces etc.
        }
    }
    if (index < (int)expr.length() && expr[index] == ')') {
        cout << "Closing parenthesis at index " << index << endl;
        index++;                        // move past ')'
    }
    cout << "Exiting parseExpression at index " << index << endl;
}

void parseOperand(const string& expr, int& index)
{
    if (isdigit((unsigned char)expr[index])) {
        cout << "Operand: " << expr[index] << endl;
        index++;
    }
    else if (expr[index] == '(') {
        cout << "Opening parenthesis at index " << index << endl;
        index++;                        // skip '('
        parseExpression(expr, index);   // indirect recursion
    }
}

// ============================ Q10 ============================

long long fib(int n, long long& calls)
{
    calls++;                            // keep this line
    if (n <= 0)
        return 0;
    if (n == 1)
        return 1;
    return fib(n - 1, calls) + fib(n - 2, calls);   // two calls: tree recursion
}

long long fibIter(int n)
{
    if (n <= 0)
        return 0;
    long long previous = 0;             // fib(0)
    long long current = 1;              // fib(1)
    for (int i = 2; i <= n; i++) {
        long long next = previous + current;
        previous = current;
        current = next;
    }
    return current;
}
