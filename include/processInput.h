#pragma once
#include "chatbot.h"
#include <vector>
#include <string>

// Stateless function:
// - chatbot: reference to a Chatbot instance (it will load languages as needed)
// - input: user input text
// - supportedLangs: list of language codes your app supports (e.g. {"nl","de"})
//
// Returns ChatResult:
// - detectedLang will always contain the detected language (or "unknown")
// - replyLang is the language used for reply, or "none" if unsupported
ChatResult processInput(Chatbot& chatbot,
                        const std::string& input,
                        const std::vector<std::string>& supportedLangs);
