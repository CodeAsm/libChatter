#include "processInput.h"
#include "detectLanguage.h"
#include <algorithm>

ChatResult processInput(Chatbot& chatbot,
                        const std::string& input,
                        const std::vector<std::string>& supportedLangs) {
    ChatResult result;
    result.detectedLang = detectLanguage(input);

    bool supported = false;
    for (auto &s : supportedLangs) {
        if (s == result.detectedLang) { supported = true; break; }
    }

    if (!supported) {
        result.response = "Sorry, ik begrijp deze taal niet.";
        result.replyLang = "none";
        return result;
    }

    // attempt to load rules_{lang}.json from ./rules/ by default
    static std::string lastLoaded = "";
    std::string jsonPath = std::string("../rules/rules_") + result.detectedLang + ".json";
    if (lastLoaded != result.detectedLang) {
        bool ok = chatbot.loadLanguageFile(jsonPath);
        if (!ok) {
            result.response = "Internal: missing rules for language " + result.detectedLang;
            result.replyLang = "none";
            return result;
        }
        lastLoaded = result.detectedLang;
    }

    result.response = chatbot.respond(input);
    result.replyLang = result.detectedLang;
    return result;
}
