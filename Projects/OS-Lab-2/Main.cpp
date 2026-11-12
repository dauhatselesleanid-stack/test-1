#include <iostream>
#include <iomanip>
#include <vector>
#include <pthread.h>
#include <unistd.h>
#include <dlfcn.h>

#include "minmaxlib.h"

using namespace std;

typedef pthread_t ThreadHandle;

const unsigned int INFINITE = 0xFFFFFFFFu;

void Sleep(unsigned int milliseconds) {
    usleep(milliseconds * 1000);
}

void WaitForSingleObject(ThreadHandle handle, unsigned int) {
    pthread_join(handle, nullptr);
}

static vector<int> g_array;
static double g_average = 0.0;
static size_t g_minIndex = 0;
static size_t g_maxIndex = 0;

void* MinMaxThread(void*) {
    void* library = dlopen("./libminmax.dylib", RTLD_LAZY);
    if (library == nullptr) {
        cerr << "Ошибка загрузки библиотеки: " << dlerror() << "\n";
        return nullptr;
    }

    FindMinMaxFunc findMinMax =
        reinterpret_cast<FindMinMaxFunc>(dlsym(library, "FindMinMaxIndices"));
    if (findMinMax == nullptr) {
        cerr << "Ошибка поиска функции: " << dlerror() << "\n";
        dlclose(library);
        return nullptr;
    }

    unsigned int minIndex = 0;
    unsigned int maxIndex = 0;
    int result = findMinMax(g_array.data(), static_cast<unsigned int>(g_array.size()), &minIndex, &maxIndex, 7);

    dlclose(library);

    if (result != 0) {
        cerr << "Ошибка: функция поиска минимума и максимума завершилась неудачно.\n";
        return nullptr;
    }

    g_minIndex = minIndex;
    g_maxIndex = maxIndex;

    cout << "Минимальный элемент: " << g_array[g_minIndex] << "\n";
    cout << "Максимальный элемент: " << g_array[g_maxIndex] << "\n";
    return nullptr;
}

void* AverageThread(void*) {
    long long sum = 0;

    for (size_t i = 0; i < g_array.size(); ++i) {
        sum += g_array[i];
        Sleep(12);
    }

    g_average = static_cast<double>(sum) / static_cast<double>(g_array.size());

    cout << "Среднее арифметическое: " << fixed << setprecision(3) << g_average << "\n";
    return nullptr;
}

int main() {
    int size = 0;

    cout << "Введите размер массива: ";
    if (!(cin >> size) || size <= 0) {
        cerr << "Ошибка: размер массива должен быть положительным.\n";
        return 1;
    }

    g_array.resize(static_cast<size_t>(size));
    cout << "Введите элементы массива: ";
    for (size_t i = 0; i < g_array.size(); ++i) {
        cin >> g_array[i];
    }

    ThreadHandle minMaxHandle;
    ThreadHandle averageHandle;

    if (pthread_create(&minMaxHandle, nullptr, MinMaxThread, nullptr) != 0) {
        cerr << "Ошибка: не удалось создать поток min_max.\n";
        return 1;
    }
    if (pthread_create(&averageHandle, nullptr, AverageThread, nullptr) != 0) {
        cerr << "Ошибка: не удалось создать поток average.\n";
        return 1;
    }

    WaitForSingleObject(minMaxHandle, INFINITE);
    WaitForSingleObject(averageHandle, INFINITE);

    int averageValue = static_cast<int>(g_average);
    g_array[g_minIndex] = averageValue;
    if (g_maxIndex != g_minIndex) {
        g_array[g_maxIndex] = averageValue;
    }

    cout << "Массив после замены минимального и максимального элементов: ";
    for (int value : g_array) {
        cout << value << " ";
    }
    cout << "\n";

    return 0;
}