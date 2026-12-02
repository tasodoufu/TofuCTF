#define _GNU_SOURCE
#include <errno.h>
#include <fcntl.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

typedef void (*halt_callback)(void);

struct vm_state {
    uint64_t operands[8];
    halt_callback on_halt;
};

static struct vm_state vm;
static size_t stack_depth;

__attribute__((noreturn, noinline, used))
static void serve_secret_recipe(void) {
    char flag[128] = {0};
    int fd = open("/flag", O_RDONLY);
    if (fd < 0) {
        static const char unavailable[] = "The secret recipe is unavailable.\n";
        write(STDOUT_FILENO, unavailable, sizeof unavailable - 1);
        _exit(1);
    }
    ssize_t length = read(fd, flag, sizeof flag - 1);
    close(fd);
    if (length > 0) {
        static const char heading[] = "The bonus bao recipe:\n";
        write(STDOUT_FILENO, heading, sizeof heading - 1);
        write(STDOUT_FILENO, flag, (size_t)length);
        write(STDOUT_FILENO, "\n", 1);
    }
    _exit(0);
}

static void ordinary_halt(void) {
    puts("The VM halts. No bonus recipe this time.");
}

int main(void) {
    char line[128];
    setvbuf(stdout, NULL, _IONBF, 0);
    vm.on_halt = ordinary_halt;
    puts("=== VM Bao ===");
    puts("Instructions: PUSH <integer> or HALT");
    puts("The operand stack holds eight values.");

    while (fgets(line, sizeof line, stdin)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (strncmp(line, "PUSH ", 5) == 0) {
            char *end = NULL;
            errno = 0;
            unsigned long long value = strtoull(line + 5, &end, 0);
            if (errno || end == line + 5 || *end != '\0') {
                puts("Invalid operand.");
                continue;
            }
            /* Off by one: valid operand indices are 0 through 7. */
            if (stack_depth > 8) {
                puts("Operand stack full.");
                continue;
            }
            vm.operands[stack_depth++] = (uint64_t)value;
            printf("PUSH accepted (depth %zu).\n", stack_depth);
            continue;
        }
        if (strcmp(line, "HALT") == 0) {
            vm.on_halt();
            return 0;
        }
        puts("Unknown instruction.");
    }
    return 0;
}
