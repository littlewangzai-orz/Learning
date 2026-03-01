/*
题目 1：实现 mycat（系统 I/O 版本）

要求：
1. 程序接受一个文件名参数。
2. 使用 open() 打开文件（只读）。
3. 使用 read() 循环读取内容，每次最多读 1024 字节。
4. 使用 write() 将读取到的内容写到标准输出（fd = 1）。
5. 用 close() 关闭文件。

训练点：
- open/read/write 的基本使用
- 文件描述符的理解
- 标准输出是 fd=1
*/

#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

#define MAXSIZE  4096
int main(int argc, char *argv[])
{
	if (argc < 2) {
		fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
		exit(1);
	}
	int fd = open(argv[1], O_RDONLY);
	if (fd < 0) {
		perror("open");
		exit(1);
	}
	char buf[MAXSIZE];
	ssize_t n;
	while ((n = read(fd, buf, sizeof(buf))) > 0) {
		write(1, buf, n);
	}

	if (n < 0) {
		perror("read()");
		exit(1);
	}

	close(fd);
	return 0;
}
