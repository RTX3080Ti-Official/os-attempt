#include "../drivers/screen.h"

int strcmp(char s1[], char s2[]) {
    int i;
    for (i = 0; s1[i] == s2[i]; i++) {
        if (s1[i] == '\0') return 0;
    }
    return s1[i] - s2[i];
}

void execute_command(char *input) {
    if (strcmp(input, "HELP") == 0) {
        print("Commands: HELP, CLEAR, PING\n");
    } else if (strcmp(input, "CLEAR") == 0) {
        clear_screen();
    } else if (strcmp(input, "PING") == 0) {
        print("PONG! Your kernel is alive.\n");
    } else {
        print("Unknown command: ");
        print(input);
        print("\n");
    }
    print("> ");
}