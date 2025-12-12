#include "EncryptionController.h"
#include "XORAlgorithm.h"
#include "SimpleKeyManager.h"
#include "FileManager.h"
#include <iostream>
#include <chrono>
#include <iomanip>

// Конструктор контроллера шифрования
EncryptionController::EncryptionController() : currentAlgorithm(1)
{
    keyManager = std::make_unique<SimpleKeyManager>();
    fileManager = std::make_unique<FileManager>();
    initializeAlgorithms();
}

// Инициализация доступных алгоритмов шифрования
void EncryptionController::initializeAlgorithms()
{
    algorithms[1] = std::make_unique<XORAlgorithm>();
}

// главногое меню
void EncryptionController::showMainMenu()
{
    std::cout << "1. Выбрать алгоритм шифрования\n";
    std::cout << "2. Сгенерировать новый ключ\n";
    std::cout << "3. Загрузить ключ из файла\n";
    std::cout << "4. Сохранить ключ в файл\n";
    std::cout << "5. Зашифровать файл\n";
    std::cout << "6. Расшифровать файл\n";
    std::cout << "7. Тест производительности\n";
    std::cout << "0. Выход\n";

    // Текущие настройки
    std::cout << "Текущий алгоритм: ";
    if (algorithms.count(currentAlgorithm))
        std::cout << algorithms[currentAlgorithm]->getName();
    else
        std::cout << "НЕ ВЫБРАН";

    std::cout << "\nКлюч: ";

    if (currentKey.empty())
        std::cout << "НЕ УСТАНОВЛЕН";
    else
        std::cout << "УСТАНОВЛЕН (" << currentKey.length() << " символов)";

    std::cout << "\nВыберите действие: ";
}

// Выбор алгоритма шифрования
void EncryptionController::selectAlgorithm()
{
    std::cout << "\n--- ВЫБОР АЛГОРИТМА ШИФРОВАНИЯ ---\n";

    for (const auto& pair : algorithms)
    {
        std::cout << pair.first << ". " << pair.second->getName()
            << " (ключ: " << pair.second->getKeySize() << " символов)\n";
    }

    std::cout << "Выберите алгоритм: ";
    int choice;
    std::cin >> choice;

    if (algorithms.count(choice))
    {
        currentAlgorithm = choice;
        std::cout << "Выбран алгоритм: " << algorithms[choice]->getName() << std::endl;
    }
    else
    {
        std::cout << "Неверный выбор алгоритма!" << std::endl;
    }
}

// Генерация нового ключа
void EncryptionController::generateKey()
{
    if (!algorithms.count(currentAlgorithm))
    {
        std::cout << "Сначала выберите алгоритм шифрования!" << std::endl;

        return;
    }

    size_t keySize = algorithms[currentAlgorithm]->getKeySize();
    currentKey = keyManager->generateKey(keySize);
    std::cout << "Сгенерирован новый ключ длиной " << currentKey.length() << " символов" << std::endl;
}

// Шифрование файла
void EncryptionController::encryptFile()
{
    if (!validateEncryptionReady()) return;

    std::string filename;
    std::cout << "Введите имя файла для шифрования: ";
    std::cin >> filename;

    try
    {
        auto start = std::chrono::high_resolution_clock::now();
        auto data = fileManager->readFile(filename);
        auto encrypted = algorithms[currentAlgorithm]->encrypt(data, currentKey);

        std::string outputName = filename + ".enc";
        fileManager->writeEncryptedFile(outputName, encrypted,
            algorithms[currentAlgorithm]->getName(), data.size());

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

        std::cout << "Файл зашифрован за " << duration.count() << " мс\n";
        std::cout << "Результат: " << outputName << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }
}

// Дешифровка файла
void EncryptionController::decryptFile()
{
    if (!validateEncryptionReady()) return;

    std::string filename;
    std::cout << "Введите имя файла для расшифровки: ";
    std::cin >> filename;

    try
    {
        auto start = std::chrono::high_resolution_clock::now();
        auto result = fileManager->readEncryptedFile(filename);
        auto decrypted = algorithms[currentAlgorithm]->decrypt(result.data, currentKey);

        decrypted.resize(result.originalSize);

        std::string outputName = filename;
        size_t pos = outputName.find(".enc");
        if (pos != std::string::npos)
            outputName = outputName.substr(0, pos);
        outputName += ".dec";

        fileManager->writeFile(outputName, decrypted);

        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

        std::cout << "Файл расшифрован за " << duration.count() << " мс\n";
        std::cout << "Алгоритм: " << result.algorithmName << "\n";
        std::cout << "Результат: " << outputName << std::endl;
    }
    catch (const std::exception& e)
    {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }
}

