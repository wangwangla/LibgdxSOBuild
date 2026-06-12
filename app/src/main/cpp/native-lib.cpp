#include <jni.h>
#include <string>

extern "C" JNIEXPORT jstring JNICALL
Java_com_tony_myapplication_MainActivity_stringFromJNI(
        JNIEnv* env,
        jobject /* this */) {
    std::string hello = "BuildSo CMake native OK";
    return env->NewStringUTF(hello.c_str());
}