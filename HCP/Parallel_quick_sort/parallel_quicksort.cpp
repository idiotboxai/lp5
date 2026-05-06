// P4_Parallel_QuickSort.cpp
// Block 1
#include <iostream>
#include <vector>
#include <omp.h>
#include <cstdlib>
using namespace std;

// Block 2
int partition(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

// Block 3
void quickSortSequential(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortSequential(arr, low, pi - 1);
        quickSortSequential(arr, pi + 1, high);
    }
}

// Block 4
void quickSortParallel(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        
        // Threshold: Avoid thread creation overhead for small arrays
        if (high - low < 10000) {
            quickSortSequential(arr, low, pi - 1);
            quickSortSequential(arr, pi + 1, high);
        } else {
            #pragma omp task shared(arr)
            quickSortParallel(arr, low, pi - 1);
            
            #pragma omp task shared(arr)
            quickSortParallel(arr, pi + 1, high);
            
            #pragma omp taskwait
        }
    }
}

// Block 5
int main() {
    int N = 1000000; // Large array to see noticeable performance difference
    vector<int> arr_seq(N);
    
    // Generate random array
    for (int i = 0; i < N; i++) {
        arr_seq[i] = rand() % 100000;
    }
    vector<int> arr_par = arr_seq; // Copy for parallel sorting

// Block 6
    double start_time, end_time;

    // Measure Sequential QuickSort
    start_time = omp_get_wtime();
    quickSortSequential(arr_seq, 0, N - 1);
    end_time = omp_get_wtime();
    cout << "Sequential QuickSort Time : " << (end_time - start_time) << " seconds\n";

// Block 7
    // Measure Parallel QuickSort
    start_time = omp_get_wtime();
    #pragma omp parallel
    {
        #pragma omp single
        quickSortParallel(arr_par, 0, N - 1);
    }
    end_time = omp_get_wtime();
    cout << "Parallel QuickSort Time   : " << (end_time - start_time) << " seconds\n";

// Block 8
    // Verify sorting success (optional sanity check)
    bool isSorted = true;
    for (int i = 0; i < N - 1; i++) {
        if (arr_par[i] > arr_par[i + 1]) {
            isSorted = false;
            break;
        }
    }
    cout << "Array successfully sorted : " << (isSorted ? "Yes" : "No") << "\n";

    return 0;
}