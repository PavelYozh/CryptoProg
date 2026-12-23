#include <iostream>
#include <fstream>
#include <string>
#include <cryptopp/cryptlib.h>
#include <cryptopp/sha.h>
#include <cryptopp/hex.h>
#include <cryptopp/files.h>

using namespace CryptoPP;
using namespace std;

int main(int argc, char* argv[]) {
    if (argc != 2) {
        cerr << "Использование: " << argv[0] << " <имя_файла>" << endl;
        return 1;
    }

    string filename = argv[1];
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        cerr << "Ошибка: не удалось открыть файл " << filename << endl;
        return 1;
    }

    // Используем алгоритм SHA-256
    SHA256 hash;
    string digest;

    // Читаем файл, хэшируем и конвертируем в hex-строку
    FileSource(file, true, new HashFilter(hash, new HexEncoder(new StringSink(digest))));

    cout << "SHA256: " << digest << endl;

    return 0;
}
