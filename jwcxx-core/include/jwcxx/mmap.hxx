#pragma once

#include <jwcxx/io_cfile.hxx>

namespace jwcxx {

struct MmapHandle : private ::jw_mmap_handle {
private:
    bool m_is_open = false;
public:
    bool is_open() const noexcept { return m_is_open; }
    MmapHandle(
        size_t          size,
        int             prot,
        int             flags,
        jw_file_desc_t  fd
    ) noexcept : jw_mmap_handle{} {
        int rc = jw_mmap(this, size, prot, flags, fd);
        m_is_open = (!rc);
    }
    ~MmapHandle() noexcept { jw_munmap(this); m_is_open = false; }

    JW_DISABLE_COPY_AND_ASSIGN(MmapHandle)    

    void *addr() noexcept { return this->mb_addr; }
    const void *addr() const noexcept { return this->mb_addr; }
    uint8_t *base_ptr() noexcept { return static_cast<uint8_t*>(this->mb_addr); }
    const uint8_t *base_ptr() const noexcept { return static_cast<uint8_t*>(this->mb_addr); }
    size_t size() noexcept { return this->mb_size; }
};

struct FileMapper : private ::jw_file_mapper_t {
private:
    bool m_is_open = false;
public:
    bool open(
        const char         *filename,
        int                 oflags,
        int                 prot
    ) noexcept {
        if (m_is_open) return false;
        m_is_open = (!jw_fmpr_open(this, filename, oflags, prot));
        return m_is_open;
    }
    void close() noexcept {
        if (!m_is_open) return;
        jw_fmpr_close(this);
        m_is_open = false;
    }
    FileMapper() noexcept : jw_file_mapper_t{JW_INVAL_FILENO, NULL, 0UL} {}
    FileMapper(
        const char         *filename,
        int                 oflags,
        int                 prot
    ) noexcept : jw_file_mapper_t{JW_INVAL_FILENO, NULL, 0UL} {
        this->open(filename, oflags, prot);
    }
    ~FileMapper() noexcept { this->close(); }
    JW_DISABLE_COPY_AND_ASSIGN(FileMapper)

    FileMapper(FileMapper &&other_rr) noexcept :
        jw_file_mapper_t{ other_rr.mf_fd, other_rr.mf_addr, other_rr.mf_size },
        m_is_open(other_rr.m_is_open)
    {
        other_rr.mf_fd      = JW_INVAL_FILENO;
        other_rr.mf_addr    = NULL;
        other_rr.mf_size    = 0UL;
        other_rr.m_is_open  = false;
    }

    FileMapper &operator=(FileMapper &&other_rr) = delete;

    bool is_open() const noexcept { return m_is_open; }
    fileno_t fileno() const noexcept { return this->mf_fd; }
    void *addr() noexcept { return this->mf_addr; }
    const void *addr() const noexcept { return this->mf_addr; }
    size_t size() noexcept { return this->mf_size; }
};

}