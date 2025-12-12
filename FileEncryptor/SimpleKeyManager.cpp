#include "SimpleKeyManager.h"
#include "XORAlgorithm.h"  
#include <fstream>
#include <limits>
#include <iostream>

// Конструктор менеджера ключей
SimpleKeyManager::SimpleKeyManager() 
{
    std::random_device rd;
    rng.seed(rd());
}

// Генерация случайного символа для ключа
char SimpleKeyManager::randomChar() 
{
    static const std::string charset =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
        "abcdefghijklmnopqrstuvwxyz"
        "0123456789"
        "!@#$%^&*()_+-=[]{}|;:,.<>?";

    std::uniform_int_distribution<> dist(0, static_cast<int>(charset.size()) - 1);
    return charset[dist(rng)];
}

// Генерация ключа заданной длины
std::string SimpleKeyManager::generateKey(size_t length)
{
    std::string key;
    key.reserve(length);

    for (size_t i = 0; i < length; ++i)
    {
        key.push_back(randomChar());
    }

    return key;
}

// Сохранение ключа в файл с проверкой целостности
void SimpleKeyManager::saveKey(const std::string& key, const std::string& filename) 
{
    std::ofstream file(filename, std::ios::binary);

    if (!file) throw FileOperationException(filename, "записи ключа в");

    // Вычисление контрольной суммы ключа
    uint32_t checksum = 0;
    for (char c : key) checksum += static_cast<unsigned char>(c);

    // Запись заголовка и данных ключа
    file << "ENCRYPTION_KEY_v1.0\n";
    file << key.length() << "\n";
    file << checksum << "\n";
    file.write(key.c_str(), static_cast<std::streamsize>(key.length()));

    if (!file.good()) throw FileOperationException(filename, "записи ключа в");
}

// Загрузка ключа из файла с проверкой целостности
std::string SimpleKeyManager::loadKey(const std::string& filename) 
{
    std::ifstream file(filename, std::ios::binary);

    if (!file) throw FileOperationException(filename, "чтения ключа из");

    // Проверка формата файла
    std::string header;
    std::getline(file, header);

    if (header != "ENCRYPTION_KEY_v1.0") 
    {
        throw EncryptionException("Неверный формат ключевого файла");
    }

    // Чтение размера ключа
    size_t length;
    file >> length;
    file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // Чтение контрольной суммы
    uint32_t expectedChecksum;
    file >> expectedChecksum;
    file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    // Чтение самого ключа
    std::vector<char> buffer(length);
    file.read(buffer.data(), static_cast<std::streamsize>(length));

    if (!file.good()) throw EncryptionException("Ошибка чтения ключа");

    std::string key(buffer.data(), length);

    // Проверка контрольной суммы
    uint32_t actualChecksum = 0;

    for (char c : key) actualChecksum += static_cast<unsigned char>(c);

    if (actualChecksum != expectedChecksum) 
    {
        throw EncryptionException("Ключ поврежден или изменен");
    }

    return key;
}

// Проверка валидности ключа
bool SimpleKeyManager::validateKey(const std::string& key)
{
    return !key.empty() && key.length() >= 8;
}