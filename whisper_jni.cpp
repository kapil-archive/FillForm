#include <jni.h>
#include <string>
#include "whisper.h"

static whisper_context *ctx;

extern "C"
JNIEXPORT void JNICALL
Java_com_example_fillform_WhisperManager_initModel(
        JNIEnv *env,
jobject thiz,
        jstring modelPath) {

const char *path = env->GetStringUTFChars(modelPath, 0);

ctx = whisper_init_from_file(path);

env->ReleaseStringUTFChars(modelPath, path);
}

extern "C"
JNIEXPORT jstring JNICALL
        Java_com_example_fillform_WhisperManager_transcribe(
        JNIEnv *env,
        jobject thiz,
jfloatArray audioData) {

int len = env->GetArrayLength(audioData);
jfloat *audio = env->GetFloatArrayElements(audioData, 0);

whisper_full_params params =
        whisper_full_default_params(WHISPER_SAMPLING_GREEDY);

params.print_progress = false;
params.print_special = false;
params.translate = true;

whisper_full(ctx, params, audio, len);

std::string result;

int n = whisper_full_n_segments(ctx);

for (int i = 0; i < n; i++) {
result += whisper_full_get_segment_text(ctx, i);
}

env->ReleaseFloatArrayElements(audioData, audio, 0);

return env->NewStringUTF(result.c_str());
}