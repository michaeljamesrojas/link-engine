#pragma once

#include <cstddef>

// Every component type has a unique compile-time ID — like an atomic number.
// The component doesn't know who reads this or why. It's an intrinsic
// characteristic of the type itself.
class ComponentTypeID {
public:
    template <typename T>
    static size_t Get()
    {
        static size_t id = s_NextID++;
        return id;
    }

    static size_t GetCount() { return s_NextID; }

private:
    static inline size_t s_NextID = 0;
};
