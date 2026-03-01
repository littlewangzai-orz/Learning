/*
题目 2：使用 lseek 获取文件大小

要求：
1. open() 以只读方式打开文件。
2. 使用 lseek(fd, 0, SEEK_END) 获取文件大小。
3. 打印出来。
4. 关闭文件。

训练点：
- lseek 的基本概念
- SEEK_SET / SEEK_CUR / SEEK_END 的作用
*/

#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

int main (int argc, char *argv[])
{
	if (argc < 2) {
		fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
		exit(1);
	}

	int fd = open(argv[1], O_RDONLY);

	if (fd < 0) {
		perror("open()");
		exit(1);
	}

	off_t size = lseek(fd, 0, SEEK_END);
	if (size < 0) {
		perror("lseek()");
		exit(1);
	}
	printf("size is: %ld\n", size) ;
	close(fd);
	return 0;
}