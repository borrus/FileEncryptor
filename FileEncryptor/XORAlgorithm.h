#pragma once
#include <vector>
#include <string>
#include <exception>

class EncryptionException : public std::exception 
{
    std::string msg;
public:
    EncryptionException(const std::string& message) : msg(message) {}
    const char* what() const noexcept override { return msg.c_str(); }
};

class FileOperationException : public EncryptionException 
{
public:
    FileOperationException(const std::string& filename, const std::string& operation)
        : EncryptionException("Îרטבךא " + operation + " פאיכא: " + filename) {
    }
};

class IEncryptionAlgorithm
{
public:
    virtual ~IEncryptionAlgorithm() = default;
    virtual std::vector<unsigned char> encrypt(const std::vector<unsigned char>& data, const std::string& key) = 0;
    virtual std::vector<unsigned char> decrypt(const std::vector<unsigned char>& data, const std::string& key) = 0;
    virtual std::string getName() const = 0;
    virtual size_t getKeySize() const = 0;
};

class XORAlgorithm : public IEncryptionAlgorithm
{
public:
    std::vector<unsigned char> encrypt(const std::vector<unsigned char>& data, const std::string& key) override;
    std::vector<unsigned char> decrypt(const std::vector<unsigned char>& data, const std::string& key) override;
    std::string getName() const override;
    size_t getKeySize() const override;
};