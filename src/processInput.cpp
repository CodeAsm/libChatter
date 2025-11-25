#include "processInput.h"
#include "detectLanguage.h"
#include <algorithm>

ChatResult processInput(Chatbot& chatbot,
                        const std::string& input,
                        const std::vector<std::string>& supportedLangs) {
    ChatResult result;
    result.detectedLang = detectLanguage(input);

    static std::string lastDetectedLang = "unknown"; // Houd de laatst gedetecteerde taal bij

    bool supported = false;
    for (auto &s : supportedLangs) {
        if (s == result.detectedLang) { 
            supported = true; 
            break; 
        }
    }

    if (!supported) {
        // Als de huidige taal niet wordt ondersteund, gebruik de laatst gedetecteerde taal
        if (lastDetectedLang != "unknown" && 
            std::find(supportedLangs.begin(), supportedLangs.end(), lastDetectedLang) != supportedLangs.end()) {
            result.detectedLang = lastDetectedLang;
            result.replyLang = lastDetectedLang;
        } else {
            result.replyLang = "none";
            result.response = chatbot.respond("default"); // Gebruik de fallbackregel
            return result;
        }
    }

    // Probeer de regels voor de gedetecteerde taal te laden
    static std::string lastLoaded = "";
    std::string jsonPath = std::string("../rules/rules_") + result.detectedLang + ".json";
    if (lastLoaded != result.detectedLang) {
        bool ok = chatbot.loadLanguageFile(jsonPath);
        if (!ok) {
            result.replyLang = "none";
            result.response = chatbot.respond("default"); // Gebruik de fallbackregel
            return result;
        }
        lastLoaded = result.detectedLang;
    }

    // Werk de laatst gedetecteerde taal bij
    lastDetectedLang = result.detectedLang;

    result.response = chatbot.respond(input);
    result.replyLang = result.detectedLang;
    return result;
}
