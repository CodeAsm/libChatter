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

std::string Chatbot::respond(const std::string& input) {
    for (const auto& rule : rules_) {
        if (rule.regex) {
            // Gebruik regex_match voor regex-regels
            std::regex pattern(rule.pattern);
            if (std::regex_match(input, pattern)) {
                return rule.response;
            }
        } else {
            // Gebruik een eenvoudige substring-zoekopdracht voor niet-regex-regels
            if (input.find(rule.pattern) != std::string::npos) {
                return rule.response;
            }
        }
    }

    // Als geen enkele regel overeenkomt, gebruik de fallbackregel
    for (const auto& rule : rules_) {
        if (rule.pattern == "default") {
            return rule.response;
        }
    }

    return ""; // Geen antwoord gevonden
}
