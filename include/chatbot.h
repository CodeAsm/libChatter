#pragma once
#include <string>
#include <vector>

struct ChatResult {
    std::string response;
    std::string detectedLang; // language detected from input (e.g., "nl", "en", "de", "unknown")
    std::string replyLang;    // language used for reply (e.g., "nl", "en", "de", "none")
};

class Chatbot {
public:
    Chatbot();
    // Load language rules from a JSON file (rules_{lang}.json)
    // Returns true on success.
    bool loadLanguageFile(const std::string& jsonPath);
    // Produce a response using the currently loaded language rules.
    std::string respond(const std::string& input);

private:
    struct Rule {
        std::string pattern;
        std::string response;
        bool regex = false;
        float weight = 1.0f;
    };
    std::vector<Rule> rules_;
};
