#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <signal.h>

int N;
volatile sig_atomic_t running = 1;

// --- Signal Handler: Prevents Ctrl+C termination ---
void handleSignal(int sig) {
    if (sig == SIGINT)
        printf("\n[SIGNAL] SIGINT caught! Program will NOT terminate.\n");
    else if (sig == SIGTERM)
        printf("\n[SIGNAL] SIGTERM caught! Ignored.\n");
}

int isPrime(int num) {
    if (num < 2) return 0;
    for (int i = 2; i * i <= num; i++)
        if (num % i == 0) return 0;
    return 1;
}

void *threadA(void *arg) {
    long long sum = 0;
    int count = 0, num = 2;
    while (count < N) {
        if (isPrime(num)) { sum += num; count++; }
        num++;
    }
    printf("[Thread A] Sum of first %d primes = %lld\n", N, sum);
    return NULL;
}

void *threadB(void *arg) {
    int elapsed = 0;
    while (elapsed < 100) {
        printf("[Thread B] Thread 1 running (t=%ds)\n", elapsed);
        sleep(2);
        elapsed += 2;
    }
    return NULL;
}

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
    // Register signal handlers
    signal(SIGINT, handleSignal); // Ctrl+C
    signal(SIGTERM, handleSignal); // kill command

    printf("Enter N: ");
    scanf("%d", &N);

    pthread_t tA, tB, tC;
    pthread_create(&tA, NULL, threadA, NULL);
    pthread_create(&tB, NULL, threadB, NULL);
    pthread_create(&tC, NULL, threadC, NULL);

    pthread_join(tA, NULL);
    pthread_join(tB, NULL);
    pthread_join(tC, NULL);

    return 0;
}