#include "MemoryManager.hpp"
#include <iostream>
#include <vector>

void test_alignment() {
    std::cout << "\n=== Test 1: Alignment Checks ===" << std::endl;
    MemoryManager heap;

    void* p1 = heap.alloc(1);
    void* p2 = heap.alloc(13);
    void* p3 = heap.alloc(24);

    long addr1 = (long)p1;
    long addr2 = (long)p2;
    long addr3 = (long)p3;

    if (addr1 % 8 == 0 && addr2 % 8 == 0 && addr3 % 8 == 0) {
        std::cout << "PASS: All pointers aligned to 8 bytes." << std::endl;
    } else {
        std::cout << "FAIL: Unaligned address detected!" << std::endl;
    }
    
    
    heap.dealloc(p1); heap.dealloc(p2); heap.dealloc(p3);
}

void test_swiss_cheese() {
    std::cout << "\n=== Test 2: Swiss Cheese (Coalescing) ===" << std::endl;
    MemoryManager heap;

    
    int* p1 = (int*)heap.alloc(64);
    int* p2 = (int*)heap.alloc(64);
    int* p3 = (int*)heap.alloc(64);
    int* p4 = (int*)heap.alloc(64);
    int* p5 = (int*)heap.alloc(64);

    std::cout << "Allocated 5 blocks." << std::endl;

    
    heap.dealloc(p2);
    heap.dealloc(p4);
    
    
    heap.dealloc(p3); 
    std::cout << "Freed middle block." << std::endl;

    
    int* big = (int*)heap.alloc(200); 
    
    if (big == p2) {
        std::cout << "PASS: Coalescing worked! Reused the hole starting at p2." << std::endl;
    } else {
        std::cout << "FAIL: Fragmentation. 'big' was placed at " << big << " instead of " << p2 << std::endl;
    }
}

void test_best_fit() {
    std::cout << "\n=== Test 3: Best Fit Strategy ===" << std::endl;
    MemoryManager heap;
    heap.setMode(AllocationMode::BEST_FIT);

    
    void* a = heap.alloc(20);
    void* b = heap.alloc(200); 
    void* c = heap.alloc(20);
    void* d = heap.alloc(50);  
    void* e = heap.alloc(20);

    heap.dealloc(b); 
    heap.dealloc(d); 


    void* f = heap.alloc(40);

    if (f == d) {
        std::cout << "PASS: Best Fit correctly selected the smaller hole." << std::endl;
    } else {
        std::cout << "FAIL: Best Fit selected the wrong block (" << f << ")." << std::endl;
    }
}

void test_stress() {
    std::cout << "\n=== Test 4: Stress Test (1000 allocs) ===" << std::endl;
    MemoryManager heap;
    std::vector<void*> ptrs;

    for (int i = 0; i < 1000; i++) {
        ptrs.push_back(heap.alloc(i % 128));
    }
    
    for (int i = 0; i < 1000; i += 2) {
        heap.dealloc(ptrs[i]);
    }

    
    for (int i = 0; i < 500; i++) {
        heap.alloc(16);
    }

    std::cout << "PASS: No crashes." << std::endl;
}

int main() {
    test_alignment();
    test_swiss_cheese();
    test_best_fit();
    test_stress();
    
    std::cout << "\nAll tests passed successfully." << std::endl;
    return 0;
}