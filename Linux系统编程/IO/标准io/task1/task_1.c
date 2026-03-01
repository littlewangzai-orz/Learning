/**
 * 作业 1：使用系统调用实现 cat（基础版）
 *
 * 要求：
 *   实现一个类似 “cat file.txt” 的程序：
 *       mycat <filename>
 *
 *   必须使用系统调用：open()、read()、write()
 *   禁止使用标准 I/O：fopen / fread / fgets / fwrite 等。
 *
 * 训练目标：
 *   1. 熟悉 open / read / write 的最基本用法。
 *   2. 理解系统调用 I/O 是无缓冲的。
 *   3. 练习处理 read() 返回值：
 *        - >0：本次读取的字节数
 *        -  0：EOF（读到文件结束）
 *        - <0：错误
 *
 * 实现方向提示（非完整答案）：
 *   - 使用 open() 打开指定文件（只读模式）。
 *   - 使用 read() 在循环中读取数据到 buffer。
 *   - 每次 read() 得到 n 字节后，用 write(1, buffer, n) 输出到 stdout。
 *   - read 返回 0 时说明到达 EOF，退出循环。
 *   - 最后 close() 文件描述符。
 *
 * 注意事项：
 *   - 记得检查 open/read/write 的错误返回值（< 0）。
 *   - 建议 buffer 大小为 4096 或 8192 字节。
 */

#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE    1024
int main (int argc, char *argv[])
{
	int fd = open(argv[1], O_RDONLY);
	char buf[MAXSIZE];
	ssize_t n = 0;

	while( (n = read(fd, buf, sizeof(buf)))> 0) {
		write(1, buf, n);
	}

	if(n < 0) {
		perror("read():");
		exit(1);
	}

	close(fd);
	exit(0);
}
 