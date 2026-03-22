#include <iostream>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

// Функція для очищення потоку вводу у разі помилки користувача
void ClearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Функція для отримання імені файлу
void GetFileName(const string& prompt, string& filename) {
    cout << prompt;
    cin >> filename;
}

// Створення вхідного текстового файлу з матрицею
void CreateMatrixFile(const string& filename) {
    ofstream fout(filename);
    if (!fout.is_open()) {
        cerr << "Помилка відкриття файлу для запису!" << endl;
        return;
    }

    int n, m;
    cout << "Введіть кількість рядків (n): ";
    while (!(cin >> n) || n <= 0) {
        cout << "Помилка. Введіть додатне ціле число: ";
        ClearInput();
    }

    cout << "Введіть кількість стовпців (m): ";
    while (!(cin >> m) || m <= 0) {
        cout << "Помилка. Введіть додатне ціле число: ";
        ClearInput();
    }

    fout << n << " " << m << endl;
    cout << "Введіть елементи матриці (" << n << " рядків по " << m << " чисел):" << endl;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            int val;
            while (!(cin >> val)) {
                cout << "Помилка вводу. Введіть число ще раз: ";
                ClearInput();
            }
            fout << val << (j < m - 1 ? " " : "");
        }
        fout << endl;
    }
    fout.close();
    cout << "Файл успішно створено!" << endl;
}

// Обчислювальна функція: читає один рядок з файлу, записує його в новий та повертає максимум
int ProcessAndFindMaxInRow(ifstream& fin, ofstream& fout, int m) {
    int maxVal = numeric_limits<int>::min();
    for (int j = 0; j < m; ++j) {
        int val;
        fin >> val;
        fout << val << " ";
        if (val > maxVal) {
            maxVal = val;
        }
    }
    return maxVal;
}

// Головна логіка опрацювання файлів
bool ProcessMatrixFile(const string& inFilename, const string& outFilename) {
    ifstream fin(inFilename);
    if (!fin.is_open()) return false;

    ofstream fout(outFilename);
    if (!fout.is_open()) return false;

    int n, m;
    if (!(fin >> n >> m)) return false;

    fout << n << " " << m << endl;

    for (int i = 0; i < n; ++i) {
        int maxVal = ProcessAndFindMaxInRow(fin, fout, m);
        fout << maxVal << endl;
    }

    fin.close();
    fout.close();
    return true;
}

void PrintFile(const string& filename) {
    ifstream fin(filename);
    if (!fin.is_open()) {
        cerr << "Помилка: не вдалося відкрити файл " << filename << endl;
        return;
    }
    cout << "\n--- Вміст файлу " << filename << " ---" << endl;
    string line;
    while (getline(fin, line)) {
        cout << line << endl;
    }
    cout << "---------------------------------\n" << endl;
    fin.close();
}

int main() {
    system("chcp 1251 > nul");

    string inFile = "input.txt";
    string outFile = "output.txt";
    int choice;

    do {
        cout << "=== МЕНЮ ===" << endl;
        cout << "1. Створити вхідний файл з матрицею" << endl;
        cout << "2. Опрацювати файл (знайти максимуми)" << endl;
        cout << "3. Вивести вміст вхідного файлу" << endl;
        cout << "4. Вивести вміст результуючого файлу" << endl;
        cout << "0. Вихід" << endl;
        cout << "Ваш вибір: ";

        if (!(cin >> choice)) {
            ClearInput();
            choice = -1;
        }

        switch (choice) {
        case 1:
            GetFileName("Введіть ім'я вхідного файлу: ", inFile);
            CreateMatrixFile(inFile);
            break;
        case 2:
            GetFileName("Введіть ім'я вхідного файлу: ", inFile);
            GetFileName("Введіть ім'я вихідного файлу: ", outFile);
            if (ProcessMatrixFile(inFile, outFile)) {
                cout << "Файл успішно опрацьовано!" << endl;
            }
            else {
                cout << "Сталася помилка при відкритті або читанні файлів." << endl;
            }
            break;
        case 3:
            GetFileName("Введіть ім'я файлу для читання: ", inFile);
            PrintFile(inFile);
            break;
        case 4:
            GetFileName("Введіть ім'я файлу для читання: ", outFile);
            PrintFile(outFile);
            break;
        case 0:
            cout << "Робота завершена." << endl;
            break;
        default:
            cout << "Невірний вибір. Спробуйте ще раз." << endl;
        }
    } while (choice != 0);

    return 0;
}