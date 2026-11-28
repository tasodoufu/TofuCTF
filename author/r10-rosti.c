#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <stddef.h>
#include <unistd.h>

const char flag_path[] = "/flag";

static void write_all(int fd, const void *buffer, size_t length) {
    const unsigned char *cursor = buffer;
    while (length > 0) {
        ssize_t result = write(fd, cursor, length);
        if (result < 0 && errno == EINTR)
            continue;
        if (result <= 0)
            _exit(1);
        cursor += (size_t)result;
        length -= (size_t)result;
    }
}

/* The fixed 256-byte read deliberately exceeds take_order's 64-byte card. */
__asm__(
    ".section .rodata\n"
    "order_prompt:\n"
    "    .asciz \"Order card (256 bytes)> \"\n"
    ".text\n"
    ".global take_order\n"
    ".type take_order,@function\n"
    "take_order:\n"
    "    push %rbp\n"
    "    mov %rsp,%rbp\n"
    "    sub $0x40,%rsp\n"
    "    mov $1,%edi\n"
    "    lea order_prompt(%rip),%rsi\n"
    "    mov $24,%edx\n"
    "    call write@PLT\n"
    "    xor %edi,%edi\n"
    "    lea -0x40(%rbp),%rsi\n"
    "    mov $256,%edx\n"
    "    call read@PLT\n"
    "    leave\n"
    "    ret\n"
    ".size take_order,.-take_order\n"
);

/* Explicit, stable gadgets keep the lesson focused on the Linux syscall ABI. */
__asm__(
    ".text\n"
    ".global pop_rax_ret\n"
    ".type pop_rax_ret,@function\n"
    "pop_rax_ret: pop %rax; ret\n"
    ".size pop_rax_ret,.-pop_rax_ret\n"
    ".global pop_rdi_ret\n"
    ".type pop_rdi_ret,@function\n"
    "pop_rdi_ret: pop %rdi; ret\n"
    ".size pop_rdi_ret,.-pop_rdi_ret\n"
    ".global pop_rsi_ret\n"
    ".type pop_rsi_ret,@function\n"
    "pop_rsi_ret: pop %rsi; ret\n"
    ".size pop_rsi_ret,.-pop_rsi_ret\n"
    ".global pop_rdx_ret\n"
    ".type pop_rdx_ret,@function\n"
    "pop_rdx_ret: pop %rdx; ret\n"
    ".size pop_rdx_ret,.-pop_rdx_ret\n"
    ".global pop_r10_ret\n"
    ".type pop_r10_ret,@function\n"
    "pop_r10_ret: pop %r10; ret\n"
    ".size pop_r10_ret,.-pop_r10_ret\n"
    ".global syscall_ret\n"
    ".type syscall_ret,@function\n"
    "syscall_ret: syscall; ret\n"
    ".size syscall_ret,.-syscall_ret\n"
    ".global syscall_end\n"
    ".type syscall_end,@function\n"
    "syscall_end: syscall; ud2\n"
    ".size syscall_end,.-syscall_end\n"
);

extern void take_order(void);

int main(void) {
    static const char prompt[] = "The kitchen accepts one oversized order card.\n";
    write_all(STDOUT_FILENO, prompt, sizeof prompt - 1);
    take_order();
    return 0;
}
