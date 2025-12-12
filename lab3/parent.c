#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <sys/mman.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <errno.h>

#define SHARED_MEM_SIZE 4096

int main() {
    char filename[256];
    char input_str[1024];
    
    printf("Введите имя файла: ");
    if (scanf("%255s", filename) != 1) {
        fprintf(stderr, "Ошибка чтения имени файла: %s\n", strerror(errno));
        exit(1);
    }
    
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    
    int file_fd = open(filename, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (file_fd == -1) {
        fprintf(stderr, "Ошибка открытия файла: %s\n", strerror(errno));
        exit(1);
    }
    
    char file_content[4096] = {0};
    printf("Введите данные (пустая строка для завершения):\n");
    
    while (1) {
        printf("- ");
        if (fgets(input_str, sizeof(input_str), stdin) == NULL) {
            break;
        }
        
        input_str[strcspn(input_str, "\n")] = '\0';
        
        if (strlen(input_str) == 0) {
            break;
        }
        
        strcat(file_content, input_str);
        strcat(file_content, "\n");
    }
    
    size_t content_size = strlen(file_content);
    
    if (ftruncate(file_fd, content_size) == -1) {
        fprintf(stderr, "Ошибка установки размера файла: %s\n", strerror(errno));
        close(file_fd);
        exit(1);
    }
    
    char* file_memory = (char*)mmap(NULL, content_size, PROT_READ | PROT_WRITE, MAP_SHARED, file_fd, 0);
    if (file_memory == MAP_FAILED) {
        fprintf(stderr, "Ошибка mmap файла: %s\n", strerror(errno));
        close(file_fd);
        exit(1);
    }
    
    strcpy(file_memory, file_content);
    
    if (munmap(file_memory, content_size) == -1) {
        fprintf(stderr, "Ошибка munmap файла: %s\n", strerror(errno));
    }
    if (close(file_fd) == -1) {
        fprintf(stderr, "Ошибка закрытия файла: %s\n", strerror(errno));
    }
    
    printf("Сохранено в файл '%s/n", filename);
    
    int shm_fd = shm_open("/calculation_results", O_CREAT | O_RDWR, 0666);
    if (shm_fd == -1) {
        fprintf(stderr, "Ошибка shm_open: %s\n", strerror(errno));
        exit(1);
    }
    
    if (ftruncate(shm_fd, SHARED_MEM_SIZE) == -1) {
        fprintf(stderr, "Ошибка ftruncate shared memory: %s\n", strerror(errno));
        close(shm_fd);
        exit(1);
    }
    
    char* shared_mem = (char*)mmap(0, SHARED_MEM_SIZE, PROT_READ | PROT_WRITE, MAP_SHARED, shm_fd, 0);
    if (shared_mem == MAP_FAILED) {
        fprintf(stderr, "Ошибка mmap shared memory: %s\n", strerror(errno));
        close(shm_fd);
        exit(1);
    }
    
    shared_mem[0] = '\0';
    
    pid_t pid = fork();
    if (pid == -1) {
        fprintf(stderr, "Ошибка fork: %s\n", strerror(errno));
        munmap(shared_mem, SHARED_MEM_SIZE);
        close(shm_fd);
        shm_unlink("/calculation_results");
        exit(1);
    }
    
    if (pid == 0) {
        close(shm_fd);
        
        execl("./child_mmap", "child_mmap", filename, NULL);
        fprintf(stderr, "Ошибка execl: %s\n", strerror(errno));
        exit(1);
    } else {
        close(shm_fd);
        
        int status;
        wait(&status);
        
        if (WIFEXITED(status)) {
            int exit_status = WEXITSTATUS(status);
            if (exit_status == 0) {
                printf("Результат:\n%s", shared_mem);
            } else {
                printf("Дочерний процесс завершился с ошибкой: %d\n", exit_status);
            }
        } else {
            printf("Дочерний процесс завершился некорректно\n");
        }
        
        if (munmap(shared_mem, SHARED_MEM_SIZE) == -1) {
            fprintf(stderr, "Ошибка munmap shared memory: %s\n", strerror(errno));
        }
        
        if (shm_unlink("/calculation_results") == -1) {
            fprintf(stderr, "Ошибка shm_unlink: %s\n", strerror(errno));
        }
    }
    
    return 0;
}