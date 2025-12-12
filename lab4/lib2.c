#include <math.h>
#include <stdlib.h>

// Метод трапеций
float SinIntegral(float A, float B, float e) {
    if (e <= 0 || B <= A) return 0;
    
    float integral = 0;
    float x = A;
    int n = (int)((B - A) / e);
    
    for (int i = 0; i < n; i++) {
        float y1 = sin(x);
        float y2 = sin(x + e);
        integral += (y1 + y2) * e / 2;
        x += e;
    }
    
    return integral;
}

// вспомогательгая
void quickSort(int* arr, int low, int high) {
    if (low < high) {
        int pivot = arr[high];
        int i = low - 1;
        
        for (int j = low; j < high; j++) {
            if (arr[j] < pivot) {
                i++;
                int temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
        
        int temp = arr[i + 1];
        arr[i + 1] = arr[high];
        arr[high] = temp;
        
        int pi = i + 1;
        
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

int* Sort(int* array, int size) {
    if (size <= 0 || array == NULL) return NULL;
    
    int* result = (int*)malloc(size * sizeof(int));
    if (result == NULL) return NULL;
    
    for (int i = 0; i < size; i++) {
        result[i] = array[i];
    }
    
    quickSort(result, 0, size - 1);
    
    return result;
}