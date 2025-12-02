#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <cmath>

using namespace std;

// Функція для перевірки коректності введення числа
void checkValidInput() {
    if (cin.fail()) {
        cin.clear();
        cin.ignore(10000, '\n');
        throw "Invalid input! A number was expected.";
    }
}

// Логіка обчислення (Варіант 4)
double calculateY(double x, int n) {
    double y = 0;

    if (x <= 0) {
        // Добуток: Prod (i^2 + i) для i від 1 до n-1
        y = 1;
        for (int i = 1; i < n; i++) {
            y *= (pow(i, 2) + i);
        }
    }
    else {
        // Подвійна сума: Sum Sum x / (i + j)
        y = 0;
        for (int i = 1; i < n; i++) {
            for (int j = 1; j < n; j++) {
                y += x / (double)(i + j);
            }
        }
    }
    return y;
}

// Функція табуляції
void tabulateFunction(double a, double b, double h, int n, ofstream* file = nullptr) {
    cout << "\n--------------------------\n";
    cout << "Calculation results:\n";
    cout << "--------------------------\n";

    if (file && file->is_open()) {
        *file << "Results:\n";
    }

    for (double x = a; x <= b + 1e-9; x += h) {
        double y = calculateY(x, n);

        // Вивід у консоль
        cout << "x = " << fixed << setprecision(2) << x
            << "\t y = " << setprecision(5) << y << endl;

        // Вивід у файл (якщо він відкритий)
        if (file && file->is_open()) {
            *file << "x = " << fixed << setprecision(2) << x
                << "\t y = " << setprecision(5) << y << endl;
        }
    }
    cout << "--------------------------\n";
}

int main() {
    // Встановлення кодування (для коректного відображення кирилиці у Windows)
    setlocale(LC_ALL, "");

    double a, b, h;
    int n;
    int choice;
    string filename;

    try {
        cout << "=== Laboratory work No. 4 (Legacy System) ===\n";
        cout << "Choose data input mode:\n";
        cout << "1. Enter manually\n";
        cout << "2. Read from file\n";
        cout << "Your choice: ";
        cin >> choice;
        checkValidInput();

        if (choice == 1) {
            cout << "Enter interval start (a): ";
            cin >> a;
            checkValidInput();

            cout << "Enter interval end (b): ";
            cin >> b;
            checkValidInput();

            cout << "Enter step (h): ";
            cin >> h;
            checkValidInput();

            cout << "Enter parameter (n > 1): ";
            cin >> n;
            checkValidInput();
        }
        else if (choice == 2) {
            cout << "Enter input file name (e.g., input.txt): ";
            cin >> filename;
            ifstream inputFile(filename);

            if (!inputFile.is_open()) {
                throw "Failed to open file for reading!";
            }

            inputFile >> a >> b >> h >> n;
            inputFile.close();

            cout << "Data read: a=" << a << ", b=" << b
                << ", h=" << h << ", n=" << n << endl;
        }
        else {
            throw "Invalid mode selection!";
        }

        if (n <= 1) throw "Parameter n must be greater than 1!";
        if (h <= 0) throw "Step h must be positive!";

        // Логіка збереження
        ofstream outputFile;
        int saveChoice;
        cout << "\nSave results to file? (1 - Yes, 0 - No): ";
        cin >> saveChoice;
        checkValidInput();

        if (saveChoice == 1) {
            cout << "Enter output file name (e.g., result.txt): ";
            cin >> filename;
            outputFile.open(filename);
            if (!outputFile.is_open()) {
                throw "Failed to create file for writing!";
            }
        }

        // Запуск табуляції
        tabulateFunction(a, b, h, n, saveChoice == 1 ? &outputFile : nullptr);

        if (outputFile.is_open()) {
            outputFile.close();
            cout << "Results successfully saved to " << filename << endl;
        }

    }
    catch (const char* msg) {
        cerr << "\n[ERROR]: " << msg << endl;
        return 1;
    }
    catch (...) {
        cerr << "\n[CRITICAL ERROR]: Unknown error." << endl;
        return 1;
    }

    return 0;
}