#pragma once
#include <string>
#include <iostream>
#include <sstream>
#include <iomanip>
#include <chrono>
#include <ctime>
#include <cstdlib>

inline void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

inline std::string getCurrentTimeStr() {
    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    struct tm tm_info;
#ifdef _WIN32
    localtime_s(&tm_info, &t);
#else
    localtime_r(&t, &tm_info);
#endif
    char buf[20];
    std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tm_info);
    return buf;
}

inline void printLine(char c = '=', int width = 62) {
    std::cout << std::string(width, c) << "\n";
}

inline void printTitle(const std::string& title, int width = 62) {
    printLine();
    int pad = (width - 2 - (int)title.size()) / 2;
    if (pad < 0) pad = 0;
    std::cout << "|" << std::string(pad, ' ') << title
              << std::string(width - 2 - pad - (int)title.size(), ' ') << "|\n";
    printLine();
}

inline std::string makeProgressBar(int current, int total, int width = 20) {
    std::string bar = "[";
    int filled = (total > 0) ? (int)((double)current / total * width) : 0;
    for (int i = 0; i < width; ++i)
        bar += (i < filled) ? '#' : '-';
    bar += "]";
    return bar;
}

inline std::string readLine(const std::string& prompt = "") {
    if (!prompt.empty()) std::cout << prompt;
    std::string line;
    std::getline(std::cin, line);
    // trim trailing whitespace (\r, spaces)
    while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
        line.pop_back();
    // trim leading spaces
    size_t start = line.find_first_not_of(' ');
    if (start != std::string::npos) line = line.substr(start);
    return line;
}

inline void pausePrompt() {
    readLine("\n계속하려면 Enter를 누르세요...");
}
