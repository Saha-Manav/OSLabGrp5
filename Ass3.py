"""
# Parallel Matrix Multiplication with Python (Using Multiprocessing)

### Assignment: 3 (10 Marks) [CO4]

### Objective:

This Python program performs parallel matrix multiplication using the multiprocessing module. The goal is to multiply two large square matrices (minimum dimension 3000x3000) with randomly initialized unsigned integer elements.

The task is to:

1. Dynamically initialize matrices with random numbers modulo a user-specified value.
2. Use parallel threads to distribute the computation load for matrix multiplication across multiple processors.
3. Measure and display the time taken for multiplication, excluding the matrix initialization time.
4. Monitor CPU utilization during execution.

### Inputs:

The program accepts four command-line arguments:

1. Dimension: The dimension of the square matrices (e.g., `3000`).
2. Number of Parallel Processes (Threads): Defines how many parallel processes to use (e.g., `1`, `2`, `4`).
3. Mod Value: The modulus used to initialize the matrix elements (e.g., `1000`).
4. Print Switch: A flag to control whether matrices are printed. `1` for printing matrices, `0` to suppress printing.

### Usage:

```
python3 Ass3.py <dimension> <num_processes> <mod_value> <print_switch>
```

### Program Flow:

1. Matrix Initialization: The program creates two random matrices of size `dimension x dimension`. The elements are initialized as unsigned integers within the range `[0, mod_value-1]`.
2. Parallel Computation: The matrix multiplication (C = A \* B) is parallelized using the multiprocessing module, allowing the program to efficiently utilize multiple CPU cores for faster computation.
3. Timing: The time for matrix multiplication is recorded using `time.perf_counter()` (high-resolution timer), excluding matrix initialization time.
4. Output:

   * Matrix A and Matrix B are printed if the print switch is set to `1`.
   * The resulting matrix C is displayed.
   * The program outputs the time elapsed for the matrix multiplication.

### Sample Input/Output:

#### Command 1: Single Process Execution

```
$ python3 Ass3.py 3000 1 10 0
```

#### Output:

```
Matrix multiplication completed using 1 process(es).
Time taken for multiplication: 65.861678 seconds

```
#### Example `cpustat` output:

```
%CPU   %USR   %SYS     PID S  CPU    Time Task
101.00  99.00   2.00    5493 R    1   3.61s python3
  1.00   0.00   1.00    3269 S    2   1.03m /usr/lib/firefox/firefox
  1.00   1.00   0.00     815 S    4   0.90s /usr/bin/dbus-daemon
  1.00   0.00   1.00    1472 S    7  11.20s /usr/lib/xorg/Xorg

  %CPU   %USR   %SYS     PID S  CPU    Time Task
100.00 100.00   0.00    5493 R    1   4.61s python3
  1.00   0.00   1.00     568 S    9   9.48s [irq/162-rtw88_p]

  %CPU   %USR   %SYS     PID S  CPU    Time Task
 94.00  92.00   2.00    5493 R    1   5.55s python3
  1.00   0.00   1.00    1600 S    9  19.73s /usr/bin/gnome-shell

```

#### Command 2: Single Process Execution with Matrices Printed

```
$ python3 Ass3.py 3 1 10 1
```

#### Output:

```
Matrix A:
[[5 6 4]
 [0 7 4]
 [8 7 8]]

Matrix B:
[[4 7 8]
 [6 9 0]
 [5 1 7]]

Matrix multiplication completed using 1 process(es).
Time taken for multiplication: 0.004838 seconds

Result Matrix C (A x B):
[[ 76  93  68]
 [ 62  67  28]
 [114 127 120]]
```


#### Command 3: Multi-Process Execution

```
$ python3 Ass3.py 3000 4 10 0
```

#### Output:

```
Matrix multiplication completed using 4 process(es).
Time taken for multiplication: 18.493562 seconds
```

#### Example `cpustat` output:

```
%CPU   %USR   %SYS     PID S  CPU    Time Task
101.00 101.00   0.00    8338 R    6   2.49s python3
100.00 100.00   0.00    8337 R    4   2.53s python3
100.00 100.00   0.00    8336 R    3   2.60s python3
100.00 100.00   0.00    8339 R    8   2.43s python3
 14.00  12.00   2.00    3525 S   10   2.12m /usr/lib/firefox/firefox
  1.00   1.00   0.00    1472 S    2  53.10s /usr/lib/xorg/Xorg

  %CPU   %USR   %SYS     PID S  CPU    Time Task
100.00 100.00   0.00    8337 R    4   3.53s python3
100.00 100.00   0.00    8338 R    6   3.49s python3
100.00 100.00   0.00    8336 R    3   3.60s python3
100.00 100.00   0.00    8339 R    8   3.43s python3
  1.00   1.00   0.00    4079 S    5  12.48s /usr/libexec/gnome-terminal-server
  1.00   1.00   0.00    1600 S    0   1.21m /usr/bin/gnome-shell
  1.00   1.00   0.00    1456 S    0   3.87s /usr/bin/pulseaudio

  %CPU   %USR   %SYS     PID S  CPU    Time Task
100.00 100.00   0.00    8337 R    4   4.53s python3
100.00 100.00   0.00    8338 R    6   4.49s python3
100.00 100.00   0.00    8336 R    3   4.60s python3
100.00 100.00   0.00    8339 R    8   4.43s python3
  1.00   1.00   0.00    1472 S    2  53.11s /usr/lib/xorg/Xorg


```

### How to Run:

1. Install Python 3 and Required Libraries:
   Before running the program, make sure Python 3 is installed on your system. You will also need the numpy library for matrix manipulation. To install numpy, use the following command:
```
pip install numpy
```

2. Run the program:
```
python3 Ass3.py <dimension> <num_processes> <mod_value> <print_switch>
```

3. Monitor CPU Usage:
   Run `cpustat` in a separate terminal during execution to capture CPU usage statistics.

"""

