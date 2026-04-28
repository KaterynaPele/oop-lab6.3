//Hex.cpp
#include "Hex.h"

//service
void Hex::clear() {
    Node* p = head;
    while (p) {
        Node* n = p->next;
        delete p;
        p = n;
    }
    head = tail = iter = 0;
    sz = 0;
    sign = 1;
}

void Hex::initZero() throw(bad_alloc) {
    clear();
    head = tail = iter = new Node(0);
    sz = 1;
    sign = 1;
}

void Hex::swapWith(Hex& other) throw() {
    int ts = sign; sign = other.sign; other.sign = ts;

    Node* th = head; head = other.head; other.head = th;
    Node* tt = tail; tail = other.tail; other.tail = tt;
    Node* ti = iter; iter = other.iter; other.iter = ti;

    size_t tz = sz; sz = other.sz; other.sz = tz;
}

void Hex::copyFrom(const Hex& other) throw(bad_alloc) {
    clear();
    sign = other.sign;
    for (Node* p = other.head; p; p = p->next) {
        pushMSD(p->digit);
    }
    if (sz == 0) initZero();
    iter = head;
}

void Hex::pushMSD(unsigned char d) throw(bad_alloc) {
    Node* n = new Node(d);
    if (!head) {
        head = tail = n;
        sz = 1;
        iter = head;
        return;
    }
    n->prev = tail;
    tail->next = n;
    tail = n;
    ++sz;
}

void Hex::removeMSD() {
    if (!tail) return;

    Node* t = tail;
    if (head == tail) {
        delete t;
        head = tail = iter = 0;
        sz = 0;
        return;
    }

    tail = tail->prev;
    tail->next = 0;
    if (iter == t) iter = tail;
    delete t;
    --sz;
}

bool Hex::isZero() const {
    return (sz == 1 && head && head->digit == 0);
}

void Hex::normalize() {
    while (sz > 1 && tail && tail->digit == 0) {
        removeMSD();
    }
    if (sz == 0) {
        initZero();
    }
    if (isZero()) sign = 1;
    if (!iter) iter = head;
}

unsigned char Hex::hexCharToDigit(char c) {
    if (c >= '0' && c <= '9') return (unsigned char)(c - '0');
    if (c >= 'A' && c <= 'F') return (unsigned char)(10 + c - 'A');
    if (c >= 'a' && c <= 'f') return (unsigned char)(10 + c - 'a');
    throw invalid_argument("invalid hex digit");
}

char Hex::digitToHexChar(unsigned char d) {
    return (d <= 9) ? (char)('0' + d) : (char)('A' + (d - 10));
}

//ctors / dtor
Hex::Hex() throw(bad_alloc) : sign(1), head(0), tail(0), sz(0), iter(0) {
    initZero();
}

Hex::Hex(size_t initialSize) throw(bad_alloc) : sign(1), head(0), tail(0), sz(0), iter(0) {
    try {
        if (initialSize == 0) initialSize = 1;
        for (size_t i = 0; i < initialSize; ++i) pushMSD(0);
        normalize();
        iter = head;
    }
    catch (...) {
        clear();
        throw;
    }
}

Hex::Hex(const char* hexStr) throw(bad_alloc) : sign(1), head(0), tail(0), sz(0), iter(0) {
    try {
        if (!hexStr) {
            initZero();
            return;
        }

        const char* p = hexStr;
        while (*p && isspace((unsigned char)*p)) ++p;

        if (*p == '+') { sign = 1; ++p; }
        else if (*p == '-') { sign = -1; ++p; }

        if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) p += 2;

        const char* begin = p;
        while (*p && !isspace((unsigned char)*p)) {
            (void)hexCharToDigit(*p); // валідація
            ++p;
        }
        const char* end = p; // one-past-last

        while (begin < end&&* begin == '0') ++begin;

        if (begin == end) {
            initZero();
            return;
        }

        for (const char* q = end; q > begin; ) {
            --q; // від LSD до MSD
            pushMSD(hexCharToDigit(*q));
        }

        normalize();
        iter = head;
    }
    catch (...) {
        clear();
        throw;
    }
}

Hex::Hex(const Hex& other) throw(bad_alloc) : sign(1), head(0), tail(0), sz(0), iter(0) {
    copyFrom(other);
}

Hex::~Hex() {
    clear();
}

//assignment
Hex& Hex::operator=(const Hex& other) {
    if (this == &other) return *this;
    Hex tmp(other);
    swapWith(tmp);
    return *this;
}

//push/pop
void Hex::push_back(unsigned char digit) throw(bad_alloc) {
    if (digit > 15) throw invalid_argument("digit must be in [0..15]");
    pushMSD(digit);
    normalize();
}

