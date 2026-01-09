#ifndef MEMORY_MANAGER_H
#define MEMORY_MANAGER_H

#include <cstddef> 
enum class AllocationMode {
    FIRST_FIT,
    BEST_FIT
};

class MemoryManager {
public:
    
    MemoryManager();
    ~MemoryManager();

    void* alloc(size_t size);
    void  dealloc(void* ptr);
    void setMode(AllocationMode mode);

private:
    
    struct Block {
        Block* next;
        Block* prev;
        size_t size;
        int    free;
    };

    Block* head;
    Block* tail;
    AllocationMode mode;
    size_t align(size_t n);
    Block* request_space(size_t len);
    void   split(Block* ptr, size_t size);
    void   merge(Block* ptr);
};

#endif
