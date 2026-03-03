#ifndef MEMORY_POOL_H
#define MEMORY_POOL_H

#include <vector>

template<typename T, size_t SIZE = 1000000>
class MemoryPool
{
private:

    std::vector<T> pool;
    size_t index = 0;

public:

    MemoryPool()
    {
        pool.resize(SIZE);
    }

    T* allocate()
    {
        if(index >= SIZE)
            return nullptr;

        return &pool[index++];
    }

    void reset()
    {
        index = 0;
    }
};

#endif