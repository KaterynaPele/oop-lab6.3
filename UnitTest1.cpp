#include "pch.h"
#include "CppUnitTest.h"
#include "../Hex.h"
#include <cstring>
#include <sstream>
#include <stdexcept>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
    TEST_CLASS(UnitTest1)
    {
    public:

        static void AssertHexEqual(const char* expected, const Hex& value)
        {
            char buf[256];
            value.toCString(buf, sizeof(buf));
            Assert::IsTrue(std::strcmp(expected, buf) == 0, L"Hex string mismatch");
        }

        TEST_METHOD(ParseNormalizeOutput_Test)
        {
            Hex h1("0D43");
            Hex h2("00000E");
            Hex h3("-0000");

            AssertHexEqual("0xD43", h1);
            AssertHexEqual("0xE", h2);
            AssertHexEqual("0x0", h3);
        }

        TEST_METHOD(IteratorCtor_Test)
        {
            unsigned char arr[] = { 0xF, 0xE, 0xD };
            Hex h(arr, arr + 3);
            AssertHexEqual("0xDEF", h);
        }

        TEST_METHOD(IteratorMethods_Test)
        {
            Hex h("1A3F");

            h.iterToLSD();
            Assert::IsTrue(h.iterValid());
            Assert::AreEqual((int)0xF, (int)h.iterGet());
            Assert::IsTrue(h.iterHasNext());
            Assert::IsFalse(h.iterHasPrev());

            h.iterNext();
            Assert::AreEqual((int)0x3, (int)h.iterGet());
            h.iterNext();
            Assert::AreEqual((int)0xA, (int)h.iterGet());
            h.iterNext();
            Assert::AreEqual((int)0x1, (int)h.iterGet());
            Assert::IsFalse(h.iterHasNext());
            Assert::IsTrue(h.iterHasPrev());

            h.iterNext();
            Assert::IsFalse(h.iterValid());
            Assert::ExpectException<std::out_of_range>([&]() { (void)h.iterGet(); });

            h.iterToMSD();
            Assert::AreEqual((int)0x1, (int)h.iterGet());
            h.iterPrev();
            Assert::AreEqual((int)0xA, (int)h.iterGet());
        }

        TEST_METHOD(IteratorSet_Test)
        {
            Hex h("2F");
            h.iterToLSD();     
            h.iterSet(0x0);         
            AssertHexEqual("0x20", h);

            h.iterToMSD();      
            h.iterSet(0x0);        
            AssertHexEqual("0x0", h);

            h.iterToLSD();
            Assert::ExpectException<std::invalid_argument>([&]() { h.iterSet((unsigned char)16); });
        }

        TEST_METHOD(PushPop_Test)
        {
            Hex h("A");
            h.push_back(0xB); 
            AssertHexEqual("0xBA", h);

            h.pop_back();    
            AssertHexEqual("0xA", h);

            h.pop_back();  
            AssertHexEqual("0x0", h);
        }

        TEST_METHOD(Arithmetic_Test)
        {
            Hex b("3A45F");
            Hex c("0D43");

            AssertHexEqual("0x3B1A2", b + c);
            AssertHexEqual("0x3971C", b - c);
            AssertHexEqual("0x304CD7DD", b * c);
            AssertHexEqual("0x46", b / c);
            AssertHexEqual("0x40D", b % c);
        }

        TEST_METHOD(Comparison_Test)
        {
            Hex b("3A45F");
            Hex c("0D43");

            Assert::IsTrue(b != c);
            Assert::IsTrue(b > c);
            Assert::IsTrue(b >= c);
            Assert::IsFalse(b < c);
            Assert::IsFalse(b <= c);
        }

        TEST_METHOD(CopyAndAssignment_Test)
        {
            Hex a("FF");
            Hex b(a);    
            Hex c("1");
            c = a;         

            b.iterToLSD();
            b.iterSet(0x0);

            c.iterToMSD();
            c.iterSet(0x0); 

            AssertHexEqual("0xFF", a);
            AssertHexEqual("0xF0", b);
            AssertHexEqual("0xF", c);
        }

        TEST_METHOD(Exceptions_Test)
        {
            Assert::ExpectException<std::invalid_argument>([]()
                {
                    Hex bad("0x1G");
                });

            Hex x("10");
            Hex z("0");

            Assert::ExpectException<std::domain_error>([&]()
                {
                    Hex q = x / z;
                    (void)q;
                });

            Assert::ExpectException<std::domain_error>([&]()
                {
                    Hex r = x % z;
                    (void)r;
                });
        }

        TEST_METHOD(DoubleConversionAndIO_Test)
        {
            Hex h("10");
            double d = (double)h;
            Assert::AreEqual(16.0, d, 1e-12);

            Hex n("-A");
            double dn = (double)n;
            Assert::AreEqual(-10.0, dn, 1e-12);

            std::stringstream ss;
            ss << "-0x2A";

            Hex in;
            ss >> in;
            AssertHexEqual("-0x2A", in);
        }
    };
}