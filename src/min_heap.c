#include <stddef.h>
#include "../include/min_heap.h"

MinHeap* heap_create(size_t capacity, size_t element_size, 
                    int (*compare)(const void*, const void*)) {
    MinHeap* heap = (MinHeap*) malloc(sizeof(MinHeap));
    heap->data = malloc(capacity * element_size);

    heap->element_size = element_size;
    heap->capacity = capacity;
    heap->size = 0;
    heap->compare = compare;

    return heap;
}

void heap_destroy(MinHeap* heap) {
    if (heap) {
        free(heap->data);
        free(heap);
    }
}

int heap_insert(MinHeap* heap, const void* element) {
    if (heap->capacity == heap->size) {
        void* tempData = realloc(heap->data, heap->capacity * 2 * heap->element_size); //to preserve the old data when memory cannot allocated
        if (!tempData) return 0;

        heap->data = tempData;
        heap->capacity = 2 * heap->capacity;
    }

    void* heapEnd = (char*)(heap->data) + heap->element_size * heap->size;
    //void* memcpy(void* destination, const void* source, size_t num);
    memcpy(heapEnd, element, heap->element_size);
    heap->size++;

    size_t index = heap->size - 1;
    while (index > 0) {
        size_t parentIndex = (index - 1) / 2;

        void* parent = (char*)heap->data + parentIndex * heap->element_size;
        void* current = (char*)heap->data + index * heap->element_size;

        //int (*compare)(const void*, const void*);  // Returns negative if first arg is smaller
        if (heap->compare(current, parent) < 0) {
            void* temp = malloc(heap->element_size);
            if (!temp) return 0;

            memcpy (temp, parent, heap->element_size);
            memcpy (parent, current, heap->element_size);
            memcpy (current, temp, heap->element_size);

            free(temp);
            index = parentIndex;
        } else break;
    }

    return 1;
}

int heap_extract_min(MinHeap* heap, void* result) {
    if (heap->size == 0) return 0;

    //void* memcpy(void* destination, const void* source, size_t num);
    memcpy(result, heap->data, heap->element_size);
    memcpy(heap->data, (char*)heap->data + (heap->size - 1) * heap->element_size, heap->element_size);
    heap->size--;

    size_t index = 0;
    while (index < heap->size) {
        size_t left = 2 * index + 1;
        size_t right = 2 * index + 2;
        size_t smallest = index;

        //int (*compare)(const void*, const void*);  // Returns negative if first arg is smaller
        if (left < heap->size && 
            heap->compare((char*)heap->data + heap->element_size * left, (char*)heap->data + heap->element_size * smallest) < 0) 
            smallest = left;
        if (right < heap->size &&
            heap->compare((char*)heap->data + heap->element_size * right, (char*)heap->data + heap->element_size * smallest) < 0)
            smallest = right;

        if (smallest != index) {
            void* temp = malloc(heap->element_size);
            if (!temp) return 0;

            memcpy (temp, (char*)heap->data + heap->element_size * smallest, heap->element_size);
            memcpy ((char*)heap->data + heap->element_size * smallest, (char*)heap->data + heap->element_size * index, heap->element_size);
            memcpy ((char*)heap->data + heap->element_size * index, temp, heap->element_size);

            free(temp);
            index = smallest;
        } else break;
    }

    return 1;
}

int heap_peek(const MinHeap* heap, void* result) {
    if (heap->size == 0) return 0;

    //void* memcpy(void* destination, const void* source, size_t num);
    memcpy(result, heap->data, heap->element_size);
    return 1;
}

size_t heap_size(const MinHeap* heap) {
    return heap->size;
}

int heap_merge(MinHeap* heap1, const MinHeap* heap2) {
    if (heap1->element_size != heap2->element_size || heap1->compare != heap2->compare) return 0;

    if (heap1->size < heap1->size + heap2->size) {
        void* tempData = realloc(heap1->data, (heap1->size + heap2->size) * heap2->element_size);
        if (!tempData) return 0;

        heap1->data = tempData;
        heap1->capacity = heap1->size + heap2->size;
    }

    memcpy((char*) heap1->data + heap1->size * heap1->element_size, heap2->data, heap2->size * heap1->element_size);
    heap1->size += heap2->size;

    for (int i = (heap1->size - 1 ) / 2; i >= 0; i--) {
        size_t index = i;
        while (index < heap1->size) {
            size_t left = 2 * index + 1;
            size_t right = 2 * index + 2;
            size_t smallest = index;

            if (left < heap1->size &&
                heap1->compare((char*)heap1->data + left * heap1->element_size, (char*)heap1->data + smallest * heap1->element_size) < 0)
                smallest = left;

            if (right < heap1->size &&
                heap1->compare((char*)heap1->data + right * heap1->element_size, (char*)heap1->data + smallest * heap1->element_size) < 0) 
                smallest = right;

            if (smallest != index) {
                void* temp = malloc(heap1->element_size);
                if (!temp) return 0;

                memcpy(temp, (char*)heap1->data + smallest * heap1->element_size, heap1->element_size);
                memcpy((char*)heap1->data + smallest * heap1->element_size, 
                       (char*)heap1->data + index * heap1->element_size, heap1->element_size);
                memcpy((char*)heap1->data + index * heap1->element_size, temp, heap1->element_size);

                free(temp);
                index = smallest;
            } else 
                break;
        }
    }
    return 1;
}
