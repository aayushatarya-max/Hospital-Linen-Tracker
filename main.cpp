#include <iostream>
#include <string>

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

int main() {
    const Linen categories[CATEGORY_COUNT] = {
        {"Bedsheets", 20}, {"Pillow covers", 15}, {"Blankets", 10}
    };
    Ward wards[WARD_COUNT] = {
        {"ICU", 20, 15, 10}, {"General", 30, 20, 12}, {"Emergency", 22, 18, 10}
    };
    for (int i = 0; i < WARD_COUNT; i++) wards[i].display(categories);

    // Exercise the two stock updates and restore the starting quantity.
    wards[0].removeStock(0, 5);
    cout << "ICU bedsheets after removing 5: " << wards[0].getStock(0) << '\n';
    wards[0].addStock(0, 5);
    cout << "ICU bedsheets after adding 5: " << wards[0].getStock(0) << '\n';
    if (!wards[0].removeStock(0, 21)) cout << "Removal of 21 rejected.\n";
    return 0;
}