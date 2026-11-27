#include <jni.h>
#include <android/log.h>
#include <pthread.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define LOG_TAG "FragRootNative"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

extern int fragroot_run(int encap_port, int sender_port, uint32_t spi, const char *aes_key_hex);

typedef struct {
    JavaVM   *vm;
    jobject   callback_global;
    int       encap_port;
    int       sender_port;
    uint32_t  spi;
    char      aes_key_hex[65];
} FragRootArgs;

static void emit_line(JNIEnv *env, jobject callback, const char *line) {
    if (!env || !callback || !line) return;
    jclass cls = (*env)->GetObjectClass(env, callback);
    if (!cls) return;
    jmethodID mid = (*env)->GetMethodID(env, cls, "onLogLine", "(Ljava/lang/String;)V");
    if (!mid) return;
    jstring jline = (*env)->NewStringUTF(env, line);
    if (jline) {
        (*env)->CallVoidMethod(env, callback, mid, jline);
        (*env)->DeleteLocalRef(env, jline);
    }
    (*env)->DeleteLocalRef(env, cls);
}

static void emit_done(JNIEnv *env, jobject callback, int exit_code) {
    if (!env || !callback) return;
    jclass cls = (*env)->GetObjectClass(env, callback);
    if (!cls) return;
    jmethodID mid = (*env)->GetMethodID(env, cls, "onComplete", "(I)V");
    if (mid) {
        (*env)->CallVoidMethod(env, callback, mid, exit_code);
    }
    (*env)->DeleteLocalRef(env, cls);
}

static void *fragroot_worker(void *arg) {
    FragRootArgs *args = (FragRootArgs *)arg;
    JNIEnv *env = NULL;
    (*args->vm)->AttachCurrentThread(args->vm, &env, NULL);

    int pfd[2];
    int use_pipe = (pipe(pfd) == 0);
    int saved_stdout = -1;
    int saved_stderr = -1;

    if (use_pipe) {
        fflush(stdout);
        fflush(stderr);
        saved_stdout = dup(STDOUT_FILENO);
        saved_stderr = dup(STDERR_FILENO);
        dup2(pfd[1], STDOUT_FILENO);
        dup2(pfd[1], STDERR_FILENO);
        close(pfd[1]);
    }

    int rc = fragroot_run(args->encap_port, args->sender_port, args->spi, args->aes_key_hex);

    if (use_pipe) {
        fflush(stdout);
        fflush(stderr);
        if (saved_stdout >= 0) {
            dup2(saved_stdout, STDOUT_FILENO);
            close(saved_stdout);
        }
        if (saved_stderr >= 0) {
            dup2(saved_stderr, STDERR_FILENO);
            close(saved_stderr);
        }

        FILE *fp = fdopen(pfd[0], "r");
        if (fp) {
            char buf[512];
            while (fgets(buf, sizeof(buf), fp) != NULL) {
                size_t len = strlen(buf);
                while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r')) {
                    buf[--len] = '\0';
                }
                if (len > 0) {
                    LOGI("%s", buf);
                    emit_line(env, args->callback_global, buf);
                }
            }
            fclose(fp);
        } else {
            close(pfd[0]);
        }
    }

    emit_done(env, args->callback_global, rc);

    if (args->callback_global) {
        (*env)->DeleteGlobalRef(env, args->callback_global);
    }
    free(args);
    (*args->vm)->DetachCurrentThread(args->vm);
    return NULL;
}

JNIEXPORT void JNICALL
Java_com_sp1ngisnowbuildingandroidappswtf_fragroot_NativeExploitBridge_startExploit(
    JNIEnv *env,
    jobject thiz,
    jint encapPort,
    jint senderPort,
    jlong spi,
    jstring aesKeyHex,
    jobject callback
) {
    (void)thiz;
    JavaVM *vm = NULL;
    (*env)->GetJavaVM(env, &vm);

    FragRootArgs *args = (FragRootArgs *)calloc(1, sizeof(FragRootArgs));
    if (!args) return;

    args->vm = vm;
    args->callback_global = (*env)->NewGlobalRef(env, callback);
    args->encap_port = (int)encapPort;
    args->sender_port = (int)senderPort;
    args->spi = (uint32_t)spi;

    const char *hex = (*env)->GetStringUTFChars(env, aesKeyHex, NULL);
    if (hex) {
        snprintf(args->aes_key_hex, sizeof(args->aes_key_hex), "%s", hex);
        (*env)->ReleaseStringUTFChars(env, aesKeyHex, hex);
    }

    pthread_t tid;
    if (pthread_create(&tid, NULL, fragroot_worker, args) == 0) {
        pthread_detach(tid);
    } else {
        if (args->callback_global) {
            (*env)->DeleteGlobalRef(env, args->callback_global);
        }
        free(args);
    }
}
