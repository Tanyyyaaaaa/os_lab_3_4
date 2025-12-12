#include <stdio.h> 
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <errno.h>

#define SHARED_MEM_SIZE 4096

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Использование: %s <имя_файла>\n", argv[0]);
        exit(1);
    }
    
    int shm_fd = shm_open("/calculation_results", O_RDWR, 0666);
    if (shm_fd == -1) {
        fprintf(stderr, "Ошибка shm_open: %s\n", strerror(errno));
        exit(1);
    }
    
    char *shared_mem = mmap(0, SHARED_MEM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (shared_mem == MAP_FAILED) {
        fprintf(stderr, "Ошибка mmap: %s\n", strerror(errno));
        close(shm_fd);
        exit(1);
    }
    
    shared_mem[0] = '\0';
    
    char *filename = argv[1];
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        fprintf(stderr, "Ошибка fopen: %s\n", strerror(errno));
        munmap(shared_mem, SHARED_MEM_SIZE);
        close(shm_fd);
        exit(1);
    }
    
    char buffer_line[1024];
    char result_buffer[64];
    size_t total_written = 0;
    
    while (fgets(buffer_line, sizeof(buffer_line), file) != NULL) {
        buffer_line[strcspn(buffer_line, "\n")] = '\0';
        
        if (strlen(buffer_line) == 0) {
            continue;
        }
        
        char *token = strtok(buffer_line, " ");
        int numb[100];
        int cnt = 0;
        
        while (token != NULL && cnt < 100) {
            numb[cnt] = atoi(token);
            cnt++;
            token = strtok(NULL, " ");
        }
        
        if (cnt < 2) {
            fprintf(stderr, "Ошибка: в строке должно быть минимум 2 числа\n");
            fclose(file);
            munmap(shared_mem, SHARED_MEM_SIZE);
            close(shm_fd);
            exit(1);
        }
        
        for (int i = 1; i < cnt; i++) {
            if (numb[i] == 0) {
                fprintf(stderr, "Ошибка: деление на ноль\n");
                fclose(file);
                munmap(shared_mem, SHARED_MEM_SIZE);
                close(shm_fd);
                exit(1);
            }
        }
        
        float result = (float)numb[0];
        for (int i = 1; i < cnt; i++) {
            result /= (float)numb[i];
        }
        
        snprintf(result_buffer, sizeof(result_buffer), "%.2f\n", result);
        
        size_t result_len = strlen(result_buffer);
        if (total_written + result_len < SHARED_MEM_SIZE - 1) {
            strcat(shared_mem, result_buffer);
            total_written += result_len;
        } else {
            fprintf(stderr, "warning: превышен размер shared memory\n");
            break;
        }
    }
    
    fclose(file);
    
    if (munmap(shared_mem, SHARED_MEM_SIZE) == -1) {
        fprintf(stderr, "Ошибка munmap: %s\n", strerror(errno));
    }
    if (close(shm_fd) == -1) {
        fprintf(stderr, "Ошибка закрытия shm_fd: %s\n", strerror(errno));
    }
    
    return 0;
}