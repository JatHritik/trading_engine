#ifndef LOCKFREE_QUEUE_H
#define LOCKFREE_QUEUE_H

#include <atomic>
#include <vector>

template<typename T, size_t SIZE = 1024>
class LockFreeQueue
{
private:

    std::vector<T> buffer;

    std::atomic<size_t> head;
    std::atomic<size_t> tail;

public:

    LockFreeQueue()
    {
        buffer.resize(SIZE);
        head.store(0);
        tail.store(0);
    }

    bool push(const T& item)
    {
        size_t currentTail = tail.load(std::memory_order_relaxed);
        size_t nextTail = (currentTail + 1) % SIZE;

        if(nextTail == head.load(std::memory_order_acquire))
            return false; // queue full

        buffer[currentTail] = item;

        tail.store(nextTail,std::memory_order_release);

        return true;
    }

    bool pop(T& item)
    {
        size_t currentHead = head.load(std::memory_order_relaxed);

        if(currentHead == tail.load(std::memory_order_acquire))
            return false; // empty

        item = buffer[currentHead];

        head.store((currentHead+1)%SIZE,std::memory_order_release);

        return true;
    }

    bool empty()
    {
        return head.load() == tail.load();
    }
};

#endif