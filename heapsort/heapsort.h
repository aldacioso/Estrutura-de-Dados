#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

const size_t ARRAY_INITIAL_CAPACITY = 10;
size_t trocas;

typedef struct
{
    int *data;
    size_t size;
    size_t capacity;
} array_t;

void array_realloc(array_t *self);
array_t *array_create(size_t capacity);                                 // O(1) | l = list()
size_t array_length(array_t *self);                                     // O(1) | len(l)
size_t array_capacity(array_t *self);                                   // O(1)
void array_delete(array_t *self);                                       // O(1)
int array_at(array_t *self, size_t index);                              // O(1) | l[index]
void array_push(array_t *self, int item);                               // O(1) | l.append(item)
void array_insert(array_t *self, int item, size_t index);               // O(N) | l.insert(index, item)
void array_remove_at(array_t *self, size_t index);                      // O(N) | del l[1]
size_t array_remove(array_t *self, int item, bool all);                 // O(N) | l.remove(item)
size_t array_find(array_t *self, int item);                             // O(N) | l.index(item)
array_t *array_clone(array_t *self);                                    // O(N) | nl = l.copy()
bool array_equals(array_t *a, array_t *b);                              // O(N) | nl == l
void array_sort(array_t *self, int (*cmp)(const void *, const void *)); // | l.sort(reverse=True)
int array_binary_search(array_t *self, int key);
void array_print(array_t *self);

void array_realloc(array_t *self)
{
    size_t new_capacity = self->capacity * 2;
    int *new_data = realloc(self->data, new_capacity * sizeof(int));
    if (new_data == NULL)
    {
        perror("ArrayDynamic:MemoryAllocationError");
        exit(EXIT_FAILURE);
    }
    self->data = new_data;
    self->capacity = new_capacity;
}

array_t *array_create(size_t capacity)
{
    array_t *array = malloc(sizeof(array_t));
    if (!array)
    {
        return NULL;
    }
    array->data = malloc(ARRAY_INITIAL_CAPACITY * sizeof(int));
    if (!array->data)
    {
        free(array);
        return NULL;
    }
    array->size = 0;
    array->capacity = ARRAY_INITIAL_CAPACITY;
    return array;
}

size_t array_length(array_t *self)
{
    return self->size;
}

size_t array_capacity(array_t *self)
{
    return self->capacity;
}

void array_delete(array_t *self)
{
    free(self->data);
    free(self);
}

void array_push(array_t *self, int item)
{
    if (self->capacity == self->size)
    {
        array_realloc(self);
    }
    self->data[self->size] = item;
    self->size++;
}

int array_at(array_t *self, size_t index)
{
    if (index > self->size)
    {
        perror("ArrayDynamic: IndexOutOfBondsError");
        exit(EXIT_FAILURE);
    }
    return self->data[index];
}

void array_insert(array_t *self, int item, size_t index)
{
    if (index >= self->size)
    {
        array_push(self, item);
    }
    if (self->capacity = self->size)
    {
        array_realloc(self);
    }

    for (int i = self->size; i < index; i--)
    {
        self->data[i] = self->data[i - 1];
    }

    self->data[index] = item;
    self->size++;
}

void array_remove_at(array_t *self, size_t index)
{
    if (index > self->size)
    {
        perror("ArrayDynamic:IndexOutOfBoundsError");
        exit(EXIT_FAILURE);
    }
    for (size_t i = index; i < self->size; i++)
    {
        self->data[i] = self->data[i + 1];
    }
    self->size--;
}

size_t array_remove(array_t *self, int item, bool all)
{
    size_t number_of_elements_removed = 0;
    for (size_t i = 0; i < self->size; i++)
    {

        if (self->data[i] == item)
        {
            array_remove_at(self, i);
            number_of_elements_removed++;
            if (all = false)
            {
                return number_of_elements_removed;
            }
        }
    }

    return number_of_elements_removed;
}

size_t array_find(array_t *self, int item)
{
    for (size_t i = 0; i < self->size; i++)
    {
        if (self->data[i] == item)
        {
            return i;
        }
    }
    perror("ArrayDynamic:ValueError");
    return 0;
}

array_t *array_clone(array_t *self)
{
    array_t *new_array = array_create(self->capacity);
    for (size_t i = 0; i < self->size; i++)
    {
        new_array->data[i] = self->data[i];
    }
    new_array->size = self->size;
    return new_array;
}

bool array_equals(array_t *a, array_t *b)
{
    if (a->size != b->size)
    {
        return false;
    }
    for (size_t i = 0; i < a->size; i++)
    {
        if (a->data[i] != b->data[i])
        {
            return false;
        }
    }
    return true;
}

void array_print(array_t *self)
{
    printf("Array {\n\tlength: %zu,\n\tcapacity: %zu, \n\tdata: [\n\t\t", self->size, self->capacity);
    for (size_t i = 0; i < self->size; i++)
    {
        printf("%d", self->data[i]);
        if (i < self->size - 1)
        {
            printf(", ");
        }
    }
    printf("\n\t]\n}\n");
}
