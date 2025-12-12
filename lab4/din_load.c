#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
    #include <windows.h>
    #define LIB_HANDLE HMODULE
    #define LIB_LOAD(path) LoadLibraryA(path)
    #define LIB_GET(handle, name) GetProcAddress(handle, name)
    #define LIB_CLOSE(handle) FreeLibrary(handle)
#else
    #include <dlfcn.h>
    #define LIB_HANDLE void*
    #define LIB_LOAD(path) dlopen(path, RTLD_LAZY)
    #define LIB_GET(handle, name) dlsym(handle, name)
    #define LIB_CLOSE(handle) dlclose(handle)
#endif

// Объявления типов функций
typedef float (*SinIntegralFunc)(float, float, float);
typedef int* (*SortFunc)(int*, int);

// Глобальные переменные для текущей библиотеки
static LIB_HANDLE currentLib = NULL;
static SinIntegralFunc currentSinIntegral = NULL;
static SortFunc currentSort = NULL;
static int currentLibNum = 1;  // 1 или 2

// Функция загрузки библиотеки
int loadLibrary(int libNum) {
    // Закрываем предыдущую библиотеку
    if (currentLib != NULL) {
        LIB_CLOSE(currentLib);
    }
    
    // Загружаем новую
    char libName[100];
    #ifdef _WIN32
        sprintf(libName, "lib%d.dll", libNum);
    #else
        sprintf(libName, "./lib%d.so", libNum);
    #endif
    
    currentLib = LIB_LOAD(libName);
    if (currentLib == NULL) {
        #ifdef _WIN32
            printf("Ошибка загрузки библиотеки: %s (код: %lu)\n", libName, GetLastError());
        #else
            printf("Ошибка загрузки библиотеки: %s\n", dlerror());
        #endif
        return 0;
    }
    
    // Получаем указатели на функции
    currentSinIntegral = (SinIntegralFunc)LIB_GET(currentLib, "SinIntegral");
    currentSort = (SortFunc)LIB_GET(currentLib, "Sort");
    
    if (currentSinIntegral == NULL || currentSort == NULL) {
        printf("Ошибка: не найдены функции в библиотеке\n");
        LIB_CLOSE(currentLib);
        currentLib = NULL;
        return 0;
    }
    
    currentLibNum = libNum;
    printf("Загружена библиотека %d\n", libNum);
    
    // Выводим информацию о реализации
    if (libNum == 1) {
        printf("  Реализация: прямоугольники + пузырьковая сортировка\n");
    } else {
        printf("  Реализация: трапеции + быстрая сортировка (Хоара)\n");
    }
    
    return 1;
}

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
    printf("=== Программа 2: Динамическая загрузка ===\n");
    printf("Библиотеки можно переключать командой '0'\n\n");
    
    // Загружаем первую библиотеку по умолчанию
    if (!loadLibrary(1)) {
        printf("Не удалось загрузить библиотеку. Проверьте наличие файлов:\n");
        #ifdef _WIN32
            printf("  lib1.dll и lib2.dll\n");
        #else
            printf("  lib1.so и lib2.so\n");
        #endif
        return 1;
    }
    
    printf("\nДоступные команды:\n");
    printf("  0          - переключить библиотеку (1 <-> 2)\n");
    printf("  1 A B e    - вычислить интеграл sin(x) от A до B с шагом e\n");
    printf("  2 n1 n2 ... nk - отсортировать массив чисел\n");
    printf("  exit       - выход из программы\n\n");
    
    char command[100];
    
    while (1) {
        printf("> ");
        if (fgets(command, sizeof(command), stdin) == NULL) break;
        
        // Убираем символ новой строки
        command[strcspn(command, "\n")] = 0;
        
        // Проверяем на выход
        if (strcmp(command, "exit") == 0) break;
        
        // Обрабатываем команды
        if (strcmp(command, "0") == 0) {
            // Переключаем библиотеку
            int newLib = (currentLibNum == 1) ? 2 : 1;
            if (loadLibrary(newLib)) {
                printf("Переключено на библиотеку %d\n", newLib);
            }
        }
        else if (command[0] == '1') {
            // Команда для SinIntegral
            float A, B, e;
            if (sscanf(command, "1 %f %f %f", &A, &B, &e) == 3) {
                if (currentSinIntegral != NULL) {
                    float result = currentSinIntegral(A, B, e);
                    printf("Результат: %.6f\n", result);
                } else {
                    printf("Ошибка: функция SinIntegral не загружена\n");
                }
            } else {
                printf("Ошибка: неверные аргументы. Используйте: 1 A B e\n");
            }
        }
        else if (command[0] == '2') {
            // Команда для Sort
            char* token = strtok(command + 1, " ");
            int numbers[100];
            int count = 0;
            
            // Считываем все числа
            while (token != NULL && count < 100) {
                numbers[count++] = atoi(token);
                token = strtok(NULL, " ");
            }
            
            if (count > 0) {
                printf("Исходный массив: ");
                printArray(numbers, count);
                
                if (currentSort != NULL) {
                    int* sorted = currentSort(numbers, count);
                    if (sorted != NULL) {
                        printf("Отсортированный: ");
                        printArray(sorted, count);
                        free(sorted);
                    } else {
                        printf("Ошибка сортировки\n");
                    }
                } else {
                    printf("Ошибка: функция Sort не загружена\n");
                }
            } else {
                printf("Ошибка: не указаны числа для сортировки\n");
            }
        }
        else {
            printf("Неизвестная команда. Доступно: 0, 1, 2, exit\n");
        }
    }
    
    // Закрываем библиотеку перед выходом
    if (currentLib != NULL) {
        LIB_CLOSE(currentLib);
    }
    
    printf("Выход из программы...\n");
    return 0;
}