import sys
import numpy as np
import multiprocessing
import time

def multiply_rows(args):
    A_chunk, B, start_row = args
    result_chunk = np.dot(A_chunk, B)
    return (start_row, result_chunk)

def main():
    if len(sys.argv) != 5:
        print("Usage: python3 Ass3.py <dimension> <num_processes> <mod> <print_switch>")
        sys.exit(1)

    # Read command-line arguments
    dimension = int(sys.argv[1])
    num_processes = int(sys.argv[2])
    mod = int(sys.argv[3])
    print_switch = int(sys.argv[4])

    # Generate matrices A and B with random unsigned integers
    A = np.random.randint(0, mod, size=(dimension, dimension), dtype=np.uint32)
    B = np.random.randint(0, mod, size=(dimension, dimension), dtype=np.uint32)

    # Optional: print input matrices
    if print_switch == 1:
        print("Matrix A:")
        print(A)
        print("\nMatrix B:")
        print(B)

    # Start the timer (exclude initialization time)
    start_time = time.perf_counter()

    # Split matrix A into chunks of rows for parallel processing
    chunk_size = dimension // num_processes
    tasks = []

    for i in range(num_processes):
        start_row = i * chunk_size
        if i == num_processes - 1:
            # Last chunk takes the remainder
            end_row = dimension
        else:
            end_row = (i + 1) * chunk_size

        A_chunk = A[start_row:end_row, :]
        tasks.append((A_chunk, B, start_row))

    # Use multiprocessing Pool to compute in parallel
    with multiprocessing.Pool(processes=num_processes) as pool:
        results = pool.map(multiply_rows, tasks)

    # Assemble the result matrix
    C = np.zeros((dimension, dimension), dtype=np.uint32)
    for start_row, result_chunk in results:
        C[start_row:start_row + result_chunk.shape[0], :] = result_chunk

    # End the timer
    end_time = time.perf_counter()
    elapsed_time = end_time - start_time

    print(f"\nMatrix multiplication completed using {num_processes} process(es).")
    print(f"Time taken for multiplication: {elapsed_time:.6f} seconds")

    if print_switch == 1:
        print("\nResult Matrix C (A x B):")
        print(C)

if __name__ == "__main__":
    multiprocessing.set_start_method('fork')  # Ensures compatibility on Unix systems
    main()
