/*

### Assignment 8T V2: File Transfer Using FIFOs and Forking in C

---

### Objective:

This C program demonstrates inter-process communication (IPC) using FIFOs (named pipes) and the `fork()` system call to transfer a large file between a parent process and two child processes. The goal is to relay a 1GB file from the parent process to the first child process using `FIFO1`, then from the first child process to the second child process using `FIFO2`, and finally, from the second child process back to the parent process via `FIFO3`. The program also measures the time taken for the triple transfer and verifies the integrity of the file by comparing the original file and the received file.

---

### Tasks:

1. **Parent Process**: The parent creates three FIFOs (`FIFO1`, `FIFO2`, `FIFO3`), forks two child processes, and initiates the transfer of a 1GB file to Child1 via `FIFO1`. Afterward, Child1 passes the file to Child2 via `FIFO2`, and finally, Child2 sends it back to the parent via `FIFO3`.
2. **Child Processes**:

   * **Child1**: Receives data from the parent through `FIFO1`, and forwards the data to Child2 through `FIFO2`.
   * **Child2**: Receives data from Child1 through `FIFO2`, and forwards it to the parent through `FIFO3`.
3. **Timer**: The program uses `clock_gettime()` to measure the total time for the file transfer process.
4. **File Integrity Check**: Once the parent receives the file, the program verifies that the received file matches the original file using the `cmp` command.
5. **Cleanup**: All FIFOs are removed after the transfer is complete.

---

### Inputs:

This program does not take command-line arguments. It uses predefined filenames for the large file and FIFOs.

---

### Outputs:

1. **Program Outputs**:

   * The program prints messages detailing each stage of the transfer, such as when each child process starts and finishes relaying data.
   * It prints the total time taken for the entire file transfer after the transfer is complete.
   * It prints the `cmp` command and instructions to verify the file integrity.

2. **Sample Output**:

   
* Starting 1GB file creation...
* File 'original_file.bin' created successfully.
* Child2: Process started.
* Parent(Receiver): Process started.
* Child1: Process started.
* Parent(Writer): Process started.
* Parent(Writer): Opened 'original_file.bin' for reading.
* Parent(Writer): Opened '/tmp/fifo1' for writing.
* Child1: Opened '/tmp/fifo1' for reading.
* Child1: Opened '/tmp/fifo2' for writing.
* Child2: Opened '/tmp/fifo2' for reading.
* Child2: Opened '/tmp/fifo3' for writing.
* Parent(Receiver): Opened '/tmp/fifo3' for reading.
* Parent(Receiver): Opened 'final_file.bin' for writing.
* Parent(Writer): Finished writing to '/tmp/fifo1'.
* Child1: Finished transferring from '/tmp/fifo1' to '/tmp/fifo2'.
* Child2: Finished transferring from '/tmp/fifo2' to '/tmp/fifo3'.
* Parent(Receiver): Finished reading from '/tmp/fifo3'.
* Comparing 'original_file.bin' and 'final_file.bin'...
* Files are identical.
* Total time for triple transfer: 0.486144 seconds

* ls -l output:
-rw-r--r-- 1 adminpc adminpc 1073741824 Oct 30 12:21 final_file.bin
-rw-r--r-- 1 adminpc adminpc 1073741824 Oct 30 12:21 original_file.bin
prw-rw-r-- 1 adminpc adminpc          0 Oct 30 12:21 /tmp/fifo1
prw-rw-r-- 1 adminpc adminpc          0 Oct 30 12:21 /tmp/fifo2
prw-rw-r-- 1 adminpc adminpc          0 Oct 30 12:21 /tmp/fifo3

 Cleaning up FIFO files...


---

### Code Details:

#### Global Definitions:

* **FIFOs**: The program uses three FIFOs:

  * `FIFO1`: Transfer from parent to Child1
  * `FIFO2`: Transfer from Child1 to Child2
  * `FIFO3`: Transfer from Child2 to parent
* **Original File**: A large file, `largefile.bin`, is used to test the transfer process.
* **Buffer Size**: A buffer size of 64KB (`65536` bytes) is used for efficient file transfer.

#### Process Logic:

1. **Relay Data Function**:

   * This function handles the actual data transfer between file descriptors. It reads from the input file descriptor (`in_fd`) and writes to the output file descriptor (`out_fd`) in chunks.
   * The function handles short reads and writes to ensure all data is transferred correctly.

2. **Parent Process**:

   * Creates the FIFOs using the `mkfifo()` system call.
   * Forks two child processes and waits for them to finish.
   * Measures the time taken for the entire file transfer.
   * Verifies the received file against the original file using the `cmp` command.
   * Cleans up by unlinking the FIFOs.

3. **Child Processes**:

   * **Child1**: Opens `FIFO1` for reading and `FIFO2` for writing. It relays the data received from the parent to Child2.
   * **Child2**: Opens `FIFO2` for reading and `FIFO3` for writing. It relays the data received from Child1 back to the parent.

4. **Error Handling**:

   * The program checks for errors at each step, such as failing to create FIFOs, open files, or perform read/write operations.
   * If an error occurs, the program prints an error message and exits.

5. **File Comparison**:

   * The parent verifies the integrity of the received file using the `cmp` command to ensure that the file was transferred correctly without any modifications.

---

### Sample Code Workflow:

1. **Create FIFOs**: The program creates `FIFO1`, `FIFO2`, and `FIFO3` using `mkfifo()`.
2. **Fork Child Processes**: The parent forks two child processes. Each child process opens the respective FIFOs and transfers the data as described.
3. **Transfer Data**:

   * The parent sends data to Child1 via `FIFO1`.
   * Child1 relays the data to Child2 via `FIFO2`.
   * Child2 sends the data back to the parent via `FIFO3`.
4. **Measure Time**: The program starts and stops a timer around the file transfer to calculate the time taken for the entire process.
5. **Verify File Integrity**: After the transfer, the parent verifies the integrity of the file using the `cmp` command.
6. **Cleanup**: The program removes the FIFOs using `unlink()`.

---

### Performance Considerations:

* **Buffer Size**: The 64KB buffer size helps to optimize the transfer speed by minimizing the number of read/write operations.
* **Timing**: The program uses `clock_gettime()` to measure the time taken for the entire transfer, and this can be optimized further depending on the hardware and system configuration.

---

### System Requirements:

* POSIX-compliant operating system (e.g., Linux or macOS).
* Sufficient disk space for the 1GB file (`largefile.bin`).
* The program assumes that the necessary system calls (e.g., `fork()`, `mkfifo()`, `open()`, etc.) are supported.

---

### Instructions to Run:

1. **Save the Code**:
   Save the C code as `Ass8_V2.c`.

2. **Compile**:
   Compile the program. You need to link the real-time library (`-lrt`) for the high-resolution timer.

   
   gcc -o Ass8_V2 Ass8_V2.c -lrt
   

3. **Run**:
   Execute the compiled program.

   
   ./Ass8_V2
   

   The program will create the FIFOs, perform the transfer, print the time, and clean up the FIFOs.
   
   Sample Output:
* Starting 1GB file creation...
* File 'original_file.bin' created successfully.
* Child2: Process started.
* Parent(Receiver): Process started.
* Child1: Process started.
* Parent(Writer): Process started.
* Parent(Writer): Opened 'original_file.bin' for reading.
* Parent(Writer): Opened '/tmp/fifo1' for writing.
* Child1: Opened '/tmp/fifo1' for reading.
* Child1: Opened '/tmp/fifo2' for writing.
* Child2: Opened '/tmp/fifo2' for reading.
* Child2: Opened '/tmp/fifo3' for writing.
* Parent(Receiver): Opened '/tmp/fifo3' for reading.
* Parent(Receiver): Opened 'final_file.bin' for writing.
* Parent(Writer): Finished writing to '/tmp/fifo1'.
* Child1: Finished transferring from '/tmp/fifo1' to '/tmp/fifo2'.
* Child2: Finished transferring from '/tmp/fifo2' to '/tmp/fifo3'.
* Parent(Receiver): Finished reading from '/tmp/fifo3'.
* Comparing 'original_file.bin' and 'final_file.bin'...
* Files are identical.
* Total time for triple transfer: 0.486144 seconds

* ls -l output:
-rw-r--r-- 1 adminpc adminpc 1073741824 Oct 30 12:21 final_file.bin
-rw-r--r-- 1 adminpc adminpc 1073741824 Oct 30 12:21 original_file.bin
prw-rw-r-- 1 adminpc adminpc          0 Oct 30 12:21 /tmp/fifo1
prw-rw-r-- 1 adminpc adminpc          0 Oct 30 12:21 /tmp/fifo2
prw-rw-r-- 1 adminpc adminpc          0 Oct 30 12:21 /tmp/fifo3

 Cleaning up FIFO files...


4. **Verify**:
   After the program finishes, run the verification command it prints to check if the file has been correctly transferred.

   
   cmp original_file.bin final_file.bin
   

   If the files are identical, `cmp` will produce no output. If they differ, it will show the first byte where they differ. After verification, you can delete the received file:

   
   rm final_file.bin

*/



