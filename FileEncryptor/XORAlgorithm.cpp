#include "XORAlgorithm.h"
#include <vector>
#include <string>

// Шифрование данных с помощью XOR и дополнительного сдвига
std::vector<unsigned char> XORAlgorithm::encrypt(const std::vector<unsigned char>& data, const std::string& key) 
{
    if (key.empty()) throw EncryptionException("Ключ не может быть пустым");

    std::vector<unsigned char> result(data.size());

    for (size_t i = 0; i < data.size(); ++i) 
    {
        // XOR с символом ключа
        result[i] = data[i] ^ static_cast<unsigned char>(key[i % key.length()]);

        // Дополнительное перемешивание - прибавление константы
        result[i] = static_cast<unsigned char>((result[i] + 37) % 256);
    }

    return result;
}

// Дешифрование данных (обратная операция)
std::vector<unsigned char> XORAlgorithm::decrypt(const std::vector<unsigned char>& data, const std::string& key)
{
    if (key.empty()) throw EncryptionException("Ключ не может быть пустым");

    std::vector<unsigned char> result(data.size());

    for (size_t i = 0; i < data.size(); ++i) 
    {
        unsigned char temp = data[i];

        // Обратное перемешивание 
        temp = static_cast<unsigned char>((temp + 219) % 256);

        // XOR с символом ключа
        result[i] = temp ^ static_cast<unsigned char>(key[i % key.length()]);
    }

    return result;
}

// Название алгоритма
std::string XORAlgorithm::getName() const 
{
    return "XOR-шифрование с перемешиванием";
}

// Рекомендуемый размер ключа
size_t XORAlgorithm::getKeySize() const 
{
    return 16;
}