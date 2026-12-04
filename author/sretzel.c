#define _GNU_SOURCE
#include <fcntl.h>
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>

struct platter {
    uint64_t portions[3];
};

/* Writable storage required by the AMD64 hidden structure-return argument. */
char sret_storage[64];

__attribute__((naked, used)) void align_ret(void) {
    __asm__("ret");
}

__attribute__((naked, used)) void pop_rdi_ret(void) {
    __asm__("pop %rdi\nret");
}

static void receive_card(void *destination, size_t length) {
    if (read(STDIN_FILENO, destination, length) < 0)
        _exit(1);
}

__attribute__((noinline, used))
struct platter reveal_recipe(void) {
    struct platter result = {{0x535245545a454c31ULL, 0xdecafbad12345678ULL,
                              0x0ddba11cafef00dULL}};
    char flag[128] = {0};
    int fd = open("/flag", O_RDONLY);
    if (fd < 0) {
        static const char unavailable[] = "The secret recipe is unavailable.\n";
        (void)write(STDOUT_FILENO, unavailable, sizeof unavailable - 1);
        _exit(1);
    }

    ssize_t length = read(fd, flag, sizeof flag - 1);
    close(fd);
    if (length > 0) {
        static const char heading[] = "The secret sretzel recipe:\n";
        (void)write(STDOUT_FILENO, heading, sizeof heading - 1);
        (void)write(STDOUT_FILENO, flag, (size_t)length);
        (void)write(STDOUT_FILENO, "\n", 1);
    }
    return result;
}

__attribute__((noreturn, noinline, used))
void finish_session(void) {
    _exit(0);
}

static void take_order(void) {
    char card[64];
    static const char prompt[] = "Send recipe card:\n";
    (void)write(STDOUT_FILENO, prompt, sizeof prompt - 1);
    /* The protocol accepts up to 256 bytes into a 64-byte card. */
    receive_card(card, 256);
    (void)write(STDOUT_FILENO, "Card received.\n", 15);
}

int main(void) {
    static const char banner[] = "=== Sretzel ===\nA pretzel-shaped ABI puzzle.\n";
    (void)write(STDOUT_FILENO, banner, sizeof banner - 1);
    take_order();
    static const char closing[] = "The counter closes.\n";
    (void)write(STDOUT_FILENO, closing, sizeof closing - 1);
    return 0;
}
