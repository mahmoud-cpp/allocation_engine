#include <iostream>

#include <cstddef>

#include <Windows.h>

using namespace std;


void* my_malloc(size_t size);

void my_free(void* ptr);


struct blockHeader {

    size_t size;

    bool is_free;

    blockHeader* next;

};

blockHeader* head = nullptr;
blockHeader* tail = nullptr;

bool at_least_one_isfree = false;

int
main()
{

    /*int* a = (int*)my_malloc(sizeof(int));

    *a = 2025;

    cout << "a = " << *a << endl;

    cout << "   Success! Value: " << *a << " at address " << a << endl;

    my_free(a);

    int* b = (int*)my_malloc(sizeof(int));

    *b = 9999;

    cout << "b = " << b << endl;

    cout << "   Success! Value: " << *b << " at address " << b << endl;

    my_free(b);
    */

    cout << "========================================" << endl;
    cout << "    AllocEngine - Comprehensive Tests   " << endl;
    cout << "========================================" << endl;

    // ============================================
    // Test 1: Basic Allocation and Free
    // ============================================
    cout << "\n[Test 1] Basic Allocation and Free" << endl;
    cout << "------------------------------------" << endl;

    int* a = (int*)my_malloc(sizeof(int));
    if (a) {
        *a = 2025;
        cout << "   Allocated integer 'a'" << endl;
        cout << "    Value: " << *a << " | Address: " << a << endl;
        my_free(a);
        cout << "   Freed 'a'" << endl;
    }
    else {
        cout << "   Failed to allocate 'a'" << endl;
    }

    // ============================================
    // Test 2: Memory Reuse (Best-Fit)
    // ============================================
    cout << "\n[Test 2] Memory Reuse (Best-Fit)" << endl;
    cout << "------------------------------------" << endl;

    int* b = (int*)my_malloc(sizeof(int));
    if (b) {
        *b = 9999;
        cout << "   Allocated integer 'b'" << endl;
        cout << "    Value: " << *b << " | Address: " << b << endl;

        if (a == b) {
            cout << "    Memory was reused (same address)" << endl;
        }
        else {
            cout << "   Different address (new block created)" << endl;
        }
        my_free(b);
        cout << "   Freed 'b'" << endl;
    }

    // ============================================
    // Test 3: Multiple Allocations
    // ============================================
    cout << "\n[Test 3] Multiple Allocations" << endl;
    cout << "------------------------------------" << endl;

    int* ptr1 = (int*)my_malloc(sizeof(int));
    int* ptr2 = (int*)my_malloc(sizeof(int) * 10); // Array
    char* ptr3 = (char*)my_malloc(50);

    if (ptr1 && ptr2 && ptr3) {
        *ptr1 = 100;
        for (int i = 0; i < 10; i++) ptr2[i] = i;
        strcpy_s(ptr3, 50, "Hello AllocEngine!");

        cout << "   ptr1 (int): " << *ptr1 << " at " << ptr1 << endl;
        cout << "   ptr2 (array): [";
        for (int i = 0; i < 10; i++) cout << ptr2[i] << (i < 9 ? "," : "");
        cout << "] at " << ptr2 << endl;
        cout << "   ptr3 (string): \"" << ptr3 << "\" at " << &ptr3 << endl;
    }
    else {
        cout << "   One or more allocations failed" << endl;
    }

    // ============================================
    // Test 4: Best-Fit Algorithm Test
    // ============================================
    cout << "\n[Test 4] Best-Fit Algorithm" << endl;
    cout << "------------------------------------" << endl;

    // Allocate different sizes
    char* smalll = (char*)my_malloc(10);
    char* medium = (char*)my_malloc(50);
    char* large = (char*)my_malloc(100);

    cout << "   Allocated: small (10B) at " << (void*)smalll << endl;
    cout << "   Allocated: medium (50B) at " << (void*)medium << endl;
    cout << "   Allocated: large (100B) at " << (void*)large << endl;

    // Free middle one
    my_free(medium);
    cout << "   Freed: medium (50B)" << endl;

    // Allocate something that fits in medium
    char* bestfit = (char*)my_malloc(40);
    if (bestfit) {
        cout << "   Allocated: bestfit (40B) at " << (void*)bestfit << endl;
        if (bestfit == medium) {
            cout << "   BEST-FIT WORKS! Reused medium block" << endl;
        }
        else {
            cout << "   New block created (medium may not be best fit)" << endl;
        }
    }

    my_free(smalll);
    my_free(large);
    my_free(bestfit);

    // ============================================
    // Test 5: Fragmentation Test
    // ============================================
    cout << "\n[Test 5] Fragmentation Test" << endl;
    cout << "------------------------------------" << endl;

    // Create fragmented memory
    int* frag[5];
    for (int i = 0; i < 5; i++) {
        frag[i] = (int*)my_malloc(sizeof(int));
        if (frag[i]) *frag[i] = i * 100;
    }
    cout << "   Allocated 5 integer blocks" << endl;

    // Free alternating blocks (creates gaps)
    my_free(frag[1]);
    my_free(frag[3]);
    cout << "   Freed blocks 1 and 3 (created gaps)" << endl;

    // Try to fill gaps
    int* fill1 = (int*)my_malloc(sizeof(int));
    int* fill2 = (int*)my_malloc(sizeof(int));

    if (fill1 && fill2) {
        *fill1 = 111;
        *fill2 = 222;
        cout << "   Filled gaps with new allocations" << endl;
        cout << "    fill1: " << *fill1 << " at " << fill1 << endl;
        cout << "    fill2: " << *fill2 << " at " << fill2 << endl;

        // Check if gaps were reused
        if ((fill1 == frag[1] || fill1 == frag[3]) &&
            (fill2 == frag[1] || fill2 == frag[3])) {
            cout << "  Gaps were reused" << endl;
        }
    }

    // Cleanup
    my_free(frag[0]);
    my_free(frag[2]);
    my_free(frag[4]);
    my_free(fill1);
    my_free(fill2);

    // ============================================
    // Test 6: Large Allocation
    // ============================================
    cout << "\n[Test 6] Large Allocation" << endl;
    cout << "------------------------------------" << endl;

    int* bigArray = (int*)my_malloc(1000 * sizeof(int));
    if (bigArray) {
        // Fill with pattern
        for (int i = 0; i < 1000; i++) {
            bigArray[i] = i;
        }

        // Verify pattern
        bool correct = true;
        for (int i = 0; i < 1000; i++) {
            if (bigArray[i] != i) {
                correct = false;
                break;
            }
        }

        if (correct) {
            cout << "   Allocated and verified 1000-int array" << endl;
            cout << "    First: " << bigArray[0] << " | Last: " << bigArray[999] << endl;
        }
        else {
            cout << "  Data corruption detected!" << endl;
        }

        my_free(bigArray);
        cout << "  Freed large array" << endl;
    }
    else {
        cout << "  Failed to allocate large array" << endl;
    }

    // ============================================
    // Test 7: Stress Test
    // ============================================
    cout << "\n[Test 7] Stress Test (100 allocations)" << endl;
    cout << "------------------------------------" << endl;

    void* stress[100];
    int successCount = 0;

    // Allocate
    for (int i = 0; i < 100; i++) {
        stress[i] = my_malloc((i % 10 + 1) * sizeof(int));
        if (stress[i]) successCount++;
    }
    cout << "  Successfully allocated: " << successCount << "/100" << endl;

    // Free all
    for (int i = 0; i < 100; i++) {
        my_free(stress[i]);
    }
    cout << "   Freed all allocations" << endl;

    // Reallocate to test reuse
    int reuseCount = 0;
    for (int i = 0; i < 50; i++) {
        void* ptr = my_malloc(sizeof(int));
        if (ptr) reuseCount++;
        my_free(ptr);
    }
    cout << "   Reuse test: " << reuseCount << "/50 successful" << endl;

    // ============================================
    // Test 8: Edge Cases
    // ============================================
    cout << "\n[Test 8] Edge Cases" << endl;
    cout << "------------------------------------" << endl;

    // Free nullptr
    my_free(nullptr);
    cout << "   Freeing nullptr (no crash)" << endl;

    // Allocate 0 bytes
    void* zero = my_malloc(0);
    cout << "   Allocating 0 bytes: " << (zero ? "returned pointer" : "returned nullptr") << endl;
    if (zero) my_free(zero);

    // Allocate 1 byte
    char* oneByte = (char*)my_malloc(1);
    if (oneByte) {
        *oneByte = 'X';
        cout << "   Allocating 1 byte: value = '" << *oneByte << "'" << endl;
        my_free(oneByte);
    }

    // ============================================
    // Test 9: Double Free Test (Dangerous!)
    // ============================================
    cout << "\n[Test 9] Double Free Test" << endl;
    cout << "------------------------------------" << endl;

    int* doubleFree = (int*)my_malloc(sizeof(int));
    if (doubleFree) {
        *doubleFree = 555;
        cout << "   Allocated: " << *doubleFree << endl;
        my_free(doubleFree);
        cout << "   First free successful" << endl;
        my_free(doubleFree); // This is bad practice but testing robustness
        cout << "   Second free (no crash, but block marked free twice)" << endl;
    }

    // ============================================
    // Test 10: Mixed Size Allocations
    // ============================================
    cout << "\n[Test 10] Mixed Size Allocations" << endl;
    cout << "------------------------------------" << endl;

    struct TestStruct {
        int id;
        char name[20];
        double value;
    };

    TestStruct* obj1 = (TestStruct*)my_malloc(sizeof(TestStruct));
    int* num = (int*)my_malloc(sizeof(int));
    char* str = (char*)my_malloc(100);

    if (obj1 && num && str) {
        obj1->id = 1;
        strcpy_s(obj1->name, 20, "AllocEngine");
        obj1->value = 3.14159;

        *num = 42;
        strcpy_s(str, 100, "Mixed allocations work!");

        cout << "   Struct: {id:" << obj1->id << ", name:\"" << obj1->name
            << "\", value:" << obj1->value << "}" << endl;
        cout << "   Int: " << *num << endl;
        cout << "   String: \"" << str << "\"" << endl;

        my_free(obj1);
        my_free(num);
        my_free(str);
        cout << "   All freed" << endl;
    }

    // ============================================
    // Final Summary
    // ============================================
    cout << "\n========================================" << endl;
    cout << "    All Tests Complete!" << endl;
    cout << "========================================" << endl;
    cout << "\nAllocEngine Status:  OPERATIONAL" << endl;
    cout << "Features Tested:" << endl;
    cout << "   Basic allocation/free" << endl;
    cout << "   Best-fit algorithm" << endl;
    cout << "   Memory reuse" << endl;
    cout << "   Dynamic block creation" << endl;
    cout << "   Fragmentation handling" << endl;
    cout << "   Large allocations" << endl;
    cout << "   Stress testing" << endl;
    cout << "   Edge cases" << endl;
    cout << "========================================" << endl;

    return 0;

}


