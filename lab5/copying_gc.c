#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

enum { ROOT_COUNT = 4, REF_COUNT = 2, SPACE_CAPACITY = 4 };

typedef struct Object Object;

struct Object {
    char name;
    Object *refs[REF_COUNT];
    Object *forward;
};

typedef struct {
    Object spaces[2][SPACE_CAPACITY];
    Object *roots[ROOT_COUNT];
    size_t active;
    size_t used;
} Heap;

typedef struct {
    Object *to_space;
    size_t scan;
    size_t free_index;
} CopyState;

static void check(bool condition, const char *message)
{
    if (!condition) {
        fprintf(stderr, "Test failed: %s\n", message);
        exit(EXIT_FAILURE);
    }
}

static Object *copy(CopyState *state, Object *source)
{
    if (source == NULL) {
        return NULL;
    }
    if (source->forward != NULL) {
        return source->forward;
    }
    if (state->free_index == SPACE_CAPACITY) {
        fputs("Out of memory: live objects exceed to-space capacity\n", stderr);
        exit(EXIT_FAILURE);
    }

    Object *destination = &state->to_space[state->free_index++];
    *destination = *source;
    destination->forward = NULL;
    source->forward = destination;
    return destination;
}

static void collect(Heap *heap)
{
    size_t to_index = 1 - heap->active;
    CopyState state = { .to_space = heap->spaces[to_index] };

    for (size_t i = 0; i < ROOT_COUNT; ++i) {
        heap->roots[i] = copy(&state, heap->roots[i]);
    }

    while (state.scan < state.free_index) {
        Object *object = &state.to_space[state.scan++];
        for (size_t i = 0; i < REF_COUNT; ++i) {
            object->refs[i] = copy(&state, object->refs[i]);
        }
    }

    heap->active = to_index;
    heap->used = state.free_index;
}

static Object *allocate(Heap *heap, char name)
{
    if (heap->used == SPACE_CAPACITY) {
        collect(heap);
        if (heap->used == SPACE_CAPACITY) {
            return NULL;
        }
    }

    Object *object = &heap->spaces[heap->active][heap->used++];
    *object = (Object){ .name = name };
    return object;
}

static Object *allocate_for_test(Heap *heap, char name)
{
    Object *object = allocate(heap, name);
    check(object != NULL, "test object fits in the heap");
    return object;
}

static bool in_active_space(const Heap *heap, const Object *reference)
{
    for (size_t i = 0; i < heap->used; ++i) {
        if (reference == &heap->spaces[heap->active][i]) {
            return true;
        }
    }

    return reference == NULL;
}

static void check_references(const Heap *heap)
{
    for (size_t i = 0; i < ROOT_COUNT; ++i) {
        check(in_active_space(heap, heap->roots[i]), "root points into the active space");
    }
    for (size_t i = 0; i < heap->used; ++i) {
        const Object *object = &heap->spaces[heap->active][i];
        for (size_t j = 0; j < REF_COUNT; ++j) {
            check(in_active_space(heap, object->refs[j]), "field points into the active space");
        }
    }
}

int main(void)
{
    Heap heap = {0};
    Object *a = allocate_for_test(&heap, 'A');
    Object *b = allocate_for_test(&heap, 'B');
    Object *x = allocate_for_test(&heap, 'X');
    Object *y = allocate_for_test(&heap, 'Y');

    heap.roots[0] = a;
    heap.roots[1] = a;
    a->refs[0] = b;
    a->refs[1] = b;
    b->refs[0] = a;
    x->refs[0] = y;
    y->refs[0] = x;

    collect(&heap);
    check(heap.used == 2, "only A and B survived");
    check_references(&heap);

    Object *new_a = heap.roots[0];
    Object *new_b = new_a->refs[0];
    check(new_a != a && new_b != b, "both objects moved to the other space");
    check(new_a->name == 'A' && new_b->name == 'B', "both objects kept their data");
    check(heap.roots[1] == new_a && new_a->refs[1] == new_b, "shared references stay shared");
    check(new_b->refs[0] == new_a && new_b->refs[1] == NULL, "cycle and null field survive");
    printf("Copying GC: moved %zu objects and preserved the cycle.\n", heap.used);

    heap.roots[2] = allocate_for_test(&heap, 'C');
    heap.roots[3] = allocate_for_test(&heap, 'D');
    check(allocate(&heap, 'E') == NULL, "full live heap rejects a new allocation");
    check(heap.used == SPACE_CAPACITY, "full heap preserved all live objects");
    check_references(&heap);
    puts("Expected out-of-memory result when all four slots are live.");

    heap.roots[3] = NULL;
    heap.roots[3] = allocate_for_test(&heap, 'E');
    check(heap.roots[3]->name == 'E', "a slot can be reused after dropping a root");
    check_references(&heap);
    puts("Allocation succeeded after dropping one root.");
    return EXIT_SUCCESS;
}
