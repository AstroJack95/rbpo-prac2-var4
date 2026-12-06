#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define ARG_BUF_SIZE 32

static int validate_path(const char *path)
{
    if (path == NULL || path[0] == '\0') {
        return 0;
    }
    if (strstr(path, "..") != NULL || path[0] == '-') {
        return 0;
    }
    for (size_t i = 0; path[i] != '\0'; i++) {
        unsigned char c = (unsigned char)path[i];
        int is_alpha = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
        int is_digit = (c >= '0' && c <= '9');
        if (!(is_alpha || is_digit || c == '/' || c == '.' || c == '_' || c == '-')) {
            return 0;
        }
    }
    return 1;
}

int main(void)
{
    char *arg = malloc(ARG_BUF_SIZE);
    if (arg == NULL) {
        perror("malloc");
        return 1;
    }

    printf("Enter directory you want to display: ");
    if (fgets(arg, ARG_BUF_SIZE, stdin) == NULL) {
        fprintf(stderr, "Error: failed to read input.\n");
        free(arg);
        return 1;
    }

    size_t len = strlen(arg);
    if (len > 0 && arg[len - 1] == '\n') {
        arg[len - 1] = '\0';
    } else {
        int ch;
        int overflow = 0;
        while ((ch = getchar()) != '\n' && ch != EOF) {
            overflow = 1;
        }
        if (overflow) {
            fprintf(stderr, "Error: input too long (max %d chars).\n", ARG_BUF_SIZE - 1);
            free(arg);
            return 2;
        }
    }

    if (!validate_path(arg)) {
        fprintf(stderr, "Forbidden: invalid characters or path format!\n");
        free(arg);
        return 2;
    }

    char prog[] = "/bin/ls";
    char opt_l[] = "-l";
    char opt_end[] = "--";
    char env_path[] = "PATH=/usr/bin:/bin";
    char env_lc[] = "LC_ALL=C";

    char *argv_exec[] = { prog, opt_l, opt_end, arg, NULL };
    char *envp_exec[] = { env_path, env_lc, NULL };

    execve(prog, argv_exec, envp_exec);

    perror("execve");
    free(arg);
    return 1;
}
