#include<iostream>
#include<vector>
#include<algorithm>

int main() {
    //默认初始化
    std::vector<int> vec1;
    //指定大小初始化
    std::vector<int> vec2(5,20);
    //指定大小和初始值初始化
    std::vector<int> vec3(5, 10);
    //使用列表初始化 C++11引入的列表初始化方式，可以直接使用花括号{}来初始化vector 用的蛮多的
    std::vector<int> vec4 = {1, 2, 3, 4, 5};
    //拷贝初始化
    std::vector<int> vec5(vec4);
    //移动初始化 C++11引入的移动语义，可以通过std::move将
    //一个vector的资源转移到另一个vector中
    std::vector<int> vec6(std::move(vec5));

    //输出vec2的内容 遍历
    std::cout << "vec2: ";
    for (int num : vec2) {
        std::cout << num << " ";
    }
    std::cout << std::endl;

    std::cout << "size of vec5: " << vec5.size() << std::endl; // vec5已经被移动了，所以size应该是0
    std::cout << "capacity of vec5: " << vec5.capacity() << std::endl;

    std::cout << "size of vec6: " << vec6.size() << std::endl;
    std::cout << "capacity of vec6: " << vec6.capacity() << std::endl;
    vec6.push_back(1);
    std::cout << "size of vec6: " << vec6.size() << std::endl;
    std::cout << "capacity of vec6: " << vec6.capacity() << std::endl;


    std::vector<int> vec7;
    // push_back()方法向vector末尾添加元素
    vec7.push_back(10);
    vec7.push_back(20);
    vec7.push_back(30);
    std::cout << "vec7: ";
    for (int num : vec7) {
        std::cout << num << " ";
    }

    // pop_back()方法从vector末尾移除元素
    vec7.pop_back();
    std::cout << "\nvec7 after pop_back: ";
    for (int num : vec7) {
        std::cout << num << " ";
    }

    //insert 方法在指定位置插入元素
    vec7.insert(vec7.begin() + 1, 15); // 在第二个位置插入15
    std::cout << "\nvec7 after insert: ";
    for (int num : vec7) {
        std::cout << num << " ";
    }

    //erase方法移除指定位置的元素
    vec7.erase(vec7.begin() + 1); // 移除第二个位置
    std::cout << "\nvec7 after erase: ";
    for (int num : vec7) {
        std::cout << num << " ";
    }

    //clear方法移除所有元素
    vec7.clear();
    std::cout << "\nvec7 after clear: ";
    for (int num : vec7) {
        std::cout << num << " ";
    }

    std::cout << "\nsize of vec7: " << vec7.size() << std::endl;
    std::cout << "capacity of vec7: " << vec7.capacity() << std::endl;

    //内存溢出 vector会自动扩容，当当前容量不足以容纳新元素时，vector会分配更大的内存空间来存储元素。通常情况下，vector的容量会翻倍增长，以减少频繁的内存分配和复制操作。
    //这种自动扩容机制使得vector在使用过程中非常方便，但也可能导致内存使用效率不高，特别是在大量添加元素时。

    //立即回收vector的内存可以使用swap技巧，即创建一个空的vector并与原vector交换，这样原vector的内存就会被释放掉。
    {
        std::vector<int> empty_vec;
        empty_vec.swap(vec7);

        std::cout << "capacity of vec7: " << vec7.capacity() << std::endl;
        std::cout << "capacity of empty_vec: " << empty_vec.capacity() << std::endl;
    }

    std::vector<std::string> vec8 = { "apple", "banana", "cherry" };
    std::cout << "first element: " << vec8.front() << std::endl; // 输出 "apple"
    std::cout << "last element: " << vec8.back() << std::endl;

    std::cout << "at " << vec8.at(1) << std::endl; // 输出 "banana"
    std::cout << "operator[]: " << vec8[2] << std::endl;

    vec8.at(1) = "blueberry"; // 修改第二个元素
    std::cout << "after modification: " << vec8.at(1) << std::endl; // 输出 "blueberry"

    try {
        std::cout << "at " << vec8.at(3) << std::endl; // 访问越界，抛出std::out_of_range异常
    } catch (std::out_of_range& e) {
        std::cerr << "Caught exception: " << e.what() << std::endl;
    }

    //迭代器迭代器是C++ STL中用于访问容器元素的一种工具，提供了一种统一的方式来遍历容器中的元素。vector的迭代器是随机
    //访问迭代器，支持指针运算，可以高效地访问元素。
    std::vector<int> vec9 = {1, 2, 3, 4, 5};
    for (auto it = vec9.begin(); it != vec9.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << std::endl;

    //修改元素
    for (auto& num : vec9) {
        num *= 2; // 将每个元素乘以
    }

    //迭代器修改
    for (auto it = vec9.begin(); it != vec9.end(); ++it) {
        *it *= 2; // 将每个元素再乘以2
    }

    //索引修改
    for (size_t i = 0; i < vec9.size(); ++i) {
        vec9[i] *= 2; // 将每个元素再乘以2
    }

    //二维矩阵
    std::vector<std::vector<int>> matrix3(3, std::vector<int>(4, 0)); // 创建一个3行4列的二维矩阵，初始值为0
    for (int i  = 0; i < matrix3.size(); ++i) {
        for (int j = 0; j < matrix3[i].size(); ++j) {
            matrix3[i][j] = i * j; // 将每个元素设置为行索引和列索引的乘积
        }
    }

    //输出二维矩阵
    std::cout << "matrix3:" << std::endl;
    for (auto row : matrix3) {
        for (auto elem : row) {
            std::cout << elem << " ";
        }
        std::cout << std::endl;
    }

    std::vector<int> vec10 = {6, 1, 0, 5, 2, 8};
    std::cout << "vec10 before sort: ";
    for (int num : vec10) {
        std::cout << num << " ";
    }
    std::cout << std::endl;
    std::sort(vec10.begin(), vec10.end()); // 升序排序
    std::cout << "vec10 after sort: ";
    for (int num : vec10) {
        std::cout << num << " ";
    }
    std::cout << std::endl;


    //从大到小
    std::sort(vec10.begin(), vec10.end(), std::greater<int>()); // 降序排序
    std::cout << "vec10 after sort in descending order: ";
    for (int num : vec10) {
        std::cout << num << " ";
    }


    return 0;
}