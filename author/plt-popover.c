#define _GNU_SOURCE
#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>

static char daily_special[96];

__attribute__((naked, used, noinline)) void rop_ret(void) {
    __asm__ volatile ("ret");
}

__attribute__((naked, used, noinline)) void rop_pop_rdi(void) {
    __asm__ volatile ("pop %rdi; ret");
}

static int prepare_daily_special(void) {
    int fd = open("/flag", O_RDONLY);
    if (fd < 0)
        return -1;

    ssize_t count = read(fd, daily_special, sizeof(daily_special) - 1);
    close(fd);
    if (count <= 0)
        return -1;
    if (daily_special[count - 1] == '\n')
        daily_special[count - 1] = '\0';
    else
        daily_special[count] = '\0';
    return 0;
}

__attribute__((noinline)) static ssize_t receive_card(void *destination, size_t limit) {
    return read(STDIN_FILENO, destination, limit);
}

__attribute__((noinline)) static void take_order(void) {
    char card[64];
    puts("Send the recipe card:");
    (void)receive_card(card, 128);
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    if (prepare_daily_special() != 0) {
        puts("Today's special is unavailable.");
        return 1;
    }

    puts("PLT Popover order terminal");
    take_order();
    puts("Order received.");
    return 0;
}
