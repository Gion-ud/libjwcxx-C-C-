#pragma once

#include <cstdio>
#include <memory>
#include <sys/mman.h>
#include <sys/stat.h>

namespace jwcxx {
    struct CFileDeleter {
        void operator()(FILE *fp) const noexcept {
            if (fp) std::fclose(fp);
        }
    };

    using CFileHandle = std::unique_ptr<FILE, CFileDeleter>;

    struct MmapDeleter {
    private:
        size_t  m_length;
    public:
        MmapDeleter(size_t length) noexcept :
            m_length(length)
        {
        }
        size_t length() const noexcept {
            return m_length;
        }
        void operator()(void *addr) const noexcept {
            if (addr && addr != MAP_FAILED)
                munmap(addr, m_length);
        }
    };
    using UniqueMmapHandle = std::unique_ptr<void, MmapDeleter>;
}