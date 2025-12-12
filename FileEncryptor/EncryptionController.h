#pragma once
#include <memory>
#include <map>
#include <string>
#include "FileManager.h"
#include "SimpleKeyManager.h"
#include "XORAlgorithm.h"

class IEncryptionAlgorithm;
class SimpleKeyManager;
class FileManager;

class EncryptionController
{
private:
    std::unique_ptr<SimpleKeyManager> keyManager;
    std::unique_ptr<FileManager> fileManager;

    std::map<int, std::unique_ptr<IEncryptionAlgorithm>> algorithms;
    std::string currentKey;
    int currentAlgorithm;

    void initializeAlgorithms();
    void showMainMenu();
    void selectAlgorithm();
    void generateKey();
    void encryptFile();
    void decryptFile();
    void batchEncryption();
    void performanceTest();
    bool validateEncryptionReady();

public:
    EncryptionController();
    void run();
};