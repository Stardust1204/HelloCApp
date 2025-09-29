#include <jni.h>
#include <string.h>
#include <android/log.h>
#include "game-logic.h"

#define LOG_TAG "PureCApp"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

JNIEXPORT jstring JNICALL
Java_com_example_hellocapp_MainActivity_getMessageFromC(JNIEnv *env, jobject thiz) {
    game_init();
    LOGI("C function called! 🔥");
    return (*env)->NewStringUTF(env, "Hello from Pure C! 🚀");
}

JNIEXPORT jstring JNICALL
Java_com_example_hellocapp_MainActivity_getGameTitle(JNIEnv *env, jobject thiz) {
    return (*env)->NewStringUTF(env, game_get_title());
}


