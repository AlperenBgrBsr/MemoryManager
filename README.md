# Custom Memory Manager

A custom implementation of a memory allocator in C++ utilizing `mmap` for page requests. This project mimics the behavior of the standard `malloc` and `free` functions, managing memory via a doubly linked list with support for coalescing and block splitting.

## Features

- **Allocation Strategies:** Supports both `FIRST_FIT` (default) and `BEST_FIT` strategies.
- **Coalescing:** Automatically merges adjacent free blocks (both forward and backward) to prevent fragmentation.
- **Splitting:** Large blocks are split into requested size + remainder to minimize internal fragmentation.
- **Alignment:** Ensures all allocations are 8-byte aligned to satisfy hardware requirements.
- **Dynamic Heap Growth:** Requests new memory pages from the OS via `mmap` when the free list is exhausted.

## Limitations

- **Not Thread-Safe:** The allocator does not utilize mutexes or atomic operations. Concurrent calls to `alloc` or `dealloc` from multiple threads will cause data races and heap corruption.
- **Linear Allocation Complexity:** Both `FIRST_FIT` and `BEST_FIT` require traversing the linked list. As the number of free blocks grows, allocation time increases linearly ($O(N)$).
- **High Metadata Overhead:** Each allocation requires a `Block` header (approx. 32 bytes). For very small allocations (e.g., integers), the metadata size exceeds the payload size.
- **No Page Release:** While the allocator reuses freed memory, it does not currently `munmap` (return) empty pages back to the operating system until the program terminates.

## Files

- `MemoryManager.hpp`: Class declaration and `Block` structure.
- `MemoryManager.cpp`: Implementation of `alloc`, `dealloc`, `split`, and `merge` logic.
- `main.cpp`: Test suite verifying alignment, coalescing, best-fit and stress handling.

## Build & Run

1.  **Clone the repository:**
    ```bash
    git clone [https://github.com/AlperenBgrBsr/MemoryManager.git](https://github.com/AlperenBgrBsr/MemoryManager.git)
    cd MemoryManager
    ```

2.  **Compile:**
    ```bash
    make
    ```

3.  **Run:**
    ```bash
    ./main
    ```
## Author
Alperen Buğra Başar
Undergraduate Student, Computer Science & Mathematics
Bilkent University
