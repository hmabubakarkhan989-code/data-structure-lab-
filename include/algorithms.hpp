// Basic algorithms used in the project: linear search, binary search,
// and selection sort. Binary search requires sorted input.

#ifndef CAMPUSCORE_ALGORITHMS_HPP
#define CAMPUSCORE_ALGORITHMS_HPP

#include <cstddef>
#include <utility>

template <typename T>
int linearSearch(const T* values, std::size_t size, const T& target) {
    for (std::size_t i = 0; i < size; ++i)
        if (values[i] == target) return static_cast<int>(i);
    return -1;
}

template <typename T>
int binarySearch(const T* values, std::size_t size, const T& target) {
    std::size_t low = 0, high = size;
    while (low < high) {
        std::size_t mid = low + (high - low) / 2;
        if (values[mid] == target) return static_cast<int>(mid);
        if (values[mid] < target) low = mid + 1;
        else high = mid;
    }
    return -1;
}

template <typename T>
void selectionSort(T* values, std::size_t size) {
    for (std::size_t i = 0; i < size; ++i) {
        std::size_t smallest = i;
        for (std::size_t j = i + 1; j < size; ++j)
            if (values[j] < values[smallest]) smallest = j;
        if (smallest != i) std::swap(values[i], values[smallest]);
    }
}

// Bubble sort: repeatedly swaps neighboring values that are out of order.
template <typename T> void bubbleSort(T* a, std::size_t n){for(std::size_t i=0;i<n;i++)for(std::size_t j=0;j+1<n-i;j++)if(a[j+1]<a[j])std::swap(a[j],a[j+1]);}
// Insertion sort: inserts each value into its correct place in the sorted part.
template <typename T> void insertionSort(T* a, std::size_t n){for(std::size_t i=1;i<n;i++){T key=a[i];std::size_t j=i;while(j>0&&key<a[j-1]){a[j]=a[j-1];--j;}a[j]=key;}}
// Recursive binary search: input must already be sorted.
template <typename T> int recursiveBinarySearch(const T* a,int low,int high,const T& target){if(low>high)return -1;int mid=low+(high-low)/2;if(a[mid]==target)return mid;if(target<a[mid])return recursiveBinarySearch(a,low,mid-1,target);return recursiveBinarySearch(a,mid+1,high,target);}

// Merge sort: divides the list, sorts both halves, then merges them.
template <typename T> void mergeSort(T* values, int left, int right) {
    if (left >= right) return;
    int middle = left + (right - left) / 2;
    mergeSort(values, left, middle);
    mergeSort(values, middle + 1, right);

    int count = right - left + 1;
    T* temp = new T[count];
    int i = left, j = middle + 1, k = 0;
    while (i <= middle && j <= right) {
        if (!(values[j] < values[i])) temp[k++] = values[i++];
        else temp[k++] = values[j++];
    }
    while (i <= middle) temp[k++] = values[i++];
    while (j <= right) temp[k++] = values[j++];
    for (int x = 0; x < count; ++x) values[left + x] = temp[x];
    delete[] temp;
}

// Quick sort: partitions around a pivot, then recursively sorts both sides.
template <typename T> void quickSort(T* values, int low, int high) {
    if (low >= high) return;
    T pivot = values[high];
    int place = low - 1;
    for (int i = low; i < high; ++i) {
        if (!(pivot < values[i])) {
            ++place;
            std::swap(values[place], values[i]);
        }
    }
    std::swap(values[place + 1], values[high]);
    int pivotIndex = place + 1;
    quickSort(values, low, pivotIndex - 1);
    quickSort(values, pivotIndex + 1, high);
}

#endif
