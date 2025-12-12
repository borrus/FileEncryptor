#pragma once
#include <vector>
#include <string>

class FileManager 
{
private:
    struct ReadResult
    {
        std::vector<unsigned char> data;
        std::string algorithmName;
        size_t originalSize;
    };

    uint32_t calculateChecksum(const std::vector<unsigned char>& data);

public:
    std::vector<unsigned char> readFile(const std::string& filename);
    void writeFile(const std::string& filename, const std::vector<unsigned char>& data);
    void writeEncryptedFile(const std::string& filename,
        const std::vector<unsigned char>& data,
        const std::string& algorithmName,
        size_t originalSize);
    ReadResult readEncryptedFile(const std::string& filename);
};