#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

__attribute__((noinline, used)) static void reveal_recipe(void) {
    char flag[128];
    int fd = open("/flag", O_RDONLY);
    if (fd < 0) {
        puts("The chef's secret recipe is unavailable.");
        return;
    }
    ssize_t n = read(fd, flag, sizeof(flag));
    close(fd);
    if (n > 0) {
        write(STDOUT_FILENO, flag, (size_t)n);
        write(STDOUT_FILENO, "\n", 1);
    }
}

__attribute__((noinline)) static void take_order(void) {
    char card[64];
    unsigned int units = 0;

    puts("Cannelloni counter: each recipe unit is eight bytes.");
    fputs("How many units (1-12)? ", stdout);
    if (scanf("%u", &units) != 1 || units < 1 || units > 12) {
        puts("That order size is not on today's menu.");
        return;
    }
    /* Keep this byte-oriented protocol from consuming bytes after the newline. */
    int ch;
    do {
        ch = getchar();
    } while (ch != '\n' && ch != EOF);

    fputs("Send the recipe card: ", stdout);
    /* BUG: card is measured in bytes, but fread multiplies size by units. */
    size_t received = fread(card, sizeof(uint64_t), units, stdin);
    if (received != units) {
        puts("The recipe card arrived incomplete.");
        return;
    }
    puts("Recipe card received.");
}

int main(void) {
    setvbuf(stdin, NULL, _IONBF, 0);
    setvbuf(stdout, NULL, _IONBF, 0);
    take_order();
    puts("Thank you for visiting the cannelloni counter.");
    return 0;
}
