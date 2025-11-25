#include "processInput.h"
#include "detectLanguage.h"
#include <algorithm>

ChatResult processInput(Chatbot& chatbot,
						const std::string& input,
						const std::vector<std::string>& supportedLangs) {
	ChatResult result;
	result.detectedLang = detectLanguage(input);

	static std::string lastDetectedLang = "unknown"; // Keep track of the last detected language

	bool supported = false;
	for (auto &s : supportedLangs) {
		if (s == result.detectedLang) { 
			supported = true; 
			break; 
		}
	}

	if (!supported) {
		// If the current language is not supported, use the last detected language
		if (lastDetectedLang != "unknown" && 
			std::find(supportedLangs.begin(), supportedLangs.end(), lastDetectedLang) != supportedLangs.end()) {
			result.detectedLang = lastDetectedLang;
			result.replyLang = lastDetectedLang;
		} else {
			result.replyLang = "none";
			result.response = chatbot.respond("default"); // Use the fallback rule
			return result;
		}
	}

	// Try to load the rules for the detected language
	static std::string lastLoaded = "";
	std::string jsonPath = std::string("../rules/rules_") + result.detectedLang + ".json";
	if (lastLoaded != result.detectedLang) {
		bool ok = chatbot.loadLanguageFile(jsonPath);
		if (!ok) {
			result.replyLang = "none";
			result.response = chatbot.respond("default"); // Use the fallback rule
			return result;
		}
		lastLoaded = result.detectedLang;
	}

	// Update the last detected language
	lastDetectedLang = result.detectedLang;

	result.response = chatbot.respond(input);
	result.replyLang = result.detectedLang;
	return result;
}
