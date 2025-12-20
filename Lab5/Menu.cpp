#include <iostream>
#include <windows.h>
#include "Tasks.h"

// Точка входа в программу: Меню выбора заданий
int main() {
    // Set console output to UTF-8 for all tasks
    SetConsoleOutputCP(65001);

    int choice = 0;
    while (true) {
        std::cout << "\n=== Lab 5 Launcher ===\n";
        std::cout << "1. Run Task 1 (DataManager - Variant 9)\n";
        std::cout << "2. Run Task 2 (Word Frequency)\n";
        std::cout << "3. Run Task 3 (Book Collection)\n";
        std::cout << "4. Run Task 4 (Count Books > 2009)\n";
        std::cout << "5. Run Task 5 (Cache Template)\n";
        std::cout << "6. Run Task 6 (Blackjack STL)\n";
        std::cout << "0. Exit\n";
        std::cout << "Select task: ";
        
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            continue;
        }

        std::cout << "\n";
        switch (choice) {
            case 1:
                main_task1();
                break;
            case 2:
                main_task2();
                break;
            case 3:
                main_task3();
                break;
            case 4:
                main_task4();
                break;
            case 5:
                main_task5();
                break;
            case 6:
                main_task6();
                break;
            case 0:
                std::cout << "Exiting...\n";
                return 0;
            default:
                std::cout << "Invalid choice. Try again.\n";
        }
        std::cout << "\n----------------------------------------\n";
    }
}
