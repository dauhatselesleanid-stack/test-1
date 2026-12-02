#pragma once
#include <atomic>
#include <mutex>
#include "sync.h"

using namespace std;

struct MarkerShared {
    int* arr;
    int size;
    mutex cs;
    Event start;

    MarkerShared(int* a, int n)
        : arr(a), size(n), start(false) {}
};

struct MarkerCtx {
    int id;
    Event blocked;
    Event resume;
    atomic<bool> terminate;

    explicit MarkerCtx(int n)
        : id(n), blocked(false), resume(true), terminate(false) {}
};

void markerThread(MarkerShared& shared, MarkerCtx& ctx);