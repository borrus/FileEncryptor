#pragma once
#include <string>
#include <random>

class SimpleKeyManager
{
private:
    std::mt19937 rng;
    char randomChar();

public:
    SimpleKeyManager();
    std::string generateKey(size_t length);
    void saveKey(const std::string& key, const std::string& filename);
    std::string loadKey(const std::string& filename);
    bool validateKey(const std::string& key);
};