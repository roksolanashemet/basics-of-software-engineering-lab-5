// Лабораторна робота № 5. Модульні тести програми Lab5 (варіант № 8)
// Назви тестів: тестованаФункція_аргументи_очікуванийРезультат
#include "CppUnitTest.h"
#include "..\Lab5\Lab5.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab5Tests
{
    // ---------- calculate(x, n) ----------
    TEST_CLASS(calculate_Tests)
    {
    public:
        TEST_METHOD(calculate_Minus2and4_Minus50returned)
        {
            double expected = -50; // 12x - 4*(1+4+9) + 3*(1+2+3+4)
            double actual = calculate(-2, 4);
            Assert::AreEqual(expected, actual, 1e-9);
        }

        TEST_METHOD(calculate_Minus1and4_Minus38returned)
        {
            Assert::AreEqual(-38.0, calculate(-1, 4), 1e-9);
        }

        TEST_METHOD(calculate_2and4_2point0833returned)
        {
            double expected = 25.0 / 12; // (2 - 1) * (1 + 1/2 + 1/3 + 1/4)
            Assert::AreEqual(expected, calculate(2, 4), 1e-9);
        }

        TEST_METHOD(calculate_0and4_Minus2point0833returned)
        {
            Assert::AreEqual(-25.0 / 12, calculate(0, 4), 1e-9);
        }

        TEST_METHOD(calculate_1and5_0returned)
        {
            Assert::AreEqual(0.0, calculate(1, 5), 1e-9); // x - 1 = 0
        }

        TEST_METHOD(calculate_Minus5and1_0returned)
        {
            Assert::AreEqual(0.0, calculate(-5, 1), 1e-9); // сума i = 1..0 порожня
        }

        TEST_METHOD(calculate_Minus0point5and4_notEqualToPositiveBranch)
        {
            // для x < 0 і x >= 0 використовуються різні формули
            Assert::AreNotEqual(calculate(0.5, 4), calculate(-0.5, 4));
        }
    };

    // ---------- checkValidParams(n) ----------
    TEST_CLASS(checkValidParams_Tests)
    {
    public:
        TEST_METHOD(checkValidParams_1_exceptionNotThrown)
        {
            bool thrown = false;
            try { checkValidParams(1); }
            catch (const char*) { thrown = true; }
            Assert::IsFalse(thrown, L"n = 1 is valid");
        }

        TEST_METHOD(checkValidParams_0_exceptionThrown)
        {
            Assert::ExpectException<const char*>([] { checkValidParams(0); });
        }

        TEST_METHOD(checkValidParams_Minus5_exceptionThrown)
        {
            Assert::ExpectException<const char*>([] { checkValidParams(-5); });
        }
    };

    // ---------- checkValidInterval(a, b, h) ----------
    TEST_CLASS(checkValidInterval_Tests)
    {
    public:
        TEST_METHOD(checkValidInterval_Minus2and2and0point5_exceptionNotThrown)
        {
            bool thrown = false;
            try { checkValidInterval(-2, 2, 0.5); }
            catch (const char*) { thrown = true; }
            Assert::IsFalse(thrown);
        }

        TEST_METHOD(checkValidInterval_1andMinus1and0point5_exceptionThrown)
        {
            Assert::ExpectException<const char*>([] { checkValidInterval(1, -1, 0.5); }); // a > b
        }

        TEST_METHOD(checkValidInterval_0and2and0_exceptionThrown)
        {
            Assert::ExpectException<const char*>([] { checkValidInterval(0, 2, 0); }); // h = 0
        }

        TEST_METHOD(checkValidInterval_0and1and0point00001_exceptionThrown)
        {
            Assert::ExpectException<const char*>([] { checkValidInterval(0, 1, 0.00001); }); // > 10000 точок
        }
    };

    // ---------- checkValidInput(in) ----------
    TEST_CLASS(checkValidInput_Tests)
    {
    public:
        TEST_METHOD(checkValidInput_5ForInt_exceptionNotThrown)
        {
            istringstream in("5");
            int n;
            in >> n;
            bool thrown = false;
            try { checkValidInput(in); }
            catch (const char*) { thrown = true; }
            Assert::IsFalse(thrown);
        }

        TEST_METHOD(checkValidInput_abcForDouble_exceptionThrown)
        {
            istringstream in("abc");
            double x;
            in >> x;
            Assert::ExpectException<const char*>([&in] { checkValidInput(in); });
        }

        TEST_METHOD(checkValidInput_3point5ForInt_exceptionThrown)
        {
            istringstream in("3.5");
            int n;
            in >> n;
            Assert::ExpectException<const char*>([&in] { checkValidInput(in); });
        }

        TEST_METHOD(checkValidInput_2xForDouble_exceptionThrown)
        {
            istringstream in("2x");
            double x;
            in >> x;
            Assert::ExpectException<const char*>([&in] { checkValidInput(in); });
        }
    };

    // ---------- countPoints(a, b, h) і pointX(a, h, k) ----------
    TEST_CLASS(countPoints_pointX_Tests)
    {
    public:
        TEST_METHOD(countPoints_Minus2and2and0point5_9returned)
        {
            Assert::AreEqual(9, countPoints(-2, 2, 0.5));
        }

        TEST_METHOD(countPoints_0and1and0point1_11returned)
        {
            Assert::AreEqual(11, countPoints(0, 1, 0.1)); // кінець b = 1 не втрачається
        }

        TEST_METHOD(countPoints_2and2and1_1returned)
        {
            Assert::AreEqual(1, countPoints(2, 2, 1));
        }

        TEST_METHOD(pointX_Minus2and0point5and3_Minus0point5returned)
        {
            Assert::AreEqual(-0.5, pointX(-2, 0.5, 3), 1e-12);
        }

        TEST_METHOD(pointX_Minus0point3and0point1and3_0returned)
        {
            // -0.3 + 3*0.1 дає похибку порядку 1e-17, функція повертає рівно 0
            Assert::AreEqual(0.0, pointX(-0.3, 0.1, 3));
        }
    };

    // ---------- readData(in, ...) ----------
    TEST_CLASS(readData_Tests)
    {
    public:
        TEST_METHOD(readData_Minus2and2and0point5and4_valuesRead)
        {
            istringstream in("-2 2 0.5 4");
            double a, b, h;
            int n;
            readData(in, a, b, h, n, false);
            Assert::AreEqual(-2.0, a);
            Assert::AreEqual(2.0, b);
            Assert::AreEqual(0.5, h);
            Assert::AreEqual(4, n);
        }

        TEST_METHOD(readData_nEquals0_exceptionThrown)
        {
            istringstream in("-2 2 0.5 0");
            double a, b, h;
            int n;
            Assert::ExpectException<const char*>([&] { readData(in, a, b, h, n, false); });
        }

        TEST_METHOD(readData_letterInsteadOfStep_exceptionThrown)
        {
            istringstream in("-2 2 q 4");
            double a, b, h;
            int n;
            Assert::ExpectException<const char*>([&] { readData(in, a, b, h, n, false); });
        }
    };

    // ---------- checkValidFileName і readDataFromFile ----------
    TEST_CLASS(file_Tests)
    {
    public:
        TEST_METHOD(checkValidFileName_resultsTxt_exceptionNotThrown)
        {
            bool thrown = false;
            try { checkValidFileName("results.txt"); }
            catch (const char*) { thrown = true; }
            Assert::IsFalse(thrown);
        }

        TEST_METHOD(checkValidFileName_empty_exceptionThrown)
        {
            Assert::ExpectException<const char*>([] { checkValidFileName(""); });
        }

        TEST_METHOD(checkValidFileName_withQuestionMark_exceptionThrown)
        {
            Assert::ExpectException<const char*>([] { checkValidFileName("res?.txt"); });
        }

        TEST_METHOD(readDataFromFile_notExistingFile_exceptionThrown)
        {
            double a, b, h;
            int n;
            Assert::ExpectException<const char*>([&] {
                readDataFromFile("no_such_file_lab5.txt", a, b, h, n);
            });
        }

        TEST_METHOD(saveToFile_and_readBack_headerWritten)
        {
            const string name = "lab5_unit_test_output.txt";
            vector<string> lines = { "line 1", "line 2" };
            saveToFile(name, lines, false, 7);

            ifstream file(name);
            string first;
            getline(file, first);
            file.close();
            remove(name.c_str());

            Assert::AreEqual("=== Calculation #7 ===", first.c_str());
        }
    };

    // ---------- findMinMax і formatResults ----------
    TEST_CLASS(results_Tests)
    {
    public:
        TEST_METHOD(findMinMax_Minus2and2and0point5and4_minAndMaxFound)
        {
            double minX, minY, maxX, maxY;
            findMinMax(-2, 2, 0.5, 4, minX, minY, maxX, maxY);
            Assert::AreEqual(-2.0, minX, 1e-9);
            Assert::AreEqual(-50.0, minY, 1e-9);
            Assert::AreEqual(2.0, maxX, 1e-9);
            Assert::AreEqual(25.0 / 12, maxY, 1e-9);
        }

        TEST_METHOD(formatResults_Minus2and2and0point5and4_tableFormed)
        {
            vector<string> lines = formatResults(-2, 2, 0.5, 4);
            string text;
            for (const string& s : lines) text += s + "\n";

            Assert::IsTrue(text.find("-50.0000") != string::npos);
            Assert::IsTrue(text.find("Points: 9") != string::npos);
            Assert::IsTrue(text.find("Max y = 2.0833 at x = 2.0000") != string::npos);
        }
    };
}
