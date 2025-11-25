package com.example.chatbot;

public class ChatResult {
    public final String response;
    public final String detectedLang;
    public final String replyLang;
    public ChatResult(String response, String detectedLang, String replyLang) {
        this.response = response;
        this.detectedLang = detectedLang;
        this.replyLang = replyLang;
    }
}

public class ChatNative {
    static { System.loadLibrary("chatbot_core"); }
    // nativeProcessInput returns ChatResult Java object
    public static native ChatResult nativeProcessInput(String input, String[] supportedLangs);
}
