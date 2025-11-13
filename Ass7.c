/*

### Assignment 7: Threaded Data Synchronization with Mutexes

### Objective:

This C program demonstrates multithreaded synchronization using the POSIX threads (Pthreads) library along with mutexes. The primary goal is to simulate the manipulation of three global totals (Total\_1, Total\_2, Total\_3) by multiple threads. Each thread will randomly move amounts between these totals while ensuring data consistency through the use of mutex locks. Additionally, one thread will periodically capture and display a snapshot of the totals.

The tasks are as follows:

1. Global Totals: Three totals (Total\_1, Total\_2, Total\_3) are initialized with a starting value.
2. Thread Functions: Four threads are created:

   * Three threads (`Th1`, `Th2`, and `Th3`) simulate the random movement of amounts between the totals.
   * One thread (`Th4`) periodically prints the snapshot of all three totals.
3. Synchronization: Use mutexes to prevent data races and ensure mutual exclusion while accessing or modifying the totals.
4. Concurrency Control: Locking of mutexes follows a strict order to avoid deadlocks (mutex\_1 < mutex\_2 < mutex\_3).
5. Simulation of Random Behavior: The threads randomly select amounts to move between the totals and simulate delays using `usleep()` to create concurrency.
6. Output: Each move is printed, and periodically, the snapshot of the totals is displayed.



### Inputs:

This program does not take command-line inputs. It is a continuous simulation that runs indefinitely and prints outputs for each action taken by the threads.

### Outputs:

* The program prints each movement made by the threads in the format:
  `ThX: Y moved from Total_A → Total_B`
* Periodically, the snapshot of the totals will be displayed as:
  `SNAPSHOT :- Total_1: X, Total_2: Y, TOTAL_3: Z GRAND: W`

### Usage:

To run the program:

1. Compile the Program:

   ```
   gcc -o Ass7 Ass7.c -lpthread
   ```

2. Run the Program:

   ```
   ./Ass7
   ```

3. Program Flow:

   * The program initializes three global totals (`Total_1`, `Total_2`, `Total_3`) to 100,000 each.
   * Four threads (`Th1`, `Th2`, `Th3`, `Th4`) are created and run concurrently.
   * Threads `Th1`, `Th2`, and `Th3` move random quantities of values between the totals in a loop.
   * `Th4` periodically prints a snapshot of the totals and their sum.

4. Snapshot Output:
   Every 1 second, `Th4` locks all mutexes, captures the current state of the totals, prints the snapshot, and then unlocks the mutexes.



### Code Details:

Global Variables:

* `Total_1`, `Total_2`, `Total_3`: Three global integers representing the totals to be manipulated.
* `mutex_1`, `mutex_2`, `mutex_3`: Three mutexes to synchronize access to the totals.

Thread Functions:

1. Th1_function: Randomly moves values from `Total_1` to either `Total_2` or `Total_3`.
2. Th2_function: Randomly moves values from `Total_2` to either `Total_1` or `Total_3`.
3. Th3_function: Randomly moves values from `Total_3` to either `Total_1` or `Total_2`.
4. Th4_function: Periodically prints a snapshot of the totals.

Mutex Locking:

* The `lock_mutexes` function ensures that the mutexes are locked in a fixed order (mutex\_1, mutex\_2, mutex\_3) to avoid deadlocks.



### Sample Output:

Th1: 6 moved from Total_1 → Total_2
Th3: 12 moved from Total_3 → Total_1
Th2: 6 moved from Total_2 → Total_1
SNAPSHOT :-
Total_1: 100012, Total_2: 100000, TOTAL_3: 99988
Th3: 3 moved from Total_3 → Total_2
Th1: 8 moved from Total_1 → Total_2
Th2: 19 moved from Total_2 → Total_3
SNAPSHOT :-
Total_1: 100004, Total_2: 99992, TOTAL_3: 100004
GRAND: 300000
Th3: 10 moved from Total_3 → Total_2
Th1: 9 moved from Total_1 → Total_2
Th2: 13 moved from Total_2 → Total_1
Th3: 14 moved from Total_3 → Total_2
Th1: 6 moved from Total_1 → Total_3
Th2: 18 moved from Total_2 → Total_1
SNAPSHOT :-
Total_1: 100020, Total_2: 99994, TOTAL_3: 99986
GRAND: 300000
Th1: 2 moved from Total_1 → Total_3
Th2: 15 moved from Total_2 → Total_3
Th3: 30 moved from Total_3 → Total_2
Th1: 4 moved from Total_1 → Total_2
Th2: 8 moved from Total_2 → Total_1
Th3: 13 moved from Total_3 → Total_2
SNAPSHOT :-
Total_1: 100022, Total_2: 100018, TOTAL_3: 99960
GRAND: 300000
Th1: 5 moved from Total_1 → Total_2
Th2: 5 moved from Total_2 → Total_3
Th3: 1 moved from Total_3 → Total_1
Th1: 8 moved from Total_1 → Total_3
Th2: 5 moved from Total_2 → Total_3
Th3: 28 moved from Total_3 → Total_1
SNAPSHOT :-
Total_1: 100038, Total_2: 100013, TOTAL_3: 99949
GRAND: 300000
Th1: 8 moved from Total_1 → Total_3
Th2: 4 moved from Total_2 → Total_3
Th3: 27 moved from Total_3 → Total_2
Th1: 10 moved from Total_1 → Total_3
Th2: 3 moved from Total_2 → Total_3
Th3: 19 moved from Total_3 → Total_2
SNAPSHOT :-
Total_1: 100020, Total_2: 100052, TOTAL_3: 99928
GRAND: 300000
Th1: 5 moved from Total_1 → Total_3
Th2: 20 moved from Total_2 → Total_1
Th3: 2 moved from Total_3 → Total_2
Th1: 8 moved from Total_1 → Total_3
Th2: 18 moved from Total_2 → Total_3
Th3: 8 moved from Total_3 → Total_2
SNAPSHOT :-
Total_1: 100027, Total_2: 100024, TOTAL_3: 99949
GRAND: 300000
Th1: 7 moved from Total_1 → Total_2
Th2: 12 moved from Total_2 → Total_1
Th3: 14 moved from Total_3 → Total_1
Th1: 9 moved from Total_1 → Total_3
Th2: 4 moved from Total_2 → Total_1
Th3: 29 moved from Total_3 → Total_1
SNAPSHOT :-
Total_1: 100070, Total_2: 100015, TOTAL_3: 99915
GRAND: 300000

Explanation:

* `Th1`, `Th2`, and `Th3` move random quantities between the totals, ensuring that the sum of all totals remains constant.
* `Th4` periodically prints the snapshot, which includes the current values of `Total_1`, `Total_2`, and `Total_3`, along with their sum (`Grand`).



### Notes:

* Concurrency: The program demonstrates the principles of multithreading with synchronization, ensuring that each thread works with the global totals without causing data corruption or race conditions.
* Deadlock Prevention: The mutexes are locked in a specific order (`mutex_1` < `mutex_2` < `mutex_3`) to avoid deadlocks.
* Performance: As the threads execute concurrently, the program simulates a real-world scenario of resource sharing among multiple threads.



### System Requirements:

* Ensure that your system supports POSIX Threads (Pthreads).
* The program will run indefinitely until manually terminated.
* The output will be printed on the terminal or console in real-time.

*/


