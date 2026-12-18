#ifndef BPT_RECORDARRAY_HPP
#define BPT_RECORDARRAY_HPP

#include <fstream>
#include <string>

template<class T>
class RecordArray {
private:
    static constexpr long long META_SIZE = 2 * sizeof(long long);
    static constexpr long long ELEMENT_SIZE = sizeof(T);
    static constexpr long long NUL = -1;

    struct Meta {
        long long free_head_offset  = NUL;
        long long active_count      = 0;
    };

    std::string filename_;
    mutable std::fstream file_;
    Meta meta_;
    long long end_offset_;

    // ---------------- 初始化与元数据 ----------------

    void initialise() {
        file_.open(filename_, std::ios::in | std::ios::out | std::ios::binary);
        if (!file_.is_open()) { // 文件不存在
            file_.clear();
            file_.open(filename_, std::ios::out | std::ios::binary); // 新建文件
            file_.close();
            file_.open(filename_, std::ios::in | std::ios::out | std::ios::binary);
        }

        file_.seekg(0, std::ios::end);
        long long file_size = file_.tellg();

        if (file_size < sizeof(Meta)) {        // 空文件
            meta_.free_head_offset = NUL;
            meta_.active_count = 0;
            end_offset_ = sizeof(Meta);
            saveMeta();
        } else {                               // 原文件
            end_offset_ = file_size;
            loadMeta();
        }
    }

    void loadMeta() {
        file_.clear();
        file_.seekg(0, std::ios::beg);
        file_.read(reinterpret_cast<char*>(meta_.info), META_SIZE);
    }

    void saveMeta() {
        file_.clear();
        file_.seekp(0, std::ios::beg);
        file_.write(reinterpret_cast<const char*>(meta_.info), META_SIZE);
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

    // ---------------- 辅助下标 ----------------

    bool valid_index(long long index) const {
        if (index < 0) return false;
        long long max_count = (end_offset_ - META_SIZE) / ELEMENT_SIZE;
        return index < max_count;
    }

    long long offsetOf(long long index) const {
        return META_SIZE + index * ELEMENT_SIZE;
    }

public:
    explicit RecordArray(const std::string& file_name = "record_array.db")
        : filename_(file_name) {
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
        file_.close();
        file_.clear();
        file_.open(filename_, std::ios::out | std::ios::binary | std::ios::trunc);
        file_.close();
        initialise();
    }

    long long append(const T& t) {
        long long index = -1;
        if (meta_.free_head_offset != -1) {
            index = meta_.free_head_offset;
            long long next_free = -1;
            readElement(offsetOf(index), next_free);
            meta_.free_head_offset = next_free;
            writeElement(offsetOf(index), t);
        } else {
            index = (end_offset_ - META_SIZE) / ELEMENT_SIZE;
            writeElement(end_offset_, t);
            end_offset_ += ELEMENT_SIZE;
        }
        ++meta_.active_count;
        return index;
    }

    bool erase(long long index) {
        if (!valid_index(index)) return false;

        long long next_free = meta_.free_head_offset;
        writeElement(offsetOf(index), next_free);
        meta_.free_head_offset = index;
        --meta_.active_count;
        return true;
    }

    bool update(const long long index, const T& t) {
        if (!valid_index(index)) return false;
        writeElement(offsetOf(index), t);
        return true;
    }

    bool get(const long long index, T& t) const {
        if (!valid_index(index)) return false;
        readElement(offsetOf(index), t);
        return true;
    }

    long long size() const {
        return meta_.active_count;
    }
};

#endif // BPT_RECORDARRAY_HPP