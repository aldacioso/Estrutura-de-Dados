#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define ARRAYCAPACITY 10

typedef struct
{
    int *data;
    size_t capacity;
    size_t length;
} array_t;

array_t *array_create(size_t capacity)
{
    if (capacity == 0)
    {
        capacity = ARRAYCAPACITY;
    }

    int *new_capacity = calloc(capacity, sizeof(int));
    if (new_capacity == NULL)
    {
        perror("ARRAY DINAMIC ERROR");
        exit(EXIT_FAILURE);
    }

    array_t *new_data = malloc(sizeof(array_t));
    if (new_data == NULL)
    {
        perror("ARRAY DINAMIC ERROR");
        exit(EXIT_FAILURE);
    }

    new_data->data = new_capacity;
    new_data->capacity = capacity;
    new_data->length = 0;
}

size_t array_length(array_t *self)
{

    return self->length;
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

int array_at(array_t *self, size_t index)
{

    if (index >= self->length)
    {
        perror("ERROR INDEX NOT ARRAY");
        exit(EXIT_FAILURE);
    }

    return self->data[index];
}

void array_realloc(array_t *self)
{

    size_t new_capacity = self->capacity * 2;

    int *new_data = realloc(self->data, new_capacity * sizeof(int));
    if (new_data == NULL)
    {
        perror("FAILURE ARRAY REALLOC");
        exit(EXIT_FAILURE);
    }
    self->data = new_data;
    self->capacity = new_capacity;
}

void array_push(array_t *self, int item)
{

    if (self->capacity == self->length)
    {
        array_realloc(self);
    }

    self->data[self->length] = item;
    self->length++;
}

void array_insert(array_t *self, int item, size_t index)
{

    if (index >= self->length)
    {
        array_push(self, item);
        return;
    }

    if (self->capacity == self->length)
    {
        array_realloc(self);
    }

    for (int i = self->length; i > index; i--)
    {
        self->data[i] = self->data[i - 1];
    }
    self->data[index] = item;
    self->length++;
}

void array_remove_at(array_t *self, size_t index)
{

    if (index > self->length)
    {
        perror("ERROR INDEX NOT ARRAY");
        exit(EXIT_FAILURE);
    }

    for (size_t i = index; i < self->length; i++)
    {
        self->data[i] = self->data[i + 1];
    }
    self->length--;
}

int array_find(array_t *self, int item)
{

    for (int i = 0; i < self->length; i++)
    {
        if (self->data[i] == item)
        {
            return i;
        }
    }
    perror("ITEM NOT ARRAY");
    return 0;
}

array_t *array_clone(array_t *self)
{

    array_t *new_array = array_create(self->capacity);

    for (int i = 0; i < self->length; i++)
    {
        new_array->data[i] = self->data[i];
    }

    new_array->length = self->length;
    return new_array;
}

void array_print(array_t *self)
{

    printf("\n\t Length: %zu \n\t Capacity: %zu\n \t Dados: [", self->length, self->capacity);

    for (int i = 0; i < self->length; i++)
    {
        printf(" %d", self->data[i]);

        if (i < self->length - 1)
        {
            printf(",");
        }
    }
    printf(" ]");
}

void array_print_reverse(array_t *self)
{

    printf("\n\t Length: %zu \n\t Capacity: %zu\n \t Dados: [", self->length, self->capacity);

    for (int i = self->length - 1; i >= 0; i--)
    {
        printf(" %d", self->data[i]);

        if (i < self->length - 1)
            ;
        {
            printf(",");
        }
    }
    printf(" ]");
}