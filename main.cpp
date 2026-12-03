#include <iostream>
#include <string>
#include <fstream>

using namespace std;

const int CATEGORY_COUNT = 3;
const int WARD_COUNT = 3;

class Linen {
private:
    string name;
    const int parLevel;

public:
    Linen(string category, int minimum) : name(category), parLevel(minimum) {}

    string getName() const { return name; }
    int getParLevel() const { return parLevel; }
};

class Ward {
private:
    string name;
    int stock[CATEGORY_COUNT];

public:
    Ward(string n, int sheets, int covers, int blankets)
        : name(n), stock{sheets, covers, blankets} {}

    string getName() const { return name; }
    int getStock(int category) const { return stock[category]; }

    bool removeStock(int category, int quantity) {
        if (quantity <= 0 || quantity > stock[category]) return false;
        stock[category] -= quantity;
        return true;
    }

    bool addStock(int category, int quantity) {
        if (quantity <= 0) return false;
        stock[category] += quantity;
        return true;
    }

    void display(const Linen categories[]) const {
        cout << "Ward: " << name << '\n';
        for (int i = 0; i < CATEGORY_COUNT; i++) {
            cout << "  " << categories[i].getName() << " | stock " << stock[i]
                 << " | par " << categories[i].getParLevel() << '\n';
        }
    }
};

class LaundryDesk {
private:
    static int held[CATEGORY_COUNT];
    static int totalHeld;

    static bool record(const Ward& ward, const Linen& linen, int quantity, bool sending) {
        ofstream file("movement.txt", ios::app);
        file << (sending ? "SEND" : "RECEIVE") << " | " << ward.getName()
             << " | " << linen.getName() << " | " << quantity << '\n';
        file.close();
        return !file.fail();
    }

public:
    static int getTotal() { return totalHeld; }

    static void display(const Linen categories[]) {
        cout << "Laundry inventory\n";
        for (int i = 0; i < CATEGORY_COUNT; i++) {
            cout << "  " << categories[i].getName() << " | held " << held[i] << '\n';
        }
        cout << "Total at laundry: " << getTotal() << '\n';
    }

    static bool transfer(Ward& ward, const Linen categories[], int category,
                         int quantity, bool sending) {
        if (category < 0 || category >= CATEGORY_COUNT || quantity <= 0) {
            cout << "Invalid category or quantity.\n";
            return false;
        }
        if (sending && quantity > ward.getStock(category)) {
            cout << "Insufficient ward stock.\n";
            return false;
        }
        if (!sending && quantity > held[category]) {
            cout << "Insufficient laundry stock for this category.\n";
            return false;
        }
        // Both stock checks have passed. Save the entry before changing either balance.
        if (!record(ward, categories[category], quantity, sending)) {
            cout << "Cannot save movement. Stock unchanged.\n";
            return false;
        }

        if (sending) {
            ward.removeStock(category, quantity);
            held[category] += quantity;
            totalHeld += quantity;
        } else {
            ward.addStock(category, quantity);
            held[category] -= quantity;
            totalHeld -= quantity;
        }
        cout << (sending ? "Sent " : "Received ") << quantity
             << " | ward stock " << ward.getStock(category)
             << " | laundry category stock " << held[category] << '\n';
        return true;
    }
};

int LaundryDesk::held[CATEGORY_COUNT] = {};
int LaundryDesk::totalHeld = 0;

void showBelowPar(const Ward wards[], const Linen categories[]) {
    cout << "Below-par report\n";
    bool found = false;
    for (int w = 0; w < WARD_COUNT; w++) {
        for (int c = 0; c < CATEGORY_COUNT; c++) {
            int stock = wards[w].getStock(c);
            int par = categories[c].getParLevel();
            if (stock < par) {
                cout << wards[w].getName() << " | " << categories[c].getName()
                     << " | stock " << stock << " | par " << par
                     << " | short " << par - stock << '\n';
                found = true;
            }
        }
    }
    if (!found) cout << "All wards meet par.\n";
}

void showHistory() {
    ifstream file("movement.txt");
    if (!file) {
        cout << "No readable movement history yet.\n";
        return;
    }
    string line;
    cout << "Movement history\n";
    while (getline(file, line)) cout << line << '\n';
    if (file.bad()) cout << "Could not read the entire history.\n";
}

int main() {
    const Linen categories[CATEGORY_COUNT] = {
        {"Bedsheets", 20}, {"Pillow covers", 15}, {"Blankets", 10}
    };
    Ward wards[WARD_COUNT] = {
        {"ICU", 20, 15, 10}, {"General", 30, 20, 12}, {"Emergency", 22, 18, 10}
    };
    for (int i = 0; i < WARD_COUNT; i++) wards[i].display(categories);
    LaundryDesk::transfer(wards[0], categories, 0, 5, true);
    LaundryDesk::transfer(wards[0], categories, 0, 3, false);
    LaundryDesk::transfer(wards[0], categories, 0, 3, false);
    LaundryDesk::display(categories);
    showBelowPar(wards, categories);
    showHistory();
    return 0;
}