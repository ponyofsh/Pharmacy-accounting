#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <map>

using namespace std;

//ФУНКЦИЯ МЕНЮ
void showMenu() {

    cout << "\n====== МЕНЮ ======\n";
    cout << "1. Показать товары\n";
    cout << "2. Купить товар\n";
    cout << "3. Пропустить дни\n";
    cout << "4. Помощь (как в аптеке)\n";
    cout << "0. Выход\n";

    cout << "Введите номер нужной услуги: ";
}

//ИНФОРМАЦИЯ ПО ТОВАРУ
class Product {

private:

    string name;
    int quantity; //количество
    int critical; //критический уровень
    int supply; //размер поставки
    int shelfLife; //срок годности товара
    int daysStored; //сколько дней товар уже хранится в аптеке
    bool expired; //истек ли срок годности товара? true/false

public:

    Product(string n, int q, int c, int s, int life)

        : name(n), quantity(q), critical(c),
          supply(s), shelfLife(life),
          daysStored(0), expired(false) {}

    string getName() const {

        return name;
    }

    int getQuantity() const {

        return quantity;
    }

    //ПОКАЗАТЬ ТОВАР
    void show(int index) {

        cout << "\nТовар №" << index + 1 << endl;
        cout << name << endl;

        if (expired)
            cout << "СТАТУС: ПРОСРОЧЕН\n";

        cout << "Количество: " << quantity << endl;
        cout << "Критический уровень: " << critical << endl;
        cout << "----------------------\n";
    }

    //ПОКУПКА
    bool buy(int amount) {

        if (expired) {

            cout << "❌ Товар просрочен\n";

            return false;
        }

        if (amount <= 0) {

            cout << "❌ Количество должно быть больше нуля\n";

            return false;
        }

        if (amount > quantity) {

            cout << "❌ Вы ввели слишком большое количество\n";
            cout << "Можно купить максимум: "
                 << quantity << endl;

            return false;
        }

        quantity -= amount;

        return true;
    }

    //АВТОЗАКАЗ
    void check() {

        if (quantity <= critical) {

            cout << "⚠️ Автозаказ товара: "
                 << name << endl;

            quantity += supply;

            expired = false;

            daysStored = 0;

            cout << "📦 Поступило "
                 << supply
                 << " шт.\n";
        }
    }

    //СЛЕДУЮЩИЙ ДЕНЬ
    void nextDay() {

        daysStored++;

        if (daysStored >= shelfLife) {

            cout << "❌ Просрочка товара: "
                 << name << endl;

            quantity = 0;

            expired = true;

            daysStored = 0;
        }
    }

    //СЛУЧАЙНЫЕ ПОКУПКИ
    void randomBuy() {

        if (!expired && quantity > 0) {
        // если товар не просрочен и он есть в наличии

            int r = rand() % 4;

            if (r > 0) {

                if (r > quantity)
                    r = quantity;

                quantity -= r;

                cout << "🛒 За день купили "
                     << r
                     << " шт. товара "
                     << name << endl;
            }
        }
    }
};

//АПТЕКА
class Pharmacy {

private:

    vector<Product> products; //динамический массив товаров
    //vector тк размер может меняться

    map<string, map<string, vector<string>>> categories;
    //map используется для хранения категорий товаров в формате
    //  «ключ–значение». Первый map хранит категории, второй — 
    // подкатегории, а vector<string> содержит список товаров. 

public:

    void addProduct(const Product& p) {
    //добавление товаров.
    //получить объект Product по ссылке и не изменять его 

        products.push_back(p);
        //метод push_back() добавляет товар в конец вектора products
    }

    //ПОКАЗАТЬ ВСЕ
    void showAll() {

        for (int i = 0; i < products.size(); i++) {
        //size - количество товаров в vector products

            products[i].show(i);
        }
    }

    //ПОИСК ПО НОМЕРУ
    Product* find(int number) {

        if (number < 1 || number > products.size()) {

            return nullptr;
        }

        return &products[number - 1];
    }

