#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sched.h>
#include <unistd.h>

#define NUM_THREADS    2
#define ITERATIONS     5000000000
#define PRINT_INTERVAL 500000000

void* thread_func(void* arg)
{
    int id = *(int*)arg;
    volatile int dummy = 0;

    for (unsigned long i = 0; i < ITERATIONS; i++)
    {
        dummy++;
        dummy = dummy * 2;
        dummy = dummy / 2;
        dummy--;
        dummy = dummy * 2;
        dummy = dummy / 2;

        if (i % PRINT_INTERVAL == 0)
            printf(
                "Thread %d (pthread ID %lu) on CPU %d (iteration %lu)\n",
                id,
                pthread_self(),
                sched_getcpu(),
                i
            );
    }

    printf("Thread %d finished on CPU %d\n", id, sched_getcpu());
    return NULL;
}

int main()
{
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    printf(
        "Main thread (PID %d) running on CPU %d\n",
        getpid(),
        sched_getcpu()
    );

    for (int i = 0; i < NUM_THREADS; i++)
    {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++)
        pthread_join(threads[i], NULL);

    printf("All threads completed.\n");
    return 0;
}
