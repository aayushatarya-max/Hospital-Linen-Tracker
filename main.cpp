#include <iostream>
#include <string>
using namespace std;

class Ward {
private:
    string name;
    int stock;

public:
    // Parameterized Constructor
    Ward(string n, int s) {
        name = n;
        stock = s;
    }

    // Display Ward Details
    void display() {
        cout << "Ward: " << name;
        cout << " | Stock: " << stock << endl;
    }
};

int main() {
    Ward w1("ICU", 20);
    Ward w2("General", 30);

    w1.display();
    w2.display();

    return 0;
}