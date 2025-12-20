#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <stdexcept>
#include <windows.h>

// Шаблонный класс Кеш
template <typename T>
class Cache {
    std::vector<T> data;
public:
    void put(T elem) {
        data.push_back(elem);
    }
    void operator+=(T elem) {
        put(elem);
    }
    bool contains(T elem) const {
        return std::find(data.begin(), data.end(), elem) != data.end();
    }
};

// Специализация Кеша для строк
template <>
class Cache<std::string> {
    std::vector<std::string> data;
public:
    void put(std::string elem) {
        if (data.size() >= 100) {
            throw std::overflow_error("Cache full: limit 100 strings");
        }
        data.push_back(elem);
    }
    void operator+=(std::string elem) {
        put(elem);
    }
    bool contains(std::string elem) const {
        if (data.empty()) return false;
        if (elem.empty()) return false;
        char target = elem[0];
        for (const auto& s : data) {
            if (!s.empty() && s[0] == target) {
                return true;
            }
        }
        return false;
    }
};

// Главная функция Задания 5: Демонстрация Кеша
int main_task5() {
    SetConsoleOutputCP(65001);
    
    std::cout << "=== Task 5: Cache Template ===\n\n";

    std::cout << "--- Testing Cache<int> ---\n";
    Cache<int> cache;
    cache.put(1);
    cache.put(2);
    cache.put(3);
    cache += 5; 
    
    std::cout << "Added: 1, 2, 3, 5\n";
    std::cout << "Cache<int> contains 5? " << cache.contains(5) << " (Expected: 1)\n";
    std::cout << "Cache<int> contains 99? " << cache.contains(99) << " (Expected: 0)\n";

    std::cout << "\n--- Testing Cache<std::string> ---\n";
    Cache<std::string> voc;
    try {
        voc.put("OK");
        std::cout << "Added 'OK'\n";
        
        bool result = voc.contains("Only");
        std::cout << "Cache<string> contains 'Only' (matching 'OK' by first char)? " 
                  << result << " (Expected: 1)\n";
                  
        result = voc.contains("Apple");
        std::cout << "Cache<string> contains 'Apple'? " 
                  << result << " (Expected: 0)\n";

    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }

    return 0;
}
