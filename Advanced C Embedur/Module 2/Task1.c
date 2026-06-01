#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

int N;

// --- Thread A: Sum of first N prime numbers ---
int isPrime(int num) {
    if (num < 2) return 0;
    for (int i = 2; i * i <= num; i++)
        if (num % i == 0) return 0;
    return 1;
}

void *threadA(void *arg) {
    long long sum = 0;
    int count = 0, num = 2;
    printf("[Thread A] Finding sum of first %d primes...\n", N);
    while (count < N) {
        if (isPrime(num)) {
            sum += num;
            count++;
        }
        num++;
    }
    printf("[Thread A] Sum of first %d primes = %lld\n", N, sum);
    return NULL;
}

// --- Thread B: Prints every 2 seconds for 100 seconds ---
void *threadB(void *arg) {
    int elapsed = 0;
    while (elapsed < 100) {
        printf("[Thread B] Thread 1 running (t=%ds)\n", elapsed);
        sleep(2);
        elapsed += 2;
    }
    return NULL;
}

// --- Thread C: Prints every 3 seconds for 100 seconds ---
void *threadC(void *arg) {
    int elapsed = 0;
    while (elapsed < 100) {
        printf("[Thread C] Thread 2 running (t=%ds)\n", elapsed);
        sleep(3);
        elapsed += 3;
    }
    return NULL;
}

int main() {
    printf("Enter N (number of primes): ");
    scanf("%d", &N);

    pthread_t tA, tB, tC;

    pthread_create(&tA, NULL, threadA, NULL);
    pthread_create(&tB, NULL, threadB, NULL);  // B & C run in parallel
    pthread_create(&tC, NULL, threadC, NULL);

    pthread_join(tA, NULL);
    pthread_join(tB, NULL);
    pthread_join(tC, NULL);

    printf("All threads completed.\n");
    return 0;
}