#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iterator>
#include <cctype>
#include <filesystem>
#include <stdexcept>
#include <clocale> 

namespace fs = std::filesystem;

const size_t MAX_CAPACITY = 64;
const std::string DUMP_FILENAME = "dump.dat";

// Класс менеджера данных (шаблон) с поддержкой сброса в файл
// --- Основной шаблонный класс ---
template <typename T>
class DataManager {
protected:
    T data[MAX_CAPACITY];
    size_t top; // Количество элементов

    void dumpToFile() {
        std::ofstream file(DUMP_FILENAME, std::ios::binary | std::ios::app);
        if (!file.is_open()) {
            throw std::runtime_error("Не удалось открыть dump.dat для записи");
        }
        file.write(reinterpret_cast<const char*>(data), top * sizeof(T));
        file.close();
        top = 0; // Очищаем массив
    }

    void loadFromFile() {
        if (!fs::exists(DUMP_FILENAME) || fs::file_size(DUMP_FILENAME) == 0) {
            return;
        }

        std::ifstream file(DUMP_FILENAME, std::ios::binary | std::ios::ate);
        if (!file.is_open()) return;

        std::streampos fileSize = file.tellg();
        size_t typeSize = sizeof(T);

        size_t numElementsToRead = MAX_CAPACITY;
        size_t bytesToRead = numElementsToRead * typeSize;

        if (fileSize < static_cast<std::streampos>(bytesToRead)) {
            bytesToRead = static_cast<size_t>(fileSize);
            numElementsToRead = bytesToRead / typeSize;
        }

        std::streampos startPos = fileSize - static_cast<std::streampos>(bytesToRead);
        file.seekg(startPos);
        file.read(reinterpret_cast<char*>(data), bytesToRead);
        file.close();

        top = numElementsToRead;

        fs::resize_file(DUMP_FILENAME, static_cast<uintmax_t>(startPos));
    }

public:
    DataManager() : top(0) {}

    // Вариант 9: Данные должны упорядочиваться по убыванию
    void push(T elem) {
        if (top == MAX_CAPACITY) {
            dumpToFile();
        }

        // Вставка с сохранением порядка (по убыванию)
        size_t i = 0;
        while (i < top && data[i] > elem) {
            i++;
        }

        // Сдвиг элементов вправо
        for (size_t k = top; k > i; --k) {
            data[k] = data[k - 1];
        }

        data[i] = elem;
        top++;
    }

    void push(T elems[], size_t n) {
        for (size_t i = 0; i < n; ++i) {
            push(elems[i]);
        }
    }

    T peek() const {
        if (top == 0) throw std::out_of_range("Контейнер пуст");
        return data[top - 1];
    }

    T pop() {
        if (top == 0) {
            loadFromFile();
            if (top == 0) throw std::out_of_range("Контейнер пуст");
        }

        T val;
        if (top < 2) {
            val = data[top - 1];
            top--;
        }
        else {
            size_t targetIndex = top - 2;
            val = data[targetIndex];

            data[targetIndex] = data[top - 1];
            top--;
        }

        if (top == 0) loadFromFile();
        return val;
    }

    const T* begin() const { return data; }
    const T* end() const { return data + top; }
};

// --- Специализация для char ---
template <>
class DataManager<char> {
private:
    char data[MAX_CAPACITY];
    size_t top;

    void dumpToFile() {
        std::ofstream file(DUMP_FILENAME, std::ios::binary | std::ios::app);
        if (!file.is_open()) throw std::runtime_error("Не удалось открыть dump.dat для записи");
        file.write(data, top);
        file.close();
        top = 0;
    }

    void loadFromFile() {
        if (!fs::exists(DUMP_FILENAME) || fs::file_size(DUMP_FILENAME) == 0) return;

        std::ifstream file(DUMP_FILENAME, std::ios::binary | std::ios::ate);
        if (!file.is_open()) return;

        std::streampos fileSize = file.tellg();
        size_t bytesToRead = MAX_CAPACITY;
        if (fileSize < static_cast<std::streampos>(bytesToRead)) {
            bytesToRead = static_cast<size_t>(fileSize);
        }

        std::streampos startPos = fileSize - static_cast<std::streampos>(bytesToRead);
        file.seekg(startPos);
        file.read(data, bytesToRead);
        file.close();

        top = bytesToRead;
        fs::resize_file(DUMP_FILENAME, static_cast<uintmax_t>(startPos));
    }

public:
    DataManager() : top(0) {}

