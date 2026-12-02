#include "marker.h"
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <thread>

using namespace std;

void markerThread(MarkerShared& shared, MarkerCtx& ctx) {
    shared.start.wait();

    {
        lock_guard<mutex> lk(shared.cs);
        srand(static_cast<unsigned>(ctx.id));
    }

    int marked = 0;

    while (true) {
        unique_lock<std::mutex> lk(shared.cs);

        int index = rand() % shared.size;

        if (shared.arr[index] == 0) {
            this_thread::sleep_for(chrono::milliseconds(5));
            shared.arr[index] = ctx.id;
            ++marked;
            this_thread::sleep_for(chrono::milliseconds(5));
            continue;
        }

        cout << "Маркер №" << ctx.id
                  << ": Количество помеченных элемент = " << marked
                  << ", не смог пометить   = " << index << "\n";
        lk.unlock();

        ctx.blocked.set();
        ctx.resume.wait();

        if (ctx.terminate.load()) {
            lock_guard<mutex> lk2(shared.cs);
            for (int i = 0; i < shared.size; ++i) {
                if (shared.arr[i] == ctx.id) shared.arr[i] = 0;
            }
            return;
        }
    }
}