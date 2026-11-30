#pragma once

#include<vector>
#include<string>
#include<utility>

template <typename T>
void merge(std::vector<T>& arr, std::size_t left, std::size_t mid, std::size_t right) {
    std::size_t n1 = mid - left + 1;
    std::size_t n2 = right - mid;

    std::vector<T> L;
    std::vector<T> R;
    L.reserve(n1);
    R.reserve(n2);
    
    // move вместо копирования
    for (std::size_t i = 0; i < n1; ++i) {
        L.push_back(std::move(arr[left + i]));
    }
    for (std::size_t j = 0; j < n2; ++j) {
        R.push_back(std::move(arr[mid + 1 + j]));
    }

    std::size_t i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        // Используем только operator< (стандарт для C++), 
        // условие !(R[j] < L[i]) эквивалентно L[i] <= R[j] и сохраняет устойчивость
        if (!(R[j] < L[i])) {
            arr[k] = std::move(L[i]);
            ++i;
        } else {
            arr[k] = std::move(R[j]);
            ++j;
        }
        ++k;
    }

    while (i < n1) {
        arr[k] = std::move(L[i]);
        ++i;
        ++k;
    }

    while (j < n2) {
        arr[k] = std::move(R[j]);
        ++j;
        ++k;
    }
}

template <typename T>
void mergeSortImpl(std::vector<T>& arr, std::size_t left, std::size_t right) {
    if (left >= right) {
        return;
    }

    std::size_t mid = left + (right - left) / 2;
    mergeSortImpl(arr, left, mid);
    mergeSortImpl(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

//функция для вызова от самого вектора
template <typename T>
void mergeSort(std::vector<T>& arr) {
    if (arr.size() > 1) {
        mergeSortImpl(arr, 0, arr.size() - 1);
    }
}