#include <stdio.h> //for printf and perror command
#include <stdlib.h> //for exit(...) and system function
#include <unistd.h> //for fork, read, write methods
#include <fcntl.h> //for open, O_RDONLY, O_WRONLY, O_CREAT, O_TRUNC
#include <sys/stat.h> //for mkfifo
#include <sys/types.h> //for pid_t
#include <time.h> //for clock_gettime, struct timespec
#include <string.h> //for string operation methods
#include <sys/wait.h> //for wait process, for waiting for child processes
#include <errno.h> //for error numbers

#define FILE_SIZE (1L << 30) // 1GB
#define BUF_SIZE (64 * 1024) // 64KB
#define ORIG_FILE "original_file.bin"
#define FINAL_FILE "final_file.bin"
#define FIFO1 "/tmp/fifo1"
#define FIFO2 "/tmp/fifo2"
#define FIFO3 "/tmp/fifo3" // Added for the third transfer


void create_large_file(const char *filename, size_t size) {
    struct stat st;
    if (stat(filename, &st) == 0 && st.st_size == size) { //In case file already exists we skip creation
        printf("File '%s' already exists. Skipping creation.\n", filename);
        return; 
    }

    printf("* Starting 1GB file creation...\n");
    int fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644); //open a file for writing, and create or clear it as needed.
    if (fd < 0) {
        perror("open");
        exit(1);
    }

    char *buffer = calloc(1, BUF_SIZE); // Zero-filled buffer
    if (buffer == NULL) {
        perror("calloc");
        close(fd);
        exit(1);
    }
    
    size_t written = 0;
    while (written < size) { //writing into file to create 1 GB file
        size_t to_write = (size - written > BUF_SIZE) ? BUF_SIZE : (size - written);
        ssize_t wrote = write(fd, buffer, to_write);
        if (wrote != to_write) {
            if (wrote < 0) {
                perror("write");
            } else {
                fprintf(stderr, "Error: Incomplete write.\n");
            }
            close(fd);
            free(buffer);
            exit(1);
        }
        written += wrote;
    }

    free(buffer);
    close(fd);
    printf("* File '%s' created successfully.\n", filename);
}


