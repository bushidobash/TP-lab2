#include "FileWordSwapper.h"
#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

void FileWordSwapper::SwapEveryTwoWords(const char* filename)
{
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        throw "Ошибка: невозможно открыть файл.";
    }

    // --- узнать размер файла ---
    file.seekg(0, ios::end);
    long size = file.tellg();
    file.seekg(0, ios::beg);

    if (size <= 0) {
        throw "Ошибка: файл пуст или недоступен.";
    }

    // --- прочитать файл в один char* ---
    char* text = new char[size + 1];
    file.read(text, size);
    text[size] = '\0';
    file.close();

    // --- разбор текста на слова через strtok ---
    int capacity = 10;
    int count = 0;
    char** words = new char*[capacity];

    const char* delimiters = " \n\t\r";
    char* token = strtok(text, delimiters);

    while (token != nullptr) {

        if (count == capacity) {
            capacity *= 2;
            char** newArr = new char*[capacity];
            for (int i = 0; i < count; i++)
                newArr[i] = words[i];
            delete[] words;
            words = newArr;
        }

        // выделяем слово
        words[count] = new char[strlen(token) + 1];
        strcpy(words[count], token);
        count++;

        token = strtok(nullptr, delimiters);
    }

    if (count == 0) {
        delete[] words;
        delete[] text;
        throw "Ошибка: файл не содержит слов.";
    }

    // --- переставить каждую пару ---
    for (int i = 0; i < count - 1; i += 2) {
        char* t = words[i];
        words[i] = words[i + 1];
        words[i + 1] = t;
    }

    // --- вывод результата ---
    cout << "\n--- Результат перестановки слов ---\n";
    for (int i = 0; i < count; i++) {
        cout << words[i] << " ";
        delete[] words[i];
    }
    cout << "\n----------------------------------\n";

    delete[] words;
    delete[] text;
}