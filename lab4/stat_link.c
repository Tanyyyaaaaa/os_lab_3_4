#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lib1.h"

void printArray(int* arr, int size) {
    if (arr == NULL) {
        printf("NULL\n");
        return;
    }
    
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    printf("Программа 1: Статическая линковка\n");
    printf("Используется реализация 1:\n");
    printf("  - SinIntegral: метод прямоугольников\n");
    printf("  - Sort: пузырьковая сортировка\n\n");
    
    printf("Доступные команды:\n");
    printf("  1 A B e   - вычислить интеграл sin(x) от A до B с шагом e\n");
    printf("  2 n1 n2 ... nk - отсортировать массив чисел\n");
    printf("  exit      - выход из программы\n\n");
    
    char command[100];
    
    while (1) {
        printf("> ");
        if (fgets(command, sizeof(command), stdin) == NULL) break;
        
        command[strcspn(command, "\n")] = 0;
        
        if (strcmp(command, "exit") == 0) break;
        
        if (command[0] == '1') {
            // SinIntegral
            float A, B, e;
            if (sscanf(command, "1 %f %f %f", &A, &B, &e) == 3) {
                float result = SinIntegral(A, B, e);
                printf("Результат: %.6f\n", result);
            } else {
                printf("Ошибка: неверные аргументы. Используйте: 1 A B e\n");
            }
        }
        else if (command[0] == '2') {
            // Sort
            char* token = strtok(command + 1, " ");
            int numbers[100];
            int count = 0;
            
            while (token != NULL && count < 100) {
                numbers[count++] = atoi(token);
                token = strtok(NULL, " ");
            }
            
            if (count > 0) {
                printf("Исходный массив: ");
                printArray(numbers, count);
                
                int* sorted = Sort(numbers, count);
                if (sorted != NULL) {
                    printf("Отсортированный: ");
                    printArray(sorted, count);
                    free(sorted);
                } else {
                    printf("Ошибка сортировки\n");
                }
            } else {
                printf("Ошибка: не указаны числа для сортировки\n");
            }
        }
        else {
            printf("Неизвестная команда. Доступно: 1, 2, exit\n");
        }
    }
    
    printf("Выход из программы...\n");
    return 0;
}