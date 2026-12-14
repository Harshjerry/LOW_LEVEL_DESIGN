#include<bits/stdc++.h>
using namespace std;

class Character {
public:
    virtual Character* clone() = 0;
    virtual void display() = 0;

    virtual ~Character() = default;
};

class Warrior : public Character {
private:
    int health;
    int attack;
    int speed;

public:
    Warrior(int h, int a, int s) {
        health = h;
        attack = a;
        speed = s;
    }

    Character* clone() override {
        return new Warrior(*this);
    }

    void display() override {
        cout << health << " "
             << attack << " "
             << speed << endl;
    }
};

int main() {
    Warrior original(100, 80, 40);

    Character* warrior1 = original.clone();
    Character* warrior2 = original.clone();

    warrior1->display();
    warrior2->display();

    delete warrior1;
    delete warrior2;
}