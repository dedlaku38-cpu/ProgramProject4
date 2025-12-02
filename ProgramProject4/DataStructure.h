#pragma once
#include <string>
#include <shared_mutex>
#include <mutex>

class DataStructure {
private:
    int data[3];
    mutable std::shared_mutex locks[3];

public:
    DataStructure();

    int read(int index) const;
    void write(int index, int value);

    operator std::string() const;
};