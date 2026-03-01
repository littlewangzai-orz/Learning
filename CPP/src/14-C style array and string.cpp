#include<iostream>
#include<cassert>
#include<cstring>
#include <vector>

int main () {
    {
        int array[] = {1, 2, 3, 4, 5}; // 编译器自动推导

        constexpr unsigned sz = 3;
        int arr[sz] = {1, 2, 3}; // C++11 允许使用 constexpr 来定义数组大小

        std::cout << arr[0] << std::endl;

        int a3[5] = { 1, 2, 3 }; // 其他元素会被默认初始化为0

    }

    {
        int array[5] = {1, 2, 3, 4, 5};

        //int array2[5] = array; // 错误：数组不能直接赋值
    }

    //理解复杂的数组声明
    {
        int array[10]; // array 是一个包含10个int的数组
        int* ptrs[10]; // ptrs 是一个包含10个元素的数组，每个元素都是一个指向int的指针
        int (*ptr)[10] = &array; // ptr 是一个指向包含10个int的数组的指针
        //引用指向一个指针
        int (*&ref_ptr)[10] = ptr; // ref_ptr 是一个引用，引用一个指向包含10个int的数组的指针
        //引用指向一个数组
        int (&ref_array)[10] = array; // ref_array 是一个引用，引用一个包含10个int的数组
    }

    {
        int array[10] = { 1, 2, 3, 4, 5 };

        for (size_t i = 0; i < sizeof(array) / sizeof(array[0]); i++) {
            std::cout << array[i] << " ";
        }
        std::cout << std::endl;
        //注意防止越界
    }
    //指针数组
    {
        int array[10];
        std::cout << "first element address:" << &array[0] << std::endl; // 输出数组第一个元素的地址
        std::cout << "array address:" << array << std::endl;
        std::cout << "array address:" << &array << std::endl; // 输出数组的地址
    }

    {
        int array[10] = { 1, 2, 3, 4, 5 };
        int* ptr_addr = array;
        int* first_addr = &array[0];
        assert(first_addr == ptr_addr); // 这两者是相等的，因为数组名会被转换为指向第一个元素的指针
    }

    {
        int array[10] = { 1, 2, 3, 4, 5 };
        auto it2(array);
        decltype(array) it3 = {1,2,3,4,5}; // decltype(array) 是 int[10]，所以 it3 是一个包含10个int的数组
    }

    //指针也是迭代器
    {
        int array[10] = { 1, 2, 3, 4, 5 };
        int* ptr_addr = array;
        ptr_addr++;
        std::cout << *ptr_addr << std::endl;
    }

    {
        int array[10] = { 1, 2, 3, 4, 5 };
        int* ptr_addr = array + sizeof(array) / sizeof(array[0]); // 指向数组最后一个元素
        for (int *b = array; b != ptr_addr; b++) {
            std::cout << *b << " ";
        }
        std::cout << std::endl;
        std::cout << "====================" << std::endl;
    }
    //C++11 获取最后一个元素的下一个位置的指针 以及指向首元素的指针
    {
        int arr[] = {1, 2, 3, 4, 5};
        int* end_ptr = std::end(arr); // 指向最后一个元素的下
        int* begin_ptr = std::begin(arr); // 指向首元素的指针
        for (int* it = begin_ptr; it != end_ptr; ++it) {
            std::cout << *it << " ";
        }
        std::cout << std::endl;
        std::cout << "====================" << std::endl;
    }


    //
    {
        constexpr int sz = 3;
        int arr[sz] = {1, 2, 3};
        int* p = arr; // 数组名 arr 会被转换为指向第一个元素的指针
        int* end_ptr = arr + sizeof(arr) / sizeof(arr[0]); // or int*end_ptr = std::end(arr) - 1; // 指向最后一个元素的指针
        std::cout << *end_ptr << " ";
        std::cout << std::endl;
        std::cout << "====================" << std::endl;
    }

    //end 和 begin 差多少
    {
        constexpr int sz = 3;
        int arr[sz] = {1, 2, 3};
        std::cout << std::end(arr) << std::endl; // 输出指向最后一个元素的下一个位置的指针
        std::cout << std::begin(arr) << std::endl; // 输出指向首地址的指针
        std::cout << std::end(arr) - std::begin(arr) << std::endl; // 输出数组的大小，即元素的数量
        //指针相减的结果 = 字节差 ÷ 指针所指向元素的大小 跟指针大小本身没关系
        std::cout << std::endl;
        std::cout << "====================" << std::endl;
    }

    //C风格字符串
    {
        /*
         * 标准库函数 strlen 计算字符串长度时，遇到第一个空字符 '\0' 就停止计数
         * strcmp 比较两个字符串时，逐个字符比较，直到遇到第一个不同的字符或字符串结束（即遇到 '\0'）。如果两个字符串完全相同，strcmp 返回 0；
         * 如果第一个字符串在字典序中小于第二个字符串，返回一个负值；如果第一个字符串在字典序中大于第二个字符串，返回一个正值。
         * strcat 用于连接两个字符串。它将第二个字符串追加到第一个字符串的末尾，并在末尾添加一个空字符 '\0' 以标志字符串的结束。
         * 使用 strcat 时，确保第一个字符串有足够的空间来容纳连接后的结果，以避免缓冲区溢出。
         * strcpy 用于复制字符串。它将第二个字符串复制到第一个字符串中，并在末尾添加一个空字符 '\0' 以标志字符串的结束。
         * 使用 strcpy 时，确保目标字符串有足够的空间来容纳复制后的结果，以避免缓冲区溢出。
        */
    }

    //strcpy
    {
        char dest[20] = "Hello, ";
        char src[] = "World!";
        strcpy(dest + strlen(dest), src); // 将 src 的内容复制到 dest 中
        std::cout << "After copy: " << dest << std::endl; // 输出 "Hello, World!"
        std::cout << std::endl;
        std::cout << "=====================" << std::endl;
    }

    {
        const char* str = "World!";
        char dest[40] = "Hello, ";
        strcat(dest, str); // 将 str 的内容追加到 dest 中
        std::cout << "After concatenation: " << dest << std::endl; // 输出 "Hello, World!"
        std::cout << std::endl;
        std::cout << "====================" << std::endl;
    }

    // 用vector初始化数组
    {
        /*
         *1. 你之前知道的方式（指定大小和初始值）
         *std::vector<int> v1(5, 5);  // 5个5：{5, 5, 5, 5, 5}
         *2. 区间初始化（从迭代器范围复制）
         *int arr[] = {1, 2, 3, 4, 5};
         *std::vector<int> v2(std::begin(arr), std::end(arr));  // {1, 2, 3, 4, 5}
         */
        int int_arr[] = {1, 2, 3, 4, 5};
        std::vector<int> arr(std::begin(int_arr), std::end(int_arr)); // 使用 std::begin 和 std::end 获取数组的范围
        for (auto &num : arr) {
            std::cout << num << " ";
        }
    }

    //C++ string 和 char * 转换
    {
        std::string s("Hello, World!");
        const char* str = s.c_str(); // 获取 C 风格字符串
        std::cout << "C-style string: " << str << std::endl; // 输出 "Hello, World!"
    }

    return 0;
}
