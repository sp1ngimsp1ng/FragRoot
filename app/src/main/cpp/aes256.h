#ifndef FRAGROOT_AES256_H
#define FRAGROOT_AES256_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

void aes256_ecb_decrypt(const uint8_t key[32], const uint8_t in[16], uint8_t out[16]);

#ifdef __cplusplus
}
#endif

#endif
