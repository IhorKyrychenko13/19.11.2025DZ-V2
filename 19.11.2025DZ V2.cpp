#include <iostream>
#include <list>
#include <algorithm>
#include <windows.h>
using namespace std;
struct Taxi {
    int number;
    string model;
    string driver;
    bool busy;
};
void showTaxi(const Taxi& t) {
    cout << t.number << " | " << t.model << " | "
        << t.driver << " | "
        << (t.busy ? "На виклику" : "Вільний") << endl;
}
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    list<Taxi> taxis;
    taxis.push_back({ 101, "Toyota", "Іванов І.І.", false });
    taxis.push_back({ 202, "BMW", "Петров П.П.", true });
    taxis.push_back({ 303, "Audi", "Сидоренко С.С.", false });
    cout << "ВСІ ТАКСІ:\n";
    for (auto& t : taxis) showTaxi(t);
    taxis.push_front({ 111, "Skoda", "Коваль К.К.", false });
    int beforeNum = 202;
    auto it = find_if(taxis.begin(), taxis.end(),
        [&](const Taxi& t) { return t.number == beforeNum; });
    if (it != taxis.end())
        taxis.insert(it, { 150, "Renault", "Бондар Б.Б.", false });
    int delNum = 303;
    it = find_if(taxis.begin(), taxis.end(),
        [&](const Taxi& t) { return t.number == delNum; });
    if (it != taxis.end())
        taxis.erase(it);
    int goNum = 101;
    for (auto& t : taxis)
        if (t.number == goNum)
            t.busy = true;
    int freeNum = 202;
    for (auto& t : taxis)
        if (t.number == freeNum)
            t.busy = false;
    cout << "\nВІЛЬНІ ТАКСІ:\n";
    for (auto& t : taxis)
        if (!t.busy) showTaxi(t);
    cout << "\nТАКСІ НА ВИКЛИКУ:\n";
    for (auto& t : taxis)
        if (t.busy) showTaxi(t);
    return 0;
}