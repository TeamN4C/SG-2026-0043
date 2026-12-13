#define _GNU_SOURCE

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>
#include <unistd.h>

static void die(const char *message)
{
    perror(message);
    exit(EXIT_FAILURE);
}

static void sleep_milliseconds(long milliseconds)
{
    struct timespec request = {
        .tv_sec = milliseconds / 1000,
        .tv_nsec = (milliseconds % 1000) * 1000000,
    };

    while (nanosleep(&request, &request) == -1 && errno == EINTR) {
    }
}

static void write_all(int fd, const char *data, size_t size)
{
    while (size > 0) {
        ssize_t written = write(fd, data, size);
        if (written == -1) {
            if (errno == EINTR) {
                continue;
            }
            die("write");
        }
        if (written == 0) {
            fputs("write returned zero\n", stderr);
            exit(EXIT_FAILURE);
        }
        data += written;
        size -= (size_t)written;
    }
}

static void copy_status(void)
{
    char buffer[4096];
    ssize_t size;
    int fd = open("/proc/self/status", O_RDONLY | O_CLOEXEC);
    if (fd == -1) {
        die("open /proc/self/status");
    }

    puts("SG0043_ACTUAL_BEGIN");
    while ((size = read(fd, buffer, sizeof(buffer))) > 0) {
        write_all(STDOUT_FILENO, buffer, (size_t)size);
    }
    if (size == -1) {
        die("read status");
    }
    if (close(fd) == -1) {
        die("close status");
    }
    puts("SG0043_ACTUAL_END");
    fflush(stdout);
}

int main(void)
{
    if (setvbuf(stdout, NULL, _IONBF, 0) != 0) {
        die("setvbuf stdout");
    }

    while (access("/tmp/sg0043-go", F_OK) == -1) {
        if (errno != ENOENT) {
            die("access trigger");
        }
        sleep_milliseconds(100);
    }

    copy_status();
    for (;;) {
        sleep_milliseconds(1000);
    }
}
