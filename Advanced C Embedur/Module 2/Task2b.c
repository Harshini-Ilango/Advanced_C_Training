#include <stdio.h>
#include <time.h>

int N;

int isPrime(int num) {
    if (num < 2) return 0;
    for (int i = 2; i * i <= num; i++)
        if (num % i == 0) return 0;
    return 1;
}

// --- Sequential functions (no threads) ---
void funcA() {
    clock_t start = clock();
    long long sum = 0; int count = 0, num = 2;
    while (count < N) {
        if (isPrime(num)) { sum += num; count++; }
        num++;
    }
    clock_t end = clock();
    printf("[Func A] Sum = %lld | Time: %.4f seconds\n",
           sum, (double)(end - start) / CLOCKS_PER_SEC);
}

void funcB() {
    clock_t start = clock();
    // Simulated: just prints without sleep for timing
    for (int i = 0; i < 100; i += 2)
        printf("[Func B] Thread 1 running (t=%ds)\n", i);
    clock_t end = clock();
    printf("[Func B] Time: %.4f seconds\n",
           (double)(end - start) / CLOCKS_PER_SEC);
}

void funcC() {
    clock_t start = clock();
    for (int i = 0; i < 100; i += 3)
        printf("[Func C] Thread 2 running (t=%ds)\n", i);
    clock_t end = clock();
    printf("[Func C] Time: %.4f seconds\n",
           (double)(end - start) / CLOCKS_PER_SEC);
}

int main() {
    printf("Enter N: ");
    scanf("%d", &N);

    clock_t totalStart = clock();

    // Sequential execution — compare with parallel thread version
    funcA();
    funcB();
    funcC();

    clock_t totalEnd = clock();
    printf("\n[TOTAL Sequential Time]: %.4f seconds\n",
           (double)(totalEnd - totalStart) / CLOCKS_PER_SEC);

    /*
     * FLOW OF EXECUTION (Sequential vs Threaded):
     * Sequential: funcA -> funcB -> funcC (one after another)
     * Threaded: tA, tB, tC all start nearly simultaneously
     * Result: Threaded is faster due to parallelism
     */
    return 0;
}