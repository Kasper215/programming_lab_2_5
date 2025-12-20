#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <clocale>
#include <windows.h>

// Класс Книга
class Book {
    std::string name;
    std::string author;
    int year;
public:
    Book(std::string n, std::string a, int y) : name(n), author(a), year(y) {}
    std::string getName() const { return name; }
    std::string getAuthor() const { return author; }
    int getYear() const { return year; }
};

// Функтор для сортировки книг по автору (первичный ключ) и названию (вторичный ключ)
struct BookSorter {
    bool operator()(const Book* a, const Book* b) const {
        if (a->getAuthor() != b->getAuthor()) {
            return a->getAuthor() < b->getAuthor();
        }
        return a->getName() < b->getName();
    }
};

// Функтор для поиска книг в диапазоне лет
struct BookFinder {
    int minYear, maxYear;
    BookFinder(int min, int max) : minYear(min), maxYear(max) {}
    bool operator()(const Book* book) const {
        return book->getYear() >= minYear && book->getYear() <= maxYear;
    }
};

// Главная функция Задания 3: Коллекция книг
int main_task3() {
    // Установка кодировки UTF-8 для консоли, чтобы русский текст отображался корректно
    SetConsoleOutputCP(65001);
    
    std::vector<Book*> books;
    books.push_back(new Book("Война и мир", "Толстой Л.Н.", 2010));
    books.push_back(new Book("Подросток", "Достоевский Ф.М.", 2004));
    books.push_back(new Book("Обрыв", "Гончаров И.А.", 2010));
    books.push_back(new Book("Анна Каренина", "Толстой Л.Н.", 1999));
    books.push_back(new Book("Обыкновенная история", "Гончаров И.А.", 2011));
    books.push_back(new Book("Утраченные иллюзии", "Бальзак О.", 2009));
    books.push_back(new Book("Оливер Твист", "Диккенс Ч.", 2001));
    books.push_back(new Book("Фауст", "Гёте И.В.", 2010));
    books.push_back(new Book("Лилия долины", "Бальзак О.", 1998));

    std::cout << "\nКниги в алфавитном порядке:\n\n";
    
    BookSorter book_sorter;
    std::sort(books.begin(), books.end(), book_sorter);
    
    std::vector<Book*>::iterator i;
    for (i = books.begin(); i != books.end(); ++i)
    {
        std::cout << (*i)->getAuthor() << " \""
            << (*i)->getName() << "\"" << std::endl;
    }

    BookFinder book_finder(2005, 2014);
    std::vector<Book*>::iterator finder = std::find_if(books.begin(), books.end(), book_finder);
    
    std::cout << "\nКниги в диапазоне года издания 2005 - 2014:\n\n";
    while (finder != books.end())
    {
        std::cout << (*finder)->getAuthor() << " \""
            << (*finder)->getName() << "\"" << std::endl;
        finder = std::find_if(++finder, books.end(), book_finder);
    }

    // Очистка памяти
    for (i = books.begin(); i != books.end(); ++i)
    {
        delete (*i);
    }

    return 0;
}