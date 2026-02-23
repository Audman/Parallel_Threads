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
    int max = 0;
    for (size_t i = data->start; i < data->end; i++)
        if (data->array[i] > max)
            max = data->array[i];

    return (void *)(intptr_t)max;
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
        array[i] = rand();

    struct timespec start, end;

    // ---------- Sequential ----------
    clock_gettime(CLOCK_MONOTONIC, &start);
    int seq_max = 0;
    for (size_t i = 0; i < ARRAY_SIZE; i++)
        if (array[i] > seq_max)
            seq_max = array[i];

    clock_gettime(CLOCK_MONOTONIC, &end);
    double seq_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;
    printf("Sequential sum:  %d\n", seq_max);
    printf("Sequential time: %.6f seconds\n\n", seq_time);

    // ----------- Parallel -----------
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

    int parallel_max = 0;
    for (int i = 0; i < NUM_THREADS; i++)
    {
        void *ret;
        pthread_join(threads[i], &ret);
        if ((intptr_t)ret > parallel_max)
            parallel_max = (intptr_t)ret;
    }

    clock_gettime(CLOCK_MONOTONIC, &end);
    double parallel_time = (end.tv_sec - start.tv_sec) + (end.tv_nsec - start.tv_nsec) / 1e9;

    printf("Parallel sum:  %d\n", parallel_max);
    printf("Parallel time: %.6f seconds\n", parallel_time);

    free(array);
    return 0;
}
