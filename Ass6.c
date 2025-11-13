/*

# Parallel Matrix Multiplication with C (Using Pthreads)

### Assignment: 6 (10 Marks) [CO4]

### Objective:

This C program performs parallel matrix multiplication using the **POSIX thread (Pthread)** library. The goal is to multiply two large square matrices (minimum size 3000x3000) with randomly initialized **unsigned character elements**.

The task is to:

1. Dynamically allocate two matrices (A and B) and a result matrix (C) using `malloc()`.
2. Initialize matrices A and B with random values using a user-specified modulo.
3. Use **Pthreads** to parallelize the matrix multiplication (C = A × B), splitting rows across multiple threads.
4. Measure and display the **time taken for matrix multiplication**, excluding the matrix initialization time.
5. Capture CPU utilization and thread information using Linux commands.



### Inputs:

The program accepts **four command-line arguments**:

1. **Matrix Size**: The dimension of the square matrices (e.g., `3000`)
2. **Number of Threads**: The number of Pthreads to create (e.g., `1`, `2`, `4`, etc.)
3. **Mod Value**: Modulo value to initialize random unsigned char matrix values (e.g., `100`)
4. **Print Switch**: A flag (`1` or `0`) to print matrices or suppress output.



### Usage:

```
./Ass6 <matrix_size> <num_threads> <mod_value> <print_switch>

Program Flow:

    Matrix Allocation & Initialization:

        Matrices A, B, and C are allocated dynamically using malloc().

        Matrices A and B are filled with random values in the range [0, mod_value - 1].

    Parallel Multiplication:

        Matrix multiplication (C = A × B) is done using multiple threads.

        Each thread computes a subset of the output matrix (row-wise splitting).

        Pthread functions used: pthread_create(), pthread_join().

    Timing:

        gettimeofday() is used to measure wall-clock time.

        Timing is captured after matrix initialization and before threads start, to exclude setup time.

    Output:

        If print_switch is 1, matrices A, B, and C are printed.

        Time taken for multiplication is printed.

Sample Input/Output:
Command 1: Single Thread Execution

$ ./Ass6 3000 1 10 0

Output:

Execution Time: 78.859897 seconds

Example cpustat Output (CPU Usage Monitoring):

%CPU   %USR   %SYS     PID S  CPU    Time Task
100.00 100.00   0.00    4409 S    1   1.28s ./Ass6
  3.00   0.00   3.00     860 S    3   0.44s /sbin/wpa_supplicant
  2.00   2.00   0.00    2550 S    2   1.36m /usr/lib/firefox/firefox
  1.00   1.00   0.00    2647 S    4  21.13s /usr/lib/firefox/firefox
  1.00   1.00   0.00    1605 S    4  30.28s /usr/bin/gnome-shell
  1.00   1.00   0.00    3989 S    1   9.30s /usr/bin/gedit
  1.00   1.00   0.00     817 S    0   1.15s /usr/bin/dbus-daemon
  1.00   0.00   1.00    1477 S    8  22.64s /usr/lib/xorg/Xorg

  %CPU   %USR   %SYS     PID S  CPU    Time Task
100.00 100.00   0.00    4409 S    1   2.28s ./Ass6
  4.00   3.00   1.00    1477 S    8  22.68s /usr/lib/xorg/Xorg
  3.00   2.00   1.00    1605 S    4  30.31s /usr/bin/gnome-shell
  3.00   3.00   0.00    3989 S    1   9.33s /usr/bin/gedit
  3.00   3.00   0.00    3671 S    2   4.43s /usr/libexec/gnome-terminal-server
  2.00   1.00   1.00    2550 S    2   1.36m /usr/lib/firefox/firefox
  1.00   0.00   1.00    2647 S    4  21.14s /usr/lib/firefox/firefox

  %CPU   %USR   %SYS     PID S  CPU    Time Task
100.00 100.00   0.00    4409 S    1   3.28s ./Ass6
  3.00   3.00   0.00    2550 S    2   1.36m /usr/lib/firefox/firefox
  2.00   2.00   0.00    3989 S    1   9.35s /usr/bin/gedit
  2.00   1.00   1.00    1477 S    8  22.70s /usr/lib/xorg/Xorg
  1.00   1.00   0.00    1605 S    4  30.32s /usr/bin/gnome-shell
  1.00   0.00   1.00    3671 S    2   4.44s /usr/libexec/gnome-terminal-server

...


Example ps -eLf | grep Ass6 Output:

adminpc     5526    4658    5526  2    2 12:05 pts/0    00:00:00 ./Ass6 3000 1 10 0
adminpc     5526    4658    5527 99    2 12:05 pts/0    00:00:03 ./Ass6 3000 1 10 0
adminpc     5529    5127    5529  0    1 12:05 pts/1    00:00:00 grep --color=auto Ass6


Example sar -P ALL 1 Output (CPU Usage Monitoring):

12:07:17 PM IST     CPU     %user     %nice   %system   %iowait    %steal     %idle
12:07:18 PM IST     all      8.53      0.00      0.25      0.00      0.00     91.22
12:07:18 PM IST       0      0.00      0.00      0.00      0.00      0.00    100.00
12:07:18 PM IST       1      0.00      0.00      0.00      0.00      0.00    100.00
12:07:18 PM IST       2      0.00      0.00      1.00      0.00      0.00     99.00
12:07:18 PM IST       3      0.00      0.00      0.00      0.00      0.00    100.00
12:07:18 PM IST       4    100.00      0.00      0.00      0.00      0.00      0.00
12:07:18 PM IST       5      0.00      0.00      0.00      0.00      0.00    100.00
12:07:18 PM IST       6      0.00      0.00      1.00      0.00      0.00     99.00
12:07:18 PM IST       7      0.00      0.00      0.00      0.00      0.00    100.00
12:07:18 PM IST       8      0.00      0.00      0.00      0.00      0.00    100.00
12:07:18 PM IST       9      0.00      0.00      0.00      0.00      0.00    100.00
12:07:18 PM IST      10      1.01      0.00      0.00      0.00      0.00     98.99
12:07:18 PM IST      11      0.98      0.00      0.98      0.00      0.00     98.04



-----------------------------------------------------------------------------------------------------------------------
Command 2: Small Matrix with Output Printed

$ ./Ass6 3 1 10 1

Output:

Execution Time: 0.000492 seconds
Matrix A:
3 7 3 
6 9 2 
0 3 0 
Matrix B:
6 5 5 
2 1 7 
9 6 6 
Result Matrix:
59 40 82 
72 51 105 
6 3 21 


-----------------------------------------------------------------------------------------------------------------------

Command 3: Multi-Threaded Execution (2 threads)

$ ./Ass6 3000 2 10 0

Output:

Execution Time: 39.791047 seconds

Example cpustat Output (CPU Usage Monitoring):

  %CPU   %USR   %SYS     PID S  CPU    Time Task
200.00 200.00   0.00    4475 S    8   5.78s ./Ass6
  3.00   2.00   1.00    2550 S    5   1.44m /usr/lib/firefox/firefox
  1.00   1.00   0.00    2647 S    1  24.14s /usr/lib/firefox/firefox
  1.00   0.00   1.00    4474 R    4   0.02s cpustat

  %CPU   %USR   %SYS     PID S  CPU    Time Task
200.00 200.00   0.00    4475 S    8   7.78s ./Ass6
  2.00   1.00   1.00    1477 S    7  27.16s /usr/lib/xorg/Xorg
  1.00   1.00   0.00    2550 S    5   1.44m /usr/lib/firefox/firefox
  1.00   1.00   0.00    2647 S    1  24.15s /usr/lib/firefox/firefox
  1.00   1.00   0.00      14 R    8   0.97s [rcu_sched]
  1.00   0.00   1.00     568 S    5   6.70s [irq/162-rtw88_p]
  1.00   1.00   0.00    1605 S    2  34.14s /usr/bin/gnome-shell
  1.00   1.00   0.00    3989 S    8  11.92s /usr/bin/gedit

  %CPU   %USR   %SYS     PID S  CPU    Time Task
200.00 200.00   0.00    4475 S    8   9.78s ./Ass6
  6.00   5.00   1.00    1477 S    7  27.22s /usr/lib/xorg/Xorg
  5.00   4.00   1.00    1605 S    2  34.19s /usr/bin/gnome-shell
  5.00   5.00   0.00    3989 S    8  11.97s /usr/bin/gedit
  4.00   4.00   0.00    3671 S    0   6.57s /usr/libexec/gnome-terminal-server
  2.00   2.00   0.00    2550 S    5   1.44m /usr/lib/firefox/firefox
  1.00   1.00   0.00     365 S   11   0.76s /lib/systemd/systemd-journald

  
  ...

 Example ps -eLf | grep Ass6 Output:
 
adminpc     5515    4658    5515  2    3 12:04 pts/0    00:00:00 ./Ass6 3000 2 10 0
adminpc     5515    4658    5516 98    3 12:04 pts/0    00:00:02 ./Ass6 3000 2 10 0
adminpc     5515    4658    5517 98    3 12:04 pts/0    00:00:02 ./Ass6 3000 2 10 0
adminpc     5519    5127    5519  0    1 12:04 pts/1    00:00:00 grep --color=auto Ass6



-----------------------------------------------------------------------------------------------------------------------

Command 4: Multi-Threaded Execution (4 threads)

$ ./Ass6 3000 4 10 0

Output:

Execution Time: 20.630430 seconds

Example cpustat Output (CPU Usage Monitoring):

  %CPU   %USR   %SYS     PID S  CPU    Time Task
398.00 398.00   0.00    4125 S    6   4.33s ./Ass6
  2.00   2.00   0.00    2550 S   10  56.15s /usr/lib/firefox/firefox
  1.00   0.00   1.00    2647 S   10  12.81s /usr/lib/firefox/firefox
  1.00   0.00   1.00    4124 R    4   0.02s cpustat

  %CPU   %USR   %SYS     PID S  CPU    Time Task
400.00 400.00   0.00    4125 S    6   8.33s ./Ass6
  8.00   5.00   3.00    2550 S   10  56.23s /usr/lib/firefox/firefox
  1.00   0.00   1.00     568 S    5   3.40s [irq/162-rtw88_p]
  1.00   1.00   0.00    1605 S    2  18.23s /usr/bin/gnome-shell
  1.00   1.00   0.00    1477 S    8  12.42s /usr/lib/xorg/Xorg

  %CPU   %USR   %SYS     PID S  CPU    Time Task
400.00 400.00   0.00    4125 S    6  12.33s ./Ass6
  2.00   1.00   1.00    2550 S   10  56.25s /usr/lib/firefox/firefox
  2.00   1.00   1.00    2647 S   10  12.83s /usr/lib/firefox/firefox

  %CPU   %USR   %SYS     PID S  CPU    Time Task
400.00 400.00   0.00    4125 S    6  16.33s ./Ass6
  2.00   2.00   0.00    2550 S   10  56.27s /usr/lib/firefox/firefox
  1.00   1.00   0.00    1605 S    2  18.24s /usr/bin/gnome-shell
  1.00   1.00   0.00    3671 S   10   1.48s /usr/libexec/gnome-terminal-server
  1.00   1.00   0.00    1477 S    8  12.43s /usr/lib/xorg/Xorg
  
  ...
  
 Example ps -eLf | grep Ass6 Output:
 
adminpc     5487    4658    5487  4    5 12:03 pts/0    00:00:00 ./Ass6 3000 4 10 0
adminpc     5487    4658    5488 99    5 12:03 pts/0    00:00:02 ./Ass6 3000 4 10 0
adminpc     5487    4658    5489 99    5 12:03 pts/0    00:00:02 ./Ass6 3000 4 10 0
adminpc     5487    4658    5490 99    5 12:03 pts/0    00:00:02 ./Ass6 3000 4 10 0
adminpc     5487    4658    5491 99    5 12:03 pts/0    00:00:02 ./Ass6 3000 4 10 0
adminpc     5493    5127    5493  0    1 12:03 pts/1    00:00:00 grep --color=auto Ass6



How to Run:
1. Compile the Program:

gcc -o Ass6 Ass6.c -lpthread

2. Run the Program:

./Ass6 <matrix_size> <num_threads> <mod_value> <print_switch>

3. Monitor CPU Usage:

    Use cpustat, sar, or top to monitor CPU usage:

    cpustat 1
    
4. List processes by name (if you know the program name):
Assuming you compiled the code and the program's executable is called Ass6:
ps -eLf | grep Ass6


Notes:

    This program uses unsigned char values, saving memory when working with large matrices.

    For large matrices (e.g., 3000×3000), ensure your system has enough RAM (~2.7 GB).

    Performance will improve as thread count increases, up to the number of physical/logical cores on your CPU.

*/




