#include "MemoryManager.hpp"
#include <sys/mman.h>
#include <unistd.h>

MemoryManager::MemoryManager() : head(nullptr), tail(nullptr), mode(AllocationMode::FIRST_FIT) {}

MemoryManager::~MemoryManager() {

}

void MemoryManager::setMode(AllocationMode newMode) {
    this->mode = newMode;
}

size_t MemoryManager::align(size_t n) {
    return (n + 7) & ~7;
}

typename MemoryManager::Block* MemoryManager::request_space(size_t len) {
    size_t total_size = len + sizeof(Block);

    size_t page_size = 4096;
    if (total_size < page_size) {
        total_size = page_size;
    }

    Block* mem = (Block*) mmap(nullptr, total_size, PROT_READ|PROT_WRITE, MAP_ANONYMOUS|MAP_PRIVATE, -1, 0);
    
    if (mem == (Block*) MAP_FAILED) {
        return nullptr;
    }
    
    if (tail) {
        tail->next = mem;
        mem->prev = tail;
    }
    
    tail = mem;
    mem->size = total_size - sizeof(Block);
    mem->next = nullptr;
    mem->free = 1; 
    
    return mem;
}

void MemoryManager::merge(Block* current) {
    if (!current) return;
    
    while (current->next && current->next->free == 1) {
        Block* next_block = current->next;
        
        
        char* current_end = (char*)current + sizeof(Block) + current->size;
        if (current_end != (char*)next_block) {
            break;
        }

        Block* next_next = next_block->next;
        current->size += next_block->size + sizeof(Block);
        current->next = next_block->next;
        
        if (next_next) {
            next_next->prev = current;
        }
        else {
            tail = current;
        }
    }
}

void MemoryManager::split(Block* ptr, size_t new_size) {
    if (!ptr) return;
    size_t aligned_size = align(new_size);
    Block* ptr_next = ptr->next;
    
    
    size_t offset = sizeof(Block) + aligned_size;
    
    
    Block* new_free = (Block*)((char*)ptr + offset);
    new_free->prev = ptr;
    new_free->next = ptr_next;
    
    ptr->next = new_free;
    if (ptr_next) {
        ptr_next->prev = new_free;
    } else {
        tail = new_free;
    }
    
   
    new_free->size = ptr->size - offset;
    ptr->size = aligned_size;
    
    
    new_free->free = 1;
    
    merge(new_free);
}

void MemoryManager::dealloc(void* ptr) {
    if (!ptr) return;
    Block* block = (Block*)ptr - 1;
    block->free = 1;
    
    
    if (block->next && block->next->free == 1) {
        merge(block);
    }
    
   
    if (block->prev && block->prev->free == 1) {
        merge(block->prev);
    }
}

void* MemoryManager::alloc(size_t len) {
    len = align(len);
    
    if (!head) {
        Block* new_block = request_space(len);
        if (!new_block) return nullptr;
        head = new_block;
        
    }

    Block* candidate = nullptr;

    if (this->mode == AllocationMode::FIRST_FIT) {
       
        Block* current = head;
        while (current) {
            if (current->free == 1 && current->size >= len) {
                candidate = current;
                break; 
            }
            current = current->next;
        }
    } 
    else if (this->mode == AllocationMode::BEST_FIT) {

        Block* current = head;
        while (current) {
            if (current -> free == 1 && current->size >= len) {
                if (current -> size == len) {
                    candidate = current;
                    break;
                }
                if (!candidate) {
                    candidate = current;
                }
                else if (candidate && current -> size < candidate -> size) {
                    candidate = current;
                }
            }
            current = current -> next;
        }
    }

    
    if (candidate) {
        if (candidate->size >= len + sizeof(Block) + 8) { 
            split(candidate, len);
        }
        candidate->free = 0;
        return (void*)(candidate + 1);
    }
    
    
    Block* new_block = request_space(len);
    if (!new_block) return nullptr;
    
    if (new_block->size >= len + sizeof(Block) + 8) {
        split(new_block, len);
    }
    new_block->free = 0;
    return (void*)(new_block + 1);
}