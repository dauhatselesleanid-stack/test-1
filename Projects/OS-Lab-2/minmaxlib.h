#ifndef MINMAXLIB_H
#define MINMAXLIB_H

#ifdef __cplusplus
extern "C" {
#endif

int FindMinMaxIndices(const int* array, unsigned int size,
                      unsigned int* minIndex, unsigned int* maxIndex,
                      unsigned int sleepMs);

typedef int (*FindMinMaxFunc)(const int*, unsigned int, unsigned int*,
                              unsigned int*, unsigned int);

#ifdef __cplusplus
}
#endif

#endif