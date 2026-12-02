#pragma once
#include <android/log.h>

#define NX_LOG_TAG "NEXUS"
#define NX_LOGI(...) __android_log_print(ANDROID_LOG_INFO, NX_LOG_TAG, __VA_ARGS__)
#define NX_LOGW(...) __android_log_print(ANDROID_LOG_WARN, NX_LOG_TAG, __VA_ARGS__)
#define NX_LOGE(...) __android_log_print(ANDROID_LOG_ERROR, NX_LOG_TAG, __VA_ARGS__)