blockHeader* request_space_from_os(size_t size) {

    void* block = VirtualAlloc(NULL, size, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);

    if (block == nullptr)
        return nullptr;

    blockHeader* header = (blockHeader*)block;

    header->size = size - sizeof(blockHeader);

    header->is_free = true;

    header->next = nullptr;

    return header;

}

void* my_malloc(size_t size)
{

    if (head == nullptr)
    {

        head = request_space_from_os(size + sizeof(blockHeader));
        if (head == nullptr)
            return nullptr;

        head->is_free = false;

        tail = head;

        return (void*)(head + 1);

    }
    else if (at_least_one_isfree)
    {

        blockHeader* bestFit = nullptr;
        blockHeader* current = head;

        blockHeader* indicator = nullptr;

        int x = 0;


        while (current != nullptr) {

            if (current->is_free)
                x++;//to help determine what value will at least one will have 

            if (current->is_free && current->size >= size) {
 
                if (bestFit == nullptr || current->size < bestFit->size) {
                    bestFit = current;
                }

            }
            indicator = current;
            current = current->next;

        }

        if (bestFit != nullptr)
        {

            bestFit->is_free = false;

            if (x < 2)
                at_least_one_isfree = false;

            return (void*)(bestFit + 1);

        }

        if (x == 0 && indicator == tail)
            at_least_one_isfree = false;

    }

    blockHeader* newblock = request_space_from_os(size + sizeof(blockHeader));
    if (newblock == nullptr)
        return nullptr;

    newblock->is_free = false;

    tail->next = newblock;

    tail = newblock;


    
    return (void*)(newblock + 1);
}

void my_free(void* ptr)
{
    if (ptr == nullptr)
        return;

    blockHeader* header_to_free = (blockHeader*)ptr - 1;

    header_to_free->is_free = true;

    at_least_one_isfree = true;
}
