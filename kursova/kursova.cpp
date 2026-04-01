#include <iostream>
#include <vector>
#include <fstream>
#include <regex>
#include <limits>
#define NOMINMAX
#include <windows.h>

using namespace std;

// ===== БАЗОВИЙ ІНТЕРФЕЙС =====
class Printable {
public:
    virtual string getInfo() const = 0;
    virtual ~Printable() {}
};

// ===== КЛАС АВТОМОБІЛЬ =====
class Car : virtual public Printable {

protected:
    string number;
    string brand;
    double capacity;
    double fuelNorm;
    string location;

public:

    Car() : capacity(0), fuelNorm(0) {}

    Car(string n, string b, double c, double f, string l)
        : number(n), brand(b), capacity(c), fuelNorm(f), location(l) {
    }

    Car(const Car& other) = default;
    Car(Car&& other) noexcept = default;

    Car& operator=(const Car& other) = default;

    void operator()(string n, string b, double c, double f, string l) {
        number = n; brand = b; capacity = c; fuelNorm = f; location = l;
    }

    string getInfo() const override {
        return brand;
    }

    double getFuelNorm() const { return fuelNorm; }
    string getNumber() const { return number; }

    virtual ~Car() {}

    friend ostream& operator<<(ostream& os, const Car& c) {
        os << c.number << "|" << c.brand << "|" << c.capacity << "|" << c.fuelNorm << "|" << c.location;
        return os;
    }

    friend istream& operator>>(istream& is, Car& c) {
        getline(is, c.number, '|');
        getline(is, c.brand, '|');
        is >> c.capacity; is.ignore();
        is >> c.fuelNorm; is.ignore();
        getline(is, c.location);
        return is;
    }
};

// ===== КЛАС ВОДІЙ =====
class Driver : virtual public Printable {

protected:
    string name;
    int id;
    double salary;

public:

    Driver() :id(0), salary(0) {}
    Driver(string n, int i, double s) :name(n), id(i), salary(s) {}

    Driver(const Driver&) = default;
    Driver(Driver&&) noexcept = default;

    Driver& operator=(const Driver&) = default;

    void operator()(string n, int i, double s) {
        name = n; id = i; salary = s;
    }

    string getInfo() const override {
        return name;
    }

    string getName() const { return name; }

    virtual ~Driver() {}

    friend ostream& operator<<(ostream& os, const Driver& d) {
        os << d.name << "|" << d.id << "|" << d.salary;
        return os;
    }

    friend istream& operator>>(istream& is, Driver& d) {
        getline(is, d.name, '|');
        is >> d.id; is.ignore();
        is >> d.salary;
        return is;
    }
};

// ===== КЛАС РЕЙС =====
class Trip : public Car, public Driver {

private:
    string date;
    string destination;
    double distance;
    double cargo;
    double fuelUsed;

public:

    Trip() :distance(0), cargo(0), fuelUsed(0) {}

    Trip(string n, string b, double c, double f, string l,
        string dn, int i, double s,
        string d, string dest, double dist, double carg)
        :Car(n, b, c, f, l), Driver(dn, i, s)
    {
        setTrip(d, dest, dist, carg);
    }

    void setTrip(string d, string dest, double dist, double carg) {

        date = d;
        destination = dest;
        distance = dist;
        cargo = carg;

        fuelUsed = distance * fuelNorm / 100.0;
    }

    string getInfo() const override {
        return destination;
    }

    double getCargo() const { return cargo; }
    double getFuel() const { return fuelUsed; }
    string getDate() const { return date; }

    friend ostream& operator<<(ostream& os, const Trip& t) {

        os << (Car&)t << "|" << (Driver&)t << "|"
            << t.date << "|" << t.destination << "|"
            << t.distance << "|" << t.cargo << "|" << t.fuelUsed;

        return os;
    }

    friend istream& operator>>(istream& is, Trip& t) {

        is >> (Car&)t; is.ignore();
        is >> (Driver&)t; is.ignore();

        getline(is, t.date, '|');
        getline(is, t.destination, '|');
        is >> t.distance; is.ignore();
        is >> t.cargo; is.ignore();
        is >> t.fuelUsed;

        return is;
    }

    void print() const {

        cout << "\n--- РЕЙС ---\n";
        cout << "Авто: " << brand << " " << number << endl;
        cout << "Водій: " << name << endl;
        cout << "Дата: " << date << endl;
        cout << "Пункт: " << destination << endl;
        cout << "Кілометраж (км): " << distance << endl;
        cout << "Перевезено (тонн): " << cargo << endl;
        cout << "Пальне (л): " << fuelUsed << endl;
    }
};

