// Лабораторна робота № 5. Тестування коду (Testing of code)
// Варіант № 8. Обчислення значень функції y(x, n) на інтервалі [a, b] з кроком h:
//   y = sum(i=1..n-1) sum(j=1..n) (x - i^2 + j),  якщо x < 0;
//   y = sum(i=0..n-1) (x - 1) / (i + 1),          якщо x >= 0.
// Обмеження: n - ціле, n >= 1; a <= b; h > 0; не більше 10000 точок.
// Програма поділена на окремі функції, помилки обробляються через try / throw / catch.
// Модульні тести - у проєкті Lab5Tests (файл Lab5Tests.cpp).

#include <iostream>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>   // зберігання результатів у вигляді рядків

using namespace std;

// Максимальна кількість точок табулювання (захист від надто малого кроку)
const int MAX_POINTS = 10000;

// Імена файлів за замовчуванням
const string DEFAULT_INPUT_FILE = "input.txt";
const string DEFAULT_OUTPUT_FILE = "results.txt";

// Перевірка коректності введення: потік не в стані помилки,
// а після числа немає зайвих символів (наприклад, "3.5" для цілого n або "2x")
void checkValidInput(istream& in)
{
    if (in.fail())
    {
        throw "Incorrect input! A number was expected.";
    }
    int next = in.peek();
    if (next != EOF && next != '\n' && next != ' ' && next != '\t' && next != '\r')
    {
        throw "Incorrect input! Extra characters after the number.";
    }
}

// Перевірка параметра n: n - ціле, n >= 1
void checkValidParams(int n)
{
    if (n < 1)
    {
        throw "Incorrect data! n must be greater than or equal to 1.";
    }
}

// Кількість точок x = a + k*h на відрізку [a, b] (обидва кінці включно)
int countPoints(double a, double b, double h)
{
    return (int)floor((b - a) / h + 1e-9) + 1;
}

// Перевірка інтервалу [a, b] і кроку h
void checkValidInterval(double a, double b, double h)
{
    if (a > b)
    {
        throw "Incorrect data! a must be less than or equal to b.";
    }
    if (h <= 0)
    {
        throw "Incorrect data! Step h must be greater than 0.";
    }
    if ((b - a) / h + 1 > MAX_POINTS)
    {
        throw "Incorrect data! Step h is too small (more than 10000 points).";
    }
}

// Обчислення значення функції y(x, n) за варіантом № 8
double calculate(double x, int n)
{
    double y = 0;
    if (x < 0)
    {
        // Подвійна сума: i = 1..n-1, j = 1..n, доданок (x - i^2 + j)
        for (int i = 1; i <= n - 1; i++)
        {
            for (int j = 1; j <= n; j++)
            {
                y += x - (double)i + j; // змінено формулу
            }
        }
    }
    else
    {
        // Сума: i = 0..n-1, доданок (x - 1) / (i + 1)
        for (int i = 0; i <= n - 1; i++)
        {
            y += (x - 1) / (i + 1);
        }
    }
    return y;
}

// Значення x для k-го кроку (винесено з printResults ЛР3,
// щоб використовувати і при формуванні рядків, і при пошуку min/max)
double pointX(double a, double h, int k)
{
    double x = a + k * h;   // без накопичення похибки
    if (fabs(x) < 1e-12) x = 0; // усунення значень типу -0.0000
    return x;
}

// Введення даних з будь-якого потоку (клавіатура або файл).
// У ЛР3 функція readData працювала лише з cin; тепер потік передається параметром,
// а підказки виводяться тільки при введенні з клавіатури (showPrompts = true).
void readData(istream& in, double& a, double& b, double& h, int& n, bool showPrompts)
{
    if (showPrompts) cout << "Enter interval start a: ";
    in >> a;
    checkValidInput(in);

    if (showPrompts) cout << "Enter interval end b: ";
    in >> b;
    checkValidInput(in);

    if (showPrompts) cout << "Enter step h: ";
    in >> h;
    checkValidInput(in);

    if (showPrompts) cout << "Enter n (integer, n >= 1): ";
    in >> n;
    checkValidInput(in);

    checkValidInterval(a, b, h);
    checkValidParams(n);
}

