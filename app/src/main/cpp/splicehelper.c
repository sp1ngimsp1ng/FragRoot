#include <sys/syscall.h>
#include <stdlib.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

#define DST_OUT_FD  0
#define DST_PIPE_FD 1
#define CHUNK_LEN   16

__attribute__((naked)) static long raw_sc1(unsigned long r0, unsigned long sc_nr) {
    asm volatile("mov x8, x1\nsvc 0\nret\n":::"x8");
}

__attribute__((naked)) static long raw_sc3(
    unsigned long r0, unsigned long r1, unsigned long r2, unsigned long sc_nr) {
    asm volatile("mov x8, x3\nsvc 0\nret\n":::"x8");
}

__attribute__((naked)) static long raw_sc6(
    unsigned long r0, unsigned long r1, unsigned long r2,
    unsigned long r3, unsigned long r4, unsigned long r5, unsigned long sc_nr) {
    asm volatile("mov x8, x6\nsvc 0\nret\n":::"x8");
}

static unsigned long str_to_u64(const char *ptr) {
    unsigned long acc = 0;
    while (*ptr) {
        acc = acc * 10 + (unsigned long)(*ptr - '0');
        ptr++;
    }
    return acc;
}

static int str_same(const char *lhs, const char *rhs) {
    while (*lhs && *rhs && *lhs == *rhs) {
        lhs++;
        rhs++;
    }
    return *lhs == *rhs;
}

static void finish_proc(unsigned long code) {
    raw_sc1(code, __NR_exit_group);
}

int main(int argc, char **argv) {
    if (argc < 3 || argc > 4) {
        finish_proc(1);
    }

    off64_t pos = (off64_t)str_to_u64(argv[1]);
    const char *path_arg = argv[2];
    const char *op_mode = (argc >= 4) ? argv[3] : NULL;

    int src_fd = (int)raw_sc3(
        (unsigned long)AT_FDCWD,
        (unsigned long)path_arg,
        (unsigned long)O_RDONLY,
        __NR_openat);
    if (src_fd < 0) {
        finish_proc(1);
    }

    if (op_mode && str_same(op_mode, "r")) {
        raw_sc3((unsigned long)src_fd, (unsigned long)pos, SEEK_SET, __NR_lseek);
        unsigned char io_buf[CHUNK_LEN];
        long bytes_in = raw_sc3((unsigned long)src_fd, (unsigned long)io_buf, CHUNK_LEN, __NR_read);
        if (bytes_in != CHUNK_LEN) {
            finish_proc(1);
        }
        if (raw_sc3(DST_OUT_FD, 0, SEEK_CUR, __NR_lseek) != (long)-29L) {
            finish_proc(3);
        }
        long bytes_out = raw_sc3(DST_OUT_FD, (unsigned long)io_buf, CHUNK_LEN, __NR_write);
        finish_proc((unsigned long)(bytes_out == CHUNK_LEN ? 0 : 2));
    }

    long spliced = raw_sc6(
        (unsigned long)src_fd,
        (unsigned long)&pos,
        DST_PIPE_FD,
        (unsigned long)NULL,
        CHUNK_LEN,
        SPLICE_F_MOVE,
        __NR_splice);
    finish_proc((unsigned long)(spliced == CHUNK_LEN ? 0 : 1));
    return 0;
}