// ===== ІТЕРАТОР =====
class TripIterator {

private:
    vector<Trip>& trips;
    size_t index;

public:
    TripIterator(vector<Trip>& t) :trips(t), index(0) {}

    bool hasNext() {
        return index < trips.size();
    }

    Trip& next() {
        return trips[index++];
    }
};

// ===== РОЗКЛАД =====
class Schedule {

public:

    vector<Trip> trips;

    double totalCargo() {

        double sum = 0;
        TripIterator it(trips);

        while (it.hasNext())
            sum += it.next().getCargo();

        return sum;
    }

    double totalFuel() {

        double sum = 0;
        TripIterator it(trips);

        while (it.hasNext())
            sum += it.next().getFuel();

        return sum;
    }

    string lastDate() {

        if (trips.empty())
            return "Немає";

        return trips.back().getDate();
    }

    void save() {

        ofstream out("schedule.txt");

        out << "ЗАГАЛЬНИЙ ОБСЯГ ПЕРЕВЕЗЕНЬ: "
            << totalCargo() << " тонн\n";

        out << "ЗАГАЛЬНІ ВИТРАТИ ПАЛЬНОГО: "
            << totalFuel() << " л\n";

        out << "ДАТА ОСТАННЬОГО РЕЙСУ: "
            << lastDate() << endl;
    }
};

// ===== БЕЗПЕЧНИЙ ВВІД =====
double readDouble(string msg) {

    double x;

    while (true) {

        cout << msg;
        cin >> x;

        if (!cin.fail()) break;

        cout << "Помилка! Введіть число\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return x;
}

string readCarNumber() {
    string letters = "А Б В Г Ґ Д Е Є Ж З И І Ї Й К Л М Н О П Р С Т У Ф Х Ц Ч Ш Щ Ь Ю Я";
    while (true) {

        string n;

        cout << "Номер авто (формат АА1234АА): ";
        getline(cin, n);

        if (n.length() != 8) {
            cout << "Помилка! Номер повинен містити 8 символів\n";
            continue;
        }


        bool ok = true;

        if (letters.find(n[0]) == string::npos) ok = false;
        if (letters.find(n[1]) == string::npos) ok = false;

        if (!isdigit(n[2]) || !isdigit(n[3]) || !isdigit(n[4]) || !isdigit(n[5]))
            ok = false;

        if (letters.find(n[6]) == string::npos) ok = false;
        if (letters.find(n[7]) == string::npos) ok = false;

        if (ok)
            return n;

        cout << "Неправильний формат! Приклад: АА1234ВС\n";
    }
}

// ===== МЕНЮ =====
void menu() {

    cout << "\n==============================\n";
    cout << "  СИСТЕМА ОБЛІКУ ПЕРЕВЕЗЕНЬ\n";
    cout << "==============================\n";
    cout << "1. Додати рейс\n";
    cout << "2. Показати рейси\n";
    cout << "3. Статистика\n";
    cout << "0. Вихід\n";
}

// ===== MAIN =====
int main() {

    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);

    Schedule s;

    int choice;

    do {

        menu();

        choice = (int)readDouble("Ваш вибір: ");

        if (choice == 1) {

            string number = readCarNumber();

            string brand;
            cout << "Марка авто: ";
            getline(cin, brand);

            double capacity = readDouble("Вантажопідйомність (тонн): ");
            double norm = readDouble("Норма пального (л/100км): ");

            string location;
            cout << "Місце приписки: ";
            getline(cin, location);

            string driver;
            cout << "Прізвище водія: ";
            getline(cin, driver);

            int id = (int)readDouble("Табельний номер: ");
            double salary = readDouble("Оклад: ");

            string date;
            cout << "Дата рейсу (дд.мм.рррр): ";
            getline(cin, date);

            string dest;
            cout << "Кінцевий пункт: ";
            getline(cin, dest);

            double dist = readDouble("Кілометраж (в км): ");
            double cargo = readDouble("Перевезено тонн: ");

            Trip t(number, brand, capacity, norm, location,
                driver, id, salary, date, dest, dist, cargo);

            s.trips.push_back(t);

            ofstream out("trips.txt", ios::app);
            out << t << endl;
        }

        if (choice == 2) {

            TripIterator it(s.trips);

            while (it.hasNext())
                it.next().print();
        }

        if (choice == 3) {

            cout << "\nЗагальний вантаж: "
                << s.totalCargo() << " тонн\n";

            cout << "Загальне пальне: "
                << s.totalFuel() << " л\n";

            s.save();
        }

    } while (choice != 0);
}