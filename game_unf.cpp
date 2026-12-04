
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <random>
#include <stdexcept>
#include <fstream>

using namespace std;

class Hero {
protected:
    string name;
    int hp;
    int maxHp;
    int attack;
    bool defending;

public:
    Hero(string n, int health, int damage): name(n), hp(health), maxHp(health), attack(damage), defending(false) {}

    virtual ~Hero() = default;

    string getName() const {
        return name;
    }

    int getHp() const {
        return hp;
    }

    bool isAlive() const {
        return hp > 0;
    }

    virtual int getBaseDamage() const {
        return attack;
    }

    void defend() {
        defending = true;
        cout << name << " принимает защитную стойку!\n";
    }

    void takeDamage(int damage) {
        if (defending) {
            damage /= 2;
            defending = false;

            cout << name << " блокирует часть урона!\n";
        }

        hp -= damage;

        if (hp < 0)
            hp = 0;

        cout << name << " получает " << damage
             << " урона. HP: " << hp << "/" << maxHp << "\n";
    }

    void reset() {
        hp = maxHp;
        defending = false;
    }

    virtual void showInfo() const {
        cout << name
             << " | HP: " << hp
             << " | Атака: " << attack << "\n";
    }

    void setHp(int health) {
    if (health < 0)
        health = 0;

    if (health > maxHp)
        health = maxHp;

    hp = health;
    }

    void setDefending(bool state) {
        defending = state;
    }

    bool isDefending() const {
        return defending;
    }
    int getMaxHp() const {
        return maxHp;
    }
};


class Archer : public Hero {
public:
    Archer() : Hero("Лучник", 80, 25) {}

    int getBaseDamage() const override {
        return attack;
    }

    void showInfo() const override {
        cout << "Лучник | HP: " << hp
             << " | Атака: " << attack
             << " | Быстрый и меткий боец\n";
    }
};


class Warrior : public Hero {
public:
    Warrior() : Hero("Воин", 120, 20) {}

    int getBaseDamage() const override {
        return attack;
    }

    void showInfo() const override {
        cout << "Воин | HP: " << hp
             << " | Атака: " << attack
             << " | Обладает большим запасом здоровья\n";
    }
};


class Mage : public Hero {
public:
    Mage() : Hero("Маг", 90, 30) {}

    int getBaseDamage() const override {
        return attack;
    }

    void showInfo() const override {
        cout << "Маг | HP: " << hp
             << " | Атака: " << attack
             << " | Обладает мощной атакой\n";
    }
};


class GameManager {
private:
    vector<unique_ptr<Hero>> heroes;
    mt19937 rng;
    int playerIndex = -1;
    int enemyIndex = -1;
    bool playerTurnNow = true;
    bool battleInProgress = false;

    void saveGame() {
        if (!battleInProgress) {
            cout << "Сейчас нет активного боя!\n";
            return;
        }

        ofstream file("save.txt");

        if (!file.is_open()) {
            cout << "Ошибка открытия файла для сохранения!\n";
            return;
        }

        file << "ARENA_SAVE_V1\n";

        file << playerIndex << "\n";
        file << enemyIndex << "\n";

        file << heroes[playerIndex]->getHp() << "\n";
        file << heroes[enemyIndex]->getHp() << "\n";

        file << heroes[playerIndex]->isDefending() << "\n";
        file << heroes[enemyIndex]->isDefending() << "\n";

        file << playerTurnNow << "\n";

        file << rng << "\n";

        file.close();

    cout << "Игра успешно сохранена!\n";
    }

    int readNumber(int min, int max) {
        while (true) {
            try {
                string input;
                getline(cin, input);

                size_t pos;
                int number = stoi(input, &pos);

                if (pos != input.size())
                    throw invalid_argument("Некорректный ввод");

                if (number < min || number > max)
                    throw out_of_range("Число вне диапазона");

                return number;
            }
            catch (const exception&) {
                cout << "Ошибка! Введите число от "
                     << min << " до " << max << ": ";
            }
        }
    }