void transfer(int read_fd, int write_fd, size_t size) {
    char *buffer = malloc(BUF_SIZE);
    if (buffer == NULL) {
        perror("malloc in transfer");
        exit(1);
    }

    size_t transferred = 0; //unsigned size variable
    ssize_t n_read; //signed size variable (used when error can happen as it returns -1)
    ssize_t n_written;

    while (transferred < size) {
        // Determine how much to read, cap at BUF_SIZE and remaining size
        size_t to_read = (size - transferred > BUF_SIZE) ? BUF_SIZE : (size - transferred);
        
        n_read = read(read_fd, buffer, to_read);
        if (n_read < 0) {
            perror("read in transfer");
            break;
        }
        if (n_read == 0) { // End of file/pipe
            break; 
        }

        // Write the exact amount that was read
        char *p_buf = buffer;
        ssize_t to_write_total = n_read;
        while (to_write_total > 0) {
            n_written = write(write_fd, p_buf, to_write_total);
            if (n_written <= 0) {
                perror("write in transfer");
                free(buffer);
                exit(1); // Exit on write error
            }
            to_write_total -= n_written;
            p_buf += n_written;
        }

        transferred += n_read;
    }

    free(buffer);
}

   
   
   
   int main() {
    struct timespec start, end;
    
    // Cleanup previous runs
    unlink(FINAL_FILE);
    unlink(FIFO1);
    unlink(FIFO2);
    unlink(FIFO3); 

    // Create all three FIFOs
    if (mkfifo(FIFO1, 0666) < 0) { perror("mkfifo FIFO1"); exit(1); }
    if (mkfifo(FIFO2, 0666) < 0) { perror("mkfifo FIFO2"); exit(1); }
    if (mkfifo(FIFO3, 0666) < 0) { perror("mkfifo FIFO3"); exit(1); }

    create_large_file(ORIG_FILE, FILE_SIZE); 

    clock_gettime(CLOCK_MONOTONIC, &start); //track the starting time

    pid_t pid1, pid2, pid_writer; // We now need three PIDs

    // Create Child 1
    pid1 = fork();
    if (pid1 < 0) {
        perror("fork 1");
        exit(1);
    }

    if (pid1 == 0) {
        // --- Child 1 Process ---
        // Reads from FIFO1, Writes to FIFO2
        printf("* Child1: Process started.\n");

        int fifo1_read = open(FIFO1, O_RDONLY);
        if (fifo1_read < 0) { perror("Child1: open FIFO1 read"); exit(1); }
        printf("* Child1: Opened '%s' for reading.\n", FIFO1);

        int fifo2_write = open(FIFO2, O_WRONLY);
        if (fifo2_write < 0) { perror("Child1: open FIFO2 write"); exit(1); }
        printf("* Child1: Opened '%s' for writing.\n", FIFO2);

        transfer(fifo1_read, fifo2_write, FILE_SIZE);
        printf("* Child1: Finished transferring from '%s' to '%s'.\n", FIFO1, FIFO2);

        close(fifo1_read);
        close(fifo2_write);
        exit(0);
    }

    // --- Parent Process (continues) ---
    // Create Child 2
    pid2 = fork();
    if (pid2 < 0) {
        perror("fork 2");
        exit(1);
    }

    if (pid2 == 0) {
        // --- Child 2 Process ---
        // Reads from FIFO2, Writes to FIFO3
        printf("* Child2: Process started.\n");

        int fifo2_read = open(FIFO2, O_RDONLY);
        if (fifo2_read < 0) { perror("Child2: open FIFO2 read"); exit(1); }
        printf("* Child2: Opened '%s' for reading.\n", FIFO2);

        int fifo3_write = open(FIFO3, O_WRONLY);
        if (fifo3_write < 0) { perror("Child2: open FIFO3 write"); exit(1); }
        printf("* Child2: Opened '%s' for writing.\n", FIFO3);

        transfer(fifo2_read, fifo3_write, FILE_SIZE);
        printf("* Child2: Finished transferring from '%s' to '%s'.\n", FIFO2, FIFO3);

        close(fifo2_read);
        close(fifo3_write);
        exit(0);
    }

    // --- Parent Process (continues) ---
    // Create Child 3 (Writer) to handle sending the file
    pid_writer = fork();
    if (pid_writer < 0) {
        perror("fork writer");
        exit(1);
    }

    if (pid_writer == 0) {
        // --- Child 3 (Writer) Process ---
        // Job: Read from ORIG_FILE, Write to FIFO1
        printf("* Parent(Writer): Process started.\n");
        
        int in_fd = open(ORIG_FILE, O_RDONLY);
        if (in_fd < 0) { perror("Parent(Writer): open ORIG_FILE"); exit(1); }
        printf("* Parent(Writer): Opened '%s' for reading.\n", ORIG_FILE);

        int fifo1_write = open(FIFO1, O_WRONLY);
        if (fifo1_write < 0) { perror("Parent(Writer): open FIFO1"); exit(1); }
        printf("* Parent(Writer): Opened '%s' for writing.\n", FIFO1);
        
        // Start the transfer
        transfer(in_fd, fifo1_write, FILE_SIZE);
        printf("* Parent(Writer): Finished writing to '%s'.\n", FIFO1);
        
        close(in_fd);
        close(fifo1_write);
        exit(0);
    }

    // --- Main Parent Process (Receiver) ---
    // Job: Read from FIFO3, Write to FINAL_FILE
    printf("* Parent(Receiver): Process started.\n");

    int fifo3_read = open(FIFO3, O_RDONLY);
    if (fifo3_read < 0) { perror("Parent(Receiver): open FIFO3"); exit(1); }
    printf("* Parent(Receiver): Opened '%s' for reading.\n", FIFO3);

    int out_fd = open(FINAL_FILE, O_CREAT | O_WRONLY | O_TRUNC, 0644);
    if (out_fd < 0) { perror("Parent(Receiver): open FINAL_FILE"); exit(1); }
    printf("* Parent(Receiver): Opened '%s' for writing.\n", FINAL_FILE);

    // This transfer will now work, because the Writer process is
    // concurrently feeding the pipe system
    transfer(fifo3_read, out_fd, FILE_SIZE);
    printf("* Parent(Receiver): Finished reading from '%s'.\n", FIFO3);

    close(fifo3_read);
    close(out_fd);

    // Wait for ALL THREE children to exit
    waitpid(pid1, NULL, 0);
    waitpid(pid2, NULL, 0);
    waitpid(pid_writer, NULL, 0);

    clock_gettime(CLOCK_MONOTONIC, &end); //track the ending time

    // Compare files
    printf("* Comparing '%s' and '%s'...\n", ORIG_FILE, FINAL_FILE);
    int cmp_result = system("cmp -s original_file.bin final_file.bin"); //checking if the two files are identical
    if (WIFEXITED(cmp_result) && WEXITSTATUS(cmp_result) == 0) {
        printf("* Files are identical.\n");
    } else {
        printf("* Files differ.\n");
    }

    double time_taken = (end.tv_sec - start.tv_sec) + 
                        (end.tv_nsec - start.tv_nsec) / 1e9; //Calculate the total time taken
    printf("* Total time for triple transfer: %.6f seconds\n", time_taken);

    // ls -l output
    printf("\n* ls -l output:\n");
    system("ls -l original_file.bin final_file.bin /tmp/fifo1 /tmp/fifo2 /tmp/fifo3");

    // Cleanup
    printf("\n Cleaning up FIFO files...\n");
    unlink(FIFO1);
    unlink(FIFO2);
    unlink(FIFO3); 

    return 0;
}
