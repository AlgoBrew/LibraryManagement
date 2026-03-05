
// Template helpers for file I/O 
#pragma once
#include <fstream>
#include <string>
#include <stdexcept>

// Writer: callable that accepts std::ostream&
template <typename Writer>
void saveToFile(const std::string& filename, 
                Writer writer,
                std::ios::openmode mode = std::ios::out) {
    std::ofstream out(filename, mode);
    if (!out) {
        throw std::runtime_error("Cannot open file for writing: " + filename);
    }
    writer(out);
}

// Reader: callable that accepts std::istream&
template <typename Reader>
void loadFromFile(const std::string& filename, Reader reader) {
    std::ifstream in(filename);
    if (!in) {
        throw std::runtime_error("Cannot open file for reading: " + filename);
    }
    reader(in);
}


//  Menu helpers 
static int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string s;
        if (!std::getline(std::cin, s)) throw std::runtime_error("Input stream closed.");
        std::stringstream ss(s);
        int x;
        if (ss >> x) return x;
        std::cout << "Invalid number. Try again.\n";
    }
}

static std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    if (!std::getline(std::cin, s)) throw std::runtime_error("Input stream closed.");
    return s;
}