#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

#define THREAD_LIMIT 64

// Matrix pointers
unsigned char **matA, **matB, **matResult;
int size, thread_count, max_rand, display_output;

// Struct to pass data to threads
typedef struct {
    int start_row;
    int end_row;
} TaskRange;

// Thread function for matrix multiplication
void* Ass6iply(void *arg) {
    TaskRange *range = (TaskRange *)arg;
    for (int row = range->start_row; row < range->end_row; row++) {
        for (int col = 0; col < size; col++) {
            matResult[row][col] = 0;
            for (int k = 0; k < size; k++) {
                matResult[row][col] += matA[row][k] * matB[k][col];
            }
        }
    }
    pthread_exit(NULL);
}

// Allocate and initialize matrices with random values
void setup_matrices() {
    matA = (unsigned char**)malloc(size * sizeof(unsigned char*));
    matB = (unsigned char**)malloc(size * sizeof(unsigned char*));
    matResult = (unsigned char**)malloc(size * sizeof(unsigned char*));

    for (int i = 0; i < size; i++) {
        matA[i] = (unsigned char*)malloc(size * sizeof(unsigned char));
        matB[i] = (unsigned char*)malloc(size * sizeof(unsigned char));
        matResult[i] = (unsigned char*)malloc(size * sizeof(unsigned char));
    }

    // Fill matA and matB with random numbers
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            matA[i][j] = rand() % max_rand;
            matB[i][j] = rand() % max_rand;
        }
    }
}

