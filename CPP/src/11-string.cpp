#include <algorithm>
#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
#include <algorithm>
#include <sstream>

using std::cout;
using std::endl;

int main() {
    system("chcp 65001"); // 设置控制台编码为 UTF-8，适用于 Windows 系统
    // 默认构造函数
    std::string str1;
    //使用字面值初始化字符串
    std::string str2 = "Hello, World!";
    //使用复制构造函数
    std::string str3(str2);
    //使用移动构造函数 (从 str2 移动，保留 str3)
    std::string str4(std::move(str2));
    //重复字符串
    std::string str5(3, 'A'); // "AAA"
    //部分初始化字符串
    std::string str6(str3, 7, 5); // "World"

    cout << "str1: \"" << str1 << "\"" << endl;
    cout << "str2: \"" << str2 << "\"" << endl;
    cout << "str3: \"" << str3 << "\"" << endl; // str3
    cout << "str4: \"" << str4 << "\"" << endl; // str4
    cout << "str5: \"" << str5 << "\"" << endl;
    cout << "str6: \"" << str6 << "\"" << endl;

    // //os 表示示输出流对象，使用 << 运算符将字符串输出到控制台
    // std::string input;
    // cout << "请输入一个字符串: ";
    // std::cin >> input;
    // cout << "你输入的字符串是: \"" << input << "\"" << endl;

    std::string first = "hello";
    std::string fisrt2 = "world";

    std::string fisrt3 = first + " " + fisrt2; // 字符串连接
    cout << "连接后的字符串: \"" << fisrt3 << "\"" << endl;

    first.append(" everyone");
    cout << "使用 append 后的字符串: \"" << first << "\"" << endl;

    std::string a = "apple";
    std::string b = "banana";

    if (a < b) {
        cout << "\"" << a << "\" 小于 \"" << b << "\"" << endl;
    } else if (a > b) {
        cout << "\"" << a << "\" 大于 \"" << b << "\"" << endl;
    } else {
        cout << "\"" << a << "\" 等于 \"" << b << "\"" << endl;
    }

    std::string txt = "Hello, World!";
    size_t pos = txt.find("World");
    if (pos != std::string::npos) {
        cout << "\"World\" 在字符串中的位置: " << pos << endl;
    } else {
        cout << "\"World\" 不在字符串中" << endl;
    }

    txt = "I am learning C++ string.";
    auto pos1 = txt.find("C++");
    if ( pos1 != std::string::npos) {
        txt.replace(pos1, 3, "C");
        cout << "替换后的字符串: \"" << txt << "\"" << endl;
    } else {
        cout << "\"string\" 不在字符串中，无法替换" << endl;
    }

    std::string substr = txt.substr(5, 10); // 从索引 3 开始，提取长度为 10 的子字符串
    cout << "提取的子字符串: \"" << substr << "\"" << endl;


    std::cout << "字符串长度: " << txt.length() << std::endl;
    std::cout << "字符串长度: " << txt.length() << std::endl;
    std::cout << "字符串容量: " << txt.capacity() << std::endl;

    txt += " Let's have fun!";
    std::cout << "字符串长度: " << txt.length() << std::endl;
    std::cout << "字符串容量: " << txt.capacity() << std::endl;

    //下标
    std::string example = "Example";
    std::cout << "字符串: " << example << std::endl;
    std::cout << "第一个字符: " << example[0] << std::endl;

    if (isupper(example[0])) {
        cout << "字符串以大写字母开头" << endl;
    } else {
        cout << "字符串不以大写字母开头" << endl;
    }

    //正向遍历
    for (size_t i = 0; i < example.length(); ++i) {
        std::cout << example[i] << std::endl;
    }
    //反向遍历
    for (int i = example.length(); i > 0; --i) {
        std::cout << example[i - 1] << std::endl;
    }
    //检测边界
    try {
        std::cout << example.at(199) << std::endl; // 这将抛出 std::out_of_range 异常
    } catch (std::out_of_range e) {
        std::cout << "捕获到异常: " << e.what() << std::endl;
    }

    //大小写转换
    std::string mixedCase = "HeLLo WoRLd";
    std::transform(mixedCase.begin(), mixedCase.end(), mixedCase.begin(), ::tolower);
    cout << "转换为小写: \"" << mixedCase << "\"" << endl;

    std::transform(mixedCase.begin(), mixedCase.end(), mixedCase.begin(),
            [](unsigned char c) { return std::toupper(c); });
    cout << "使用lambda转换为大写: \"" << mixedCase << "\"" << endl;

    std::stringstream ss;
    ss << "这是一个字符串流示例。";

    std::string streamStr = ss.str();
    cout << "从字符串流获取的字符串: \"" << streamStr << "\"" << endl;

    return 0;
}