    //ПОКУПКА ТОВАРА
    void buyProduct(int number, int amount) {

        Product* p = find(number);

        if (!p) {

            cout << "❌ Товар с таким номером не найден\n";

            return;
        }

        while (true) {

            if (p->buy(amount)) {

                cout << "✅ Спасибо за покупку!\n";

                p->check();

                break;
            }

            cout << "Введите другое количество: ";

            if (!(cin >> amount) || cin.peek() != '\n') {
            // Функция peek() является встроенным методом потока ввода cin. 
            // Она позволяет посмотреть следующий символ во входном потоке, 
            // не извлекая его. Она используется для проверки 
            // отсутствия лишних символов после введённого числа
            // и обеспечения корректности пользовательского ввода.
                cin.clear(); //сбрасываем ошибку ввода
                cin.ignore(1000, '\n'); //удаляем весь неправильный ввод

                cout << "❌ Ошибка ввода\n";

                continue;
            }
        }
    }

    //ПРОПУСК ДНЕЙ
    void skipDays(int d) {

        while (d <= 0 || d > 35) {

            if (d <= 0) {

                cout << "❌ Введите положительное число дней\n";
            }

            else {

                cout << "❌ Можно пропустить максимум 35 дней\n";
            }

            cout << "Введите другое количество дней: ";

            if (!(cin >> d) || cin.peek() != '\n') {

                cin.clear();
                cin.ignore(1000, '\n');

                cout << "❌ Ошибка ввода\n";

                d = -1;

                continue;
            }
        }

        for (int i = 0; i < d; i++) {

            cout << "\n📅 День "
                 << i + 1
                 << endl;

            for (auto &p : products) {

                p.randomBuy();

                p.nextDay();

                p.check();
            }
        }

        cout << "\n⏩ Прошло дней: "
             << d
             << endl;
    }

    //КАТЕГОРИИ
    void initCategories() {

        categories["Травма"]["Рана"] =
        {"Перекись", "Йод", "Зеленка"};

        categories["Травма"]["Перевязка"] =
        {"Бинт", "Пластырь"};

        categories["Желудок"]["Отравление"] =
        {"Уголь", "Смекта"};

        categories["Сердце"]["Боль"] =
        {"Нитроглицерин", "Корвалол"};

        categories["Боль"]["Обезболивание"] =
        {"Парацетамол", "Аспирин"};
    }

    //УМНЫЙ ВЫБОР
    void smartChoice() {

        while (true) {

            cout << "\nЧто вас беспокоит?\n";

            vector<string> keys; //вектор категорий
            //в keys хранятся названия категорий

            int i = 1;

            for (auto &c : categories) {

                cout << i
                     << ". "
                     << c.first
                     << endl;
                // first = ключ, second = значение
                keys.push_back(c.first); //добавляем название категории в vector keys

                i++;
            }

            cout << "0. Назад\n";

            cout << "Введите номер категории: ";

            int choice;

            if (!(cin >> choice)) {

                cin.clear(); //очищаем ошибку

                cin.ignore(1000, '\n'); //очищаем поток вводв

                cout << "❌ Ошибка ввода\n";

                continue;
            }

            if (choice == 0)
                return;

            if (choice < 1 || choice > keys.size()) {

                cout << "❌ Неверный номер категории\n";

                continue;
            }

            string cat = keys[choice - 1];

            //ПОДКАТЕГОРИИ
            while (true) {

                cout << "\nУточните:\n";

                vector<string> sub; //создается вектор подкатегорий

                int j = 1;

                for (auto &s : categories[cat]) {

                    cout << j
                         << ". "
                         << s.first
                         << endl;

                    sub.push_back(s.first);

                    j++;
                }

                cout << "0. Назад\n";

                cout << "Введите номер подкатегории: ";

                int subChoice;

                if (!(cin >> subChoice)) {

                    cin.clear();

                    cin.ignore(1000, '\n');

                    cout << "❌ Ошибка ввода\n";

                    continue;
                }

                if (subChoice == 0)
                    break;

                if (subChoice < 1 || subChoice > sub.size()) {

                    cout << "❌ Неверный номер подкатегории\n";

                    continue;
                }

                string subcat = sub[subChoice - 1];

                cout << "\nПодойдут:\n";

                //показываем только подходящие товары
                for (auto &item : categories[cat][subcat]) {

                    for (int i = 0; i < products.size(); i++) {

                        if (products[i].getName() == item) {

                            cout << "Товар №"
                                 << i + 1
                                 << " — "
                                 << item
                                 << endl;
                        }
                    }
                }

                cout << "\nВведите номер товара: ";

                int number;

                if (!(cin >> number) || cin.peek() != '\n') {

                    cin.clear();
                    cin.ignore(1000, '\n');

                    cout << "❌ Ошибка ввода\n";

                    continue;
                }

                cout << "Количество: ";

                int amount;

                if (!(cin >> amount) || cin.peek() != '\n') {

                    cin.clear();
                    cin.ignore(1000, '\n');

                    cout << "❌ Ошибка ввода\n";

                    continue;
                }

                buyProduct(number, amount);

                return;
            }
        }
    }
};

