//
// Created by DELL on 2025/11/15.
//

#include "includes/trampoline.h"
#include <unistd.h>
#include <sys/mman.h>
#include "string.h"
#include "includes/utils.h"

// 60 00 00 58 ; ldr x0, 12
// 10 00 40 F8 ; ldr x16, [x0]
// 00 02 1f d6 ; br x16
// 78 56 34 12
// 89 67 45 23 ; 0x2345678912345678 (addr of the hook method)
unsigned char trampoline[] = {
        0x00, 0x00, 0x00, 0x00, // code_size_ in OatQuickMethodHeader
        0x60, 0x00, 0x00, 0x58,
        0x10, 0x00, 0x40, 0xf8,
        0x00, 0x02, 0x1f, 0xd6,
        0x78, 0x56, 0x34, 0x12,
        0x89, 0x67, 0x45, 0x23
};

// 60 00 00 58 ; ldr x0, 12
// 90 00 00 58 ; ldr x16, 16
// 00 02 1f d6 ; br x16
// 78 56 34 12
// 89 67 45 23 ; 0x2345678912345678 (addr of the hook method)
// 78 56 34 12
// 89 67 45 23 ; 0x2345678912345678 (original entry point of the target method)
unsigned char trampolineForBackup[] = {
        0x60, 0x00, 0x00, 0x58,
        0x90, 0x00, 0x00, 0x58,
        0x00, 0x02, 0x1f, 0xd6,
        0x78, 0x56, 0x34, 0x12,
        0x89, 0x67, 0x45, 0x23,
        0x78, 0x56, 0x34, 0x12,
        0x89, 0x67, 0x45, 0x23
};
static unsigned char *currentTrampolineOff = 0;

void setupTrampoline(uint32_t code){
    trampoline[9] |= code << 4;
    trampoline[10] |= code >> 4;
}

void* genTrampoline(void *Hookmethod,void* entrypoint){
    //根据不同架构计算跳板大小，不过我直接改成了arm64了，虽然可以写死但为了好看还是先这么写
    //计算大小竟然纯粹是为了看开辟的写shellcode的空间还够不够，服了
    u_long trampoline_size = entrypoint != NULL ? sizeof(trampolineForBackup) : sizeof(trampoline);
    LOGD("跳板大小:0x%lx",trampoline_size);
    u_long pagesize = getpagesize();
    unsigned char *targetAddr = NULL;
    //把开头准备好
    if(currentTrampolineOff == 0){
        targetAddr = mmap(0,pagesize,PROT_EXEC | PROT_READ | PROT_WRITE,MAP_ANONYMOUS | MAP_PRIVATE,0,0);
        LOGD("mmap申请的内存空间:%p",targetAddr);
        memset((void*)targetAddr,0,pagesize);
    }else{
        targetAddr = currentTrampolineOff;
    }

    if(entrypoint != NULL){
        memcpy((void*)targetAddr,(void*)trampolineForBackup,trampoline_size);
        LOGD("memcpy trampolineForBackup: %p",targetAddr);
    }else{
        memcpy((void*)targetAddr,(void*)trampoline,trampoline_size);
        LOGD("memcpy trampoline: %p",targetAddr);

    }
    if(entrypoint) {
        memcpy(targetAddr + 20, &entrypoint, pointer_size);
        memcpy(targetAddr + 12, &Hookmethod, pointer_size);
    }
    else {
        //从偏移0x10处相当于一个重定位操作，把占位的0x123412改成正常的artmethod
        memcpy(targetAddr + 16, &Hookmethod, pointer_size);
    }


    if(entrypoint == NULL) {
        targetAddr += 4;
    }

    currentTrampolineOff = targetAddr + trampoline_size;

    return targetAddr;
}