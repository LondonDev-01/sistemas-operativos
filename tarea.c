#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <errno.h>

#define MAX_LINE   1024
#define MAX_ARGS   128

static int parse_line(char *line, char **args) {
    int argc = 0;
    char *token = strtok(line, " \t\n");
    while (token != NULL && argc < MAX_ARGS - 1) {
        args[argc++] = token;
        token = strtok(NULL, " \t\n");
    }
    args[argc] = NULL;
    return argc;
}

static void print_prompt(void) {
    char prompt[64];
    int len = snprintf(prompt, sizeof(prompt), "[myshell %d]$ ", (int)getpid());
    write(STDOUT_FILENO, prompt, len);
}

static ssize_t read_line(char *buf, size_t size) {
    ssize_t n = 0, total = 0;
    char c;
    while (total < (ssize_t)(size - 1)) {
        n = read(STDIN_FILENO, &c, 1);
        if (n <= 0) {
            if (total == 0) return -1;
            break;
        }
        if (c == '\n') break;
        buf[total++] = c;
    }
    buf[total] = '\0';
    return total;
}

static void execute_command(char **args) {
    pid_t pid = fork();

    if (pid < 0) {
        perror("myshell: fork");
        return;
    }

    if (pid == 0) {
        execvp(args[0], args);

        fprintf(stderr, "myshell: %s: %s\n", args[0], strerror(errno));
        _exit(EXIT_FAILURE);
    }

    int status;
    waitpid(pid, &status, 0);
}

int main(void) {
    char  line[MAX_LINE];
    char *args[MAX_ARGS];

    while (1) {
        print_prompt();

        ssize_t n = read_line(line, sizeof(line));

        if (n < 0) {
            write(STDOUT_FILENO, "\n", 1);
            break;
        }

        if (n == 0) continue;

        int argc = parse_line(line, args);
        if (argc == 0) continue;

        if (strcmp(args[0], "exit") == 0) {
            write(STDOUT_FILENO, "Saliendo de myshell. ¡Hasta luego!\n", 36);
            break;
        }

        execute_command(args);
    }

    return EXIT_SUCCESS;
}