void Hex::pop_back() {
    if (sz <= 1) {
        if (!head) initZero();
        head->digit = 0;
        sign = 1;
        sz = 1;
        head->prev = head->next = 0;
        tail = head;
        iter = head;
        return;
    }
    removeMSD();
    normalize();
}

//iterator methods
void Hex::iterToLSD() { iter = head; }
void Hex::iterToMSD() { iter = tail; }
bool Hex::iterValid() const { return iter != 0; }
bool Hex::iterHasNext() const { return iter && iter->next; }
bool Hex::iterHasPrev() const { return iter && iter->prev; }

void Hex::iterNext() {
    if (!iter) throw out_of_range("iterator is invalid");
    iter = iter->next;
}
void Hex::iterPrev() {
    if (!iter) throw out_of_range("iterator is invalid");
    iter = iter->prev;
}
unsigned char Hex::iterGet() const {
    if (!iter) throw out_of_range("iterator is invalid");
    return iter->digit;
}
void Hex::iterSet(unsigned char d) {
    if (!iter) throw out_of_range("iterator is invalid");
    if (d > 15) throw invalid_argument("digit must be in [0..15]");
    iter->digit = d;
    normalize();
}

//conversion
void Hex::toCString(char* out, size_t outSize) const {
    if (!out) throw invalid_argument("null output buffer");

    size_t need = (sign < 0 && !isZero() ? 1 : 0) + 2 + sz + 1; // sign + "0x" + digits + '\0'
    if (outSize < need) throw length_error("buffer too small");

    size_t pos = 0;
    if (sign < 0 && !isZero()) out[pos++] = '-';
    out[pos++] = '0';
    out[pos++] = 'x';

    for (Node* p = tail; p; p = p->prev) {
        out[pos++] = digitToHexChar(p->digit);
    }
    out[pos] = '\0';
}

Hex::operator double() const {
    long double v = 0.0;
    for (Node* p = tail; p; p = p->prev) {
        v = v * 16.0 + (long double)p->digit;
    }
    if (sign < 0) v = -v;
    return (double)v;
}

//abs helpers
int Hex::compareAbs(const Hex& a, const Hex& b) {
    if (a.sz < b.sz) return -1;
    if (a.sz > b.sz) return 1;

    Node* pa = a.tail;
    Node* pb = b.tail;
    while (pa && pb) {
        if (pa->digit < pb->digit) return -1;
        if (pa->digit > pb->digit) return 1;
        pa = pa->prev;
        pb = pb->prev;
    }
    return 0;
}

Hex Hex::addAbs(const Hex& a, const Hex& b) throw(bad_alloc) {
    Hex r;
    r.clear();
    r.sign = 1;

    Node* pa = a.head;
    Node* pb = b.head;
    unsigned carry = 0;

    while (pa || pb || carry) {
        unsigned av = pa ? pa->digit : 0;
        unsigned bv = pb ? pb->digit : 0;
        unsigned s = av + bv + carry;
        r.pushMSD((unsigned char)(s & 0xF));
        carry = s >> 4;

        if (pa) pa = pa->next;
        if (pb) pb = pb->next;
    }

    if (r.sz == 0) r.initZero();
    r.normalize();
    r.iter = r.head;
    return r;
}

Hex Hex::subAbs(const Hex& a, const Hex& b) throw(bad_alloc) {
    // pre: |a| >= |b|
    Hex r;
    r.clear();
    r.sign = 1;

    Node* pa = a.head;
    Node* pb = b.head;
    int borrow = 0;

    while (pa) {
        int av = pa->digit;
        int bv = pb ? pb->digit : 0;
        int d = av - bv - borrow;
        if (d < 0) { d += 16; borrow = 1; }
        else borrow = 0;

        r.pushMSD((unsigned char)d);
        pa = pa->next;
        if (pb) pb = pb->next;
    }

    if (r.sz == 0) r.initZero();
    r.normalize();
    r.iter = r.head;
    return r;
}

//unary
Hex Hex::operator+() const {
    return *this;
}

Hex Hex::operator-() const {
    Hex t(*this);
    if (!t.isZero()) t.sign = -t.sign;
    return t;
}

Hex& Hex::operator++() {
    *this += Hex("1");
    return *this;
}
Hex Hex::operator++(int) {
    Hex old(*this);
    ++(*this);
    return old;
}
Hex& Hex::operator--() {
    *this -= Hex("1");
    return *this;
}
Hex Hex::operator--(int) {
    Hex old(*this);
    --(*this);
    return old;
}

