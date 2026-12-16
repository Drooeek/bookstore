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
    static constexpr size_t INFOS_SIZE = info_len * sizeof(int);
    static constexpr size_t ELEMENT_SIZE = sizeof(T);

public:
    RecordArray() = default;

    explicit RecordArray(const string& file_name) : file_name_(file_name) {}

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

    void get_info(int &tmp, int n) {
        if (n < 1 || n > info_len) return;
        size_t offset = (n - 1) * sizeof(int);
        file_.open(file_name_, std::ios::in | std::ios::binary);
        file_.seekg(offset);
        file_.read(reinterpret_cast<char*>(&tmp), sizeof(int));
        file_.close();
    }

    void update_info(int tmp, int n) {
        if (n < 1 || n > info_len) return;
        size_t offset = (n - 1) * sizeof(int);
        file_.open(file_name_, std::ios::in | std::ios::out | std::ios::binary);
        file_.seekp(offset);
        file_.write(reinterpret_cast<char*>(&tmp), sizeof(int));
        file_.close();
    }

    long long append(const T &t) {
        file_.open(file_name_, std::ios::in | std::ios::out | std::ios::binary);
        file_.seekp(0, std::ios::end);
        long long index = (static_cast<long long>(file_.tellp()) - static_cast<long long>(INFOS_SIZE)) 
                        / static_cast<long long>(ELEMENT_SIZE);
        file_.write(reinterpret_cast<const char*>(&t), ELEMENT_SIZE);
        file_.close();
        return index;
    }

    void update(const T &t, const long long index) {
        long long offset = static_cast<long long>(INFOS_SIZE) + index * static_cast<long long>(ELEMENT_SIZE);
        file_.open(file_name_, std::ios::in | std::ios::out | std::ios::binary);
        file_.seekp(offset);
        file_.write(reinterpret_cast<const char*>(&t), ELEMENT_SIZE);
        file_.close();
    }

    void get(T &t, const long long index) {
        long long offset = static_cast<long long>(INFOS_SIZE) + index * static_cast<long long>(ELEMENT_SIZE);
        file_.open(file_name_, std::ios::in | std::ios::binary);
        file_.seekg(offset);
        file_.read(reinterpret_cast<char*>(&t), ELEMENT_SIZE);
        file_.close();
    }
};

#endif // BPT_RECORDARRAY_HPP
