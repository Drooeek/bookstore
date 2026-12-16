#ifndef BPT_RECORDARRAY_HPP
#define BPT_RECORDARRAY_HPP

#include <fstream>
#include <string>

using std::string;
using std::fstream;
using std::ifstream;
using std::ofstream;

template<class T, int info_len = 2>
class RecordArray {
private:
    fstream file_;
    string file_name_;
    static constexpr size_t HEADER_SIZE = info_len * sizeof(int);
    static constexpr size_t ELEMENT_SIZE = sizeof(T);

public:
    RecordArray() = default;

    explicit RecordArray(const string& file_name) : file_name_(file_name) {}

    // 初始化文件：创建空文件并写入 info_len 个初始为 0 的 int 元数据
    void initialise(string file_name = "") {
        if (!file_name.empty()) {
            file_name_ = file_name;
        }
        file_.open(file_name_, std::ios::out | std::ios::binary);
        int tmp = 0;
        for (int i = 0; i < info_len; ++i) {
            file_.write(reinterpret_cast<char*>(&tmp), sizeof(int));
        }
        file_.close();
    }

    // 读取第 n 个 int 元数据，n 为 1 基
    void get_info(int &tmp, int n) {
        if (n < 1 || n > info_len) return;
        size_t offset = (n - 1) * sizeof(int);
        file_.open(file_name_, std::ios::in | std::ios::binary);
        file_.seekg(offset);
        file_.read(reinterpret_cast<char*>(&tmp), sizeof(int));
        file_.close();
    }

    // 写入第 n 个 int 元数据，n 为 1 基
    void write_info(int tmp, int n) {
        if (n < 1 || n > info_len) return;
        size_t offset = (n - 1) * sizeof(int);
        file_.open(file_name_, std::ios::in | std::ios::out | std::ios::binary);
        file_.seekp(offset);
        file_.write(reinterpret_cast<char*>(&tmp), sizeof(int));
        file_.close();
    }

    // 在文件末尾追加写入元素 t，返回该元素的数组下标（0 基）
    // 返回的 index 可直接用于 read / update 函数
    long long write(const T &t) {
        file_.open(file_name_, std::ios::in | std::ios::out | std::ios::binary);
        file_.seekp(0, std::ios::end);
        // 计算当前末尾对应第几个元素：(文件尾字节偏移 - 头部大小) / 元素大小
        long long index = (static_cast<long long>(file_.tellp()) - static_cast<long long>(HEADER_SIZE)) 
                        / static_cast<long long>(ELEMENT_SIZE);
        file_.write(reinterpret_cast<const char*>(&t), ELEMENT_SIZE);
        file_.close();
        return index;
    }

    // 更新第 index 个数组元素（0 基），index 需由 write 函数生成
    void update(const T &t, const long long index) {
        long long offset = static_cast<long long>(HEADER_SIZE) + index * static_cast<long long>(ELEMENT_SIZE);
        file_.open(file_name_, std::ios::in | std::ios::out | std::ios::binary);
        file_.seekp(offset);
        file_.write(reinterpret_cast<const char*>(&t), ELEMENT_SIZE);
        file_.close();
    }

    // 读取第 index 个数组元素（0 基），index 需由 write 函数生成
    void read(T &t, const long long index) {
        long long offset = static_cast<long long>(HEADER_SIZE) + index * static_cast<long long>(ELEMENT_SIZE);
        file_.open(file_name_, std::ios::in | std::ios::binary);
        file_.seekg(offset);
        file_.read(reinterpret_cast<char*>(&t), ELEMENT_SIZE);
        file_.close();
    }
};

#endif // BPT_RECORDARRAY_HPP
