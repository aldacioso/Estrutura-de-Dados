#include "heapsort.h"

static void swap_value(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
    trocas++;
}

static void heapify(int *data, size_t heap_size, size_t node_index)
{
    while (true)
    {

        size_t father = node_index;
        size_t left_child = 2 * node_index + 1;
        size_t right_child = 2 * node_index + 2;

        if (left_child < heap_size && data[left_child] > data[father])
        {
            father = left_child;
        }

        if (right_child < heap_size && data[right_child] > data[father])
        {
            father = right_child;
        }

        if (father == node_index)
        {
            break;
        }

        swap_value(&data[node_index], &data[father]);
        node_index = father;
    }
}

void heapsort(array_t *array)
{
    if (array == NULL || array->data == NULL || array->size < 2)
    {
        return;
    }

    for (size_t node_base = array->size / 2; node_base > 0; node_base--)
    {
        size_t node_index = node_base - 1;
        heapify(array->data, array->size, node_index);
    }
    for (size_t last_node_index = array->size - 1; last_node_index > 0; last_node_index--)
    {
        swap_value(&array->data[0], &array->data[last_node_index]);
        heapify(array->data, last_node_index, 0);
    }
}

int main()
{

    array_t *vetor;
    vetor = array_create(ARRAY_INITIAL_CAPACITY);

    for (int i = 0; i < 5; i++)
    {
        int valor = rand() % 5;
        array_push(vetor, valor);
    }
    trocas = 0;
    printf("Antes: ");
    array_print(vetor);

    heapsort(vetor);

    printf("Depois: ");
    array_print(vetor);
    printf("Total de trocas: %zu\n", trocas);
    return 0;
}