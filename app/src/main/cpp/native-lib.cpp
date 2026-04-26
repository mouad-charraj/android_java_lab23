#include <jni.h>
#include <string>
#include <cstring>
#include <cstdio>
#include <cstdlib>
#include <android/log.h>
#include <sys/ptrace.h>
#include <unistd.h>

#define LOG_TAG_MOUAD "ANTI_DEBUG_MOUAD"
#define LOGI_MOUAD(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG_MOUAD, __VA_ARGS__)
#define LOGW_MOUAD(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG_MOUAD, __VA_ARGS__)
#define LOGE_MOUAD(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG_MOUAD, __VA_ARGS__)

static bool isBeingTraced_mouad() {
    long result_mouad = ptrace(PTRACE_TRACEME, 0, 0, 0);
    if (result_mouad == -1) {
        LOGE_MOUAD("Etat suspect : trace/debug detecte");
        return true;
    }
    LOGI_MOUAD("Aucun trace/debug detecte via ptrace");
    return false;
}

static bool containsSuspiciousLibraryNames_mouad() {
    FILE* maps_mouad = fopen("/proc/self/maps", "r");
    if (!maps_mouad) {
        LOGW_MOUAD("Impossible d'ouvrir /proc/self/maps");
        return false;
    }

    char line_mouad[512];

    while (fgets(line_mouad, sizeof(line_mouad), maps_mouad)) {
        if (strstr(line_mouad, "frida") ||
            strstr(line_mouad, "xposed") ||
            strstr(line_mouad, "libfrida") ||
            strstr(line_mouad, "gdbserver") ||
            strstr(line_mouad, "libgdb") ||
            strstr(line_mouad, "magisk")) {
            LOGE_MOUAD("Signature suspecte trouvee dans maps : %s", line_mouad);
            fclose(maps_mouad);
            return true;
        }
    }

    fclose(maps_mouad);
    LOGI_MOUAD("Aucune signature suspecte trouvee dans /proc/self/maps");
    return false;
}

extern "C"
JNIEXPORT jboolean JNICALL
Java_com_example_jnidemo_MainActivity_isDebugDetected(
        JNIEnv* env,
        jobject /* this */) {

    bool traced_mouad = isBeingTraced_mouad();
    bool suspiciousMaps_mouad = containsSuspiciousLibraryNames_mouad();

    if (traced_mouad || suspiciousMaps_mouad) {
        LOGE_MOUAD("Etat de securite : DEBUG / INSTRUMENTATION detecte");
        return JNI_TRUE;
    }

    LOGI_MOUAD("Etat de securite : OK");
    return JNI_FALSE;
}

extern "C"
JNIEXPORT jstring JNICALL
Java_com_example_jnidemo_MainActivity_helloFromJNI(
        JNIEnv* env,
        jobject /* this */) {
    return env->NewStringUTF("Hello from C++ via JNI - Mouad");
}

extern "C"
JNIEXPORT jint JNICALL
Java_com_example_jnidemo_MainActivity_factorial(
        JNIEnv* env,
        jobject /* this */,
        jint n_mouad) {

    if (n_mouad < 0) {
        return -1;
    }

    long long fact_mouad = 1;
    for (int i_mouad = 1; i_mouad <= n_mouad; i_mouad++) {
        fact_mouad *= i_mouad;
    }

    return static_cast<jint>(fact_mouad);
}
