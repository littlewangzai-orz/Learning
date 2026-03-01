/*
1. 打开文件 test.txt（w+ 模式）
2. 准备一个 8 字节的缓冲区，用字符 'B' 填满
3. 循环 20 次：
	   a) 写入 8 字节到文件尾
	   b) 将文件指针移动回刚才写的 8 字节的开头
	   c) 读 8 字节出来，检查内容是否全是 'B'
	   d) 把文件指针移回文件末尾（SEEK_END）
4. 最终打印文件大小
*/

#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[])
{	
	FILE *fps = fopen("./test.txt", "w+");
	const int SIZE = 1024;
	char buf[SIZE] = {0};
	buf[0] = 'B';
	buf[1] = 'B';
	buf[2] = 'B';
	buf[3] = 'B';
	buf[4] = 'B';
	buf[5] = 'B';
	buf[6] = 'B';
	buf[7] = 'B';

	int i = 0;
	while (i < 20) {
		fseek(fps, 0, SEEK_END);
		fwrite(buf, 1, 8, fps);

		fseek(fps, -8, SEEK_END);
		fflush(fps);
		size_t n = fread(buf, 1, 8, fps);

		for (int k = 0; k < 8; k++) {
			printf("%c", buf[k]);
		}
		printf("\n");
		i++;
	}

	fseek(fps, 0, SEEK_END);
	printf("%ld\n", ftell(fps));

	fclose(fps);
	return 0;
}