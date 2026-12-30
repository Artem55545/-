#include <iostream>
#include <stdexcept>
#include <string>

using namespace std;

// перевод строки в число
// если в строке есть что то кроме цифр то ошибка
int parseInteger(const string& text) {
    for (int i = 0; i < text.length(); i++) { // проверяю каждый символ
        if (text[i] < '0' || text[i] > '9') {
            throw invalid_argument("string contains not only digits");
        }
    }
    return stoi(text);
}

// расчет платы за хранение по тарифу
int calculateFee(int term) {
    if (term < 1 || term > 72) {
        throw out_of_range("term must be from 1 to 72 hours");
    }

    int fee = 0;
    if (term <= 24) {
        // первые сутки по 20 руб за час
        fee = term * 20;
    }
    else {
        // первые сутки 20 руб + остальное по 10 руб
        fee = 24 * 20;
        fee = fee + (term - 24) * 10;
    }
    return fee;
}

int main() {
    string text;
    int term;
    int fee;

    try {
        cout << "Enter the storage period (1 to 72 hours): ";
        if (!getline(cin, text)) {
            throw runtime_error("storage period is required");
        }

        term = parseInteger(text);
        fee = calculateFee(term);

        cout << "Storage fee: " << fee << " rub." << endl;

    }
    catch (const invalid_argument& error) {
        cerr << "Invalid number format: " << error.what() << endl;
        return 1;
    }
    catch (const out_of_range& error) {
        cerr << "Invalid value: " << error.what() << endl;
        return 1;
    }
    catch (const exception& error) {
        cerr << "Operation failed: " << error.what() << endl;
        return 1;
    }

    return 0;
}
