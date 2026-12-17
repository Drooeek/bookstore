#ifndef BPT_RECORDARRAY_HPP
#define BPT_RECORDARRAY_HPP

#include <fstream>
#include <string>

template<class T, long long info_len = 2>
class RecordArray {
private:
    static constexpr long long INFOS_SIZE = info_len * sizeof(long long);
    static constexpr long long ELEMENT_SIZE = sizeof(T);

    struct Meta {
        long long info[info_len];
        long long end_offset;
    };

    std::string file_name_;
    mutable std::fstream file_;
    Meta meta_;

    // ---------------- 初始化与元数据 ----------------

    void initialise() {
        file_.open(file_name_, std::ios::in | std::ios::out | std::ios::binary);
        if (!file_.is_open()) {
            file_.clear();
            file_.open(file_name_, std::ios::out | std::ios::binary);
            file_.close();
            file_.open(file_name_, std::ios::in | std::ios::out | std::ios::binary);
        }

        file_.clear();
        file_.seekg(0, std::ios::end);
        long long file_size = file_.tellg();

        if (file_size < INFOS_SIZE) {
            for (long long i = 0; i < info_len; ++i) {
                meta_.info[i] = 0;
            }
            meta_.end_offset = INFOS_SIZE;
            saveMeta();
        } else {
            loadMeta();
            meta_.end_offset = file_size;
        }
    }

    void loadMeta() {
        file_.clear();
        file_.seekg(0, std::ios::beg);
        file_.read(reinterpret_cast<char*>(meta_.info), INFOS_SIZE);
    }

    void saveMeta() {
        file_.clear();
        file_.seekp(0, std::ios::beg);
        file_.write(reinterpret_cast<const char*>(meta_.info), INFOS_SIZE);
    }

    // ---------------- 元素读写 ----------------

    void readElement(long long offset, T& in) const {
        file_.clear();
        file_.seekg(offset, std::ios::beg);
        file_.read(reinterpret_cast<char*>(&in), ELEMENT_SIZE);
    }

    void writeElement(long long offset, const T& out) {
        file_.clear();
        file_.seekp(offset, std::ios::beg);
        file_.write(reinterpret_cast<const char*>(&out), ELEMENT_SIZE);
    }

    // ---------------- 辅助下标检查 ----------------

    bool valid_index(long long index) const {
        if (index < 0) return false;
        long long max_count = (meta_.end_offset - INFOS_SIZE) / ELEMENT_SIZE;
        return index < max_count;
    }

public:
    explicit RecordArray(const std::string& file_name)
        : file_name_(file_name) {
        initialise();
    }

    ~RecordArray() {
        if (file_.is_open()) {
            saveMeta();
            file_.close();
        }
    }

    RecordArray(const RecordArray&) = delete;
    RecordArray& operator=(const RecordArray&) = delete;

    void clear() {
        if (file_.is_open()) {
            file_.close();
        }
        file_.clear();
        file_.open(file_name_, std::ios::out | std::ios::binary | std::ios::trunc);
        file_.close();
        initialise();
    }

    bool get_info(long long index, long long& i) const {
        if (index < 1 || index > info_len) return false;
        i = meta_.info[index - 1];
        return true;
    }

    bool update_info(long long index, long long i) {
        if (index < 1 || index > info_len) return false;
        meta_.info[index - 1] = i;
        saveMeta();
        return true;
    }

    long long append(const T& t) {
        long long index = (meta_.end_offset - INFOS_SIZE) / ELEMENT_SIZE;
        writeElement(meta_.end_offset, t);
        meta_.end_offset += ELEMENT_SIZE;
        return index;
    }

    bool update(const long long index, const T& t) {
        if (!valid_index(index)) return false;
        long long offset = INFOS_SIZE + index * ELEMENT_SIZE;
        writeElement(offset, t);
        return true;
    }

    bool get(const long long index, T& t) const {
        if (!valid_index(index)) return false;
        long long offset = INFOS_SIZE + index * ELEMENT_SIZE;
        readElement(offset, t);
        return true;
    }
};

#endif // BPT_RECORDARRAY_HPP