#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define INITIAL_VALUE_1 100000
#define INITIAL_VALUE_2 100000
#define INITIAL_VALUE_3 100000

// Global totals
int Total_1 = INITIAL_VALUE_1;
int Total_2 = INITIAL_VALUE_2;
int Total_3 = INITIAL_VALUE_3;

// Mutexes
pthread_mutex_t mutex_1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_2 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t mutex_3 = PTHREAD_MUTEX_INITIALIZER;

void lock_mutexes(pthread_mutex_t *m1, pthread_mutex_t *m2) {
  // Enforce fixed order: mutex_1 < mutex_2 < mutex_3
  if (m1 == &mutex_1 && m2 == &mutex_2) {
    pthread_mutex_lock(&mutex_1);
    pthread_mutex_lock(&mutex_2);
  } else if (m1 == &mutex_1 && m2 == &mutex_3) {
    pthread_mutex_lock(&mutex_1);
    pthread_mutex_lock(&mutex_3);
  } else if (m1 == &mutex_2 && m2 == &mutex_3) {
    pthread_mutex_lock(&mutex_2);
    pthread_mutex_lock(&mutex_3);
  }
}

void unlock_mutexes(pthread_mutex_t *m1, pthread_mutex_t *m2) {
  pthread_mutex_unlock(m2);
  pthread_mutex_unlock(m1);
}

