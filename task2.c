#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <stdint.h>

#define ARRAY_SIZE 50000000
#define NUM_THREADS 4

struct thread_data
{
    int *array;
    size_t start;
    size_t end;
};

void *partial_sum(void *arg)
{
    struct thread_data *data = (struct thread_data *)arg;
    long long sum = 0;
    for (size_t i = data->start; i < data->end; i++)
        sum += data->array[i];

    return (void *)(intptr_t)sum;
}

int main()
{
    int *array = malloc(ARRAY_SIZE * sizeof(int));
    if (!array) {
        perror("malloc");
        exit(1);
    }

    srand(42);
    for (size_t i = 0; i < ARRAY_SIZE; i++)
        array[i] = rand()%100;

    struct timespec start, end;

    // ---------- Sequential ----------
    clock_gettime(CLOCK_MONOTONIC, &start);
    long long seq_sum = 0;
    for (size_t i = 0; i < ARRAY_SIZE; i++) {
        seq_sum += array[i];
    }
    clock_gettime(CLOCK_MONOTONIC, &end);
    double seq_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Sequential sum:  %lld\n", seq_sum);
    printf("Sequential time: %.6f seconds\n\n", seq_time);

    // ---------- Parallel ----------
    pthread_t threads[NUM_THREADS];
    struct thread_data thread_data_array[NUM_THREADS];
    size_t chunk_size = ARRAY_SIZE / NUM_THREADS;

    clock_gettime(CLOCK_MONOTONIC, &start);
    for (int i = 0; i < NUM_THREADS; i++)
    {
        thread_data_array[i].array = array;
        thread_data_array[i].start = i * chunk_size;
        thread_data_array[i].end = (i == NUM_THREADS - 1) ? ARRAY_SIZE : (i + 1) * chunk_size;
        pthread_create(&threads[i], NULL, partial_sum, &thread_data_array[i]);
    }

    long long parallel_sum = 0;
    for (int i = 0; i < NUM_THREADS; i++)
    {
        void *ret;
        pthread_join(threads[i], &ret);
        parallel_sum += (intptr_t)ret;
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double parallel_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("Parallel sum:  %lld\n", parallel_sum);
    printf("Parallel time: %.6f seconds\n", parallel_time);

    free(array);
    return 0;
}
