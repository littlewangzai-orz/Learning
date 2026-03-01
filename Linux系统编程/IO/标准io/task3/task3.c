/*
 * 本实验用于观察 stdout 的缓冲行为。
 *
 * 1. 当 stdout 指向终端（TTY）时：
 *      - 默认采用“行缓冲”（line-buffered）
 *      - 只有遇到换行符 '\n' 或缓冲区满时才会立即输出
 *      - 因此：
 *          printf("hello"); sleep(3);
 *        由于没有 '\n'，字符串会在缓冲区中停留，3 秒内不会显示
 *
 *          printf("hello\n"); sleep(3);
 *        因为有换行符，行缓冲立即刷新，"hello" 会立刻显示
 *
 * 2. 当 stdout 被重定向到文件时（例如 ./a.out > out.txt）：
 *      - stdout 会变成“全缓冲”（fully-buffered）
 *      - 即使有 '\n' 也不会立即写入文件，必须缓冲区满或程序结束才会写入
 *
 * 总结：
 *      - stdout 是对 TTY：行缓冲 → 遇到 '\n' 才立即写
 *      - stdout 对文件：全缓冲 → 通常程序结束时才写
 *
 * 通过本实验可以看到：不用换行符时，输出会被缓冲，不会立刻显示。
 */

#include <stdio.h>
#include <unistd.h>

int main(void)
{
    /*
     * stdout 对终端是行缓冲：遇到 '\n' 才会立即刷新。
     * 因此下面这句 printf("hello"); 不会立刻输出，
     * "hello" 会在缓冲区里等待，直到程序结束或 flush。
     */
    // printf("hello");

     /*
     * 加上 '\n' 后，行缓冲会立即刷新，
     * 所以 "hello\n" 会马上打印出来，不会等 sleep 结束。
     */
    printf("hello\n");
    // 如果重定向到文件 stdout 不再是 TTY → 变成 全缓冲，即使有 \n 也不会马上写入文件
    /*
     * fflush(stdout) 会强制把 stdout 的缓冲区内容立刻写出去，
     * 所以即使没有换行符，也能马上看到 "hello"。
     */
    // fflush(stdout);
    sleep(3);

    return 0;
}