//MAIN
int main() {

    system("chcp 65001 > nul");

    srand(time(0)); //для случайных покупок

    Pharmacy pharmacy; //создаем объект аптеки

    pharmacy.initCategories();

    //ТОВАРЫ
    pharmacy.addProduct(Product("Парацетамол", 10, 3, 20, 5));
    pharmacy.addProduct(Product("Аспирин", 8, 2, 15, 4));
    pharmacy.addProduct(Product("Перекись", 10, 3, 20, 5));
    pharmacy.addProduct(Product("Йод", 10, 3, 20, 5));
    pharmacy.addProduct(Product("Бинт", 10, 3, 20, 5));
    pharmacy.addProduct(Product("Пластырь", 10, 3, 20, 5));
    pharmacy.addProduct(Product("Уголь", 10, 3, 20, 5));
    pharmacy.addProduct(Product("Смекта", 10, 3, 20, 5));
    pharmacy.addProduct(Product("Нитроглицерин", 10, 3, 20, 5));
    pharmacy.addProduct(Product("Корвалол", 10, 3, 20, 5));
    pharmacy.addProduct(Product("Зеленка", 10, 3, 20, 5));

    string choice;

    while (true) {

        showMenu();

        cin >> choice;

        // ===== ПРОВЕРКА =====
        if (choice != "0" &&
            choice != "1" &&
            choice != "2" &&
            choice != "3" &&
            choice != "4") {

            cout << "❌ Ошибка ввода\n";

            continue;
        }

        //ВЫХОД
        if (choice == "0") {

            cout << "👋 Программа завершена\n";

            break;
        }

        //ПОКАЗАТЬ ТОВАРЫ
        else if (choice == "1") {

            pharmacy.showAll();
        }

        //КУПИТЬ
        else if (choice == "2") {

            int number;
            int amount;

            pharmacy.showAll();

            cout << "\nВведите номер товара: ";

            if (!(cin >> number) || cin.peek() != '\n') {

                cin.clear();
                cin.ignore(1000, '\n');

                cout << "❌ Ошибка ввода\n";

                continue;
            }

            cout << "Количество: ";

            if (!(cin >> amount) || cin.peek() != '\n') {

                cin.clear();
                cin.ignore(1000, '\n');

                cout << "❌ Ошибка ввода\n";

                continue;
            }

            pharmacy.buyProduct(number, amount);
        }

        //ПРОПУСТИТЬ ДНИ
        else if (choice == "3") {

            int days;

            cout << "Сколько дней пропустить: ";

            if (!(cin >> days) || cin.peek() != '\n') {

                cin.clear();
                cin.ignore(1000, '\n');

                cout << "❌ Ошибка ввода\n";

                continue;
            }

            pharmacy.skipDays(days);
        }

        //ПОМОЩЬ
        else if (choice == "4") {

            pharmacy.smartChoice();
        }
    }

    return 0;
}
