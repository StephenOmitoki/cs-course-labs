#include <iostream>

using namespace std;

float divide(float a, float b) {
    if (0 == b)
        throw "divide : attempt to divide by zero";
    return a / b;
}

float tryDivide(void) {
    float number1, number2;
    cin >> number1 >> number2;
    try {
        return divide(number1, number2);
    }
    catch (const char *msg) {
        cout << "ERROR from " << msg << endl;
        throw;
    }
}

float DoDivide(void) {
    try {
        return tryDivide();
    }
    catch (const char *msg) {
        return 0.0f;
    }
}

int main() {
    cout << DoDivide() << endl;
    return 0;
}