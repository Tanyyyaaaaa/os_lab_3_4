#include <math.h>
#include <stdlib.h>

float SinIntegral(float A, float B, float e) {
    if (e <= 0 || B <= A) return 0;
    
    float integral = 0;
    float x = A;
    int n = (int)((B - A) / e);
    
    for (int i = 0; i < n; i++) {
        integral += sin(x) * e;
        x += e;
    }
    
    return integral;
}

int* Sort(int* array, int size) {
    if (size <= 0 || array == NULL) return NULL;
    
    int* result = (int*)malloc(size * sizeof(int));
    if (result == NULL) return NULL;
    
    for (int i = 0; i < size; i++) {
        result[i] = array[i];
    }
    
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (result[j] > result[j + 1]) {
                int temp = result[j];
                result[j] = result[j + 1];
                result[j + 1] = temp;
            }
        }
    }
    
    return result;
}