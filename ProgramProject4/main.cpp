#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <thread>
#include <chrono>
#include <random>
#include "DataStructure.h"

using namespace std;

void process_command(DataStructure& ds, const string& line) {
    if (line.empty()) return;
    stringstream ss(line);
    string cmd;
    ss >> cmd;

    if (cmd == "read") {
        int idx;
        ss >> idx;
        ds.read(idx);
    }
    else if (cmd == "write") {
        int idx, val;
        ss >> idx >> val;
        ds.write(idx, val);
    }
    else if (cmd == "string") {
        string s = ds;
    }
}

long long measure_time(const vector<string>& commands, int thread_count) {
    DataStructure ds;
    vector<thread> threads;

    auto start_time = chrono::high_resolution_clock::now();

    // Розбиваємо список команд на рівні частини для кожного потоку
    int chunk_size = commands.size() / thread_count;

    for (int i = 0; i < thread_count; i++) {
        int start = i * chunk_size;
        int end = (i == thread_count - 1) ? commands.size() : start + chunk_size;

        threads.emplace_back([&, start, end]() {
            for (int k = start; k < end; k++) {
                process_command(ds, commands[k]);
            }
            });
    }

    for (auto& t : threads) {
        if (t.joinable()) t.join();
    }

    auto end_time = chrono::high_resolution_clock::now();
    return chrono::duration_cast<chrono::milliseconds>(end_time - start_time).count();
}

void generate_file(const string& filename, int lines, string mode) {
    ofstream file(filename);
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(0, 99);

    for (int i = 0; i < lines; i++) {
        int p = dist(gen);
        string cmd = "";

        if (mode == "variant") {
            // Розподіл ймовірностей згідно Варіанту №4
            if (p < 15) cmd = "read 0";
            else if (p < 16) cmd = "write 0 1";
            else if (p < 66) cmd = "read 1";
            else if (p < 69) cmd = "write 1 1";
            else if (p < 74) cmd = "read 2";
            else if (p < 75) cmd = "write 2 1";
            else cmd = "string";
        }
        else if (mode == "equal") {
            // Рівномірний розподіл
            if (p < 14) cmd = "read 0"; else if (p < 28) cmd = "write 0 1";
            else if (p < 42) cmd = "read 1"; else if (p < 56) cmd = "write 1 1";
            else if (p < 70) cmd = "read 2"; else if (p < 84) cmd = "write 2 1";
            else cmd = "string";
        }
        else {
            // Сценарій з частим записом
            if (p < 30) cmd = "write 0 1"; else if (p < 60) cmd = "write 1 1";
            else if (p < 90) cmd = "write 2 1"; else cmd = "string";
        }
        file << cmd << endl;
    }
}

void run_scenario(const string& name, const string& filename) {
    cout << "=== " << name << " ===" << endl;
    ifstream file(filename);
    vector<string> commands;
    string line;
    // Зчитуємо файл у пам'ять, щоб не враховувати IO у бенчмарку
    while (getline(file, line)) commands.push_back(line);

    cout << "1 Thread:  " << measure_time(commands, 1) << " ms" << endl;
    cout << "2 Threads: " << measure_time(commands, 2) << " ms" << endl;
    cout << "3 Threads: " << measure_time(commands, 3) << " ms" << endl;
    cout << "-------------------------" << endl;
}

int main() {
    generate_file("test_variant.txt", 100000, "variant");
    generate_file("test_equal.txt", 100000, "equal");
    generate_file("test_bad.txt", 100000, "bad");

    cout << "Files generated.\n" << endl;

    run_scenario("Case A (Variant 4)", "test_variant.txt");
    run_scenario("Case B (Equal)", "test_equal.txt");
    run_scenario("Case C (Write Heavy)", "test_bad.txt");

    cin.get();
    return 0;
}