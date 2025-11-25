#include "detectLanguage.h"
#include <string>
#include <map>
#include <vector>
#include <algorithm>

static std::string lower(const std::string& s) {
    std::string out = s;
    std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c){ return std::tolower(c); });
    return out;
}

std::string detectLanguage(const std::string& text) {
    std::string t = lower(text);

    static std::map<std::string, std::vector<std::string>> langWords = {
        { "nl", {" de ", " het ", " een ", "hallo", "hoi", "ik ", "jij", "gaat", "ben", "hoe"} },
        { "en", {" the ", " and ", " hello", " hi ", " you ", " are ", " how "} },
        { "de", {" der ", " die ", " und ", "hallo", " ich ", " du ", " wie ", "geht"} }
    };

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
