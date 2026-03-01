/*
题目 3：实现 mycopy src dst

要求：
1. open(src, O_RDONLY)
2. open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0666)
3. 用 read() / write() 按块复制文件内容
4. 关闭两个文件

训练点：
- 多文件描述符操作
- 文件权限和 O_CREAT 的用法
- read 返回 0 表示 EOF
*/

#include <fcntl.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	if (argc < 3) {
		fprintf(stderr, "Usage...\n");
		exit(1);
	}

	char *src = argv[1];
	char *dst = argv[2];

	int src_fd = open(src, O_RDONLY);
	if (src_fd < 0) {
		perror("open() src");
		exit(1);
	}

	//注意这边给权限 不然打也打不开
	int dst_fd = open(dst, O_WRONLY | O_CREAT | O_TRUNC, 0600);
	if (dst_fd < 0) {
		close(src_fd);
		perror("open() dst");
		exit(1);
	}
	int n;
	char buf[4096];
	while ( (n = read(src_fd, buf, sizeof(buf))) > 0) {
		ssize_t w = write(dst_fd, buf, n);
		if (w != n) {
			perror("write");
			exit(1);
		}
	}

	if (n < 0) {
		perror("read():");
		exit(1);
	}
	close(dst_fd);
	close(src_fd);
}