/*
Memory Mapping and Page Fault Monitoring with `mmap()`

### Assignment: 4 (10 Marks) [CO2]

### Objective:

This C program demonstrates the use of the `mmap()` system call to map a large file (approximately 8GB) into the virtual address space. It then performs random write and read operations at specific offsets and verifies the consistency of the data using the `sar` command to monitor page faults. The goal is to observe how page faults increase as memory is accessed and to analyze the behavior of memory-mapped files.

### Task:

1. File Creation: Create a file of size 8GB using the `fallocate` command.
2. Random Writes and Reads: Randomly choose a byte value (X) between 0-255 and a random offset (F) between 0 and 8GB. Write the byte value X to the file at offset F, and then read the value back from the same offset.
3. Verification: If the value read does not match the value written, print an error message and terminate the program.
4. Infinite Loop: The write-read-verification sequence is executed in an infinite loop.
5. Page Fault Monitoring: The `sar -B 1` command is run in parallel to monitor page faults, which will increase as the program performs its operations.

### Inputs:

* File Name: "BIG__FILE" 
* File Size: 8GB
* Random Byte Value (X): Randomly generated between 0 and 255
* Random Offset (F): Randomly generated between 0 and 8GB

### Program Flow:

1. File Creation and Allocation: The program first creates an 8GB file using the `open()` system call and allocates space using `fallocate()`.
2. Memory Mapping: The file is mapped into the process's virtual address space using `mmap()`, with both read and write permissions.
3. Random Write-Read Operations:

   * The program generates random values for the byte (`X`) and the offset (`F`).
   * It writes the byte value `X` to the mapped memory at the offset `F`.
   * It then reads back the value at the same offset.
   * If there is a mismatch, an error message is printed with the hexadecimal offset and the mismatched values.
4. Continuous Execution: This sequence repeats indefinitely.
5. Page Fault Monitoring: The `sar -B 1` command is executed in parallel to observe the system's page fault behavior. As the program runs, page faults will increase, reflecting the memory mapping and accesses.

### Sample Input/Output:

#### Command 1: Program Execution

```
$ gcc Ass4.c 
$ ./a.out
```

#### Output:

```
Verified: Offset 0xc4819ea, Value 0xea
Verified: Offset 0x4b1ea93a, Value 0xb3
Verified: Offset 0x1b5e5e98, Value 0xb5
Verified: Offset 0x21cd4fcd, Value 0x45
Verified: Offset 0x1b30f0ce, Value 0x9f
Verified: Offset 0xa3a146e, Value 0xd8
Verified: Offset 0x53f3525f, Value 0x9a
Verified: Offset 0x2cb37865, Value 0x6d
Verified: Offset 0x79e3873, Value 0xa7
...
```

#### `sar -B 1` Output:

```
$ sar -B 1
Linux 5.15.0-139-generic (adminpc-HP-Pro-Tower-280-G9-PCI-Desktop-PC) 	21/08/25 	_x86_64_	(12 CPU)

12:04:53 PM IST  pgpgin/s pgpgout/s   fault/s  majflt/s  pgfree/s pgscank/s pgscand/s pgsteal/s    %vmeff
12:04:54 PM IST      0.00    968.00     52.00      0.00    314.00      0.00      0.00      0.00      0.00
12:04:55 PM IST      0.00     76.00    214.00      0.00    521.00      0.00      0.00      0.00      0.00
12:04:56 PM IST      0.00      0.00      1.00      0.00     61.00      0.00      0.00      0.00      0.00
12:04:57 PM IST      8.00      4.00   3216.00      0.00   3497.00      0.00      0.00      0.00      0.00
12:04:58 PM IST      0.00     12.00   1821.00      0.00   3579.00      0.00      0.00      0.00      0.00
12:04:59 PM IST      0.00     48.00 160331.00  79462.00  11780.00      0.00      0.00      0.00      0.00
12:05:00 PM IST      0.00   5572.00 400735.00 198092.00   1854.00      0.00      0.00      0.00      0.00
12:05:01 PM IST      0.00 191412.00 178259.00  82403.00   8581.00      0.00      0.00      0.00      0.00
12:05:02 PM IST      0.00      0.00     35.00      0.00    311.00      0.00      0.00      0.00      0.00
12:05:03 PM IST      0.00      0.00    129.00      0.00    104.00      0.00      0.00      0.00      0.00
^C

Average:         0.80  19809.20  74479.30  35995.70   3060.20      0.00      0.00      0.00      0.00

```

### How to Run:

1. Prerequisites:

   * Ensure that the `sar` command is installed on your system. It is typically part of the `sysstat` package.
   * Compile the program using `gcc`:

     ```
     gcc Ass4.c 
     ```

2. Execute the Program:
   Run the compiled program:

   ```
   ./a.out
   ```

3. Monitor Page Faults:
   In a separate terminal, run the `sar` command to observe page faults:

   ```
   sar -B 1
   ```
*/

#define _GNU_SOURCE

#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <unistd.h>
#include <time.h>
#include <sys/mman.h>
#include <stdint.h>

#define TOTAL_FILE_SIZE (8L * 1024 * 1024 * 1024)  // 8GB

// Generate a random byte between 0-255
unsigned char generate_random_value() {
    return rand() % 256;
}

// Generate a random offset within file boundaries
off_t generate_random_position() {
    return random() % TOTAL_FILE_SIZE;  // Use random() for larger ranges
}

int main() {
    const char* file_name = "BIG__FILE";
    int file_descriptor;

    // Seed random number generator
    srandom(time(NULL));

    // Create or open file
    file_descriptor = open(file_name, O_RDWR | O_CREAT, S_IRUSR | S_IWUSR);
    if (file_descriptor < 0) {
        perror("File open error");
        exit(EXIT_FAILURE);
    }

    // Allocate 8GB space using fallocate
    if (fallocate(file_descriptor, 0, 0, TOTAL_FILE_SIZE) < 0) {
        perror("File allocation error");
        close(file_descriptor);
        exit(EXIT_FAILURE);
    }

    // Memory map the file
    void* file_memory = mmap(NULL, TOTAL_FILE_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, file_descriptor, 0);
    if (file_memory == MAP_FAILED) {
        perror("Memory mapping failed");
        close(file_descriptor);
        exit(EXIT_FAILURE);
    }

    // Infinite loop to test random writes and reads
    while (1) {
        unsigned char random_byte = generate_random_value();
        off_t random_offset = generate_random_position();

        *((unsigned char*)(file_memory + random_offset)) = random_byte;

        unsigned char read_back = *((unsigned char*)(file_memory + random_offset));

        if (random_byte != read_back) {
            printf("Error: Mismatch at offset %#lx → Written: %#x, Read: %#x\n", random_offset, random_byte, read_back);
            munmap(file_memory, TOTAL_FILE_SIZE);
            close(file_descriptor);
            exit(EXIT_FAILURE);
        }

        printf("Verified: Offset %#lx, Value %#x\n", random_offset, random_byte);
    }

    // Cleanup (not reachable due to infinite loop)
    munmap(file_memory, TOTAL_FILE_SIZE);
    close(file_descriptor);

    return 0;
}
