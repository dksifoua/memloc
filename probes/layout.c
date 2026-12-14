#include <stddef.h>
#include <stdio.h>

static void object_representation_layout_a();
static void object_representation_layout_b();

int main() {
    object_representation_layout_a();
    object_representation_layout_b();
}

void object_representation_layout_b() {
    typedef struct {
        int id;
        size_t size;
        char flag;
    } layout_b_t;

    constexpr size_t id_offset = offsetof(layout_b_t, id);
    constexpr size_t id_size = sizeof(((layout_b_t*)nullptr)->id);
    constexpr size_t id_alignment = alignof(typeof(((layout_b_t*)nullptr)->id));

    constexpr size_t size_offset = offsetof(layout_b_t, size);
    constexpr size_t size_size = sizeof(((layout_b_t*)nullptr)->size);
    constexpr size_t size_alignment = alignof(typeof(((layout_b_t*)nullptr)->size));

    constexpr size_t flag_offset = offsetof(layout_b_t, flag);
    constexpr size_t flag_size = sizeof(((layout_b_t*)nullptr)->flag);
    constexpr size_t flag_alignment = alignof(typeof(((layout_b_t*)nullptr)->flag));

    constexpr size_t size = sizeof(layout_b_t);
    constexpr size_t alignment = alignof(layout_b_t);
    constexpr size_t internal_padding = (size_offset - id_offset - id_size) + (
        flag_offset - size_offset - size_size);
    constexpr size_t tail_padding = (size - flag_offset - flag_size);
    constexpr double padding_pct = 100.0 * (internal_padding + tail_padding) / size;

    printf("type=layout_b_t size=%zu alignment=%zu internal=%zu tail=%zu padding=%.2f%%\n",
           size, alignment, internal_padding, tail_padding, padding_pct);
    printf("member=id offset=%zu size=%zu alignment=%zu\n", id_offset, id_size,
           id_alignment);
    printf("member=size offset=%zu size=%zu alignment=%zu\n", size_offset, size_size,
           size_alignment);
    printf("member=flag offset=%zu size=%zu alignment=%zu\n", flag_offset, flag_size,
           flag_alignment);
    printf("\n");
}

void object_representation_layout_a() {
    typedef struct {
        char flag;
        size_t size;
        int id;
    } t;

    constexpr size_t flag_offset = offsetof(t, flag);
    constexpr size_t flag_size = sizeof(((t*)nullptr)->flag);
    constexpr size_t flag_alignment = alignof(typeof(((t*)nullptr)->flag));

    constexpr size_t size_offset = offsetof(t, size);
    constexpr size_t size_size = sizeof(((t*)nullptr)->size);
    constexpr size_t size_alignment = alignof(typeof(((t*)nullptr)->size));

    constexpr size_t id_offset = offsetof(t, id);
    constexpr size_t id_size = sizeof(((t*)nullptr)->id);
    constexpr size_t id_alignment = alignof(typeof(((t*)nullptr)->id));

    constexpr size_t size = sizeof(t);
    constexpr size_t alignment = alignof(t);
    constexpr size_t internal_padding = (size_offset - flag_offset - flag_size) + (
        id_offset - size_offset - size_size);
    constexpr size_t tail_padding = (size - id_offset - id_size);
    constexpr double padding_pct = 100.0 * (internal_padding + tail_padding) / size;

    printf("type=layout_a_t size=%zu alignment=%zu internal=%zu tail=%zu padding=%.2f%%\n",
           size, alignment, internal_padding, tail_padding, padding_pct);
    printf("member=flag offset=%zu size=%zu alignment=%zu\n", flag_offset, flag_size,
           flag_alignment);
    printf("member=size offset=%zu size=%zu alignment=%zu\n", size_offset, size_size,
           size_alignment);
    printf("member=id offset=%zu size=%zu alignment=%zu\n", id_offset, id_size,
           id_alignment);
    printf("\n");
}
