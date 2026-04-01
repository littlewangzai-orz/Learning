#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define PRODUCER_COUNT 3
#define CONSUMER_COUNT 3
#define CONSUMER_LIMIT 5

/*
 * 练习框架说明:
 * 1. 使用两个条件变量
 *    - not_empty: 队列非空, 消费者才能消费
 *    - not_full : 达到消费上限时, 生产者等待
 * 2. 共享资源由 mutex 保护
 * 3. 你自己补全关键逻辑(TODO)
 */

typedef struct Node {
    int value;
    struct Node* next;
} Node;

static pthread_mutex_t mutex;
static pthread_cond_t not_empty;
static pthread_cond_t not_full;

static Node* head = NULL;
static Node* tail = NULL;
static int count = 0;

void* producer(void* arg) {
    (void)arg;
    while (1) {
        pthread_mutex_lock(&mutex);

        while (count >= CONSUMER_LIMIT) {
            /* TODO: pthread_cond_wait(&not_full, &mutex); */
            break;
        }

        /*
         * TODO:
         * 1. 申请并初始化新节点
         * 2. 尾插入队(head/tail)
         * 3. count++
         * 4. 通知 not_empty
         */

        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
    return NULL;
}

void* consumer(void* arg) {
    (void)arg;
    while (1) {
        pthread_mutex_lock(&mutex);

        while (count == 0) {
            /* TODO: pthread_cond_wait(&not_empty, &mutex); */
            break;
        }

        /*
         * TODO:
         * 1. 头删出队
         * 2. 队列空时维护 tail = NULL
         * 3. count--
         * 4. free 节点
         * 5. 通知 not_full
         */

        pthread_mutex_unlock(&mutex);
        sleep(1);
    }
    return NULL;
}

int main(void) {
    pthread_t producers[PRODUCER_COUNT];
    pthread_t consumers[CONSUMER_COUNT];

    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&not_empty, NULL);
    pthread_cond_init(&not_full, NULL);

    /* TODO: 创建生产者线程 */
    for (int i = 0; i < PRODUCER_COUNT; ++i) {
        /* pthread_create(&producers[i], NULL, producer, NULL); */
    }

    /* TODO: 创建消费者线程 */
    for (int i = 0; i < CONSUMER_COUNT; ++i) {
        /* pthread_create(&consumers[i], NULL, consumer, NULL); */
    }

    /* TODO: 根据你的退出方案决定是否 join */
    for (int i = 0; i < PRODUCER_COUNT; ++i) {
        /* pthread_join(producers[i], NULL); */
    }
    for (int i = 0; i < CONSUMER_COUNT; ++i) {
        /* pthread_join(consumers[i], NULL); */
    }

    pthread_cond_destroy(&not_empty);
    pthread_cond_destroy(&not_full);
    pthread_mutex_destroy(&mutex);
    return 0;
}