// Output matrix to console
void print_matrix(unsigned char **matrix) {
    for (int i = 0; i < size; i++) {
        for (int j = 0; j < size; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

// Main program
int main(int argc, char *argv[]) {
    struct timeval t_start, t_end;
    pthread_t threads[THREAD_LIMIT];
    TaskRange task_ranges[THREAD_LIMIT];

    if (argc != 5) {
        printf("Usage: %s <matrix_size> <num_threads> <mod_value> <print_option>\n", argv[0]);
        return -1;
    }

    size = atoi(argv[1]);
    thread_count = atoi(argv[2]);
    max_rand = atoi(argv[3]);
    display_output = atoi(argv[4]);

    if (thread_count > THREAD_LIMIT) {
        thread_count = THREAD_LIMIT;
    }

    setup_matrices();

    // Capture start time
    gettimeofday(&t_start, NULL);

    // Distribute matrix rows across threads
    int rows_each = size / thread_count;
    for (int i = 0; i < thread_count; i++) {
        task_ranges[i].start_row = i * rows_each;
        task_ranges[i].end_row = (i == thread_count - 1) ? size : (i + 1) * rows_each;
        pthread_create(&threads[i], NULL, Ass6iply, (void *)&task_ranges[i]);
    }

    // Wait for all threads to finish
    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    // Capture end time
    gettimeofday(&t_end, NULL);

    // Calculate execution time
    double duration = (t_end.tv_sec - t_start.tv_sec) * 1e6;
    duration = (duration + (t_end.tv_usec - t_start.tv_usec)) * 1e-6;
    printf("Execution Time: %.6f seconds\n", duration);

    // Print matrices if requested
    if (display_output == 1) {
        printf("Matrix A:\n");
        print_matrix(matA);
        printf("Matrix B:\n");
        print_matrix(matB);
        printf("Result Matrix:\n");
        print_matrix(matResult);
    }

    // Release memory
    for (int i = 0; i < size; i++) {
        free(matA[i]);
        free(matB[i]);
        free(matResult[i]);
    }
    free(matA);
    free(matB);
    free(matResult);

    return 0;
}
