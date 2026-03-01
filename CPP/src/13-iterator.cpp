#include <iostream>
#include <vector>
#include <string>
int main() {
    {
        std::vector<int> v = {1, 2, 3};
        auto iter_begin = v.begin();
        auto iter_end = v.end(); // 尾迭代器 是指向容器末尾的迭代器，不能解引用

        std::cout << "iterator begin: " << *iter_begin << std::endl; // 输出 1

        *iter_begin = 2;
        std::cout << "iterator changed: " << v.at(0)<< std::endl; // 输出 2
    }

    {
        std::vector<int> v = {1, 2, 3};
        auto iter_begin = v.begin();
        auto iter_end = v.end();

        if (iter_begin == iter_end) {
            std::cout << "empty" << std::endl;
        } else {
            std::cout << "iter_begin: " << *iter_begin << std::endl;
        }
    }

    {
        std::string s("some string");
        //判断是否为空
        if (s.begin() == s.end()) {
            std::cout << "empty string" << std::endl;
        } else {
            auto iter_begin = s.begin();
            *iter_begin = toupper(*iter_begin);
            std::cout << "string changed: " << s << std::endl; // 输出 "Some string"
        }
    }

    {

        std::string str = "another string";

        if (str.begin() != str.end()) {
            for (auto iter = str.begin(); iter != str.end() && !isspace(*iter); ++iter) {
                *iter = toupper(*iter);
            }
        }

        std::cout << "string changed: " << str << std::endl; // 输出 "Nother string"
    }

    {
        std::vector<int>::const_iterator cit;
        std::vector<int> v = {1, 2, 3};
        cit = v.cbegin();

        for (cit = v.cbegin(); cit != v.cend(); ++cit) {
            std::cout << *cit << std::endl;
        }

        const std::vector<int> v2 = {10, 20, 30};
        cit = v2.begin(); // 返回的是 const_iterator
        cit = v.begin();
    }

    {
        //复合类型
        std::vector<std::string> vs = {"hello", "world"};
        auto iter = vs.begin();
        if (iter != vs.end()) {
            if ((*iter).empty()) {
                std::cout << "empty" << std::endl;
            } else {
                std::cout << "not empty" << std::endl;
            }
        } else {
            std::cout << "empty" << std::endl;
        }

        for (auto iter = vs.begin(); iter != vs.end(); ++iter) {
            std::cout << *iter << std::endl;
        }
    }

    {
        std::vector<std::string> vs = {"hello", "","world"};
        for (auto iter = vs.begin(); iter != vs.end() && !iter->empty(); ++iter) {
            std::cout << *iter << std::endl;
        }
    }

    {
        std::cout << "==================" << std::endl;
        std::vector<int> vec = {1, 2, 3, 4, 5};
        // auto next_iter = vec.erase(vec.begin());
        //只剩奇数
        for (auto iter = vec.begin(); iter != vec.end();) {
            if (*iter % 2 == 0) {
                iter = vec.erase(iter); // erase 返回下一个元素的迭代器
                continue;
            }

            iter++;
        }

        for (auto num : vec) {
            std::cout << num << std::endl;
        }
    }

    {
        std::cout << "==================" << std::endl;
        std::vector<int> vec = {1, 2, 3, 4, 5};
        auto iter = vec.begin() + vec.size() / 2;
        std::cout << *iter << std::endl;
    }
    //二分查找 必须是有序的
    {
        std::vector<int> vec = {1, 2, 3, 4, 5};
        auto beg = vec.begin(), end = vec.end();
        auto mid = beg + (end - beg) / 2;

        while ( mid != end && *mid != 3) {
            if (*mid < 3) {
                beg = mid + 1;
            } else {
                end = mid;
            }
            mid = beg + (end - beg) / 2;
        }

        if ( mid != end) {
            std::cout << "found: " << *mid << std::endl;
        } else {
            std::cout << "not found" << std::endl;
        }
    }

    // ==================== 通用二分查找模板 ====================
    // 版本1: [left, right] 闭区间 (用索引，更通用)
    {
        std::cout << "\n========== 版本1: [left, right] 闭区间 ==========" << std::endl;
        std::vector<int> vec = {1, 2, 3, 4, 5};
        int target = 3;

        int left = 0, right = vec.size() - 1;  // [left, right]
        int result = -1;

        while (left <= right) {  // 关键：left <= right
            int mid = left + (right - left) / 2;

            if (vec[mid] == target) {
                result = mid;
                break;
            } else if (vec[mid] < target) {
                left = mid + 1;   // 排除mid及其左侧
            } else {
                right = mid - 1;  // 排除mid及其右侧
            }
        }

        if (result != -1) {
            std::cout << "找到: " << target << " at index " << result << std::endl;
        } else {
            std::cout << "未找到: " << target << std::endl;
        }
    }

    // 版本2: [left, right) 左闭右开 (用索引，类似STL)
    {
        std::cout << "\n========== 版本2: [left, right) 左闭右开 ==========" << std::endl;
        std::vector<int> vec = {1, 2, 3, 4, 5};
        int target = 4;

        int left = 0, right = vec.size();  // [left, right)
        int result = -1;

        while (left < right) {  // 关键：left < right
            int mid = left + (right - left) / 2;

            if (vec[mid] == target) {
                result = mid;
                break;
            } else if (vec[mid] < target) {
                left = mid + 1;   // 移动左边界
            } else {
                right = mid;      // 注意这里是 mid 不是 mid-1
            }
        }

        if (result != -1) {
            std::cout << "找到: " << target << " at index " << result << std::endl;
        } else {
            std::cout << "未找到: " << target << std::endl;
        }
    }

    // 版本3: 迭代器版本 (左闭右开)
    {
        std::cout << "\n========== 版本3: 迭代器版本 ==========" << std::endl;
        std::vector<int> vec = {1, 2, 3, 4, 5};
        int target = 2;

        auto left = vec.begin();
        auto right = vec.end();
        auto result = vec.end();

        while (left < right) {  // 关键：left < right
            auto mid = left + (right - left) / 2;

            if (*mid == target) {
                result = mid;
                break;
            } else if (*mid < target) {
                left = mid + 1;
            } else {
                right = mid;
            }
        }

        if (result != vec.end()) {
            std::cout << "找到: " << target << " value=" << *result << std::endl;
        } else {
            std::cout << "未找到: " << target << std::endl;
        }
    }

    // ==================== 边界对比总结 ====================
    std::cout << "\n========== 边界对比总结 ==========" << std::endl;
    std::cout << "[left, right]  闭区间: while(left <= right), right = mid-1, left = mid+1" << std::endl;
    std::cout << "[left, right)  开区间: while(left < right),  right = mid,     left = mid+1" << std::endl;
    std::cout << "迭代器版本    开区间: while(left < right),  right = mid,     left = mid+1" << std::endl;

    return 0;
}