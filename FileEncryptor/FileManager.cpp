#include "FileManager.h"
#include "XORAlgorithm.h"
#include <fstream>
#include <limits>
#include <iostream>

// Чтение файла в бинарном режиме
std::vector<unsigned char> FileManager::readFile(const std::string& filename) 
{
    std::ifstream file(filename, std::ios::binary | std::ios::ate);

    if (!file) throw FileOperationException(filename, "открытия");

    // Получаем размер файла
    std::streamsize size = file.tellg();
    file.seekg(0, std::ios::beg);

    // Чтение данных в буфер
    std::vector<unsigned char> buffer(static_cast<size_t>(size));

    if (!file.read(reinterpret_cast<char*>(buffer.data()), size))
    {
        throw FileOperationException(filename, "чтения");
    }

    return buffer;
}

// Запись данных в файл
void FileManager::writeFile(const std::string& filename, const std::vector<unsigned char>& data)
{
    std::ofstream file(filename, std::ios::binary);

    if (!file) throw FileOperationException(filename, "создания");

    if (!file.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size())))
    {
        throw FileOperationException(filename, "записи");
    }
}

// Вычисление контрольной суммы для проверки целостности
uint32_t FileManager::calculateChecksum(const std::vector<unsigned char>& data)
{
    uint32_t checksum = 0x12345678;

    for (size_t i = 0; i < data.size(); ++i) 
    {
        checksum = (checksum + data[i]) ^ (checksum << 13);
        checksum = (checksum << 5) | (checksum >> 27);
    }

    return checksum;
}

// Запись зашифрованного файла с метаданными
void FileManager::writeEncryptedFile(const std::string& filename,
    const std::vector<unsigned char>& data,
    const std::string& algorithmName,
    size_t originalSize)
{
    std::ofstream file(filename, std::ios::binary);

    if (!file) throw FileOperationException(filename, "создания");

    //метаданные: размер, название алгоритма, контрольна сумма
    file.write(reinterpret_cast<const char*>(&originalSize), sizeof(originalSize));

    size_t algoNameSize = algorithmName.size();
    file.write(reinterpret_cast<const char*>(&algoNameSize), sizeof(algoNameSize));
    file.write(algorithmName.c_str(), static_cast<std::streamsize>(algoNameSize));

    uint32_t crc = calculateChecksum(data);
    file.write(reinterpret_cast<const char*>(&crc), sizeof(crc));

    // Записываем сами данные
    file.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));
}

// Чтение зашифрованного файла с проверкой целостности
FileManager::ReadResult FileManager::readEncryptedFile(const std::string& filename)
{
    std::ifstream file(filename, std::ios::binary);

    if (!file) throw FileOperationException(filename, "открытия");

    ReadResult result;

    // Читаем метаданные
    file.read(reinterpret_cast<char*>(&result.originalSize), sizeof(result.originalSize));

    size_t algoNameSize;
    file.read(reinterpret_cast<char*>(&algoNameSize), sizeof(algoNameSize));

    std::vector<char> algoNameBuffer(algoNameSize);
    file.read(algoNameBuffer.data(), static_cast<std::streamsize>(algoNameSize));
    result.algorithmName = std::string(algoNameBuffer.data(), algoNameSize);

    uint32_t expectedCRC;
    file.read(reinterpret_cast<char*>(&expectedCRC), sizeof(expectedCRC));

    // Читаем оставшиеся данные
    file.seekg(0, std::ios::end);
    std::streamsize totalSize = file.tellg();
    file.seekg(sizeof(size_t) + sizeof(size_t) + algoNameSize + sizeof(uint32_t), std::ios::beg);

    std::streamsize dataSize = totalSize - file.tellg();
    result.data.resize(static_cast<size_t>(dataSize));
    file.read(reinterpret_cast<char*>(result.data.data()), dataSize);

    // Проверка целостности данных
    uint32_t actualCRC = calculateChecksum(result.data);

    if (actualCRC != expectedCRC)
    {
        throw EncryptionException("Файл поврежден или изменен");
    }

    return result;
}