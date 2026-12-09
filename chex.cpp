#include "picosha2.h"
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <windows.h>

std::string hashFileSHA256(const std::string& filepath) {
    std::ifstream file(filepath, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Cannot open file: " + filepath);
    }

    std::vector<unsigned char> hash(picosha2::k_digest_size);
    picosha2::hash256(file, hash.begin(), hash.end());

    return picosha2::bytes_to_hex_string(hash.begin(), hash.end());
}

int main() {
	SetConsoleOutputCP(CP_UTF8);
	SetConsoleCP(CP_UTF8);
	std::cout<<"╔══════════════════════════════════════════════════╗\n";
	std::cout<<"║ Compact              ░▒▓▒▓░   ▒    ▓  ▒   ░      ║\n";
	std::cout<<"║ Hash                     ░▒▓  ▓    ▒  ▓░ ▒▓      ║\n";
	std::cout<<"║ Extractor                 ░▒  ▒░▓▒░▓   ▒░▓       ║\n";
	std::cout<<"║                           ▓░  ░    ▒   ░▓▒       ║\n";
	std::cout<<"║ V.1.0                    ░▒▓  ▓    ░  ▓▒ ░▒      ║\n";
	std::cout<<"║ VoidEnder, (C) 2026  ░▒▓▒▓░   ▒    ▓  ▒   ▓      ║\n";
	std::cout<<"╚══════════════════════════════════════════════════╝\n";
    std::string filepath;
    std::cout << "Enter the file name or path: ";
    std::getline(std::cin, filepath);

    // Strip surrounding quotes in case the user dragged and dropped a file into the terminal
    if (filepath.size() >= 2 && filepath.front() == '"' && filepath.back() == '"') {
        filepath = filepath.substr(1, filepath.size() - 2);
    }

    try {
        std::string hash = hashFileSHA256(filepath);
        std::cout << "SHA-256: " << hash << '\n';
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
