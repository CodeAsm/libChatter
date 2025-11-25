# Chatbot Module (C++ rule-based, language detection)

This package contains a portable C++ rule-based chatbot module that:
- Detects language (NL/EN/DE) using a lightweight keyword scorer
- Loads JSON rule files per language (rules_{lang}.json)
- Responds only in languages you declare supported
- Returns a struct containing: response, detectedLang, replyLang

Files:
- include/: public headers
- src/: implementation
- rules/: example rules for nl/en/de
- demo/: small console demo
- android/: JNI example (CMake + Java class)
- CMakeLists.txt

Requirements:
- CMake >= 4.2.0 (cause who needs older support? if so, hack the cmakefile please)
- A C++17 compiler
- Internet access for CMake to fetch nlohmann/json (or add it manually)

Build (Linux):
```
mkdir build && cd build
cmake ..
cmake --build .
./chatbot_demo
```

Android:
- See android/README-android.md and android/CMakeLists.txt for usage inside an NDK build.
