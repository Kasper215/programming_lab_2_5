#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <cstring>
#include <vector>
#include <string>
#include <algorithm>
#include <map>
#include <cctype>

// Максимальная длина строки буфера
const size_t MAXLEN = 1000;

// Главная функция Задания 2: Частотный анализ слов
int main_task2() {
    std::ifstream f("Sonnets.txt");
    if (!f.is_open()) {
        std::cerr << "Error: Could not open Sonnets.txt" << std::endl;
        return 1;
    }

    std::map<std::string, int> counts;
    char text[MAXLEN];

    // Считываем файл построчно
    while (f.getline(text, MAXLEN)) {
        char* substr = std::strtok(text, " .,:!;?-\t\r\n");
        
        while (substr != 0) {
            std::string word = substr;

            // Преобразование к нижнему регистру
            std::transform(word.begin(), word.end(), word.begin(), 
                           [](unsigned char c){ return std::tolower(c); });

            // Фильтр: длина слова > 3 букв
            if (word.length() > 3) {
                counts[word]++;
            }

            substr = std::strtok(NULL, " .,:!;?-\t\r\n");
        }
    }
    f.close();

    // Перенос в вектор для сортировки
    // Фильтр: встречаются не менее 7 раз
    std::vector<std::pair<std::string, int>> sortedWords;
    for (const auto& pair : counts) {
        if (pair.second >= 7) {
            sortedWords.push_back(pair);
        }
    }

    // Сортировка по убыванию частоты
    std::sort(sortedWords.begin(), sortedWords.end(), 
              [](const std::pair<std::string, int>& a, const std::pair<std::string, int>& b) {
                  return a.second > b.second; 
              });

    // Вывод результатов
    for (const auto& pair : sortedWords) {
        std::cout << pair.first << " " << pair.second << std::endl;
    }

    return 0;
}
