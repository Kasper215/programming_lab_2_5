#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <functional> 
#include <windows.h>  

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

int main_task4() {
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

    std::cout << "\n=== Книги в коллекции ===\n";
    for (const auto* book : books) {
        std::cout << book->getAuthor() << " \"" << book->getName() << "\" (" << book->getYear() << ")\n";
    }

 
    
    using namespace std::placeholders;
    
    int count = std::count_if(books.begin(), books.end(),
        std::bind(std::greater<int>(),
            std::bind(&Book::getYear, _1),
            2009
        )
    );

    std::cout << "\nКоличество книг новее 2009 года: " << count << std::endl;

 
    for (auto* book : books) {
        delete book;
    }

    return 0;
}
