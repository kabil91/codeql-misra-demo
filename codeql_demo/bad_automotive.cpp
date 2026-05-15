// bad_automotive.cpp
// This file intentionally contains MISRA C++ 2023 violations.
// Use it to see what CodeQL detects and reports in the Security tab.
//test
#include <stdio.h>      // VIOLATION: banned C-style I/O header (MISRA 27-0-1)
#include <stdlib.h>     // VIOLATION: banned C standard library  (MISRA 18-0-1)

int global_speed = 0;   // VIOLATION: global namespace pollution (MISRA 7-3-1)

// Uses printf — not timing-deterministic in real-time systems
void print_speed() {
    printf("Speed is: %d\n", global_speed);
}

// switch without default — undefined behavior if gear=99 arrives from a sensor
void handle_gear(int gear) {
    switch (gear) {
        case 1: global_speed = 10; break;
        case 2: global_speed = 30; break;
        case 3: global_speed = 60; break;
        // NO DEFAULT → if gear=5 arrives, nothing happens, speed is unchanged
    }
}

// malloc — dynamic memory allocation is banned in safety systems
int* allocate_buffer(int size) {
    return (int*)malloc(size * sizeof(int));
}

// Recursive function — stack depth is unbounded, banned in MISRA
int factorial(int n) {
    if (n <= 1) return 1;
    return n * factorial(n - 1);
}

// Implicit int→char conversion — silent overflow if global_speed > 127
void check_speed() {
    char speed_byte = global_speed;
    if (speed_byte > 100) {
        print_speed();
    }
}

int main() {
    allocate_buffer(10);
    handle_gear(5);   // gear=5 → no matching case → undefined
    factorial(10);
    check_speed();
    return 0;
}
