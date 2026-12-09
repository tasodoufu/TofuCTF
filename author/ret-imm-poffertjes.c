#define _GNU_SOURCE
#include <fcntl.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

enum { ORDER_CODE = 0x51a7 };

__attribute__((noinline, used)) static void serve_secret(unsigned long code) {
    char flag[128];
    if (code != ORDER_CODE) {
        puts("That ticket does not match the order.");
        return;
    }

    int fd = open("/flag", O_RDONLY);
    if (fd < 0) {
        puts("The secret recipe is unavailable.");
        return;
    }
    ssize_t count = read(fd, flag, sizeof(flag));
    close(fd);
    if (count > 0) {
        (void)write(STDOUT_FILENO, flag, (size_t)count);
        (void)write(STDOUT_FILENO, "\n", 1);
    }
    _exit(0);
}

/* pop rdi; ret $0x10 consumes the destination and skips two stack words. */
__attribute__((naked, noinline, used)) static void ret_imm16_gadget(void) {
    __asm__ volatile("pop %rdi\n\tret $0x10");
}

__attribute__((noinline)) static ssize_t receive_card(void *destination,
                                                       size_t capacity) {
    return read(STDIN_FILENO, destination, capacity);
}

__attribute__((noinline)) static void take_order(void) {
    char card[64];

    puts("Poffertjes counter: one ticket, one secret order.");
    fputs("Send your recipe card: ", stdout);
    /* BUG: the service reads twice the size of the fixed recipe-card buffer. */
    (void)receive_card(card, sizeof(card) * 2);
    puts("Card received.");
}

int main(void) {
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);
    take_order();
    puts("Thanks for visiting the Poffertjes counter.");
    return 0;
}
