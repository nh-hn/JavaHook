//
// Created by DELL on 2025/11/15.
//


#ifndef RESERVANCE_TRAMPOLINE_H
#define RESERVANCE_TRAMPOLINE_H

#include <stdint.h>

void setupTrampoline(uint32_t code);

void *genTrampoline(void *Hookmethod,void* entrypoint);

#endif //RESERVANCE_TRAMPOLINE_H
