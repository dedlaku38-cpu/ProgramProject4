#include "DataStructure.h"
#include <string>

using namespace std;

DataStructure::DataStructure() {
    data[0] = 0;
    data[1] = 0;
    data[2] = 0;
}

int DataStructure::read(int index) const {
    shared_lock<shared_mutex> lock(locks[index]);
    return data[index];
}

void DataStructure::write(int index, int value) {
    unique_lock<shared_mutex> lock(locks[index]);
    data[index] = value;
}

DataStructure::operator string() const {
    // Lock order: 0 -> 1 -> 2
    shared_lock<shared_mutex> l0(locks[0]);
    shared_lock<shared_mutex> l1(locks[1]);
    shared_lock<shared_mutex> l2(locks[2]);

    return to_string(data[0]) + " " + to_string(data[1]) + " " + to_string(data[2]);
}