#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

static int minutes(const char *s) {
    if (strlen(s) != 5 || s[2] != ':') return -1;
    for (int i = 0; i < 5; i++)
        if (i != 2 && !isdigit((unsigned char)s[i])) return -1;
    int hour = 10*(s[0]-'0') + s[1]-'0';
    int minute = 10*(s[3]-'0') + s[4]-'0';
    return hour < 24 && minute < 60 ? 60*hour + minute : -1;
}

int main(int argc, char **argv) {
    if (argc < 5 || argc % 2 == 0) {
        fprintf(stderr, "Usage: slot START END BOOKED_START BOOKED_END [... ]\n");
        return 2;
    }
    int start = minutes(argv[1]), end = minutes(argv[2]);
    int overlap = 0;
    for (int i = 1; i < argc; i += 2) {
        int a = minutes(argv[i]), b = minutes(argv[i+1]);
        if (a < 0 || a >= b) {
            fprintf(stderr, "Invalid interval: %s %s\n", argv[i], argv[i+1]);
            return 2;
        }
        // Half-open intervals allow back-to-back bookings.
        if (i > 1 && start < b && a < end) overlap = 1;
    }
    puts(overlap ? "Busy" : "Available");
    return overlap;
}
