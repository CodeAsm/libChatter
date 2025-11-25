#include "chatbot.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <regex>
#include <algorithm>

using json = nlohmann::json;

Chatbot::Chatbot() {}

bool Chatbot::loadLanguageFile(const std::string& jsonPath) {
    std::ifstream ifs(jsonPath);
    if (!ifs.is_open()) return false;
    json j;
    try {
        ifs >> j;
    } catch (...) {
        return false;
    }

    rules_.clear();
    if (!j.contains("rules") || !j["rules"].is_array()) return false;
    for (auto &r : j["rules"]) {
        Rule rule;
        if (r.contains("pattern")) rule.pattern = r["pattern"].get<std::string>();
        if (r.contains("response")) rule.response = r["response"].get<std::string>();
        if (r.contains("regex")) rule.regex = r["regex"].get<bool>();
        if (r.contains("weight")) rule.weight = r["weight"].get<float>();
        rules_.push_back(rule);
    }
    return true;
}

// Very simple respondent:
// - regex rules get priority (if they match)
// - fallback: substring (case-insensitive) match
static std::string toLower(const std::string& s) {
    std::string out = s;
    std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c){ return std::tolower(c); });
    return out;
}

std::string Chatbot::respond(const std::string& input) {
    std::string text = toLower(input);
    const Rule* best = nullptr;
    float bestScore = 0.0f;

    for (const auto& r : rules_) {
        float score = 0.0f;
        if (r.regex) {
            try {
                std::regex re(r.pattern, std::regex::icase);
                std::smatch m;
                if (std::regex_search(input, m, re)) {
                    score = r.weight * 2.0f;
                    // allow simple capturing replacement {1}, {2}...
                    if (!r.response.empty() && m.size() > 1) {
                        std::string resp = r.response;
                        for (size_t i = 1; i < m.size(); ++i) {
                            std::string token = "{" + std::to_string(i) + "}";
                            resp = std::regex_replace(resp, std::regex(token), m[i].str());
                        }
                        return resp;
                    }
                }
            } catch (...) {
                // invalid regex -> skip
            }
        } else {
            // substring check on lowercase
            std::string pat = toLower(r.pattern);
            if (!pat.empty() && text.find(pat) != std::string::npos) {
                score = r.weight;
            }
        }
        if (score > bestScore) {
            bestScore = score;
            best = &r;
        }
    }

    if (best) return best->response;
    return std::string("Sorry, I don't understand.");
}
