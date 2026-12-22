# C-Project
# College Event Registration and Management System

A menu-driven C mini project for managing college events and student registrations.

## Features
- Add and display events.
- Register students for events.
- Generate a registration ID.
- Prevent registrations after event capacity is reached.
- Cancel a registration.
- Generate participant and capacity reports.
- Store event and registration records in text files.

## C concepts demonstrated
- Arrays: event and registration record collections.
- Functions: separate functions for event, registration, booking and reporting modules.
- Pointers: arrays are passed to file load/save functions.
- Structures: `Event` and `Registration`.
- Union: payment information uses a shared-memory union with a payment-type tag.
- File handling: `FILE *`, `fopen`, `fscanf`, `fprintf`, `fclose`.
- Storage classes: `auto` local variables, `register` loop counters can be added in a report loop, `static` registration ID, and `extern` shared application flag.

## Compile
Using GCC:
```bash
gcc main.c event_module.c registration_module.c booking_module.c report_module.c -o college_event
```

## Run
```bash
./college_event
```
On Windows:
```bash
college_event.exe
```

The program creates `events.txt` and `registrations.txt` in the current working directory.

## Team module split
1. Event management — `event_module.c`
2. Student registration — `registration_module.c`
3. Booking management — `booking_module.c`
4. Reports — `report_module.c`

Each team member should understand, test, and commit their own module from their own GitHub account.

## Important demo note
Payment information is simulated for demonstrating a union. Do not enter real card numbers or sensitive payment details.
