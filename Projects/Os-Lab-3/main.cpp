#include <algorithm>
#include <iostream>
#include <memory>
#include <thread>
#include <vector>
#include "marker.h"

using namespace std;

static void printArray(const int* arr, int n) {
    for (int i = 0; i < n; ++i) cout << arr[i] << ' ';
    cout << endl;
}

int main() {
    int n = 0;
    cout << "Размер массива: ";
    while (!(cin >> n) || n <= 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Введите положительное: ";
    }
    int* arr = new int[n];

    fill(arr, arr + n, 0);

    int k = 0;
    cout << "Количество маркеров: ";
    while (!(cin >> k) || k <= 0) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Введите положительное: ";
    }

    MarkerShared shared(arr, n);
    vector<std::unique_ptr<MarkerCtx>> ctxs;
    vector<std::thread> threads;

    for (int i = 1; i <= k; ++i) {
        ctxs.emplace_back(new MarkerCtx(i));
        threads.emplace_back(markerThread, ref(shared), ref(*ctxs.back()));
    }

    shared.start.set();

    vector<bool> active(k + 1, true);
    int activeCount = k;

    while (activeCount > 0) {
        for (int i = 1; i <= k; ++i)
            if (active[i]) ctxs[i - 1]->blocked.wait();

        cout << "Массив: ";
        printArray(arr, n);

        int id = 0;
        while (true) {
            cout << "Ноемр маркера для остановки: ";
            if (cin >> id && id >= 1 && id <= k && active[id]) break;
            if (cin.eof()) return 1;
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Таких нет\n";
        }

        ctxs[id - 1]->terminate = true;
        ctxs[id - 1]->resume.set();

        threads[id - 1].join();
        active[id] = false;
        --activeCount;

        cout << "Массив: ";
        printArray(arr, n);

        for (int i = 1; i <= k; ++i) {
            if (active[i]) {
                ctxs[i - 1]->blocked.reset();
                ctxs[i - 1]->resume.set();
            }
        }
    }

    delete[] arr;
    cout << "Все маркеры завершены" << "\n";
    return 0;
}