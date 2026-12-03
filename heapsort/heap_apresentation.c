#include "arraydinamico.h"
#include <time.h>

void heapsort(array_t *self, int *value)
{
    int heapSize = self->length; // variável para contar tamanho do heap
    int buildIndex = heapSize / 2;
    int parentIndex, childIndex, valueToPlace;

    while (true)
    {
        if (buildIndex > 0)
        {
            buildIndex--;
            valueToPlace = self->data[buildIndex];
        }
        else
        {
            heapSize--;
            if (heapSize <= 0) // verifica se ainda tem números a ordenar no vetor
                return;
            valueToPlace = self->data[heapSize];
            self->data[heapSize] = self->data[0];
            (*value)++;
        }

        parentIndex = buildIndex; // fase 1: nó atual; fase 2: sempre a raiz (0)
        childIndex = buildIndex * 2 + 1;

        while (childIndex < heapSize)
        {
            if ((childIndex + 1 < heapSize) && (self->data[childIndex + 1] > self->data[childIndex]))
                childIndex++;

            if (self->data[childIndex] > valueToPlace)
            {
                self->data[parentIndex] = self->data[childIndex];
                parentIndex = childIndex;
                childIndex = parentIndex * 2 + 1;
                (*value)++;
            }
            else
            {
                break;
            }
        }
        self->data[parentIndex] = valueToPlace;
        (*value)++;
    }
}

bool isSorted(array_t *self)
{
    for (int i = 1; i < self->length; i++)
        if (self->data[i - 1] > self->data[i])
            return false;
    return true;
}

int main(void)
{
    srand(0);

    array_t *vetor;
    vetor = array_create(ARRAYCAPACITY);

    int vetor_teste;

    printf("\n\nDigite o número de valores no vetor: ");
    scanf("%d", &vetor_teste);

    for (int i = 0; i < vetor_teste; i++)
    {
        int valor = rand() % 100;
        array_push(vetor, valor);
    }

    int value = 0;

    printf("\n\nVetor antes da ordenação: \n");
    array_print(vetor);
    heapsort(vetor, &value);
    printf("\n\nVetor depois da ordenação: \n");
    array_print(vetor);
    printf("\n\nArray em ordem decrescente: ");
    array_print_reverse(vetor);
    printf("\n\nEstá ordenado? %s\n", isSorted(vetor) ? "SIM" : "NÃO");

    printf("\n\nMOVIMENTAÇÕES:\t%d", value);

    puts("");

    return 0;
}