void *Th1_function(void *arg) {
  while (1) {
    int rand_qty = (rand() % 10) + 1; // 1–10
    int target = rand() % 2; // 0 = Total_2, 1 = Total_3

    if (target == 0) {
      lock_mutexes(&mutex_1, &mutex_2);
      Total_1 -= rand_qty;
      Total_2 += rand_qty;
      printf("Th1: %d moved from Total_1 → Total_2\n", rand_qty);
      unlock_mutexes(&mutex_1, &mutex_2);
    } else {
      lock_mutexes(&mutex_1, &mutex_3);
      Total_1 -= rand_qty;
      Total_3 += rand_qty;
      printf("Th1: %d moved from Total_1 → Total_3\n", rand_qty);
      unlock_mutexes(&mutex_1, &mutex_3);
    }
    usleep(500000);
  }
  return NULL;
}

void *Th2_function(void *arg) {
  while (1) {
    int rand_qty = (rand() % 20) + 1; // 1–20
    int target = rand() % 2; // 0 = Total_1, 1 = Total_3

    if (target == 0) {
      lock_mutexes(&mutex_1, &mutex_2);
      Total_2 -= rand_qty;
      Total_1 += rand_qty;
      printf("Th2: %d moved from Total_2 → Total_1\n", rand_qty);
      unlock_mutexes(&mutex_1, &mutex_2);
    } else {
      lock_mutexes(&mutex_2, &mutex_3);
      Total_2 -= rand_qty;
      Total_3 += rand_qty;
      printf("Th2: %d moved from Total_2 → Total_3\n", rand_qty);
      unlock_mutexes(&mutex_2, &mutex_3);
    }
    usleep(500000);
  }
  return NULL;
}

void *Th3_function(void *arg) {
  while (1) {
    int rand_qty = (rand() % 30) + 1; // 1–30
    int target = rand() % 2; // 0 = Total_1, 1 = Total_2

    if (target == 0) {
      lock_mutexes(&mutex_1, &mutex_3);
      Total_3 -= rand_qty;
      Total_1 += rand_qty;
      printf("Th3: %d moved from Total_3 → Total_1\n", rand_qty);
      unlock_mutexes(&mutex_1, &mutex_3);
    } else {
      lock_mutexes(&mutex_2, &mutex_3);
      Total_3 -= rand_qty;
      Total_2 += rand_qty;
      printf("Th3: %d moved from Total_3 → Total_2\n", rand_qty);
      unlock_mutexes(&mutex_2, &mutex_3);
    }
    usleep(500000);
  }
  return NULL;
}

void *Th4_function(void *arg) {
  while (1) {
    // Lock all three before reading for consistency
    pthread_mutex_lock(&mutex_1);
    pthread_mutex_lock(&mutex_2);
    pthread_mutex_lock(&mutex_3);

    int t1 = Total_1, t2 = Total_2, t3 = Total_3;
    int grand = t1 + t2 + t3;

    pthread_mutex_unlock(&mutex_3);
    pthread_mutex_unlock(&mutex_2);
    pthread_mutex_unlock(&mutex_1);

    printf("SNAPSHOT :-\nTotal_1: %d, Total_2: %d, TOTAL_3: %d\nGRAND: %d\n",
           t1, t2, t3, grand);

    usleep(1000000);
  }
  return NULL;
}

int main() {
  srand(time(NULL));

  pthread_t th1, th2, th3, th4;
  pthread_create(&th1, NULL, Th1_function, NULL);
  pthread_create(&th2, NULL, Th2_function, NULL);
  pthread_create(&th3, NULL, Th3_function, NULL);
  pthread_create(&th4, NULL, Th4_function, NULL);

  pthread_join(th1, NULL);
  pthread_join(th2, NULL);
  pthread_join(th3, NULL);
  pthread_join(th4, NULL);

  return 0;
}