//arithmetic
Hex operator+(const Hex& a, const Hex& b) throw(bad_alloc) {
    if (a.sign == b.sign) {
        Hex r = Hex::addAbs(a, b);
        r.sign = a.sign;
        r.normalize();
        return r;
    }

    int cmp = Hex::compareAbs(a, b);
    if (cmp == 0) return Hex("0");

    if (cmp > 0) {
        Hex r = Hex::subAbs(a, b);
        r.sign = a.sign;
        r.normalize();
        return r;
    }
    else {
        Hex r = Hex::subAbs(b, a);
        r.sign = b.sign;
        r.normalize();
        return r;
    }
}

Hex operator-(const Hex& a, const Hex& b) throw(bad_alloc) {
    return a + (-b);
}

Hex operator*(const Hex& a, const Hex& b) throw(bad_alloc) {
    size_t n = a.sz + b.sz + 1;
    unsigned int* tmp = new unsigned int[n];
    for (size_t i = 0; i < n; ++i) tmp[i] = 0;

    size_t i = 0;
    for (Hex::Node* pa = a.head; pa; pa = pa->next, ++i) {
        size_t j = 0;
        for (Hex::Node* pb = b.head; pb; pb = pb->next, ++j) {
            tmp[i + j] += (unsigned int)pa->digit * (unsigned int)pb->digit;
        }
    }

    for (size_t k = 0; k + 1 < n; ++k) {
        tmp[k + 1] += tmp[k] / 16U;
        tmp[k] %= 16U;
    }

    Hex r;
    r.clear();
    r.sign = (a.sign == b.sign) ? 1 : -1;
    for (size_t k = 0; k < n; ++k) {
        r.pushMSD((unsigned char)tmp[k]);
    }
    delete[] tmp;

    r.normalize();
    r.iter = r.head;
    return r;
}

// простий (повільний) варіант: повторним відніманням
Hex operator/(const Hex& a, const Hex& b) throw(bad_alloc) {
    if (b.isZero()) throw domain_error("division by zero");

    Hex aa(a); aa.sign = 1;
    Hex bb(b); bb.sign = 1;

    if (Hex::compareAbs(aa, bb) < 0) return Hex("0");

    Hex q("0");
    Hex one("1");
    Hex r(aa);

    while (Hex::compareAbs(r, bb) >= 0) {
        r = r - bb;
        q = q + one;
    }

    q.sign = (a.sign == b.sign) ? 1 : -1;
    q.normalize();
    return q;
}

Hex operator%(const Hex& a, const Hex& b) throw(bad_alloc) {
    if (b.isZero()) throw domain_error("mod by zero");
    Hex q = a / b;
    Hex r = a - q * b;
    r.normalize();
    return r;
}

//compound
Hex& Hex::operator+=(const Hex& rhs) throw(bad_alloc) { *this = *this + rhs; return *this; }
Hex& Hex::operator-=(const Hex& rhs) throw(bad_alloc) { *this = *this - rhs; return *this; }
Hex& Hex::operator*=(const Hex& rhs) throw(bad_alloc) { *this = *this * rhs; return *this; }
Hex& Hex::operator/=(const Hex& rhs) throw(bad_alloc) { *this = *this / rhs; return *this; }
Hex& Hex::operator%=(const Hex& rhs) throw(bad_alloc) { *this = *this % rhs; return *this; }

//compare
bool operator==(const Hex& a, const Hex& b) {
    if (a.sign != b.sign || a.sz != b.sz) return false;
    Hex::Node* pa = a.head;
    Hex::Node* pb = b.head;
    while (pa && pb) {
        if (pa->digit != pb->digit) return false;
        pa = pa->next;
        pb = pb->next;
    }
    return true;
}
bool operator!=(const Hex& a, const Hex& b) { return !(a == b); }

bool operator<(const Hex& a, const Hex& b) {
    if (a.sign != b.sign) return a.sign < b.sign;
    int cmp = Hex::compareAbs(a, b);
    return (a.sign > 0) ? (cmp < 0) : (cmp > 0);
}
bool operator<=(const Hex& a, const Hex& b) { return (a < b) || (a == b); }
bool operator>(const Hex& a, const Hex& b) { return !(a <= b); }
bool operator>=(const Hex& a, const Hex& b) { return !(a < b); }

//io
ostream& operator<<(ostream& os, const Hex& h) {
    size_t cap = h.sz + 8;
    char* buf = new char[cap];
    h.toCString(buf, cap);
    os << buf;
    delete[] buf;
    return os;
}

istream& operator>>(istream& is, Hex& h) {
    string s;
    is >> s;
    if (!is) return is;
    Hex tmp(s.c_str());
    h = tmp;
    return is;
}