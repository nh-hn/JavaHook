//
// Created by DELL on 2025/11/15.
//

#ifndef RESERVANCE_UTILS_H
#define RESERVANCE_UTILS_H
#include "android/log.h"
#include <sys/types.h>

#define LOG_TAG "YAHFA"

#define LOGD(...) ((void)__android_log_print(ANDROID_LOG_DEBUG , LOG_TAG, __VA_ARGS__))

typedef unsigned long u_long;
//开辟的空间大小

#define pointer_size sizeof(void *)

#define writeAddr(addr, value) *((void **)(addr)) = (value)

#define roundUpToPtrSize(v) (v + pointer_size - 1 - ((v + pointer_size - 1) & (pointer_size - 1)))

#define read32(addr) *((uint32_t *)(addr))

#define readAddr(addr) *((void **)(addr))

#define write32(addr, value) *((uint32_t *)(addr)) = (value)



static uint32_t kAccNative = 0x0100;
static u_int32_t kAccCompileDontBother = 0x01000000;
static uint32_t OFFSET_entry_point_from_interpreter_in_ArtMethod;
static uint32_t OFFSET_entry_point_from_quick_compiled_code_in_ArtMethod;
static uint32_t OFFSET_access_flags_in_ArtMethod;
static uint32_t kAccFastInterpreterToInterpreterInvoke = 0x40000000;


#endif //RESERVANCE_UTILS_H
