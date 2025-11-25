#include "chatbot.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <regex>
#include <algorithm>

using json = nlohmann::json;

Chatbot::Chatbot() {}

// Load the language rules from a JSON file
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

// Helper function to replace placeholders in the response
std::string replacePlaceholders(const std::string& response, const std::vector<std::string>& groups) {
	std::string result = response;
	for (size_t i = 1; i < groups.size(); ++i) { // Start at 1, because {0} is the full match
		std::string placeholder = "{" + std::to_string(i) + "}";
		size_t pos = result.find(placeholder);
		while (pos != std::string::npos) {
			result.replace(pos, placeholder.length(), groups[i]);
			pos = result.find(placeholder, pos + groups[i].length());
		}
	}
	return result;
}

// Generate a response based on the input
std::string Chatbot::respond(const std::string& input) {
	for (const auto& rule : rules_) {
		if (rule.regex) {
			// Use regex_match for regex rules
			std::regex pattern(rule.pattern);
			std::smatch match;
			if (std::regex_match(input, match, pattern)) {
				// Collect the capturing groups
				std::vector<std::string> groups;
				for (size_t i = 0; i < match.size(); ++i) {
					groups.push_back(match[i].str());
				}
				// Replace placeholders in the response
				return replacePlaceholders(rule.response, groups);
			}
		} else {
			// Use a simple substring search for non-regex rules
			if (input.find(rule.pattern) != std::string::npos) {
				return rule.response;
			}
		}
	}

	// If no rule matches, use the fallback rule
	for (const auto& rule : rules_) {
		if (rule.pattern == "default") {
			return rule.response;
		}
	}

	return ""; // No response found
}
