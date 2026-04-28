#include <stdio.h>
#include <iostream>
#include <math.h>
#include "Converters.h"
#include <string>
#include <cmath>
#include <algorithm>

char Numbers[16] = { '0','1','2','3','4','5','6','7','8','9','A','B','C','D','E','F' };

// Вспомогательная функция для перевода Hex/Oct символа в число
int charToVal(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return 0;
}

void Converters::DecToAny(double num, int sys) {
    double intPart;
    double fracPart = modf(num, &intPart);
    std::string resInt = "";
    long long number = static_cast<long long>(intPart);

    if (number == 0) resInt = "0";
    while (number > 0) {
        resInt = Numbers[number % sys] + resInt;
        number /= sys;
    }

    std::cout << "Result: " << resInt;

    if (fracPart > 0) {
        std::cout << ".";
        for (int i = 0; i < 10 && fracPart > 0; i++) { // Ограничение 10 знаков
            fracPart *= sys;
            double digit;
            fracPart = modf(fracPart, &digit);
            std::cout << Numbers[static_cast<int>(digit)];
        }
    }
    std::cout << "\n\n";
}

void Converters::BinToOct(std::string num) {
    size_t dotPos = num.find('.');
    std::string intPart = (dotPos == std::string::npos) ? num : num.substr(0, dotPos);
    std::string fracPart = (dotPos == std::string::npos) ? "" : num.substr(dotPos + 1);

    // Дополняем целую часть слева
    while (intPart.length() % 3 != 0) intPart = "0" + intPart;
    // Дополняем дробную часть справа
    while (fracPart.length() % 3 != 0 && !fracPart.empty()) fracPart += "0";

    std::cout << "Triads: ";
    // Вывод целой части
    for (int i = 0; i < intPart.length(); i += 3) std::cout << intPart.substr(i, 3) << " ";
    if (!fracPart.empty()) {
        std::cout << " . ";
        for (int i = 0; i < fracPart.length(); i += 3) std::cout << fracPart.substr(i, 3) << " ";
    }

    std::cout << "\nDigits:  ";
    // Перевод целой части
    for (int i = 0; i < intPart.length(); i += 3) {
        int val = (intPart[i] - '0') * 4 + (intPart[i + 1] - '0') * 2 + (intPart[i + 2] - '0');
        std::cout << val << "   ";
    }
    if (!fracPart.empty()) {
        std::cout << ".  ";
        for (int i = 0; i < fracPart.length(); i += 3) {
            int val = (fracPart[i] - '0') * 4 + (fracPart[i + 1] - '0') * 2 + (fracPart[i + 2] - '0');
            std::cout << val << "   ";
        }
    }
    std::cout << "\n\n";
}

void Converters::OctToBin(std::string num) {
    std::string result = "";
    std::cout << "Triads: ";

    for (char c : num) {
        if (c == '.' || c == ',') {
            std::cout << " . ";
            result += ".";
            continue;
        }

        int digit = c - '0';
        std::string triad = "";
        triad += std::to_string((digit >> 2) & 1);
        triad += std::to_string((digit >> 1) & 1);
        triad += std::to_string((digit >> 0) & 1);

        std::cout << triad << " ";
        result += triad;
    }

    // Вывод исходных цифр под триадами для наглядности
    std::cout << "\nDigits:  ";
    for (char c : num) {
        if (c == '.' || c == ',') std::cout << ".  ";
        else std::cout << c << "   ";
    }

    std::cout << "\nResult: " << result << "\n\n";
}

void Converters::BinToHex(std::string num) {
    size_t dotPos = num.find('.');
    std::string intPart = (dotPos == std::string::npos) ? num : num.substr(0, dotPos);
    std::string fracPart = (dotPos == std::string::npos) ? "" : num.substr(dotPos + 1);

    // Дополняем целую часть слева
    while (intPart.length() % 4 != 0) intPart = "0" + intPart;
    // Дополняем дробную часть справа
    while (fracPart.length() % 4 != 0 && !fracPart.empty()) fracPart += "0";

    std::cout << "Tetrads: ";
    for (int i = 0; i < intPart.length(); i += 4) std::cout << intPart.substr(i, 4) << " ";
    if (!fracPart.empty()) {
        std::cout << ". ";
        for (int i = 0; i < fracPart.length(); i += 4) std::cout << fracPart.substr(i, 4) << " ";
    }

    std::cout << "\nDigits:  ";
    for (int i = 0; i < intPart.length(); i += 4) {
        int val = (intPart[i] - '0') * 8 + (intPart[i + 1] - '0') * 4 + (intPart[i + 2] - '0') * 2 + (intPart[i + 3] - '0');
        std::cout << Numbers[val] << "    ";
    }
    if (!fracPart.empty()) {
        std::cout << ". ";
        for (int i = 0; i < fracPart.length(); i += 4) {
            int val = (fracPart[i] - '0') * 8 + (fracPart[i + 1] - '0') * 4 + (fracPart[i + 2] - '0') * 2 + (fracPart[i + 3] - '0');
            std::cout << Numbers[val] << "    ";
        }
    }
    std::cout << "\n\n";
}

void Converters::HexToBin(std::string num) {
    std::string result = "";
    std::cout << "Tetrads: ";

    for (char c : num) {
        if (c == '.' || c == ',') {
            std::cout << ".    ";
            result += ".";
            continue;
        }

        int val = charToVal(c); // Используем функцию charToVal из предыдущего ответа
        std::string tetrad = "";
        for (int i = 3; i >= 0; i--) {
            tetrad += std::to_string((val >> i) & 1);
        }

        std::cout << tetrad << " ";
        result += tetrad;
    }

    // Вывод исходных символов под тетрадами
    std::cout << "\nDigits:  ";
    for (char c : num) {
        if (c == '.' || c == ',') std::cout << ".    ";
        else std::cout << c << "    ";
    }

    std::cout << "\nResult: " << result << "\n\n";
}
