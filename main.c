#include <stdio.h>
#include <stdlib.h>

#define da(T) \
    typedef struct {\
        T *items;\
        size_t count;\
        size_t capacity;\
    } da_##T;\
    da_##T

#define da_append(xs, x)\
    do {\
        if (xs.count >= xs.capacity) {\
            if (xs.capacity == 0) xs.capacity = 256;\
            else xs.capacity *= 2;\
            xs.items = realloc(xs.items, xs.capacity * sizeof(*xs.items));\
        }\
        xs.items[xs.count++] = x;\
    } while (0)

int main(void) {
    da(float) xs = {0};
    for (int x = 0; x<10; ++x) da_append(xs, (float)x * 1.1f);
    for (size_t i = 0; i < xs.count; ++i) printf("%f\n", xs.items[i]);
    return 0;
} 