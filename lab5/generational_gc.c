#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { YOUNG_CAP = 4, OLD_LIMIT = 2, OLD_CAP = OLD_LIMIT + YOUNG_CAP };
enum { ROOT_COUNT = 2, REF_COUNT = 2, PROMOTION_AGE = 2 };

typedef struct Object {
    struct Object *refs[REF_COUNT];
    struct Object *forward;
    struct Object *next;
    int age;
    char name;
    bool marked;
} Object;

static Object nursery[2][YOUNG_CAP];
static Object *roots[ROOT_COUNT];
static Object *old, *remembered[OLD_CAP], *promoted[YOUNG_CAP];
static int active, used, copied, old_count, remembered_count, promoted_count;

static bool is_old(const Object *object) {
    return object != NULL && object->age >= PROMOTION_AGE;
}

static void out_of_memory(void) {
    fputs("Out of memory\n", stderr);
    exit(EXIT_FAILURE);
}

static void write_barrier(Object *owner) {
    if (!is_old(owner)) return;

    for (int i = 0; i < remembered_count; ++i) {
        if (remembered[i] == owner) {
            remembered[i] = remembered[--remembered_count];
            break;
        }
    }
    for (int i = 0; i < REF_COUNT; ++i) {
        Object *child = owner->refs[i];
        if (child != NULL && !is_old(child)) {
            remembered[remembered_count++] = owner;
            break;
        }
    }
}

static void set_ref(Object *owner, int field, Object *target) {
    owner->refs[field] = target;
    write_barrier(owner);
}

static void mark_old(Object *object, Object **stack, int *count) {
    if (is_old(object) && !object->marked) {
        object->marked = true;
        stack[(*count)++] = object;
    }
}

static void major_gc(void) {
    Object *stack[OLD_CAP];
    int count = 0;
    for (int i = 0; i < ROOT_COUNT; ++i) {
        mark_old(roots[i], stack, &count);
    }
    for (int i = 0; i < used; ++i) {
        for (int j = 0; j < REF_COUNT; ++j) {
            mark_old(nursery[active][i].refs[j], stack, &count);
        }
    }
    while (count > 0) {
        Object *object = stack[--count];
        for (int i = 0; i < REF_COUNT; ++i) {
            mark_old(object->refs[i], stack, &count);
        }
    }

    remembered_count = 0;
    Object **link = &old;
    while (*link != NULL) {
        Object *object = *link;
        if (object->marked) {
            object->marked = false;
            write_barrier(object);
            link = &object->next;
        } else {
            *link = object->next;
            free(object);
            --old_count;
        }
    }
}

static Object *move_young(Object *source) {
    if (source == NULL || is_old(source)) return source;
    if (source->forward != NULL) return source->forward;

    Object copy = *source;
    copy.forward = NULL;
    ++copy.age;

    Object *destination;
    if (copy.age == PROMOTION_AGE) {
        destination = malloc(sizeof *destination);
        if (destination == NULL) out_of_memory();
        copy.next = old;
        old = destination;
        promoted[promoted_count++] = destination;
        ++old_count;
    } else {
        destination = &nursery[1 - active][copied++];
    }
    *destination = copy;
    source->forward = destination;
    return destination;
}

static void scan_fields(Object *object) {
    for (int i = 0; i < REF_COUNT; ++i) {
        object->refs[i] = move_young(object->refs[i]);
    }
    write_barrier(object);
}

static void minor_gc(void) {
    Object *previous[OLD_CAP];
    int previous_count = remembered_count;
    memcpy(previous, remembered, (size_t)previous_count * sizeof *previous);
    remembered_count = 0;
    copied = 0;
    promoted_count = 0;

    for (int i = 0; i < ROOT_COUNT; ++i) {
        roots[i] = move_young(roots[i]);
    }
    for (int i = 0; i < previous_count; ++i) {
        scan_fields(previous[i]);
    }

    int scan = 0, promotion_scan = 0;
    while (scan < copied || promotion_scan < promoted_count) {
        if (scan < copied) {
            scan_fields(&nursery[1 - active][scan++]);
        } else {
            scan_fields(promoted[promotion_scan++]);
        }
    }

    active = 1 - active;
    used = copied;
    if (old_count > OLD_LIMIT) major_gc();
    if (old_count > OLD_LIMIT) out_of_memory();
}

static Object *allocate(char name) {
    if (used == YOUNG_CAP) minor_gc();
    if (used == YOUNG_CAP) out_of_memory();

    Object *object = &nursery[active][used++];
    *object = (Object){ .name = name };
    return object;
}

int main(void) {
    roots[0] = allocate('P');
    minor_gc();
    Object *young = allocate('Y');
    set_ref(roots[0], 0, young);
    minor_gc();
    assert(is_old(roots[0]) && remembered_count == 1);
    assert(!is_old(roots[0]->refs[0]));

    for (int i = 0; i < 16; ++i) allocate('x');
    assert(is_old(roots[0]->refs[0]));
    puts("Minor GC: P and Y promoted, temporary objects collected.");

    young = allocate('Z');
    set_ref(roots[0], 1, young);
    set_ref(young, 0, roots[0]);
    assert(remembered_count == 1);
    minor_gc();
    roots[0] = roots[0]->refs[1];
    major_gc();
    assert(old_count == 2);

    set_ref(roots[0], 0, NULL);
    minor_gc();
    assert(old_count == 1 && is_old(roots[0]) && roots[0]->name == 'Z');
    assert(remembered_count == 0);
    puts("Major GC: reclaimed P and Y, kept Z.");

    roots[0] = NULL;
    major_gc();
    return EXIT_SUCCESS;
}
