#include <iostream>
#include <fstream>
#include <string>
#include <random>
#include <algorithm>
#include <limits>
#include <cstdlib>

using namespace std;

// parameters
const string SAVE_FILE = "hammurabi_save.txt";
const int TOTAL_ROUNDS = 10;
const int WHEAT_PER_PERSON = 20;
const int ACRES_PER_PERSON = 10;
const double SEED_PER_ACRE = 0.5;

struct GameState {
    int round = 1;            
    int population = 100;
    int wheat = 2800;
    int acres = 1000;
    int price = 20;           // for current round
    int harvestPerAcre = 3;   // for prev round
    int harvestTotal = 0;
    int ratsAte = 0;
    int starved = 0;          // for prev round
    int arrived = 0;          // for prev round
    bool plague = false;
    double totalStarvedPercent = 0; 
};

// make random
mt19937 rng(random_device{}());

// чтобы в коде ссылаться на одну функцию рандома
int randRange(int a, int b) {
    return uniform_int_distribution<int>(a, b)(rng);
}

bool saveGame(const GameState& s) {
    ofstream f(SAVE_FILE);
    if (!f) return false;
    f << s.round << ' ' << s.population << ' ' << s.wheat << ' ' << s.acres << ' '
      << s.price << ' ' << s.harvestPerAcre << ' ' << s.harvestTotal << ' '
      << s.ratsAte << ' ' << s.starved << ' ' << s.arrived << ' '
      << (s.plague ? 1 : 0) << ' ' << s.totalStarvedPercent << '\n';
    return true;
}

bool loadGame(GameState& s) {
    ifstream f(SAVE_FILE);
    if (!f) return false;
    int pl;
    f >> s.round >> s.population >> s.wheat >> s.acres >> s.price
      >> s.harvestPerAcre >> s.harvestTotal >> s.ratsAte >> s.starved
      >> s.arrived >> pl >> s.totalStarvedPercent;
    if (!f) return false;
    s.plague = pl != 0;
    return true;
}

void deleteSave() {
    ofstream f(SAVE_FILE, ios::trunc); 
}

bool hasSave() {
    ifstream f(SAVE_FILE);
    GameState tmp;
    if (f.good())
    {
        return loadGame(tmp);
    }
    else
    {
        return false;
    }
        
}

// Read and check number
bool readInt(const string& prompt, int& value) {
    while (true) {
        cout << prompt;
        if (cin >> value) return true;
        if (cin.eof()) return false;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Повелитель, введи целое число!\n";
    }
}

void printReport(const GameState& s) {
    cout << "\nМой повелитель, соизволь поведать тебе\n";
    cout << "  в году " << s.round << " твоего высочайшего правления\n";
    if (s.starved > 0)
        cout << "  " << s.starved << " человек умерли с голоду";
    if (s.arrived > 0)
        cout << (s.starved > 0 ? ", и " : "  ") << s.arrived
             << " человек прибыли в наш великий город";
    if (s.starved > 0 || s.arrived > 0) cout << ";\n";
    if (s.plague) cout << "  Чума уничтожила половину населения;\n";
    cout << "  Население города сейчас составляет " << s.population << " человек;\n";
    if (s.round > 1) {
        cout << "  Мы собрали " << s.harvestTotal << " бушелей пшеницы, по "
             << s.harvestPerAcre << " бушеля с акра;\n";
        cout << "  Крысы истребили " << s.ratsAte << " бушелей пшеницы, оставив "
             << s.wheat << " бушеля в амбарах;\n";
    } else {
        cout << "  В амбарах " << s.wheat << " бушелей пшеницы;\n";
    }
    cout << "  Город сейчас занимает " << s.acres << " акров;\n";
    cout << "  1 акр земли стоит сейчас " << s.price << " бушель.\n";
}

void printResult(const GameState& s) {
    double P = s.totalStarvedPercent / TOTAL_ROUNDS;
    double L = s.population > 0 ? double(s.acres) / s.population : 0;
    cout << "\n=== Итоги правления ===\n";
    cout << "Среднегодовой процент умерших от голода: " << P << "%\n";
    cout << "Акров земли на одного жителя: " << L << "\n\n";
    if (P > 33 && L < 7)
        cout << "Из-за вашей некомпетентности в управлении, народ устроил бунт, и изгнал вас из города. "
                "Теперь вы вынуждены влачить жалкое существование в изгнании.\n";
    else if (P > 10 && L < 9)
        cout << "Вы правили железной рукой, подобно Нерону и Ивану Грозному. "
                "Народ вздохнул с облегчением, и никто больше не желает видеть вас правителем.\n";
    else if (P > 3 && L < 10)
        cout << "Вы справились вполне неплохо, у вас, конечно, есть недоброжелатели, "
                "но многие хотели бы увидеть вас во главе города снова.\n";
    else
        cout << "Фантастика! Карл Великий, Дизраэли и Джефферсон вместе не справились бы лучше.\n";
}

