#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <pthread.h>

/*
 * 练习目标:
 * 1. 使用链表模拟任务队列.
 * 2. 使用互斥锁保护共享资源 head.
 * 3. 使用条件变量实现 "队列为空时消费者阻塞等待".
 * 4. 生产者放入新节点后通知消费者.
 * 5. 消费者必须用 while 检查队列是否为空, 不要写成 if.
 *
 * 建议你先完成基础版:
 * 1. producer 中创建节点, 头插到链表.
 * 2. consumer 中从链表头取出节点并释放.
 * 3. main 中创建多个生产者和消费者线程.
 *
 * 完成后可以继续挑战:
 * 1. 把 pthread_cond_broadcast 改成 pthread_cond_signal 观察现象.
 * 2. 给线程参数传编号, 打印更清晰的日志.
 * 3. 增加退出条件, 让程序可以正常回收资源后结束.
 */

typedef struct Node
{
    int number;
    struct Node* next;
} Node;

pthread_cond_t cond;
pthread_mutex_t mutex;
Node* head = NULL;

void* producer(void* arg)
{
    while(1)
    {
        pthread_mutex_lock(&mutex);

        /*
         * TODO:
         * 1. 创建一个新节点.
         * 2. 给 number 赋值.
         * 3. 用尾插法把节点加入链表.
         * 4. 打印生产日志.
         */
        Node* node = (Node*) malloc(sizeof(Node));
        node->number = rand() % 100;
        node->next = NULL;
        if(head == NULL){
            head = node;
        } else {
            Node* tail = head;
            while(tail->next != NULL)
            {
                tail = tail->next;
            }
            tail->next = node;
        }
        printf("Producer %ld produced %d\n", pthread_self(), node->number);
        pthread_mutex_unlock(&mutex);

        /*
         * TODO:
         * 至少通知一个等待中的消费者.
         * 可选: 比较 signal 和 broadcast 的行为区别.
         */
        pthread_cond_broadcast(&cond);
        /* TODO: 模拟生产耗时. */
        sleep(rand() % 3);
    }

    return NULL;
}

void* consumer(void* arg)
{
    while(1)
    {
        pthread_mutex_lock(&mutex);

        /*
         * TODO:
         * 当队列为空时阻塞等待.
         * 注意:
         * 1. 必须用 while, 不能用 if.
         * 2. pthread_cond_wait 会先解锁, 被唤醒后再重新加锁.
         */
        while(head == NULL)
        {
            /* TODO: 调用 pthread_cond_wait(&cond, &mutex); */
            pthread_cond_wait(&cond, &mutex);
        }

        /*
         * TODO:
         * 1. 取出头结点.
         * 3. 打印消费日志.
         * 4. 释放节点内存.
         */
        Node *node = head;
        head = node->next;
        printf("Consumer %ld consumed %d\n", pthread_self(), node->number);
        free(node);
        pthread_mutex_unlock(&mutex);

        /* TODO: 模拟消费耗时. */
        sleep(rand() % 3);
    }

    return NULL;
}

int main()
{
    /* TODO: 初始化条件变量和互斥锁. */
    pthread_cond_init(&cond, NULL);
    pthread_mutex_init(&mutex, NULL);

    pthread_t ptid[5];
    pthread_t ctid[5];

    /*
     * TODO:
     * 1. 创建多个生产者线程.
     * 2. 创建多个消费者线程.
     */
    for(int i=0; i<5; ++i)
    {
        /* TODO: pthread_create(&ptid[i], NULL, producer, NULL); */
        pthread_create(&ptid[i], NULL, producer, NULL);
        printf("Created producer thread %ld\n", ptid[i]);
    }

    for(int i=0; i<5; ++i)
    {
        /* TODO: pthread_create(&ctid[i], NULL, consumer, NULL); */
        pthread_create(&ctid[i], NULL, consumer, NULL);
    }

    /*
     * TODO:
     * 当前线程函数里是死循环, join 会一直阻塞.
     * 先保留 join 写法, 等你以后加了退出条件再体验完整回收流程.
     */
    for(int i=0; i<5; ++i)
    {
        /* TODO: pthread_join(ptid[i], NULL); */
        pthread_join(ptid[i], NULL);
    }

    for(int i=0; i<5; ++i)
    {
        /* TODO: pthread_join(ctid[i], NULL); */
        pthread_join(ctid[i], NULL);
    }

    /* TODO: 销毁条件变量和互斥锁. */
    pthread_cond_destroy(&cond);
    pthread_mutex_destroy(&mutex);

    return 0;
}
