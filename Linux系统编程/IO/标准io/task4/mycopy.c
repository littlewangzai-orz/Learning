/*
作业：使用 fseek 顺序复制文件（基础版）

要求：
1. 打开源文件和目标文件。
2. 使用一个整数 pos 表示当前读取位置，从 0 开始。
3. 在循环中：
	  - 调用 fseek(src, pos, SEEK_SET) 将文件指针移动到第 pos 个字节。
	  - 用 fgetc(src) 读取该字节，如果是 EOF 则结束循环。
	  - 用 fputc() 写入到目标文件。
	  - pos 自增 1。
4. 关闭两个文件。

目标：理解 fseek 的作用是“让文件指针移动到你指定的位置”。
这里使用 fseek 故意模拟“手动移动文件指针”，效率低但用于学习。
*/
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{
	if (argc < 3)
	{
		fprintf(stderr, "Usage: %s <src> <dst>\n", argv[0]);
		exit(1);
	}
	FILE *fps_src = fopen(argv[1], "r"); // 读src文件
	// 假如读写src文件失败
	if (!fps_src)
	{
		perror("open src():");
		exit(1);
	}
	// 成功
	FILE *fps_dis = fopen(argv[2], "w");
	if (!fps_dis)
	{
		fclose(fps_src);
		perror("open dis():");
		exit(1);
	}
	long pos = 0;
	// 两个文件都被打开了
	while (1)
	{
		fseek(fps_src, pos, SEEK_SET);
		int c = fgetc(fps_src);
		if (c == EOF)
			break;
		fputc(c, fps_dis);
		pos++;
	}

	fclose(fps_src);
	fclose(fps_dis);
	exit(0);
}