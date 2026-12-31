#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

enum { ROOT_COUNT = 4, REF_COUNT = 2 };

typedef struct Object Object;

struct Object {
    char name;
    bool marked;
    Object *refs[REF_COUNT];
    Object *heap_next;
    Object *work_next;
};

static Object *heap;
static Object *roots[ROOT_COUNT];

static void check(bool condition, const char *message)
{
    if (!condition) {
        fprintf(stderr, "Test failed: %s\n", message);
        exit(EXIT_FAILURE);
    }
}

static Object *allocate(char name)
{
    Object *object = malloc(sizeof *object);
    if (object == NULL) {
        fputs("Out of memory while allocating an object\n", stderr);
        exit(EXIT_FAILURE);
    }

    *object = (Object){ .name = name, .heap_next = heap };
    heap = object;
    return object;
}

static void discover(Object **work, Object *object)
{
    if (object != NULL && !object->marked) {
        object->marked = true;
        object->work_next = *work;
        *work = object;
    }
}

static void mark(void)
{
    Object *work = NULL;

    for (size_t i = 0; i < ROOT_COUNT; ++i) {
        discover(&work, roots[i]);
    }

    while (work != NULL) {
        Object *object = work;
        work = object->work_next;
        object->work_next = NULL;

        for (size_t i = 0; i < REF_COUNT; ++i) {
            discover(&work, object->refs[i]);
        }
    }
}

static size_t sweep(void)
{
    size_t freed = 0;
    Object **link = &heap;

    while (*link != NULL) {
        Object *object = *link;
        if (object->marked) {
            object->marked = false;
            link = &object->heap_next;
        } else {
            *link = object->heap_next;
            free(object);
            ++freed;
        }
    }

    return freed;
}

static size_t collect(void)
{
    mark();
    return sweep();
}

static bool contains(const Object *reference)
{
    for (const Object *object = heap; object != NULL; object = object->heap_next) {
        if (object == reference) {
            return true;
        }
    }

    return reference == NULL;
}

int main(void)
{
    Object *a = allocate('A');
    Object *b = allocate('B');
    Object *x = allocate('X');
    Object *y = allocate('Y');

    roots[0] = a;
    a->refs[0] = b;
    b->refs[0] = a;
    x->refs[0] = y;
    y->refs[0] = x;

    size_t freed = collect();
    check(freed == 2 && contains(a) && contains(b), "only A and B survive");

    for (size_t i = 0; i < ROOT_COUNT; ++i) {
        check(contains(roots[i]), "root points into the live heap");
    }
    for (const Object *object = heap; object != NULL; object = object->heap_next) {
        check(!object->marked, "survivor mark was cleared");
        for (size_t i = 0; i < REF_COUNT; ++i) {
            check(contains(object->refs[i]), "survivor field points into the live heap");
        }
    }
    check(a->refs[0] == b && b->refs[0] == a, "live cycle is intact");
    printf("Mark-and-Sweep: freed %zu, kept A and B.\n", freed);

    roots[0] = NULL;
    freed = collect();
    check(freed == 2 && heap == NULL, "removing the root frees the cycle");
    check(collect() == 0, "collecting an empty heap frees zero objects");
    printf("After removing the root: freed %zu.\n", freed);
    return EXIT_SUCCESS;
}