    void push(char elem) {
        if (top == MAX_CAPACITY) {
            dumpToFile();
        }

        char toInsert = elem;
        // Замена знаков пунктуации на подчеркивание
        if (std::ispunct(static_cast<unsigned char>(elem))) {
            toInsert = '_';
        }

        // Сортировка по убыванию
        size_t i = 0;
        while (i < top && data[i] > toInsert) {
            i++;
        }

        for (size_t k = top; k > i; --k) {
            data[k] = data[k - 1];
        }

        data[i] = toInsert;
        top++;
    }

    void push(char elems[], size_t n) {
        for (size_t i = 0; i < n; ++i) {
            push(elems[i]);
        }
    }

    char peek() const {
        if (top == 0) throw std::out_of_range("Контейнер пуст");
        return data[top - 1];
    }

    char pop() {
        if (top == 0) {
            loadFromFile();
            if (top == 0) throw std::out_of_range("Контейнер пуст");
        }

        char val;
        if (top < 2) {
            val = data[top - 1];
            top--;
        }
        else {
            size_t targetIndex = top - 2;
            val = data[targetIndex];
            data[targetIndex] = data[top - 1];
            top--;
        }

        if (top == 0) loadFromFile();
        return val;
    }

    char popUpper() {
        char c = pop();
        return std::toupper(static_cast<unsigned char>(c));
    }

    char popLower() {
        char c = pop();
        return std::tolower(static_cast<unsigned char>(c));
    }


    const char* begin() const { return data; }
    const char* end() const { return data + top; }
};

// Главная функция Задания 1: Демонстрация DataManager
int main_task1() {
    setlocale(LC_ALL, "Russian");

    if (fs::exists(DUMP_FILENAME)) fs::remove(DUMP_FILENAME);

    try {
        std::cout << "=== Тест 1: Целые числа (Вариант 9) ===" << std::endl;
        DataManager<int> manager;
        manager.push(-9);

        int a[60] = { 0 };
        manager.push(a, 60);

        int x = manager.peek();
        std::cout << "Просмотр последнего (peek): " << x << "" << std::endl;

   
        for (int i = 1; i < 15; ++i) {
            manager.push(i);
        }

        x = manager.pop();
        std::cout << "Извлечение предпоследнего (pop): " << x << std::endl;

        std::cout << "Текущее содержимое буфера: ";
        std::copy(manager.begin(), manager.end(), std::ostream_iterator<int>(std::cout, " "));
        std::cout << "\n\n";

        
        std::cout << "=== Тест 2: Вещественные числа ===" << std::endl;
        DataManager<double> dblMgr;
        double dArr[] = { 1.1, 5.5, 3.3 };
    
        dblMgr.push(dArr, 3);

        std::cout << "Буфер: ";
        std::copy(dblMgr.begin(), dblMgr.end(), std::ostream_iterator<double>(std::cout, " "));

      
        std::cout << "\nИзвлечение предпоследнего: " << dblMgr.pop() << "\n\n";


        std::cout << "=== Тест 3: Символы (Char) ===" << std::endl;
        DataManager<char> char_manager;
   
        char_manager.push('h');
        char_manager.push('e');
        char_manager.push('l');
        char_manager.push('l');
        char_manager.push('o');
        char_manager.push(' ');
        char_manager.push('W');
        char_manager.push('o');
        char_manager.push('r');
        char_manager.push('l');
        char_manager.push('d');
        char_manager.push('!');

        std::cout << "Буфер символов: ";
        std::copy(char_manager.begin(), char_manager.end(), std::ostream_iterator<char>(std::cout, " "));
        std::cout << "\n";

        char ch = char_manager.popUpper();
        std::cout << "popUpper: " << ch << std::endl;

    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }

    return 0;
}