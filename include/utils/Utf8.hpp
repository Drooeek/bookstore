// include/utils/Utf8.hpp
#pragma once

#include <cstddef>
#include <cstdint>
#include <string>

class Utf8 {
private:
    static constexpr uint32_t kInvalidCP = 0xFFFFFFFFu;

    static bool isContinuation(unsigned char b) {
        return (b & 0xC0u) == 0x80u;
    }

    static uint32_t decode(const char* s, size_t pos, size_t& len) {
        const unsigned char* p = reinterpret_cast<const unsigned char*>(s + pos);
        const unsigned char b0 = p[0];

        // 1 字节：0xxxxxxx
        if (b0 < 0x80u) {
            len = 1;
            return b0;
        }

        // 2 字节：110xxxxx 10xxxxxx
        if ((b0 & 0xE0u) == 0xC0u) {
            if (!isContinuation(p[1])) { len = 1; return kInvalidCP; }
            uint32_t cp = ((b0 & 0x1Fu) << 6) | (p[1] & 0x3Fu);
            if (cp < 0x80u) { len = 1; return kInvalidCP; } // overlong
            len = 2;
            return cp;
        }

        // 3 字节：1110xxxx 10xxxxxx 10xxxxxx
        if ((b0 & 0xF0u) == 0xE0u) {
            if (!isContinuation(p[1]) || !isContinuation(p[2])) { len = 1; return kInvalidCP; }
            uint32_t cp = ((b0 & 0x0Fu) << 12) | ((p[1] & 0x3Fu) << 6) | (p[2] & 0x3Fu);
            if (cp < 0x800u) { len = 1; return kInvalidCP; }                    // overlong
            if (cp >= 0xD800u && cp <= 0xDFFFu) { len = 1; return kInvalidCP; } // surrogate
            len = 3;
            return cp;
        }

        // 4 字节：11110xxx 10xxxxxx 10xxxxxx 10xxxxxx
        if ((b0 & 0xF8u) == 0xF0u) {
            if (!isContinuation(p[1]) || !isContinuation(p[2]) || !isContinuation(p[3])) {
                len = 1;
                return kInvalidCP;
            }
            uint32_t cp = ((b0 & 0x07u) << 18) | ((p[1] & 0x3Fu) << 12) |
                          ((p[2] & 0x3Fu) << 6) | (p[3] & 0x3Fu);
            if (cp < 0x10000u) { len = 1; return kInvalidCP; }   // overlong
            if (cp > 0x10FFFFu) { len = 1; return kInvalidCP; }  // exceed Unicode
            len = 4;
            return cp;
        }

        // 非法首字节：
        len = 1;
        return kInvalidCP;
    }

    static bool isAsciiVisible(uint32_t cp) {
        return cp >= 0x20u && cp <= 0x7Eu && cp != 0x22u/*'"'*/;
    }

    static bool isHan(uint32_t cp) {
        struct Range { uint32_t lo, hi; };
        static constexpr Range kHanRanges[] = {
            {0x3400,  0x4DBF},   // CJK Unified Ideographs Extension A
            {0x4E00,  0x9FFF},   // CJK Unified Ideographs
            {0xF900,  0xFAFF},   // CJK Compatibility Ideographs
            {0x20000, 0x2A6DF},  // CJK Unified Ideographs Extension B
            {0x2A700, 0x2B73F},  // CJK Unified Ideographs Extension C
            {0x2B740, 0x2B81F},  // CJK Unified Ideographs Extension D
            {0x2B820, 0x2CEAF},  // CJK Unified Ideographs Extension E
            {0x2CEB0, 0x2EBEF},  // CJK Unified Ideographs Extension F
            {0x2EBF0, 0x2EE5F},  // CJK Unified Ideographs Extension I
            {0x2F800, 0x2FA1F},  // CJK Compatibility Ideographs Supplement
            {0x30000, 0x3134F},  // CJK Unified Ideographs Extension G
            {0x31350, 0x323AF},  // CJK Unified Ideographs Extension H
            {0x323B0, 0x3347F},  // CJK Unified Ideographs Extension J
        };
        for (const Range& r : kHanRanges) {
            if (cp >= r.lo && cp <= r.hi) {
                return true;
            }
        }
        return false;
    }

    static bool isAllowedSpecial(uint32_t cp) {
        switch (cp) {
            case 0x00B7u: // '·'
            case 0x2014u: // '—'
            case 0xFF08u: // '（'
            case 0xFF09u: // '）'
            case 0xFF1Au: // '：'
                return true;
            default:
                return false;
        }
    }

public:
    static bool isValidUtf8(const std::string& s, int max_chars) {
        if (s.empty()) return false;
        int count = 0;
        size_t pos = 0;
        while (pos < s.size()) {
            size_t len = 0;
            uint32_t cp = decode(s.c_str(), pos, len);
            if (cp == kInvalidCP) return false;
            if (!(isAsciiVisible(cp) || isHan(cp) || isAllowedSpecial(cp))) return false;
            pos += len;
            ++count;
            if (count > max_chars) return false;
        }
        return true;
    }
};