    int calculateDamage(Hero& hero) {
        uniform_int_distribution<int> distribution(-5, 5);

        int damage = hero.getBaseDamage()
                   + distribution(rng);

        return max(1, damage);
    }

    int selectHero() {
        cout << "\n===== ВЫБОР ГЕРОЯ =====\n";

        for (int i = 0; i < heroes.size(); i++) {
            cout << i + 1 << ". ";
            heroes[i]->showInfo();
        }

        cout << "0. Выход\n";
        cout << "Ваш выбор: ";

        return readNumber(0, 3);
    }

    int selectEnemy(int playerIndex) {
        cout << "\n===== ВЫБОР ПРОТИВНИКА =====\n";

        for (int i = 0; i < heroes.size(); i++) {
            if (i == playerIndex)
                continue;

            cout << i + 1 << ". ";
            heroes[i]->showInfo();
        }

        cout << "Ваш выбор: ";

        while (true) {
            int choice = readNumber(1, 3);

            if (choice - 1 != playerIndex)
                return choice - 1;

            cout << "Нельзя выбрать своего героя!\n";
            cout << "Выберите другого противника: ";
        }
    }

int playerTurn(Hero& player, Hero& enemy) {
    cout << "\nВаш ход!\n";
    cout << "1. Атака\n";
    cout << "2. Защита\n";
    cout << "3. Сохранить игру\n";
    cout << "4. Выйти в главное меню\n";
    cout << "Выберите действие: ";

    int choice = readNumber(1, 4);

        if (choice == 1) {
            int damage = calculateDamage(player);

            cout << player.getName()
            << " атакует противника!\n";

        enemy.takeDamage(damage);
        return 1;
        }
        else if (choice == 2) {
            player.defend();
            return 1;
        }
        else if (choice == 3) {
            saveGame();
            return 0;
        }
        else {
            return -1;
        }
    }

    void enemyTurn(Hero& enemy, Hero& player) {
        uniform_int_distribution<int> action(1, 2);

        int choice = action(rng);

        cout << "\nХод противника!\n";

        if (choice == 1) {
            int damage = calculateDamage(enemy);

            cout << enemy.getName()
                 << " атакует!\n";

            player.takeDamage(damage);
        }
        else {
            enemy.defend();
        }
    }

    void continueBattle() {
        Hero& player = *heroes[playerIndex];
        Hero& enemy = *heroes[enemyIndex];

        while (player.isAlive() && enemy.isAlive()) {

            if (playerTurnNow) {
                int result = playerTurn(player, enemy);

                if (result == -1) {
                    cout << "\nВозвращение в главное меню...\n";
                    return;
                }

                if (result == 1) {
                    playerTurnNow = false;
                }
            }
            else {
                enemyTurn(enemy, player);
                playerTurnNow = true;
            }

            cout << "\n----------------------------\n";
            cout << player.getName()
            << " HP: " << player.getHp() << "\n";
            cout << enemy.getName()
            << " HP: " << enemy.getHp() << "\n";
            cout << "----------------------------\n";
        }

        if (player.isAlive()) {
            cout << "\nПОБЕДА! Вы выиграли сражение!\n";
        }
        else {
            cout << "\nПОРАЖЕНИЕ! Ваш герой пал.\n";
            cout << "Игра окончена.\n";
        }

        battleInProgress = false;
}

