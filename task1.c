#include <stdio.h>
#include <pthread.h>

void* thread_function(void* arg)
{
    int thread_num = *((int*)arg);
    printf("T%d running (pthread ID: %lu)\n", thread_num, pthread_self());
    return NULL;
}

int main()
{
    pthread_t threads[3];
    int thread_nums[3] = {1, 2, 3};

    for (int i = 0; i < 3; i++)
        pthread_create(&threads[i], NULL, thread_function, &thread_nums[i]);

    for (int i = 0; i < 3; i++)
        pthread_join(threads[i], NULL);

    return 0;
}
