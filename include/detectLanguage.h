#pragma once
#include <string>
#include <vector>

// Detect a language code ("nl","en","de","unknown") using a lightweight keyword scorer.
std::string detectLanguage(const std::string& text);