// Тест производительности алгоритма
void EncryptionController::performanceTest()
{
    if (!validateEncryptionReady()) return;

    std::cout << "\n--- ТЕСТ ПРОИЗВОДИТЕЛЬНОСТИ ---\n";
    std::vector<size_t> testSizes = { 1024, 10240, 102400 };

    for (size_t size : testSizes)
    {
        // Генерация тестовых данных
        std::vector<unsigned char> testData(size);
        for (size_t i = 0; i < size; ++i)
            testData[i] = static_cast<unsigned char>(i % 256);

        // Замер времени шифрования + дешифрования
        auto start = std::chrono::high_resolution_clock::now();
        auto encrypted = algorithms[currentAlgorithm]->encrypt(testData, currentKey);
        auto encrypted2 = algorithms[currentAlgorithm]->decrypt(encrypted, currentKey);
        auto end = std::chrono::high_resolution_clock::now();

        // Расчет скорости
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(end - start);
        double speed = (size * 2.0) / duration.count();

        // Проверка корректности
        bool correct = (testData.size() == encrypted2.size());

        if (correct) 
        {
            for (size_t i = 0; i < testData.size(); ++i)
            {
                if (testData[i] != encrypted2[i])
                {
                    correct = false;
                    break;
                }
            }
        }

        // результаты
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Размер: " << std::setw(7) << size << " байт | ";
        std::cout << "Время: " << std::setw(8) << duration.count() << " мкс | ";
        std::cout << "Скорость: " << std::setw(6) << speed << " МБ/с";
        std::cout << " | " << (correct ? "OK" : "ERROR") << std::endl;
    }
}

// Проверка готовности системы к шифрованию
bool EncryptionController::validateEncryptionReady()
{
    if (!algorithms.count(currentAlgorithm))
    {
        std::cout << "Сначала выберите алгоритм шифрования!" << std::endl;
        return false;
    }

    if (currentKey.empty())
    {
        std::cout << "Сначала установите ключ шифрования!" << std::endl;
        return false;
    }

    if (!keyManager->validateKey(currentKey))
    {
        std::cout << "Ключ не соответствует требованиям безопасности!" << std::endl;
        return false;
    }

    return true;
}

// Главный цикл
void EncryptionController::run()
{
    int choice;

    do
    {
        showMainMenu();
        std::cin >> choice;

        switch (choice)
        {
        case 1: selectAlgorithm(); break;
        case 2: generateKey(); break;
        case 3:
        {
            std::string filename;
            std::cout << "Введите имя файла с ключом: ";
            std::cin >> filename;
            try 
            {
                currentKey = keyManager->loadKey(filename);
                std::cout << "Ключ загружен из файла: " << filename << std::endl;
            }
            catch (const std::exception& e)
            {
                std::cerr << "Ошибка: " << e.what() << std::endl;
            }
            break;
        }
        case 4: 
        {
            if (currentKey.empty())
            {
                std::cout << "Сначала сгенерируйте или установите ключ!" << std::endl;
                break;
            }
            std::string filename;
            std::cout << "Введите имя файла для сохранения ключа: ";
            std::cin >> filename;
            try 
            {
                keyManager->saveKey(currentKey, filename);
                std::cout << "Ключ сохранен в файл: " << filename << std::endl;
            }
            catch (const std::exception& e) 
            {
                std::cerr << "Ошибка: " << e.what() << std::endl;
            }
            break;
        }
        case 5: encryptFile(); break;
        case 6: decryptFile(); break;
        case 7: performanceTest(); break;
        case 0:
            std::cout << "Выход..." << std::endl;
            break;
        default:
            std::cout << "Неверный выбор!" << std::endl;
        }

        if (choice != 0) 
        {
            std::cout << "\nНажмите Enter для продолжения...";
            std::cin.ignore();
            std::cin.get();
        }

    } while (choice != 0);
}