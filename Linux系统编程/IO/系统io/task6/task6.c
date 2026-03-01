/*
题目 6：实现 mytee file

要求：
1. open(file, O_WRONLY | O_CREAT | O_TRUNC, 0666)
2. 循环从标准输入 read()
3. 每次把内容 write() 到标准输出（fd=1）
4. 同时 write() 到文件
5. EOF 时退出

训练点：
- read/write 基础
- 标准输入是 fd=0
- 同时向两个 fd 写数据
*/
