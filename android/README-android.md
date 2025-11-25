Android JNI example:
- android/chatbot_jni.cpp contains a simple JNI wrapper (C++). Build it with your app's CMake by adding chatbot_core sources.
- Java class example: com.example.chatbot.ChatNative (shown in android/ChatNative.java)
- Ensure rules/ are placed in your app's assets or internal storage; adjust jsonPath in processInput.cpp to load from assets if needed.
