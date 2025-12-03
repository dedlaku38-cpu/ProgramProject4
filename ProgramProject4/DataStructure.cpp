#include "DataStructure.h"
#include <string>
#include <mutex> // Обов'язково для std::lock

using namespace std;

DataStructure::DataStructure() {
    data[0] = 0;
    data[1] = 0;
    data[2] = 0;
}

int DataStructure::read(int index) const {
    // shared_lock дозволяє багатьом потокам читати одночасно
    shared_lock<shared_mutex> lock(locks[index]);
    return data[index];
}

void DataStructure::write(int index, int value) {
    // unique_lock блокує доступ повністю (для запису)
    unique_lock<shared_mutex> lock(locks[index]);
    data[index] = value;
}

DataStructure::operator string() const {


    // Використовуємо std::defer_lock: створюємо обгортки, але поки не блокуємо
    shared_lock<shared_mutex> l0(locks[0], std::defer_lock);
    shared_lock<shared_mutex> l1(locks[1], std::defer_lock);
    shared_lock<shared_mutex> l2(locks[2], std::defer_lock);

    // std::lock — це розумний алгоритм стандартної бібліотеки.
    // Він блокує всі передані м'ютекси без ризику Deadlock, незалежно від порядку.
    std::lock(l0, l1, l2);


    return to_string(data[0]) + " " + to_string(data[1]) + " " + to_string(data[2]);
}