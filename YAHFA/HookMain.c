//
// Created by DELL on 2025/11/13.
//
#include "jni.h"
#include <android/log.h>

#include "includes/utils.h"
#include "includes/trampoline.h"



static uint32_t getFlags(char *method) {
    uint32_t access_flags = read32(method + OFFSET_access_flags_in_ArtMethod);
    return access_flags;
}

static void setFlags(char *method, uint32_t access_flags) {
    write32(method + OFFSET_access_flags_in_ArtMethod, access_flags);
}


static void* getArtMethod(JNIEnv *env,jobject jmethod){
    void *artmethod = NULL;
    if(android_get_device_api_level() >= 30){
        LOGD("版本大于30，回来重新处理");
    }else{
        artmethod = (void *)(*env)->FromReflectedMethod(env,jmethod);
    }
    return artmethod;
}


static void setNonCompilable(void *method) {

    uint32_t access_flags = getFlags(method);
    uint32_t old_flags = access_flags;
    access_flags |= kAccCompileDontBother;
    setFlags(method, access_flags);
    LOGD("setNonCompilable: change access flags from 0x%x to 0x%x", old_flags, access_flags);

}


static int replaceArtMethod(JNIEnv *env,void* origin,void* hook,int isback){
    //先搞一个入口函数 核心就是把entry_point_from_jni_改成了hookartmethod的地址
    // entry_point_from_quick_compiled_code_改成了一段跳板，这段跳板做了什么事，先取出那段artmethod地址，然后加载里面的compiled_code，然后就执行了hook函数
    void *enter_point = NULL;
    if(isback) {
        LOGD("isback====1");
        void *originEntrypoint = readAddr((char *) hook + OFFSET_entry_point_from_quick_compiled_code_in_ArtMethod);
        // entry point hardcoded
        enter_point = genTrampoline(hook, originEntrypoint);
    }
    else {
        // entry point from ArtMethod struct
        enter_point = genTrampoline(hook, NULL);
    }
    LOGD("enter_point:%p",enter_point);
    LOGD("replace entry point from %p to %p",
         readAddr((char *) origin + OFFSET_entry_point_from_quick_compiled_code_in_ArtMethod),
         enter_point
    );
    writeAddr((char *) origin + OFFSET_entry_point_from_quick_compiled_code_in_ArtMethod,enter_point);
    if (OFFSET_entry_point_from_interpreter_in_ArtMethod != 0) {
        void *interpEntrypoint = readAddr((char *) hook + OFFSET_entry_point_from_interpreter_in_ArtMethod);
        writeAddr((char *) origin + OFFSET_entry_point_from_interpreter_in_ArtMethod,interpEntrypoint);
    }
    uint32_t access_flags = getFlags(origin);
    uint32_t old_flags = access_flags;
    access_flags &= ~kAccFastInterpreterToInterpreterInvoke;
    access_flags |= kAccNative;
    setFlags(origin, access_flags);
    LOGD("change access flags from 0x%x to 0x%x", old_flags, access_flags);
    return 1;
}


void Hook_init(){
    //sdk版本为29
    kAccCompileDontBother = 0x02000000;
    OFFSET_access_flags_in_ArtMethod = 4;
    OFFSET_entry_point_from_quick_compiled_code_in_ArtMethod = roundUpToPtrSize(4 * 4 + 2 * 2) + pointer_size;
    LOGD("OFFSET_entry_point_from_quick_compiled_code_in_ArtMethod:%d",OFFSET_entry_point_from_quick_compiled_code_in_ArtMethod);

    setupTrampoline(OFFSET_entry_point_from_quick_compiled_code_in_ArtMethod);
}


void Java_com_xz_reservance_HookMain_dohook(JNIEnv* jniEnv,jclass clazz
                                                ,jobject origin,jobject hook,jobject back){
    //获取他俩的artmethod
    void* origin_artmethod = getArtMethod(jniEnv,origin);
    void* hook_artmethod = getArtMethod(jniEnv,hook);
    void* back_artmethod = NULL;
    if(back != NULL){
        back_artmethod = getArtMethod(jniEnv,back);
        LOGD("origin_artmethod:%p, hook_Art: %p, Back_Art: %p",origin_artmethod,hook_artmethod,back_artmethod);
    }else{
        LOGD("origin_artmethod:%p, hook_Art: %p",origin_artmethod,hook_artmethod);
    }

    Hook_init();

    setNonCompilable(origin_artmethod);
    if(back_artmethod){
        setNonCompilable(back_artmethod);
        replaceArtMethod(jniEnv,back_artmethod, origin_artmethod,1);

    }
    if(replaceArtMethod(jniEnv,origin_artmethod,hook_artmethod,0) > 0){
        LOGD("替换方法成功，点击运行即可");
    }else{
        LOGD("替换失败");
    }
}


