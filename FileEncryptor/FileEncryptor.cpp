#include <iostream>
#include "EncryptionController.h"

int main()
{
    setlocale(LC_ALL, "Russian");

    std::cout << "СИСТЕМА ШИФРОВАНИЯ ФАЙЛОВ\n\n\n";  

    try 
    {
        EncryptionController controller;
        controller.run();
    }
    catch (const std::exception& e) 
    {
        std::cerr << "Критическая ошибка в работе программы: " << e.what() << std::endl;

        return 1;
    }

    return 0;
}