// Перевірка імені файлу: не порожнє і без заборонених у Windows символів
void checkValidFileName(const string& fileName)
{
    if (fileName.empty())
    {
        throw "Incorrect file name! The name is empty.";
    }
    if (fileName.find_first_of("\\/:*?\"<>|") != string::npos)
    {
        throw "Incorrect file name! Characters \\ / : * ? \" < > | are not allowed.";
    }
}

// Зчитування вхідних даних з текстового файлу (a b h n)
void readDataFromFile(const string& fileName, double& a, double& b, double& h, int& n)
{
    checkValidFileName(fileName);
    ifstream file(fileName);
    if (!file.is_open())
    {
        throw "Error! Cannot open the input file.";
    }
    readData(file, a, b, h, n, false);
    file.close();
}

// Пошук найменшого та найбільшого значення y на інтервалі
void findMinMax(double a, double b, double h, int n,
                double& minX, double& minY, double& maxX, double& maxY)
{
    int points = countPoints(a, b, h);
    for (int k = 0; k < points; k++)
    {
        double x = pointX(a, h, k);
        double y = calculate(x, n);
        if (k == 0 || y < minY) { minY = y; minX = x; }
        if (k == 0 || y > maxY) { maxY = y; maxX = x; }
    }
}

// Формування результатів у вигляді рядків (vector<string>).
// У ЛР3 printResults одразу виводила таблицю в потік; тепер таблиця
// формується один раз і далі виводиться на екран та/або записується у файл.
vector<string> formatResults(double a, double b, double h, int n)
{
    vector<string> lines;
    ostringstream line;

    line << "Function y(x, n), variant 8";
    lines.push_back(line.str()); line.str("");

    line << "a = " << a << ", b = " << b << ", h = " << h << ", n = " << n;
    lines.push_back(line.str()); line.str("");

    lines.push_back("-----------------------------------");
    line << setw(6) << "Step" << setw(12) << "x" << setw(16) << "y";
    lines.push_back(line.str()); line.str("");
    lines.push_back("-----------------------------------");

    line << fixed << setprecision(4);
    int points = countPoints(a, b, h);
    for (int k = 0; k < points; k++)
    {
        double x = pointX(a, h, k);
        line << setw(6) << k + 1 << setw(12) << x << setw(16) << calculate(x, n);
        lines.push_back(line.str()); line.str("");
    }
    lines.push_back("-----------------------------------");

    // Підсумок: кількість точок, мінімум і максимум функції
    double minX = 0, minY = 0, maxX = 0, maxY = 0;
    findMinMax(a, b, h, n, minX, minY, maxX, maxY);
    line << "Points: " << points;
    lines.push_back(line.str()); line.str("");
    line << "Min y = " << minY << " at x = " << minX;
    lines.push_back(line.str()); line.str("");
    line << "Max y = " << maxY << " at x = " << maxX;
    lines.push_back(line.str()); line.str("");
    lines.push_back("-----------------------------------");

    return lines;
}

// Виведення готових рядків у потік (екран або файл)
void printResults(ostream& out, const vector<string>& lines)
{
    for (const string& s : lines)
    {
        out << s << endl;
    }
}

// Запис рядків у файл: перезапис (append = false) або дописування в кінець
void saveToFile(const string& fileName, const vector<string>& lines, bool append, int runNumber)
{
    checkValidFileName(fileName);
    ofstream file(fileName, append ? ios::app : ios::out);
    if (!file.is_open())
    {
        throw "Error! Cannot open the output file.";
    }
    file << "=== Calculation #" << runNumber << " ===" << endl;
    printResults(file, lines);
    file << endl;
    file.close();
}

