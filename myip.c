#include "fcgi_stdio.h" /* fcgi library; put it first*/

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define SD_LISTEN_FDS_START 3

static int parse_positive_int(const char *value, long *result)
{
    char *end = NULL;
    long parsed;

    if (!value || !*value) {
        return -1;
    }

    errno = 0;
    parsed = strtol(value, &end, 10);
    if (errno || *end || parsed < 0) {
        return -1;
    }

    *result = parsed;
    return 0;
}

static int initialize(void)
{
    long listen_pid;
    long listen_fds;

    if (parse_positive_int(getenv("LISTEN_PID"), &listen_pid) < 0 ||
        listen_pid != getpid()) {
        fprintf(stderr, "myip: expected systemd socket activation for this process\n");
        return -1;
    }

    if (parse_positive_int(getenv("LISTEN_FDS"), &listen_fds) < 0 ||
        listen_fds != 1) {
        fprintf(stderr, "myip: expected exactly one inherited socket from systemd\n");
        return -1;
    }

    if (dup2(SD_LISTEN_FDS_START, STDIN_FILENO) < 0) {
        perror("myip: dup2");
        return -1;
    }

    unsetenv("LISTEN_PID");
    unsetenv("LISTEN_FDS");
    unsetenv("LISTEN_FDNAMES");

    return 0;
}

int main(void)
{
    /* Initialization. */  
    if (initialize() < 0) {
        return EXIT_FAILURE;
    }

    /* Response loop. */
    while (FCGI_Accept() >= 0)   {

        char *ip = getenv("REMOTE_ADDR");
        if (ip) {
            printf("Content-type: text/plain\r\n\r\n%s\n", ip);
        } else {
            printf("Content-type: text/plain\r\n\r\n");
        }
    }
}
