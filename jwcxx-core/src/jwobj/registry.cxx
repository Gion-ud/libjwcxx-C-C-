#include <jwobj/registry.hxx>
#include <jwcxx/hidx.hxx>
#include <jwcxx/buffer.hxx>
#include <pthread.h>
#include <jwfmt/logger.hxx>
#include <jwcxx/list.hxx>


namespace jwcxx {

struct _type_entry : type_info, jwcxx::hidx_slot_t, jwcxx::list_link {
    type_id_t   ti_id   = 0UL;
    uintptr_t   ti_ctx  = 0UL;
    char        ti_name[];

    _type_entry(
        const char *name,
        size_t      name_len,
        type_id_t   id,
        uintptr_t   ctx
    ) noexcept :
        type_info(),
        jwcxx::hidx_slot_t(),
        jwcxx::list_link(),
        ti_id(id),
        ti_ctx(ctx)
    {
        memcpy(ti_name, name, name_len);
        ti_name[name_len] = '\0';
    }

    ~_type_entry() noexcept = default;


    const _type_entry *prev() const noexcept {
        return static_cast<const _type_entry*>(
            static_cast<const _type_entry*>(this)->jwcxx::list_link::prev()
        );
    }

    const _type_entry *next() const noexcept {
        return static_cast<const _type_entry*>(
            static_cast<const _type_entry*>(this)->jwcxx::list_link::next()
        );
    }

    static _type_entry *create(
        const char *name,
        type_id_t   id,
        uintptr_t   ctx
    ) noexcept {
        size_t name_len = strlen(name);
        auto *mem = ::operator new(
            sizeof(_type_entry) + name_len + 1,
            std::nothrow
        );
        if (!mem) return nullptr;

        return ::new (mem) _type_entry(name, name_len, id, ctx);
    }

    void destroy() noexcept { ::delete(this); }
};

const char *type_info::name() const noexcept {
    return static_cast<const _type_entry*>(this)->ti_name;
}

type_id_t type_info::id() const noexcept {
    return static_cast<const _type_entry*>(this)->ti_id;
}

uint32_t type_info::hash() const noexcept {
    return static_cast<const _type_entry*>(this)->key_hash();
}

const type_info *type_info::prev() const noexcept {
    return static_cast<const _type_entry*>(this)->prev();
}

const type_info *type_info::next() const noexcept {
    return static_cast<const _type_entry*>(this)->next();
}


struct _registry_impl : type_registry {
    jwcxx::hash_index   m_hidx;
    jwcxx::list         m_list;
    pthread_mutex_t     m_mutex;
    bool                m_is_mutex_init = false;

    static _type_entry *_get_tent_from_slot(jwcxx::hidx_slot_t *slotp) noexcept {
        return (!slotp) ? nullptr : static_cast<_type_entry *>(slotp);
    }

    _type_entry *_lookup_type(type_id_t id) noexcept {
        auto *slotp = m_hidx.find(&id, sizeof(id));
        return _get_tent_from_slot(slotp);
    }

    struct lock_guard {
    private:
        _registry_impl *m_owner_p   = nullptr;
        bool            m_is_locked = false;
    public:
        lock_guard(_registry_impl *owner_p) noexcept : m_owner_p(owner_p) {
            int rc = pthread_mutex_lock(&m_owner_p->m_mutex);
            if (rc) {
                jw_log_err("pthread_mutex_lock failed: %s", strerror(rc));
                return;
            }
            m_is_locked = true;
            return;
        }
        bool is_locked() const noexcept {
            return m_is_locked;
        }
        ~lock_guard() noexcept {
            if (!m_is_locked) return;
            int rc = pthread_mutex_unlock(&m_owner_p->m_mutex);
            if (rc)
                jw_log_err("pthread_mutex_unlock failed: %s", strerror(rc));
        }
        lock_guard(const lock_guard &) = delete;
        lock_guard &operator=(const lock_guard &) = delete;
    };

    _registry_impl() noexcept : m_hidx() {    
        errno = 0;
        if (!m_hidx.is_init()) {
            jw_log_err("jwkv::hash_index m_hidx() failed: %s", strerror(errno));
            return;
        }

        int rc = pthread_mutex_init(&m_mutex, nullptr);
        if (rc) {
            jw_log_err("pthread_mutex_init failed: %s", strerror(rc));
            return;
        }

        m_is_mutex_init = true;
    }
    ~_registry_impl() noexcept override {
        if (m_is_mutex_init)
            pthread_mutex_destroy(&m_mutex);

        if (m_hidx.is_init()) {
            for (auto &buc_ref : m_hidx) {
                jwcxx::hidx_slot_t *slotp = buc_ref.chain_head();
                while (slotp) {
                    auto *tentp = _get_tent_from_slot(slotp);
                    slotp = slotp->next();

                    tentp->destroy();
                }
            }
        }
    }
    JW_DISABLE_COPY_AND_ASSIGN(_registry_impl)

    bool is_init() const noexcept { return m_hidx.is_init() && m_is_mutex_init; }


    // int register_type(const char *name, type_id_t id) noexcept override
    const type_info *add_type(
        const char *name,
        type_id_t   id,
        uintptr_t   ctx
    ) noexcept override {
        lock_guard guard(this);
        if (!guard.is_locked()) return nullptr; // JWOBJREG_ELOCK

        auto *eslotp = m_hidx.find(&id, sizeof(id));
        if (eslotp)
            return _get_tent_from_slot(eslotp); // JWOBJREG_EEXIST

        auto *entp = _type_entry::create(name, id, ctx);
        if (!entp) return nullptr; // JWOBJREG_ENOMEM

        if (!m_hidx.insert(
            entp,
            &entp->ti_id,
            sizeof(&entp->ti_id)
        )) {
            entp->destroy();
            return nullptr; // JWOBJREG_ENOMEM
        }
        m_list.link_head(entp);

        return entp;
    }

    int del_type(uintptr_t id) noexcept override {
        lock_guard guard(this);
        if (!guard.is_locked()) return JWOBJREG_ELOCK;

        auto *tentp = this->_lookup_type(id);
        if (tentp) {
            m_hidx.erase(tentp);
            tentp->destroy();
            return JWOBJREG_OK;
        } else {
            return JWOBJREG_ENOENT;
        }
    }

    const type_info *lookup(uintptr_t id) noexcept override {
        lock_guard guard(this);
        if (!guard.is_locked()) return nullptr;

        return this->_lookup_type(id);
    }

    const type_info *list_head() noexcept override {
        lock_guard guard(this);
        if (!guard.is_locked()) return nullptr;

        return static_cast<_type_entry*>(&m_list);
    }
};

static _registry_impl g_reg = {};


JW_EXTERN_C JW_EXPORT type_registry *jwcxx_get_global_registry() JW_NOEXCEPT {
    JW_PANIC_IF(!g_reg.is_init());
    return &g_reg;
}

JW_EXTERN_C JW_EXPORT type_registry *jwcxx_type_registry_create() JW_NOEXCEPT {
    auto regp = ::new (std::nothrow) _registry_impl();
    if (!regp || !regp->is_init()) {
        ::delete regp;
        return nullptr;
    }
    return regp;
}

JW_EXTERN_C JW_EXPORT void jwcxx_type_registry_destroy(type_registry *tregp) JW_NOEXCEPT {
    JW_PANIC_IF(tregp == &g_reg);
    ::delete tregp;
}



}


