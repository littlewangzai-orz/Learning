#include <stdio.h>
#include <stdlib.h>
#define MAXSIZE  4096
int main(int argc, char *argv[])
{	

	if (argc < 3) {
		fprintf(stderr, "Usage: %s <src> <dst>\n", argv[0]);
		exit(1);
	}
	FILE *fps_src = fopen(argv[1], "r"); //读src文件
	//假如读写src文件失败
	if (!fps_src) {
		perror("open src():");
		exit(1);
	}
	//成功
	FILE *fps_dis = fopen(argv[2], "w");
	if (!fps_dis) {
		fclose(fps_src);
		perror("open dis():");
		exit(1);
	}
	//两个文件都被打开了
	size_t n = 0;
	char buf[MAXSIZE] = {0};
	while((n = fread(buf, 1, sizeof(buf), fps_src)) > 0) {
		fwrite(buf, 1, n, fps_dis);
	}

	
	fclose(fps_src);
	fclose(fps_dis);
	exit(0);
}