    void startBattle(Hero& player, Hero& enemy) {
        player.reset();
        enemy.reset();

        battleInProgress = true;

        cout << "\n============================\n";
        cout << "       НАЧАЛО БОЯ!\n";
        cout << "============================\n";

        cout << player.getName()
            << " VS " << enemy.getName() << "\n";

        uniform_int_distribution<int> turnOrder(0, 1);

        playerTurnNow = turnOrder(rng) == 0;

        if (playerTurnNow) {
            cout << "Первым ходит игрок!\n";
        }
        else {
            cout << "Первым ходит противник!\n";
        }

        continueBattle();
    }
    void loadGame() {
        ifstream file("save.txt");

        if (!file.is_open()) {
            cout << "Не удалось открыть файл сохранения!\n";
            return;
        }

        string version;
        int savedPlayerIndex;
        int savedEnemyIndex;
        int playerHp;
        int enemyHp;
        int playerDefending;
        int enemyDefending;
        int savedPlayerTurn;

        file >> version
        >> savedPlayerIndex
        >> savedEnemyIndex
        >> playerHp
        >> enemyHp
        >> playerDefending
        >> enemyDefending
        >> savedPlayerTurn;

    mt19937 savedRng;

    if (version != "ARENA_SAVE_V1" ||
        !file ||
        !(file >> savedRng)) {
        cout << "Файл сохранения повреждён!\n";
        return;
    }

    if (savedPlayerIndex < 0 || savedPlayerIndex >= heroes.size() ||
        savedEnemyIndex < 0 || savedEnemyIndex >= heroes.size() ||
        savedPlayerIndex == savedEnemyIndex ||
        playerHp < 0 || playerHp > heroes[savedPlayerIndex]->getMaxHp() ||
        enemyHp < 0 || enemyHp > heroes[savedEnemyIndex]->getMaxHp() ||
        (playerDefending != 0 && playerDefending != 1) ||
        (enemyDefending != 0 && enemyDefending != 1) ||
        (savedPlayerTurn != 0 && savedPlayerTurn != 1)) {

        cout << "Данные сохранения некорректны!\n";
        return;
    }

    playerIndex = savedPlayerIndex;
    enemyIndex = savedEnemyIndex;

    heroes[playerIndex]->setHp(playerHp);
    heroes[enemyIndex]->setHp(enemyHp);

    heroes[playerIndex]->setDefending(playerDefending);
    heroes[enemyIndex]->setDefending(enemyDefending);

    playerTurnNow = savedPlayerTurn;

    rng = savedRng;

    battleInProgress = true;

    cout << "\nСохранение успешно загружено!\n";
    cout << heroes[playerIndex]->getName()
         << " VS "
         << heroes[enemyIndex]->getName() << "\n";

    continueBattle();
    }

public:
    GameManager() : rng(random_device{}()) {
        heroes.push_back(make_unique<Archer>());
        heroes.push_back(make_unique<Warrior>());
        heroes.push_back(make_unique<Mage>());
    }

    void run() {
        cout << "============================\n";
        cout << "       АРЕНА ГЕРОЕВ\n";
        cout << "============================\n";

        while (true) {
            cout << "\n===== ГЛАВНОЕ МЕНЮ =====\n";
            cout << "1. Начать новую игру\n";
            cout << "2. Загрузить сохранение\n";
            cout << "0. Выход из игры\n";
            cout << "Ваш выбор: ";

            int choice = readNumber(0, 2);

            if (choice == 0) {
                cout << "Выход из игры. До свидания!\n";
                break;
            }

            if (choice == 2) {
                loadGame();
                continue;
            }

            int selectedPlayer = selectHero();

            if (selectedPlayer == 0) {
                cout << "Возврат в главное меню.\n";
                continue;
            }

            playerIndex = selectedPlayer - 1;

            cout << "\nВы выбрали: "
                << heroes[playerIndex]->getName() << "\n";

            int selectedEnemy = selectEnemy(playerIndex);

            enemyIndex = selectedEnemy;

            startBattle(
                *heroes[playerIndex],
                *heroes[enemyIndex]
            );

        cout << "\nБой завершен! Возвращение в меню.\n";
    }
}
};

int main() {
    try {
        setlocale(LC_ALL, "");

        GameManager game;
        game.run();
    }
    catch (const exception& e) {
        cerr << "Критическая ошибка: "
             << e.what() << "\n";
        return 1;
    }

    return 0;
}
