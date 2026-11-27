#include <stdint.h>
#include <stddef.h>

char libcxx_start[16] = {0};
char libcxx_data[128] = {0};
uint32_t libcxx_len = 64;
char libcxx_first_inst_copy[4] = {0};
uint32_t libcxx_ko_target_off = 0;

int find_hook_target(const char *lib, const char *sym,
                     uint64_t *hook, uint64_t *payload, uint32_t *first_insn,
                     size_t shellcode_size) {
    (void)lib;
    (void)sym;
    (void)shellcode_size;
    if (hook) *hook = 0;
    if (payload) *payload = 0;
    if (first_insn) *first_insn = 0;
    return 1;
}
