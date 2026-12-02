// Advent of Code input loader.
//
// Standalone:  loader day05.cpp        -> prints the input for day 5
// As a library: #define LOADER_NO_MAIN, #include "loader.cpp", then
//               std::string input = aoc::load_input(__FILE__);
//
// The day is the last number in the file name (day05.cpp, 5.cpp, d_5_solution.cpp).
// Inputs are cached in ./inputs/dayNN.txt; if missing they are downloaded with curl
// using the session cookie from the AOC_SESSION env var or a ./.session file.
// The year defaults to 2026 and can be overridden with the AOC_YEAR env var.

#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>

namespace aoc {

namespace fs = std::filesystem;

inline int parse_day(const std::string& path) {
    const std::string stem = fs::path(path).stem().string();
    int end = static_cast<int>(stem.size()) - 1;
    while (end >= 0 && !std::isdigit(static_cast<unsigned char>(stem[end]))) --end;
    if (end < 0) throw std::runtime_error("no day number found in file name: " + path);
    int begin = end;
    while (begin > 0 && std::isdigit(static_cast<unsigned char>(stem[begin - 1]))) --begin;
    const int day = std::stoi(stem.substr(begin, end - begin + 1));
    if (day < 1 || day > 25) throw std::runtime_error("day out of range (1-25): " + std::to_string(day));
    return day;
}

inline std::string read_file(const fs::path& p) {
    std::ifstream in(p, std::ios::binary);
    if (!in) throw std::runtime_error("cannot open " + p.string());
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

inline std::string trim(const std::string& s) {
    size_t b = 0, e = s.size();
    while (b < e && std::isspace(static_cast<unsigned char>(s[b]))) ++b;
    while (e > b && std::isspace(static_cast<unsigned char>(s[e - 1]))) --e;
    return s.substr(b, e - b);
}

inline std::string session_token() {
    std::string token;
    if (const char* env = std::getenv("AOC_SESSION")) token = trim(env);
    else if (fs::exists(".session")) token = trim(read_file(".session"));
    if (token.empty()) throw std::runtime_error("no session cookie: set AOC_SESSION or create a .session file");
    for (unsigned char c : token)
        if (!std::isalnum(c)) throw std::runtime_error("session cookie contains invalid characters");
    return token;
}

inline std::string load_input(const std::string& dayFile) {
    const int day = parse_day(dayFile);
    char name[32];
    std::snprintf(name, sizeof name, "day%02d.txt", day);
    const fs::path cache = fs::path("inputs") / name;

    if (fs::exists(cache) && fs::file_size(cache) > 0) return read_file(cache);

    const char* yearEnv = std::getenv("AOC_YEAR");
    const int year = yearEnv ? std::atoi(yearEnv) : 2026;
    if (year < 2015) throw std::runtime_error("invalid AOC_YEAR");

    fs::create_directories(cache.parent_path());
    const fs::path tmp = cache.string() + ".part";
    const std::string cmd = "curl -fsSL -A \"aoc-loader (personal use)\" -H \"Cookie: session=" + session_token() +
                            "\" -o \"" + tmp.string() + "\" https://adventofcode.com/" + std::to_string(year) +
                            "/day/" + std::to_string(day) + "/input";
    const int rc = std::system(cmd.c_str());
    if (rc != 0) {
        std::error_code ec;
        fs::remove(tmp, ec);
        throw std::runtime_error("download failed (curl exit " + std::to_string(rc) +
                                 "); check the session cookie and that the day is unlocked");
    }
    fs::rename(tmp, cache);
    return read_file(cache);
}

}  // namespace aoc

#ifndef LOADER_NO_MAIN
int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "usage: " << argv[0] << " <dayNN.cpp>\n";
        return 2;
    }
    try {
        std::cout << aoc::load_input(argv[1]);
    } catch (const std::exception& e) {
        std::cerr << "error: " << e.what() << '\n';
        return 1;
    }
}
#endif
