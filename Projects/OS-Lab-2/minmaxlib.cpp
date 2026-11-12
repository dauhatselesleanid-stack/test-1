#include "minmaxlib.h"

#include <unistd.h>

int FindMinMaxIndices(const int* array, unsigned int size,
                      unsigned int* minIndex, unsigned int* maxIndex,
                      unsigned int sleepMs) {
    if (array == nullptr || minIndex == nullptr || maxIndex == nullptr || size == 0) {
        return -1;
    }

    unsigned int minPos = 0;
    unsigned int maxPos = 0;

    for (unsigned int i = 1; i < size; ++i) {
        if (array[i] < array[minPos]) {
            minPos = i;
        }
        usleep(sleepMs * 1000);

        if (array[i] > array[maxPos]) {
            maxPos = i;
        }
        usleep(sleepMs * 1000);
    }

    *minIndex = minPos;
    *maxIndex = maxPos;
    return 0;
}