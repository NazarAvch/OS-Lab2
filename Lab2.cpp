#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <iostream>
#include <cmath>
#include <clocale>

struct ThreadData {
    int* arr;
    int n;
    int minVal;
    int maxVal;
    double avgVal;
};

DWORD WINAPI MinMaxThread(LPVOID lpParam) {
    ThreadData* data = static_cast<ThreadData*>(lpParam);
    int min = data->arr[0];
    int max = data->arr[0];
    for (int i = 1; i < data->n; i++) {
        if (data->arr[i] < min) {
            min = data->arr[i];
        }
        Sleep(7);
        if (data->arr[i] > max) {
            max = data->arr[i];
        }
        Sleep(7);
    }
    data->minVal = min;
    data->maxVal = max;
    std::cout << "Минимальный элемент: " << min << std::endl;
    std::cout << "Максимальный элемент: " << max << std::endl;
    return 0;
}

DWORD WINAPI AverageThread(LPVOID lpParam) {
    ThreadData* data = static_cast<ThreadData*>(lpParam);
    double sum = 0;
    for (int i = 0; i < data->n; i++) {
        sum += data->arr[i];
        Sleep(12);
    }
    data->avgVal = sum / data->n;
    std::cout << "Среднее арифметическое: " << data->avgVal << std::endl;
    return 0;
}

int main() {
    setlocale(LC_ALL, "Russian");
    
    int n;
    std::cout << "Введите размер массива: ";
    std::cin >> n;
    if (n <= 0) {
        std::cerr << "Некорректный размер.\n";
        return 1;
    }

    int* arr = new int[n];
    std::cout << "Введите " << n << " целых чисел:\n";
    for (int i = 0; i < n; i++) {
        std::cin >> arr[i];
    }

    ThreadData data;
    data.arr = arr;
    data.n = n;

    HANDLE hMinMax = CreateThread(NULL, 0, MinMaxThread, &data, 0, NULL);
    HANDLE hAverage = CreateThread(NULL, 0, AverageThread, &data, 0, NULL);

    if (hMinMax == NULL || hAverage == NULL) {
        std::cerr << "Ошибка создания потоков.\n";
        delete[] arr;
        return 1;
    }

    WaitForSingleObject(hMinMax, INFINITE);
    WaitForSingleObject(hAverage, INFINITE);

    CloseHandle(hMinMax);
    CloseHandle(hAverage);

    int roundedAvg = static_cast<int>(std::round(data.avgVal));

    for (int i = 0; i < n; i++) {
        if (arr[i] == data.minVal || arr[i] == data.maxVal) {
            arr[i] = roundedAvg;
        }
    }

    std::cout << "\nМассив после замены:\n";
    for (int i = 0; i < n; i++) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;

    delete[] arr;

    std::cout << "\nНажмите Enter для выхода...";
    std::cin.ignore();
    std::cin.get();
    return 0;
}