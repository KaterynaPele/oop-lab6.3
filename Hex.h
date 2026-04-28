//Hex.h
#ifndef HEX_H
#define HEX_H

#include <iostream>
#include <stdexcept>
#include <new>
#include <cstddef>
#include <cstring>
#include <cctype>
#include <string>

using namespace std;

#ifdef _MSC_VER
#pragma warning(disable:4290) // для throw(bad_alloc) у MSVC
#endif

class Hex {
private:
    struct Node {
        unsigned char digit; // 0..15
        Node* prev;
        Node* next;
        Node(unsigned char d = 0) : digit(d), prev(0), next(0) {}
    };

    int sign;      // +1 / -1
    Node* head;    // молодша цифра (LSD)
    Node* tail;    // старша цифра (MSD)
    size_t sz;     // кількість цифр
    Node* iter;    // внутрішній ітератор

    void clear();
    void initZero() throw(bad_alloc);
    void copyFrom(const Hex& other) throw(bad_alloc);
    void swapWith(Hex& other) throw();

    void pushMSD(unsigned char d) throw(bad_alloc);
    void removeMSD();
    void normalize();
    bool isZero() const;

    static unsigned char hexCharToDigit(char c);
    static char digitToHexChar(unsigned char d);

    static int compareAbs(const Hex& a, const Hex& b);
    static Hex addAbs(const Hex& a, const Hex& b) throw(bad_alloc);
    static Hex subAbs(const Hex& a, const Hex& b) throw(bad_alloc); // |a|>=|b|

public:
    // Конструктори
    Hex() throw(bad_alloc);
    explicit Hex(size_t initialSize) throw(bad_alloc);
    Hex(const char* hexStr) throw(bad_alloc);

    template<typename It>
    Hex(It first, It last) throw(bad_alloc) : sign(1), head(0), tail(0), sz(0), iter(0) {
        try {
            if (first == last) {
                initZero();
                return;
            }
            for (It p = first; p != last; ++p) {
                unsigned char d = (unsigned char)(*p); // очікується LSD -> MSD
                if (d > 15) throw invalid_argument("digit must be in [0..15]");
                pushMSD(d);
            }
            normalize();
            iter = head;
        }
        catch (...) {
            clear();
            throw;
        }
    }

    Hex(const Hex& other) throw(bad_alloc);
    ~Hex();

    // Присвоєння
    Hex& operator=(const Hex& other);

    // Зміна розміру (для варіантів 11-24)
    void push_back(unsigned char digit) throw(bad_alloc); // додати в кінець (MSD)
    void pop_back();                                      // видалити з кінця (MSD)

    // Ітератор як набір методів списку
    void iterToLSD();          // на молодшу цифру
    void iterToMSD();          // на старшу цифру
    bool iterValid() const;    // чи валідний
    bool iterHasNext() const;  // є рух до старшої
    bool iterHasPrev() const;  // є рух до молодшої
    void iterNext();           // рух до старшої
    void iterPrev();           // рух до молодшої
    unsigned char iterGet() const;
    void iterSet(unsigned char d);

    // Перетворення
    void toCString(char* out, size_t outSize) const;
    operator double() const;

    // Унарні
    Hex operator+() const;
    Hex operator-() const;
    Hex& operator++();
    Hex operator++(int);
    Hex& operator--();
    Hex operator--(int);

    // Арифметика
    friend Hex operator+(const Hex& a, const Hex& b) throw(bad_alloc);
    friend Hex operator-(const Hex& a, const Hex& b) throw(bad_alloc);
    friend Hex operator*(const Hex& a, const Hex& b) throw(bad_alloc);
    friend Hex operator/(const Hex& a, const Hex& b) throw(bad_alloc);
    friend Hex operator%(const Hex& a, const Hex& b) throw(bad_alloc);

    // Операції з присвоєнням
    Hex& operator+=(const Hex& rhs) throw(bad_alloc);
    Hex& operator-=(const Hex& rhs) throw(bad_alloc);
    Hex& operator*=(const Hex& rhs) throw(bad_alloc);
    Hex& operator/=(const Hex& rhs) throw(bad_alloc);
    Hex& operator%=(const Hex& rhs) throw(bad_alloc);

    // Порівняння
    friend bool operator==(const Hex& a, const Hex& b);
    friend bool operator!=(const Hex& a, const Hex& b);
    friend bool operator<(const Hex& a, const Hex& b);
    friend bool operator<=(const Hex& a, const Hex& b);
    friend bool operator>(const Hex& a, const Hex& b);
    friend bool operator>=(const Hex& a, const Hex& b);

    // Ввід/вивід
    friend ostream& operator<<(ostream& os, const Hex& h);
    friend istream& operator>>(istream& is, Hex& h);
};