// Возвращает false, если игрок вышел/ввод закончился.
bool askDecisions(const GameState& s, int& buy, int& eat, int& sow) {
    while (true) {
        int sell = 0;
        if (!readInt("Сколько акров земли повелеваешь купить? ", buy)) return false;
        if (buy < 0) { cout << "Повелитель, число не может быть отрицательным!\n"; continue; }
        if (buy == 0) {
            if (!readInt("Сколько акров земли повелеваешь продать? ", sell)) return false;
            if (sell < 0) { cout << "Повелитель, число не может быть отрицательным!\n"; continue; }
        }
        if (!readInt("Сколько бушелей пшеницы повелеваешь съесть? ", eat)) return false;
        if (!readInt("Сколько акров земли повелеваешь засеять? ", sow)) return false;
        if (eat < 0 || sow < 0) {
            cout << "Повелитель, число не может быть отрицательным!\n"; continue;
        }

        int acresAfter = s.acres + buy - sell;
        long long wheatAfter = (long long)s.wheat - (long long)buy * s.price
                               + (long long)sell * s.price;

        bool ok = true;
        if (sell > s.acres) ok = false;
        else if (wheatAfter < 0) ok = false;
        else if (eat > wheatAfter) ok = false;
        else if (sow > acresAfter) ok = false;
        else if (sow * SEED_PER_ACRE > wheatAfter - eat) ok = false;
        else if (sow > s.population * ACRES_PER_PERSON) ok = false;

        if (!ok) {
            cout << "\nО, повелитель, пощади нас! У нас только " << s.population
                 << " человек, " << s.wheat << " бушелей пшеницы и "
                 << s.acres << " акров земли!\n\n";
            continue;
        }
        // применяем куплю/продажу
        // (изменение состояния делает вызывающий код через buy -> чистая разница)
        buy = buy - sell; // buy > 0 покупка, < 0 продажа
        return true;
    }
}

// Возвращает true, если игра окончена (проигрыш)
bool playRound(GameState& s, int buy, int eat, int sow) {
    // купля/продажа
    s.acres += buy;
    s.wheat -= buy * s.price;
    // еда
    s.wheat -= eat;
    // посев
    s.wheat -= (int)(sow * SEED_PER_ACRE);

    // урожай
    s.harvestPerAcre = randRange(1, 6);
    s.harvestTotal = sow * s.harvestPerAcre;
    s.wheat += s.harvestTotal;

    // крысы
    int maxRats = (int)(0.07 * s.wheat);
    s.ratsAte = randRange(0, maxRats);
    s.wheat -= s.ratsAte;

    // голод
    int fed = eat / WHEAT_PER_PERSON;
    s.starved = max(0, s.population - fed);
    double starvedPercent = s.population > 0 ? 100.0 * s.starved / s.population : 0;
    if (starvedPercent > 45) {
        cout << "\nБолее 45% населения умерло от голода за год (" << s.starved
             << " из " << s.population << ")! Народ низложил вас.\n";
        return true;
    }
    s.totalStarvedPercent += starvedPercent;
    s.population -= s.starved;

    // прибывшие
    int arrived = (int)(s.starved / 2.0 + (5 - s.harvestPerAcre) * s.wheat / 600.0 + 1);
    s.arrived = max(0, min(50, arrived));
    s.population += s.arrived;

    // чума
    s.plague = randRange(1, 100) <= 15;
    if (s.plague) s.population /= 2;

    // следующий раунд
    s.round++;
    s.price = randRange(17, 26);
    return false;
}

int main() {
    system("chcp 65001");
    GameState s;
    bool started = false;

    if (hasSave()) {
        cout << "Найдено сохранение. Продолжить игру? (1 - продолжить, 0 - начать заново): ";
        int c;
        if (cin >> c && c == 1) {
            started = loadGame(s);
            if (!started) cout << "Не удалось загрузить сохранение, начинаем заново.\n";
        }
    }
    if (!started) {
        s = GameState();
        s.price = randRange(17, 26);
        deleteSave();
    }

    while (s.round <= TOTAL_ROUNDS) {
        printReport(s);

        int choice;
        if (!readInt("\nПродолжить (1) или выйти с сохранением (0)? ", choice)) {
            saveGame(s);
            return 0;
        }
        if (choice == 0) {
            if (saveGame(s)) cout << "Прогресс сохранён. До встречи, повелитель!\n";
            else cout << "Ошибка сохранения!\n";
            return 0;
        }

        cout << "Что пожелаешь, повелитель?\n";
        int buy, eat, sow;
        if (!askDecisions(s, buy, eat, sow)) {
            saveGame(s);
            return 0;
        }

        if (playRound(s, buy, eat, sow)) {
            deleteSave();
            return 0;
        }
    }

    printResult(s);
    deleteSave();
    return 0;
}