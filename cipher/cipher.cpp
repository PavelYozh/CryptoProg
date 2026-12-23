#include <iostream>
#include <fstream>
#include <string>
#include <cryptopp/cryptlib.h>
#include <cryptopp/aes.h>
#include <cryptopp/modes.h>
#include <cryptopp/filters.h>
#include <cryptopp/files.h>
#include <cryptopp/sha.h>
#include <cryptopp/osrng.h>

using namespace CryptoPP;
using namespace std;

// Формирование ключа из пароля (SHA-256 -> 32 байта для AES-256)
void deriveKey(const string& password, byte* key) {
    SHA256 hash;
    hash.CalculateDigest(key, (const byte*)password.data(), password.size());
}

void encryptFile(const string& inFile, const string& outFile, const string& password) {
    byte key[SHA256::DIGESTSIZE]; // 32 байта
    deriveKey(password, key);

    byte iv[AES::BLOCKSIZE]; // 16 байт
    AutoSeededRandomPool rnd;
    rnd.GenerateBlock(iv, sizeof(iv)); // Генерация случайного вектора инициализации

    try {
        ifstream in(inFile, ios::binary);
        if (!in.is_open()) throw runtime_error("Не удалось открыть исходный файл");
        
        ofstream out(outFile, ios::binary);
        if (!out.is_open()) throw runtime_error("Не удалось открыть файл для записи");

        // Записываем IV в начало файла, чтобы использовать его при расшифровании
        out.write((char*)iv, sizeof(iv));

        CBC_Mode<AES>::Encryption encryptor;
        encryptor.SetKeyWithIV(key, sizeof(key), iv);

        FileSource(in, true,
            new StreamTransformationFilter(encryptor,
                new FileSink(out)
            )
        );
        cout << "Файл успешно зашифрован." << endl;
    } catch (const CryptoPP::Exception& e) {
        cerr << "Ошибка Crypto++: " << e.what() << endl;
    } catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
    }
}

void decryptFile(const string& inFile, const string& outFile, const string& password) {
    byte key[SHA256::DIGESTSIZE];
    deriveKey(password, key);

    byte iv[AES::BLOCKSIZE];

    try {
        ifstream in(inFile, ios::binary);
        if (!in.is_open()) throw runtime_error("Не удалось открыть зашифрованный файл");

        // Считываем IV из начала файла
        in.read((char*)iv, sizeof(iv));
        if (in.gcount() != sizeof(iv)) throw runtime_error("Неверный формат зашифрованного файла");

        ofstream out(outFile, ios::binary);
        if (!out.is_open()) throw runtime_error("Не удалось открыть файл для записи результата");

        CBC_Mode<AES>::Decryption decryptor;
        decryptor.SetKeyWithIV(key, sizeof(key), iv);

        FileSource(in, true,
            new StreamTransformationFilter(decryptor,
                new FileSink(out)
            )
        );
        cout << "Файл успешно расшифрован." << endl;
    } catch (const CryptoPP::Exception& e) {
        cerr << "Ошибка Crypto++: " << e.what() << endl;
    } catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
    }
}

void printUsage(const char* progName) {
    cout << "Интерфейс программы:" << endl;
    cout << "  " << progName << " enc <исходный_файл> <файл_результата> <пароль>" << endl;
    cout << "  " << progName << " dec <исходный_файл> <файл_результата> <пароль>" << endl;
}

int main(int argc, char* argv[]) {
    if (argc != 5) {
        printUsage(argv[0]);
        return 1;
    }

    string mode = argv[1];
    string inFile = argv[2];
    string outFile = argv[3];
    string password = argv[4];

    if (mode == "enc") {
        encryptFile(inFile, outFile, password);
    } else if (mode == "dec") {
        decryptFile(inFile, outFile, password);
    } else {
        cerr << "Неверный режим. Используйте 'enc' (зашифрование) или 'dec' (расшифрование)." << endl;
        printUsage(argv[0]);
        return 1;
    }

    return 0;
}
