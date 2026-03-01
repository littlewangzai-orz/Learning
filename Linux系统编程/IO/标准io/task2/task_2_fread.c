/**
 * 作业 2：使用标准 I/O 实现 cat（对照版）
 *
 * 要求：
 *   实现一个类似 “cat file.txt” 的程序：
 *       myfcat <filename>
 *
 *   必须使用标准 I/O 函数：
 *       fopen()、fgets()、fputs()
 *   或者使用：
 *       fread()、fwrite()
 *
 * 训练目标：
 *   1. 体验 stdio 的缓冲机制（行缓冲 / 全缓冲）。
 *   2. 对比标准 I/O 与系统调用 I/O 在代码复杂度上的差异。
 *   3. 理解标准 I/O 对文件操作提供的更高级抽象（例如自动维护缓冲区）。
 *
 * 实现方向提示（非完整答案）：
 *   - 使用 fopen() 以文本或二进制模式打开文件。
 *   - 方法 A：使用 fgets() 每次读一行，再用 fputs() 输出。
 *   - 方法 B：使用 fread() 按块读取，再用 fwrite() 输出到 stdout。
 *   - 循环直到 fgets() 返回 NULL 或 fread() 返回 0。
 *   - 最后 fclose() 关闭文件指针。
 *
 * 注意事项：
 *   - fgets() 会包含换行符，需要直接 fputs() 输出即可。
 *   - fread() / fwrite() 适用于二进制文件，不受行缓冲限制。
 *   - stdout 在终端通常为行缓冲，在重定向到文件时为全缓冲。
 */

#include <stdio.h>
#include <stdlib.h>
#define MAXSIZE 4096

int main (int argc, char *argv[])
{
	if(argc < 2)
	{
		fprintf(stderr, "Usage...\n");
		exit(1);
	}

	FILE *fd = fopen(argv[1], "r");
	if(!fd) {
		perror("open():");
		exit(1);
	}

	char buf[MAXSIZE];
	size_t n = 0;
	while((n = fread(buf, 1, sizeof(buf),fd)) > 0) {
		fwrite(buf, 1, n, stdout);
	}
	
	fclose(fd);
	exit(0);
}