#include <iostream>
#include "chatbot.h"
#include "processInput.h"

// Simple demo main function
int main() {
    Chatbot bot;
    std::vector<std::string> supported = {"nl", "en", "de"};

    std::cout << "Chatbot demo. Type 'quit' to exit.\n";
    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        if (line == "quit") break;

        ChatResult r = processInput(bot, line, supported);
        std::cout << "[detected] " << r.detectedLang << "  [replyLang] " << r.replyLang << "\n";
        std::cout << r.response << "\n";
    }
    return 0;
}
