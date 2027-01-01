#pragma once

#define _JW_FILEIO_IMPL

#include <jw/compiler.h>
#include <memory>
#include <sys/mman.h>
#include <sys/stat.h>
#include <jw/fileio.h>

namespace jwcxx {

struct CFileDeleter {
    void operator()(FILE *fp) const noexcept {
        if (fp) fclose(fp);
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

using fileno_t = jw_file_desc_t;
struct fildes_handle {
private:
    fileno_t    m_fd    = JW_INVAL_FILENO;
public:
    bool is_open() const noexcept { return (m_fd != JW_INVAL_FILENO); }
    bool open(const char *filename, int oflag) noexcept {
        if (this->is_open()) return false;
        m_fd = jw_open_file(filename, oflag);
        return (m_fd != JW_INVAL_FILENO);
    }
    bool close() noexcept {
        return (!is_open()) ? false : (!jw_close_file(m_fd));
    }
    off_t filesize() const noexcept { return jw_file_size_fd(m_fd); }
    fileno_t get() noexcept { return m_fd; }
    fildes_handle() noexcept {}
    fildes_handle(const char *filename, int oflag) noexcept { this->open(filename, oflag); }
    ~fildes_handle() noexcept { this->close(); }
    JW_DISABLE_COPY_AND_ASSIGN(fildes_handle)
};

}