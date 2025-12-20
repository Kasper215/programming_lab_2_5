#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <random>
#include <ctime>
#include <iomanip>
#include <exception>
#include <windows.h>

using namespace std;


class Card;
class Deck;

enum class Suit { Hearts, Diamonds, Clubs, Spades };
enum class Rank {
    Two = 2, Three, Four, Five, Six, Seven, Eight, Nine, Ten,
    Jack, Queen, King, Ace
};

class BustException : public exception {
public:
    const char* what() const noexcept override {
        return "Перебор! Сумма очков превысила 21.";
    }
};

class Card {
private:
    Rank rank;
    Suit suit;
public:
    Card(Rank r, Suit s) : rank(r), suit(s) {}
    int getValue() const {
        if (rank >= Rank::Two && rank <= Rank::Ten) {
            return static_cast<int>(rank);
        }
        if (rank >= Rank::Jack && rank <= Rank::King) {
            return 10;
        }
        return 11;
    }
    Rank getRank() const { return rank; }
    friend ostream& operator<<(ostream& os, const Card& card);
};

ostream& operator<<(ostream& os, const Card& card) {
    if (card.rank >= Rank::Two && card.rank <= Rank::Ten) {
        os << static_cast<int>(card.rank);
    }
    else {
        switch (card.rank) {
        case Rank::Jack: os << "J"; break;
        case Rank::Queen: os << "Q"; break;
        case Rank::King: os << "K"; break;
        case Rank::Ace: os << "A"; break;
        }
    }
    switch (card.suit) {
    case Suit::Spades:   os << "♠"; break; 
    case Suit::Clubs:    os << "♣"; break; 
    case Suit::Diamonds: os << "♦"; break; 
    case Suit::Hearts:   os << "♥"; break; 
    }
    return os;
}

// Класс Колода карт
class Deck {
private:
    vector<Card> cards;
public:
    Deck() {
        for (int d = 0; d < 4; ++d) {
            for (int s = 0; s < 4; ++s) {
                for (int r = 2; r <= 14; ++r) {
                    cards.emplace_back(static_cast<Rank>(r), static_cast<Suit>(s));
                }
            }
        }
    }
    void shuffleDeck() {
        static mt19937 rng(static_cast<unsigned>(time(nullptr)));
        shuffle(cards.begin(), cards.end(), rng);
    }
    Card draw() {
        if (cards.empty()) {
            throw runtime_error("Колода пуста!");
        }
        Card c = cards.back();
        cards.pop_back();
        return c;
    }
    size_t size() const { return cards.size(); }
};

// Класс Рука (карты игрока/дилера)
class Hand {
public:
    vector<Card> cards;
    bool isBusted = false;
    bool isStand = false;
    int bet = 0;
    void addCard(const Card& c) {
        cards.push_back(c);
        if (getScore() > 21) {
            isBusted = true;
            throw BustException();
        }
    }
    int getScore() const {
        int score = 0;
        int aces = 0;
        for (const auto& c : cards) {
            int val = c.getValue();
            if (val == 11) aces++;
            score += val;
        }
        while (score > 21 && aces > 0) {
            score -= 10;
            aces--;
        }
        return score;
    }
    void clear() {
        cards.clear();
        isBusted = false;
        isStand = false;
    }
    bool canSplit() const {
        return cards.size() == 2 && cards[0].getValue() == cards[1].getValue();
    }
    bool sameRank() const {
        return cards.size() == 2 && cards[0].getRank() == cards[1].getRank();
    }
};

class Person {
protected:
    string name;
public:
    Person(string n) : name(n) {}
    virtual void playTurn(Deck& deck) = 0;
    virtual ~Person() {}
};

// Класс Дилер
class Dealer : public Person {
public:
    Hand hand;
    Dealer() : Person("Дилер") {}
    void playTurn(Deck& deck) override {
        try {
            while (hand.getScore() < 17) {
                hand.addCard(deck.draw());
            }
        }
        catch (const BustException&) {
        }
    }
    void printFirstCard() const {
        cout << "Дилер: " << hand.cards[0] << " ??" << endl;
    }
    void printHand() const {
        cout << "Дилер: ";
        for (const auto& c : hand.cards) cout << c << " ";
        cout << "(" << hand.getScore() << ")" << endl;
    }
};

// Класс Игрок
class Player : public Person {
public:
    vector<Hand> hands;
    int totalMoney;
    Player(int money) : Person("Игрок"), totalMoney(money) {}
    void reset() {
        hands.clear();
        hands.resize(1);
    }
    void playTurn(Deck& deck) override {
        for (size_t i = 0; i < hands.size(); ++i) {
            bool turnOver = false;
            while (!turnOver && !hands[i].isBusted && !hands[i].isStand) {
                printStatus(i);
                cout << "1. Хватит (Stand)\n2. Еще (Hit)\n";
                if (hands[i].cards.size() == 2 && hands[i].sameRank() && hands.size() == 1) {
                    cout << "3. Сплит (Split)?\n";
                }
                int choice;
                cin >> choice;
                if (cin.fail()) {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    continue;
                }

                if (choice == 1) {
                    hands[i].isStand = true;
                    turnOver = true;
                }
                else if (choice == 2) {
                    try {
                        hands[i].addCard(deck.draw());
                        cout << "Вы взяли: " << hands[i].cards.back() << endl;
                        if (hands[i].getScore() == 21) {
                            cout << "21! Автоматически хватит." << endl;
                            hands[i].isStand = true;
                            turnOver = true;
                        }
                    }
                    catch (const BustException&) {
                        printStatus(i);
                        cout << "Перебор! (" << hands[i].getScore() << ")" << endl;
                        turnOver = true;
                    }
                }
                else if (choice == 3 && hands[i].cards.size() == 2 && hands[i].sameRank() && hands.size() == 1) {
                    performSplit(deck);
                }
                else {
                    cout << "Неверный выбор." << endl;
                }
            }
        }
    }
    void performSplit(Deck& deck) {
        if (totalMoney < hands[0].bet * 2) {
            cout << "Недостаточно средств для сплита!" << endl;
            return;
        }
        cout << "--- СПЛИТ ---" << endl;
        hands.resize(2);
        Card c = hands[0].cards[1];
        hands[0].cards.pop_back();
        hands[1].cards.push_back(c);
        hands[1].bet = hands[0].bet;
        try {
            hands[0].addCard(deck.draw());
            hands[1].addCard(deck.draw());
        }
        catch (const BustException&) {}
        printStatus(0);
        cout << "Рука 1 разделилась. Теперь у вас две руки." << endl;
    }
    void printStatus(size_t handIdx) const {
        cout << "Кошелек: " << totalMoney << endl;
        if (hands.size() > 1) cout << "Рука #" << handIdx + 1 << endl;
        cout << "Вы: ";
        for (const auto& c : hands[handIdx].cards) cout << c << " ";
        cout << " (" << hands[handIdx].getScore() << ")" << endl;
    }
};

