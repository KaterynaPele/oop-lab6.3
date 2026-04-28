//main.cpp
#include "Hex.h"
#include <iostream>

using namespace std;

int main() {
    try {
        Hex b, c;
        cout << "Input b (hex): ";
        cin >> b;
        cout << "Input c (hex): ";
        cin >> c;

        cout << "b = " << b << endl;
        cout << "c = " << c << endl;

        cout << "b + c = " << (b + c) << endl;
        cout << "b - c = " << (b - c) << endl;
        cout << "b * c = " << (b * c) << endl;

        Hex zero("0");
        if (c == zero) {
            cout << "b / c: division by zero" << endl;
            cout << "b % c: modulo by zero" << endl;
        }
        else {
            cout << "b / c = " << (b / c) << endl;
            cout << "b % c = " << (b % c) << endl;
        }

        cout << boolalpha;
        cout << "b == c ? " << (b == c) << endl;
        cout << "b != c ? " << (b != c) << endl;
        cout << "b < c ? " << (b < c) << endl;
        cout << "b <= c ? " << (b <= c) << endl;
        cout << "b > c ? " << (b > c) << endl;
        cout << "b >= c ? " << (b >= c) << endl;

        // Демонстрація ітератора-методів списку:
        cout << "b digits LSD->MSD: ";
        b.iterToLSD();
        while (b.iterValid()) {
            unsigned char d = b.iterGet();
            char ch = (d <= 9) ? char('0' + d) : char('A' + d - 10);
            cout << ch;
            if (!b.iterHasNext()) break;
            cout << ' ';
            b.iterNext();
        }
        cout << endl;

    }
    catch (const bad_alloc&) {
        cerr << "bad_alloc" << endl;
    }
    catch (const exception& e) {
        cerr << "Error: " << e.what() << endl;
    }
    return 0;
}
