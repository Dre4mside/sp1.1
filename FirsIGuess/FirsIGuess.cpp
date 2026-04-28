#include <stdio.h>
#include <iostream>
#include <math.h>
#include "Converters.h"

int main()
{
    Converters convert;
    int action, neededSystem;
    std::string number;
    double decNum;

        //Блок выбора действия
        std::cout << "Choose action: \n "
            "1. Convert from 10 in any other(2-16) \n "
            "2. Convert from 2 to 8 \n "
            "3. Convert from 8 to 2 \n "
            "4. Convert from 2 to 16 \n "
            "5. Convert from 16 to 2 \n "
            "6. Exit the console \n";

    do {
        std::cout << "Action - ";
        std::cin >> action; std::cout << "\n";

        //Switch для действия
        switch (action)
        {
        case 1:  //Из 10 в любую дргую
            std::cout << "Enter the number - ";
            std::cin >> decNum;
            std::cout << "Enter the system you need - ";
            std::cin >> neededSystem;
            convert.DecToAny(decNum, neededSystem);
            break;
        case 2:  //Из 2 в 8
            std::cout << "Enter the number - ";
            std::cin >> number;
            convert.BinToOct(number);
            break;
        case 3:  //Из 8 в 2
            std::cout << "Enter the number - ";
            std::cin >> number;
            convert.OctToBin(number);
            break;
        case 4:  //Из 2 в 16
            std::cout << "Enter the number - ";
            std::cin >> number;
            convert.BinToHex(number);
            break;
        case 5: //Из 16 в 2
            std::cout << "Enter the number - ";
            std::cin >> number;
            convert.HexToBin(number);
        }
    } while (action != 6);

    return 0;
}