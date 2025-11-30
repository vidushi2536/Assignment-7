#include <iostream>
#include <algorithm>


void printArray(const int arr[], int n) {
    for (int i = 0; i < n; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << "\n";
}




void selectionSort(int arr[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        int min_idx = i;
        for (int j = i + 1; j < n; ++j) {
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        std::swap(arr[i], arr[min_idx]);
    }
}


void insertionSort(int arr[], int n) {
    for (int i = 1; i < n; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}


void bubbleSort(int arr[], int n) {
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                std::swap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void merge(int arr[], int l, int m, int r) {
    int n1 = m - l + 1;
    int n2 = r - m;

    
    int* L = new int[n1]; 
    int* R = new int[n2];

    for (int i = 0; i < n1; ++i)
        L[i] = arr[l + i];
    for (int j = 0; j < n2; ++j)
        R[j] = arr[m + 1 + j];

    int i = 0, j = 0, k = l;
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }
    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];

    
    delete[] L;
    delete[] R;
}

void mergeSort(int arr[], int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        merge(arr, l, m, r);
    }
}


int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; ++j) {
        if (arr[j] <= pivot) {
            std::swap(arr[++i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return i + 1;
}


void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

void testSimpleSort(void (*sortFunc)(int[], int), const char* name, int initialArr[], int n) {

    int* arrCopy = new int[n];
    std::copy(initialArr, initialArr + n, arrCopy);

    std::cout << name << ":\n";
    sortFunc(arrCopy, n);
    printArray(arrCopy, n);
    std::cout << "---\n";
    
    delete[] arrCopy;
}


void testRecursiveSort(void (*sortFunc)(int[], int, int), const char* name, int initialArr[], int n) {
    int* arrCopy = new int[n];
    std::copy(initialArr, initialArr + n, arrCopy);

    std::cout << name << ":\n";
    sortFunc(arrCopy, 0, n - 1);
    printArray(arrCopy, n);
    std::cout << "---\n";

    delete[] arrCopy;
}

int main() {

    int test_data[] = {64, 25, 12, 22, 11, 5, 8};
  
    const int n = sizeof(test_data) / sizeof(test_data[0]);

    std::cout << "Initial Array: ";
    printArray(test_data, n);
    std::cout << "       \n";

    testSimpleSort(selectionSort, "Selection Sort (O(n^2))", test_data, n);
    testSimpleSort(insertionSort, "Insertion Sort (O(n^2))", test_data, n);
    testSimpleSort(bubbleSort, "Bubble Sort (O(n^2))", test_data, n);

    testRecursiveSort(mergeSort, "Merge Sort (O(n log n))", test_data, n);
    testRecursiveSort(quickSort, "Quick Sort (O(n log n))", test_data, n);
    
    return 0;
}
