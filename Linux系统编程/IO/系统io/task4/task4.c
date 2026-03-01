/*
题目 4：创建一个带文件空洞的文件

要求：
1. open("hole.txt", O_WRONLY | O_CREAT | O_TRUNC, 0666)
2. write "ABC"
3. lseek(fd, 4096, SEEK_SET)  // 跳到 4KB 之后
4. write "XYZ"
5. 关闭文件

运行 ls -l 和 du -h 比较文件大小和实际占用空间。

训练点：
- 文件空洞（sparse file）
- lseek 可以跳到文件末尾之外
*/

#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

int main ()
{
	int fd = open("hole.txt", O_WRONLY | O_CREAT | O_TRUNC, 0600);

	if (fd < 0) {
		perror("open():");
		exit(1);
	}

	char buf[4] = "ABC";
	ssize_t n = write(fd, buf, sizeof(buf));

	if (n != sizeof(buf)) {
		perror("write():");
		exit(1);
	}

	off_t t = lseek(fd, 4096, SEEK_SET);

	if (t < 0) {
		perror("lseek()");
		exit(1);
	}

	buf[0] = 'X';
	buf[1] = 'Y';
	buf[2] = 'Z';

	n = write(fd, buf, sizeof(buf));

	if (n != sizeof(buf)) {
		perror("write():");
		exit(1);
	}
	
	close(fd);
	return 0;

}