// Класс Игра (Блек-джек)
class Game {
    Deck deck;
    Dealer dealer;
    Player player;
public:
    Game() : player(1000) { // Money start 1000
        deck.shuffleDeck();
    }
    void showDecksInfo() {
        cout << "В шузе осталось карт: " << deck.size() << endl;
    }
    void playRound() {
        player.reset();
        dealer.hand.clear();
        if (deck.size() < 20) {
            cout << "Перетасовка колоды..." << endl;
            deck = Deck();
            deck.shuffleDeck();
        }
        int bet;
        do {
            cout << "Ваша ставка? (Доступно: " << player.totalMoney << "): ";
            cin >> bet;
            if (cin.fail()) { cin.clear(); cin.ignore(1000, '\n'); bet = 0; }
        } while (bet <= 0 || bet > player.totalMoney);
        player.hands[0].bet = bet;
        try {
            player.hands[0].addCard(deck.draw());
            dealer.hand.addCard(deck.draw());
            player.hands[0].addCard(deck.draw());
            dealer.hand.addCard(deck.draw());
        }
        catch (const BustException&) {}
        showDecksInfo();
        dealer.printFirstCard();
        player.playTurn(deck);
        bool allBusted = true;
        for (const auto& h : player.hands) {
            if (!h.isBusted) allBusted = false;
        }
        if (allBusted) {
            cout << "Все ваши руки сгорели. Дилер выиграл." << endl;
            for (const auto& h : player.hands) player.totalMoney -= h.bet;
        }
        else {
            cout << "Ход дилера..." << endl;
            dealer.printHand();
            dealer.playTurn(deck);
            dealer.printHand();
            for (size_t i = 0; i < player.hands.size(); ++i) {
                Hand& ph = player.hands[i];
                if (player.hands.size() > 1) cout << "--- Результат Руки #" << i + 1 << " ---" << endl;
                if (ph.isBusted) {
                    cout << "Перебор! Вы проиграли ставку " << ph.bet << endl;
                    player.totalMoney -= ph.bet;
                }
                else if (dealer.hand.isBusted) {
                    cout << "Дилер перебрал! Вы выиграли " << ph.bet << endl;
                    player.totalMoney += ph.bet;
                }
                else {
                    int pScore = ph.getScore();
                    int dScore = dealer.hand.getScore();
                    cout << "Вы: " << pScore << ", Дилер: " << dScore << " -> ";
                    if (pScore > dScore) {
                        cout << "Победа!" << endl;
                        player.totalMoney += ph.bet;
                    }
                    else if (pScore < dScore) {
                        cout << "Поражение." << endl;
                        player.totalMoney -= ph.bet;
                    }
                    else {
                        cout << "Ровно (Push). Ставка возвращается." << endl;
                    }
                }
            }
        }
        cout << "Баланс: " << player.totalMoney << endl;
    }
    void run() {
        while (player.totalMoney > 0) {
            playRound();
            cout << "Сыграть еще? (1 - Да, 0 - Нет): ";
            int c;
            cin >> c;
            if (c != 1) break;
        }
        if (player.totalMoney <= 0) cout << "Вы банкрот!" << endl;
    }
};

class IFormattable {
public:
    virtual std::string format() const = 0;
    virtual ~IFormattable() = default;
};

void prettyPrint(const IFormattable& object) {
    std::string s = object.format();
    cout << "PrettyPrint: " << s << endl;
}

class DeckClassAdapter : public IFormattable, public Deck {
public:
    DeckClassAdapter() : Deck() {}
    std::string format() const override {
        return "Deck Class Adapter: Contains " + std::to_string(size()) + " cards.";
    }
};

class DeckObjectAdapter : public IFormattable {
private:
    Deck& deck;
public:
    DeckObjectAdapter(Deck& d) : deck(d) {}
    std::string format() const override {
        return "Deck Object Adapter: Wraps deck with " + std::to_string(deck.size()) + " cards.";
    }
};

// Главная функция Задания 6: Игра Блек-джек (STL)
int main_task6() {

    cout << "Демонстрация паттерна Адаптер:" << endl;
    DeckClassAdapter classAdapter;
    classAdapter.shuffleDeck();
    prettyPrint(classAdapter);
    Deck myDeck;
    DeckObjectAdapter objectAdapter(myDeck);
    prettyPrint(objectAdapter);
    
    cout << "\n--- Запуск игры ---" << endl;
    try {
        Game game;
        game.run();
    }
    catch (const exception& e) {
        cerr << "Ошибка: " << e.what() << endl;
    }

    return 0;
}
