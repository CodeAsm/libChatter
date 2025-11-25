#include <jni.h>
#include <string>
#include "chatbot.h"
#include "processInput.h"

static Chatbot g_bot;

extern "C"
JNIEXPORT jobject JNICALL
Java_com_example_chatbot_ChatNative_nativeProcessInput(JNIEnv* env, jclass,
                                                      jstring input_j,
                                                      jobjectArray supportedLangs_j) {
    const char* cinput = env->GetStringUTFChars(input_j, nullptr);
    std::string input = cinput;
    env->ReleaseStringUTFChars(input_j, cinput);

    // convert supportedLangs_j to vector<string>
    jsize len = env->GetArrayLength(supportedLangs_j);
    std::vector<std::string> supported;
    for (jsize i = 0; i < len; ++i) {
        jstring s = (jstring) env->GetObjectArrayElement(supportedLangs_j, i);
        const char* cs = env->GetStringUTFChars(s, nullptr);
        supported.emplace_back(cs);
        env->ReleaseStringUTFChars(s, cs);
        env->DeleteLocalRef(s);
    }

    ChatResult r = processInput(g_bot, input, supported);

    // Build a small Java ChatResult object (com.example.chatbot.ChatResult)
    jclass crCls = env->FindClass("com/example/chatbot/ChatResult");
    jmethodID ctor = env->GetMethodID(crCls, "<init>", "(Ljava/lang/String;Ljava/lang/String;Ljava/lang/String;)V");
    jstring resp = env->NewStringUTF(r.response.c_str());
    jstring detected = env->NewStringUTF(r.detectedLang.c_str());
    jstring reply = env->NewStringUTF(r.replyLang.c_str());
    jobject crObj = env->NewObject(crCls, ctor, resp, detected, reply);

    env->DeleteLocalRef(resp);
    env->DeleteLocalRef(detected);
    env->DeleteLocalRef(reply);

    return crObj;
}
