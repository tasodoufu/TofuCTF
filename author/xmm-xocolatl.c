#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>
#include <unistd.h>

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

__attribute__((noinline, used))
void read_card(void *buffer, size_t capacity) {
    unsigned char *cursor = buffer;
    size_t received = 0;
    while (received < capacity) {
        ssize_t result = read(STDIN_FILENO, cursor + received, capacity - received);
        if (result < 0 && errno == EINTR)
            continue;
        if (result <= 0)
            return;
        received += (size_t)result;
    }
}

__attribute__((noreturn, noinline, used))
static void reveal_recipe(void) {
    char flag[128] = {0};
    int fd = open("/flag", O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
        static const char unavailable[] = "The chocolate recipe is unavailable.\n";
        write_all(STDOUT_FILENO, unavailable, sizeof unavailable - 1);
        _exit(1);
    }
    ssize_t length = read(fd, flag, sizeof flag - 1);
    close(fd);
    if (length > 0) {
        static const char heading[] = "The secret Xocolatl recipe:\n";
        write_all(STDOUT_FILENO, heading, sizeof heading - 1);
        write_all(STDOUT_FILENO, flag, (size_t)length);
        write_all(STDOUT_FILENO, "\n", 1);
    }
    _exit(0);
}

__attribute__((noreturn, noinline, used))
void serve_xocolatl(double token) {
    if (token == 13.375)
        reveal_recipe();
    static const char denied[] = "That is not the secret ingredient.\n";
    write_all(STDOUT_FILENO, denied, sizeof denied - 1);
    _exit(0);
}

/* Deliberate gadgets: the first transfers RAX's bits into the first FP arg. */
__asm__(
    ".text\n"
    ".global pop_rax_ret\n"
    ".type pop_rax_ret,@function\n"
    "pop_rax_ret:\n"
    "    pop %rax\n"
    "    ret\n"
    ".size pop_rax_ret,.-pop_rax_ret\n"
    ".global rax_to_xmm0_ret\n"
    ".type rax_to_xmm0_ret,@function\n"
    "rax_to_xmm0_ret:\n"
    "    movq %rax,%xmm0\n"
    "    ret\n"
    ".size rax_to_xmm0_ret,.-rax_to_xmm0_ret\n"
);

/* Fixed 64-byte card followed by saved RBP and RIP; the input cap is 112. */
__asm__(
    ".section .rodata\n"
    "order_prompt:\n"
    "    .asciz \"Chocolate order card> \"\n"
    ".text\n"
    ".global take_order\n"
    ".type take_order,@function\n"
    "take_order:\n"
    "    push %rbp\n"
    "    mov %rsp,%rbp\n"
    "    sub $0x40,%rsp\n"
    "    mov $1,%edi\n"
    "    lea order_prompt(%rip),%rsi\n"
    "    mov $22,%edx\n"
    "    call write@PLT\n"
    "    lea -0x40(%rbp),%rdi\n"
    "    mov $112,%esi\n"
    "    call read_card\n"
    "    leave\n"
    "    ret\n"
    ".size take_order,.-take_order\n"
);

extern void take_order(void);

int main(void) {
    take_order();
    return 0;
}