#endif
// ========================== Hex.h ==========================
#ifndef HEX_H
#define HEX_H

#include <iostream>
#include <stdexcept>
#include <new>
#include <cstddef>
#include <cstring>
#include <cctype>
#include <string>

using namespace std;

#ifdef _MSC_VER
#pragma warning(disable:4290) // для throw(bad_alloc) у MSVC
#endif

class Hex {
private:
    struct Node {
        unsigned char digit; // 0..15
        Node* prev;
        Node* next;
        Node(unsigned char d = 0) : digit(d), prev(0), next(0) {}
    };

    int sign;      // +1 / -1
    Node* head;    // молодша цифра (LSD)
    Node* tail;    // старша цифра (MSD)
    size_t sz;     // кількість цифр
    Node* iter;    // внутрішній ітератор

    void clear();
    void initZero() throw(bad_alloc);
    void copyFrom(const Hex& other) throw(bad_alloc);
    void swapWith(Hex& other) throw();

    void pushMSD(unsigned char d) throw(bad_alloc);
    void removeMSD();
    void normalize();
    bool isZero() const;

    static unsigned char hexCharToDigit(char c);
    static char digitToHexChar(unsigned char d);

    static int compareAbs(const Hex& a, const Hex& b);
    static Hex addAbs(const Hex& a, const Hex& b) throw(bad_alloc);
    static Hex subAbs(const Hex& a, const Hex& b) throw(bad_alloc); // |a|>=|b|

public:
    // Конструктори
    Hex() throw(bad_alloc);
    explicit Hex(size_t initialSize) throw(bad_alloc);
    Hex(const char* hexStr) throw(bad_alloc);

    template<typename It>
    Hex(It first, It last) throw(bad_alloc) : sign(1), head(0), tail(0), sz(0), iter(0) {
        try {
            if (first == last) {
                initZero();
                return;
            }
            for (It p = first; p != last; ++p) {
                unsigned char d = (unsigned char)(*p); // очікується LSD -> MSD
                if (d > 15) throw invalid_argument("digit must be in [0..15]");
                pushMSD(d);
            }
            normalize();
            iter = head;
        }
        catch (...) {
            clear();
            throw;
        }
    }

    Hex(const Hex& other) throw(bad_alloc);
    ~Hex();

    // Присвоєння
    Hex& operator=(const Hex& other);

    // Зміна розміру (для варіантів 11-24)
    void push_back(unsigned char digit) throw(bad_alloc); // додати в кінець (MSD)
    void pop_back();                                      // видалити з кінця (MSD)

    // Ітератор як набір методів списку
    void iterToLSD();          // на молодшу цифру
    void iterToMSD();          // на старшу цифру
    bool iterValid() const;    // чи валідний
    bool iterHasNext() const;  // є рух до старшої
    bool iterHasPrev() const;  // є рух до молодшої
    void iterNext();           // рух до старшої
    void iterPrev();           // рух до молодшої
    unsigned char iterGet() const;
    void iterSet(unsigned char d);

    // Перетворення
    void toCString(char* out, size_t outSize) const;
    operator double() const;

    // Унарні
    Hex operator+() const;
    Hex operator-() const;
    Hex& operator++();
    Hex operator++(int);
    Hex& operator--();
    Hex operator--(int);

    // Арифметика
    friend Hex operator+(const Hex& a, const Hex& b) throw(bad_alloc);
    friend Hex operator-(const Hex& a, const Hex& b) throw(bad_alloc);
    friend Hex operator*(const Hex& a, const Hex& b) throw(bad_alloc);
    friend Hex operator/(const Hex& a, const Hex& b) throw(bad_alloc);
    friend Hex operator%(const Hex& a, const Hex& b) throw(bad_alloc);

    // Операції з присвоєнням
    Hex& operator+=(const Hex& rhs) throw(bad_alloc);
    Hex& operator-=(const Hex& rhs) throw(bad_alloc);
    Hex& operator*=(const Hex& rhs) throw(bad_alloc);
    Hex& operator/=(const Hex& rhs) throw(bad_alloc);
    Hex& operator%=(const Hex& rhs) throw(bad_alloc);

    // Порівняння
    friend bool operator==(const Hex& a, const Hex& b);
    friend bool operator!=(const Hex& a, const Hex& b);
    friend bool operator<(const Hex& a, const Hex& b);
    friend bool operator<=(const Hex& a, const Hex& b);
    friend bool operator>(const Hex& a, const Hex& b);
    friend bool operator>=(const Hex& a, const Hex& b);

    // Ввід/вивід
    friend ostream& operator<<(ostream& os, const Hex& h);
    friend istream& operator>>(istream& is, Hex& h);
};

#endif