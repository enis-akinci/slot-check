# Slot Check

Can a study group reserve a room from 09:00 to 10:00? This C11 command-line tool compares a proposed slot with any number of existing bookings for one room on one day.

```sh
cc -std=c11 -Wall -Wextra slot.c -o slot
./slot 09:00 10:00 08:00 09:00 10:00 11:00
# Available
sh test.sh
```

The first pair is the request. Each later pair is an existing reservation. Use 24-hour HH:MM times. A booking that ends at 09:00 leaves the room free at 09:00. Overnight and zero-length intervals are invalid.

The scan takes O(n) time and constant extra space. Exit codes are 0 for available, 1 for busy and 2 for invalid input.

An independent learning exercise built with AI assistance using synthetic examples.
