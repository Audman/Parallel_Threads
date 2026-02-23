#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <stdint.h>
#include <math.h>

#define MAX_NUM 50000000 //20000000
#define NUM_THREADS 4

int is_prime(int n)
{
    if (n < 2)
        return 0;
    if (n == 2)
        return 1;
    if (n % 2 == 0)
        return 0;
    int limit = (int)sqrt(n);
    for (int i = 3; i <= limit; i += 2)
        if (n % i == 0)
            return 0;

    return 1;
}

struct thread_data
{
    int start;
    int end;
};

void *count_primes(void *arg)
{
    struct thread_data *data = (struct thread_data *)arg;
    long long count = 0;
    for (int i = data->start; i <= data->end; i++)
        if (is_prime(i))
            count++;

    return (void *)(intptr_t)count;
}

int main() {
    struct timespec start, end;

    // ---------- Sequential prime count ----------
    clock_gettime(CLOCK_MONOTONIC, &start);
    long long seq_count = 0;
    for (int i = 1; i <= MAX_NUM; i++)
        if (is_prime(i))
            seq_count++;

    clock_gettime(CLOCK_MONOTONIC, &end);
    double seq_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Sequential prime count: %lld\n", seq_count);
    printf("Sequential time: %.6f seconds\n", seq_time);

    // ---------- Parallel prime count ----------
    pthread_t threads[NUM_THREADS];
    struct thread_data thread_data_array[NUM_THREADS];
    int chunk_size = MAX_NUM / NUM_THREADS;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < NUM_THREADS; i++)
    {
        thread_data_array[i].start = i * chunk_size + 1;
        thread_data_array[i].end = (i == NUM_THREADS - 1) ? MAX_NUM : (i + 1) * chunk_size;
        pthread_create(&threads[i], NULL, count_primes, &thread_data_array[i]);
    }

    long long parallel_count = 0;
    for (int i = 0; i < NUM_THREADS; i++)
    {
        void *ret;
        pthread_join(threads[i], &ret);
        parallel_count += (intptr_t)ret;
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double parallel_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("\nParallel prime count: %lld\n", parallel_count);
    printf("Parallel time: %.6f seconds\n", parallel_time);

    int *primes = malloc(3110000 * sizeof(int));
    if (!primes)
    {
        perror("malloc");
        return 1;
    }

    clock_gettime(CLOCK_MONOTONIC, &start);

    int count = 1;
    primes[0] = 2;

    for (int n = 3; n <= MAX_NUM; n += 2)
    {
        int is_prime = 1;
        int limit = (int)sqrt(n);
        for (int i = 0; i < count; i++)
        {
            int p = primes[i];
            if (p > limit)
                break;
            if (n % p == 0)
            {
                is_prime = 0;
                break;
            }
        }
        if (is_prime)
            primes[count++] = n;
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double elapsed = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("\nBetter Sequental prime count: %d\n", count);
    printf("Better Sequental Time: %.6f seconds\n", elapsed);

    free(primes);

    return 0;
}
