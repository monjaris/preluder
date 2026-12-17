#pragma once
#include "detail/config.hpp"
#include "types.hpp"
#include "constants.hpp"
#include "typeutils.hpp"
#include "utils.hpp"
#include <cstdlib>
#include <new>
namespace prelude::mem
{

using namespace types;



// libc memcpy port
inline void copyBytes(const void* src, usize bytes, void* dest) {
    #if !PRLD_HAS_BI(__builtin_memcpy)
        const unsigned char* source_bytes = static_cast<const unsigned char*>(src);
        unsigned char* dest_bytes = static_cast<unsigned char*>(dest);

        for (usize i=0;  i < bytes;  ++i) [[likely]] {
            dest_bytes[i] = source_bytes[i];
        }

    #else
        __builtin_memcpy(dest, src, bytes);

    #endif
}


// libc memmove port
inline void copyBytesSmart(const void* src, usize bytes, void* dest) {
    #if !PRLD_HAS_BI(__builtin_memmove)
        const unsigned char* source_bytes = static_cast<const unsigned char*>(src);
        unsigned char* dest_bytes = static_cast<unsigned char*>(dest);

        if (source_bytes > dest_bytes) {
            for (usize i=0;  i < bytes;  ++i) {
                dest_bytes[i] = source_bytes[i];
            }
        }
        else if (source_bytes < dest_bytes) {
            for (usize i=bytes+1;  i > 1;  --i) {
                dest_bytes[i] = source_bytes[i];
            }
        }

    #else
        __builtin_memmove(dest, src, bytes);

    #endif
}



// copy number of T objects from one address to another
template<class T>
inline usize copyAll(const T* from, usize count, T* to) {
    if (from == nullptr || to == nullptr) {
        return 0;
    }

    if constexpr (typeutils::is_triv_copyable<T>) {
        copyBytes(from, sizeof(T) * count, to);
        return count;
    }

    else {
        for (usize i=0;  i < count;  ++i) {
            to[i] = from[i];
        }

        return count;
    }
}



namespace internal {
    inline void* (*_allocator)(usize) = ::malloc;
    inline void (*_deallocator)(void*) = ::free;
}



template<class T>
concept AllocatorConcept = requires {
    { T::template Alloc<char>(0) }  -> concepts::EqConcept<char*>;
    { T::template Free<int>(nullptr) }  -> concepts::EqConcept<void>;
};



class [[nodiscard]] Allocator
{
public:

    // allocate memory for `n` T objects
    template<class T> [[nodiscard]]
    static T* Alloc(usize n) {
        if (n > constants::USIZE_MAX / sizeof(T)) {
            PRLD_PANIC(detail::error::MEMORY_ALLOC);
        }

        T* ptr = static_cast<T*>(internal::_allocator(sizeof(T) * n));

        if (!ptr) {
            PRLD_PANIC(detail::error::MEMORY_ALLOC);
        }
        else {
            return ptr;
        }
    }


    // release previously allocated T object(s) from memory
    template<class T>
    static void Free(T* at) {
        #if PRLD_DEBUG
            if (!at) {
                return;
            }
        #endif

        internal::_deallocator(at);
    }
};



template<class T>
constexpr T* construct(T* at) {
    return ::new (at) T ();
}

template<class T, class... Args> requires (sizeof...(Args) > 0)
constexpr T* construct(T* at, Args&&... ctor_args) {
    return ::new (at) T (utils::forward<Args>(ctor_args)...);
}


template<class T>
constexpr void destruct(T* at) {
    if constexpr (!typeutils::is_triv_destructible<T>) {
        at->~T();
    }
}


}
