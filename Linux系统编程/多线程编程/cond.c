#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>

#define PRODUCER_COUNT 3
#define CONSUMER_COUNT 3
#define QUEUE_CAPACITY 5

/*
 * 练习目标:
 * 1. 用链表实现一个有界队列.
 * 2. 用 mutex 保护共享资源.
 * 3. 用两个条件变量:
 *    - not_empty: 队列非空, 消费者才能消费
 *    - not_full : 队列未满, 生产者才能生产
 * 4. 生产者使用尾插, 消费者使用头删.
 * 5. wait 前一定要用 while 检查条件.
 *
 * 你需要自己补全的关键点:
 * 1. 维护 head / tail / queue_size.
 * 2. 队列满时生产者阻塞.
 * 3. 队列空时消费者阻塞.
 * 4. 生产后通知 not_empty.
 * 5. 消费后通知 not_full.
 */

typedef struct Node
{
    int number;
    struct Node* next;
} Node;

pthread_mutex_t mutex;
pthread_cond_t not_empty;
pthread_cond_t not_full;

Node* head = NULL;
Node* tail = NULL;
int queue_size = 0;

void* producer(void* arg)
{
    while(1)
    {
        pthread_mutex_lock(&mutex);

        while(queue_size == QUEUE_CAPACITY)
        {
            /* TODO: 等待队列出现空位 */
            /* pthread_cond_wait(&not_full, &mutex); */
        }

        /*
         * TODO:
         * 1. 创建新节点并初始化.
         * 2. 使用尾插法入队:
         *    - 空队列时同时更新 head 和 tail
         *    - 非空时 tail->next = node; tail = node;
         * 3. queue_size++
         * 4. 打印生产日志
         */

        /* TODO: 通知消费者队列非空了 */
        /* pthread_cond_signal(&not_empty); */

        pthread_mutex_unlock(&mutex);
        sleep(rand() % 3);
    }

    return NULL;
}

void* consumer(void* arg)
{
    while(1)
    {
        pthread_mutex_lock(&mutex);

        while(queue_size == 0)
        {
            /* TODO: 等待队列里有数据 */
            /* pthread_cond_wait(&not_empty, &mutex); */
        }

        /*
         * TODO:
         * 1. 取出头结点.
         * 2. head 向后移动.
         * 3. 如果删完后队列为空, 别忘了 tail = NULL.
         * 4. queue_size--
         * 5. 打印消费日志
         * 6. free 节点
         */

        /* TODO: 通知生产者队列有空位了 */
        /* pthread_cond_signal(&not_full); */

        pthread_mutex_unlock(&mutex);
        sleep(rand() % 3);
    }

    return NULL;
}

int main(void)
{
    pthread_t ptid[PRODUCER_COUNT];
    pthread_t ctid[CONSUMER_COUNT];

    /* TODO: 初始化 mutex / not_empty / not_full */
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&not_empty, NULL);
    pthread_cond_init(&not_full, NULL);

    /* TODO: 创建多个生产者线程 */
    for(int i = 0; i < PRODUCER_COUNT; ++i)
    {
        /* pthread_create(&ptid[i], NULL, producer, NULL); */
    }

    /* TODO: 创建多个消费者线程 */
    for(int i = 0; i < CONSUMER_COUNT; ++i)
    {
        /* pthread_create(&ctid[i], NULL, consumer, NULL); */
    }

    /*
     * 现在 producer / consumer 都是死循环,
     * 所以 join 之后主线程会一直等待.
     * 等你将来加退出条件后, 再把 join 真正补全体验完整回收流程.
     */
    for(int i = 0; i < PRODUCER_COUNT; ++i)
    {
        /* pthread_join(ptid[i], NULL); */
    }

    for(int i = 0; i < CONSUMER_COUNT; ++i)
    {
        /* pthread_join(ctid[i], NULL); */
    }

    /* TODO: 销毁 mutex / not_empty / not_full */
    pthread_cond_destroy(&not_empty);
    pthread_cond_destroy(&not_full);
    pthread_mutex_destroy(&mutex);

    return 0;
}
