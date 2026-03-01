/*
练习题：统计文件中最长行长度（使用 getline）

目标：
编写一个程序：longest_line filename

要求：
1. 使用 getline 从文件中逐行读取内容。
2. 每读取一行，打印两项信息：
      - 当前行的实际长度（使用 strlen(line) 计算）
      - getline 当前分配的缓冲区容量（linesize 的值）
3. 在所有读取的行中，找出长度最长的一行（基于 strlen）。
4. 程序结束时，打印：
      - 文件中最长行的长度
      - getline 最终分配的缓冲区容量（linesize）

训练目的：
- 熟悉 getline 的使用方法（自动分配与扩容）。
- 理解 “实际行长度” 和 “缓冲区容量” 的区别。
- 学会处理变长字符串和行级文本分析。

提示：
- getline 的原型：ssize_t getline(char **lineptr, size_t *n, FILE *stream)
- 若 *lineptr 为 NULL，getline 会自动 malloc；
- 如果容量不够，getline 会自动 realloc 并更新 *n；
- 返回值 < 0 表示 EOF 或错误。

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[]) {
	FILE *fps = fopen(argv[1], "r");
	if(!fps) {
		perror("open():");
		return 1;
	}
	
	size_t linesize = 0;
	char *line = NULL;
	int length_max = 0;
	while (1) {
		if (getline(&line, &linesize, fps) < 0) {
			break;
		}

		printf("the length of current line is: %ld\n", strlen(line));
		printf("%ld\n", linesize);
		if (strlen(line) > length_max) {
			length_max = strlen(line);
		}
	}
	//If *lineptr was set to NULL before the call, then the buffer should be freed by the user program even on failure
	free(line);
	printf("the longest size of the file is :%d\n", length_max);

	fclose(fps);
	return 0;
}