// Зчитування цілого рядка з клавіатури з підказкою
string readLine(const string& prompt)
{
    cout << prompt;
    string s;
    if (!getline(cin, s))
    {
        throw "Input stream closed.";
    }
    // прибираємо пробіли на початку та в кінці
    size_t first = s.find_first_not_of(" \t\r");
    if (first == string::npos) return "";
    size_t last = s.find_last_not_of(" \t\r");
    return s.substr(first, last - first + 1);
}

// Запит щодо збереження у файл (y/n), тепер з перевіркою відповіді
bool askSaveToFile()
{
    string answer = readLine("Save results to file? (y/n): ");
    if (answer == "y" || answer == "Y") return true;
    if (answer == "n" || answer == "N") return false;
    throw "Incorrect answer! Enter y or n.";
}

// Відновлення потоку cin після помилки введення
void clearInput()
{
    if (cin.eof()) return;
    cin.clear();
    cin.ignore(10000, '\n');
}

// Головне меню
void printMenu()
{
    cout << endl;
    cout << "========== MENU ==========" << endl;
    cout << "1 - Enter data from keyboard" << endl;
    cout << "2 - Read data from file" << endl;
    cout << "0 - Exit" << endl;
}

// Один цикл роботи: введення даних, обчислення, виведення, збереження
void runCalculation(int choice, int& runNumber)
{
    double a, b, h;
    int n;

    if (choice == 1)
    {
        try
        {
            readData(cin, a, b, h, n, true);
        }
        catch (...)
        {
            clearInput(); // відкидаємо некоректний рядок, щоб він не потрапив у меню
            throw;        // повторно генеруємо той самий виняток для main
        }
        cin.ignore(10000, '\n'); // залишок рядка після n
    }
    else
    {
        string inName = readLine("Input file name (Enter = " + DEFAULT_INPUT_FILE + "): ");
        if (inName.empty()) inName = DEFAULT_INPUT_FILE;
        readDataFromFile(inName, a, b, h, n);
        cout << "Data read from file " << inName << ": a = " << a << ", b = " << b
             << ", h = " << h << ", n = " << n << endl;
    }

    vector<string> lines = formatResults(a, b, h, n);
    runNumber++; // номер успішного обчислення (для заголовка у файлі)
    cout << endl;
    printResults(cout, lines);

    if (askSaveToFile())
    {
        string outName = readLine("Output file name (Enter = " + DEFAULT_OUTPUT_FILE + "): ");
        if (outName.empty()) outName = DEFAULT_OUTPUT_FILE;
        checkValidFileName(outName);

        string mode = readLine("1 - overwrite file, 2 - append to file: ");
        if (mode != "1" && mode != "2")
        {
            throw "Incorrect answer! Enter 1 or 2.";
        }
        saveToFile(outName, lines, mode == "2", runNumber);
        cout << "Results " << (mode == "2" ? "appended to" : "saved to")
             << " file " << outName << endl;
    }
    else
    {
        cout << "Results were not saved." << endl;
    }
}

// main: у ЛР3 програма виконувала одне обчислення і при помилці
// завершувалась. Тепер робота триває в меню, а помилка одного обчислення
// не зупиняє програму - користувач може повторити спробу.
int main()
{
    int runNumber = 0;

    while (true)
    {
        printMenu();
        string choice;
        try
        {
            choice = readLine("Your choice: ");
        }
        catch (...)
        {
            break; // кінець потоку введення
        }

        if (choice == "0")
        {
            cout << "Program finished." << endl;
            break;
        }
        if (choice != "1" && choice != "2")
        {
            cerr << "Incorrect choice! Enter 0, 1 or 2." << endl;
            continue;
        }

        try
        {
            runCalculation(choice == "1" ? 1 : 2, runNumber);
        }
        catch (const char* ex)
        {
            cerr << ex << endl;
            if (cin.eof()) break;
        }
        catch (...)
        {
            cerr << "Unknown error" << endl;
            if (cin.eof()) break;
        }
    }

    return 0;
}
