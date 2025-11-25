#include "detectLanguage.h"
#include <string>
#include <map>
#include <vector>
#include <algorithm>
#include <fstream>
#include <nlohmann/json.hpp> // Ensure you have added the JSON library

using json = nlohmann::json;

// Helper function to convert string to lowercase
static std::string lower(const std::string& s) {
    std::string out = s;
    std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c){ return std::tolower(c); });
    return out;
}

// Load language words from a JSON file
std::map<std::string, std::vector<std::string>> loadLangWords(const std::string& filePath) {
    std::ifstream file(filePath);
    if (!file.is_open()) {
        throw std::runtime_error("Failed to open language words file: " + filePath);
    }

    json j;
    file >> j;

    std::map<std::string, std::vector<std::string>> langWords;
    for (auto& [key, value] : j.items()) {
        langWords[key] = value.get<std::vector<std::string>>();
    }

    return langWords;
}

// Detect the language of the given text
std::string detectLanguage(const std::string& text) {
    std::string t = lower(text);

    // Load the language words list from the JSON file
    static std::map<std::string, std::vector<std::string>> langWords = loadLangWords("../rules/lang_words.json");

    std::map<std::string, int> score;
    for (auto &kv : langWords) {
        score[kv.first] = 0;
        for (auto &w : kv.second) {
            if (t.find(w) != std::string::npos) score[kv.first]++;
        }
    }

    std::string best = "unknown";
    int bestScore = 0;
    for (auto &kv : score) {
        if (kv.second > bestScore) {
            bestScore = kv.second;
            best = kv.first;
        }
    }

    return best;
}
