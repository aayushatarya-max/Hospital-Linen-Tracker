#include <iostream>
#include <string>

using namespace std;

const int CATEGORY_COUNT = 3;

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
    int stock;

public:
    Ward(string n, int s) : name(n), stock(s) {}

    void display() const {
        cout << "Ward: " << name << " | Stock: " << stock << '\n';
    }
};

int main() {
    const Linen categories[CATEGORY_COUNT] = {
        {"Bedsheets", 20}, {"Pillow covers", 15}, {"Blankets", 10}
    };
    Ward w1("ICU", 20);
    Ward w2("General", 30);
    w1.display();
    w2.display();
    for (int i = 0; i < CATEGORY_COUNT; i++) {
        cout << categories[i].getName() << " | par " << categories[i].getParLevel() << '\n';
    }
    return 0;
}