#define _POSIX_C_SOURCE 200809L
#include <errno.h>
#include <fcntl.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <unistd.h>

struct receipt {
    char note[32];
    char approved[4];
    char reserve[4];
};

_Static_assert(offsetof(struct receipt, approved) == 32, "unexpected receipt layout");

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

static ssize_t read_line(char *buffer, size_t capacity) {
    size_t used = 0;
    while (used + 1 < capacity) {
        char byte;
        ssize_t result = read(STDIN_FILENO, &byte, 1);
        if (result < 0 && errno == EINTR)
            continue;
        if (result <= 0) {
            if (used == 0)
                return result;
            break;
        }
        if (byte == '\n')
            break;
        buffer[used++] = byte;
    }
    if (used + 1 == capacity) {
        char byte;
        while (read(STDIN_FILENO, &byte, 1) == 1 && byte != '\n')
            ;
    }
    buffer[used] = '\0';
    return (ssize_t)used;
}

static void reveal_recipe(void) {
    char flag[128] = {0};
    int fd = open("/flag", O_RDONLY | O_CLOEXEC);
    if (fd < 0) {
        static const char unavailable[] = "The kitchen is closed.\n";
        write_all(STDOUT_FILENO, unavailable, sizeof unavailable - 1);
        _exit(1);
    }
    ssize_t length = read(fd, flag, sizeof flag - 1);
    close(fd);
    if (length > 0) {
        static const char recipe[] = "The secret congee recipe: ";
        write_all(STDOUT_FILENO, recipe, sizeof recipe - 1);
        write_all(STDOUT_FILENO, flag, (size_t)length);
        write_all(STDOUT_FILENO, "\n", 1);
    }
    _exit(0);
}

int main(void) {
    struct receipt ticket = {0};
    char first[32] = {0};
    char second[8] = {0};
    static const char first_prompt[] = "Base congee note> ";
    static const char second_prompt[] = "Finishing note> ";

    write_all(STDOUT_FILENO, first_prompt, sizeof first_prompt - 1);
    if (read_line(first, sizeof first) < 0)
        return 1;
    write_all(STDOUT_FILENO, second_prompt, sizeof second_prompt - 1);
    if (read_line(second, sizeof second) < 0)
        return 1;

    /* Bug: each note is individually bounded, but combined capacity is not. */
    strcpy(ticket.note, first);
    strcat(ticket.note, second);

    if (memcmp(ticket.approved, "PASS", sizeof ticket.approved) == 0)
        reveal_recipe();

    static const char rejected[] = "Order rejected.\n";
    write_all(STDOUT_FILENO, rejected, sizeof rejected - 1);
    return 0;
}
