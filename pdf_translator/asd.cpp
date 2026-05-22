#include <iostream>
#include <unistd.h> // Для fork(), getpid(), getppid(), exit()
#include <sys/wait.h> // Для waitpid()
#include <sys/types.h> // Для pid_t
#include <cstdlib> // Для exit(), EXIT_SUCCESS, EXIT_FAILURE
#include <cstdio> // Для perror()

int main() {
    pid_t pid_child1, pid_child2;
    int status1, status2;

    std::cout << "Родительский процесс: PID = " << getpid() << std::endl;
    std::cout << "Родительский процесс: Создание первого потомка..." << std::endl;

    // Создаем первого потомка
    pid_child1 = fork();

    if (pid_child1 < 0) {
        // Ошибка при создании первого потомка
        perror("Ошибка fork() для первого потомка");
        return EXIT_FAILURE;
    } else if (pid_child1 == 0) {
        // --- Код первого потомка ---
        std::cout << "Первый потомок: PID = " << getpid()
                  << ", Родитель PID = " << getppid() << std::endl;
        std::cout << "Первый потомок: Выполняю работу..." << std::endl;
        // Имитация работы
        sleep(2); // Небольшая задержка, чтобы увидеть порядок
        std::cout << "Первый потомок: Завершаю работу." << std::endl;
        exit(EXIT_SUCCESS); // Завершаем первого потомка
        // --- Конец кода первого потомка ---
    } else {
        // --- Код родительского процесса после создания первого потомка ---
        std::cout << "Родительский процесс: Создан первый потомок с PID = " << pid_child1 << std::endl;
        std::cout << "Родительский процесс: Создание второго потомка..." << std::endl;

        // Создаем второго потомка
        pid_child2 = fork();

        if (pid_child2 < 0) {
            // Ошибка при создании второго потомка
            perror("Ошибка fork() для второго потомка");
            // Важно: нужно что-то сделать с уже созданным первым потомком.
            // Можно послать ему сигнал на завершение или просто подождать его.
            // В данном простом случае, подождем его и выйдем с ошибкой.
            std::cerr << "Родительский процесс: Ошибка создания второго потомка. Ожидание первого..." << std::endl;
            waitpid(pid_child1, &status1, 0);
            return EXIT_FAILURE;
        } else if (pid_child2 == 0) {
            // --- Код второго потомка ---
            std::cout << "Второй потомок: PID = " << getpid()
                      << ", Родитель PID = " << getppid() << std::endl;
            std::cout << "Второй потомок: Выполняю работу..." << std::endl;
            // Имитация работы
            sleep(4); // Задержка больше, чтобы он завершился позже первого
            std::cout << "Второй потомок: Завершаю работу." << std::endl;
            exit(EXIT_SUCCESS); // Завершаем второго потомка
            // --- Конец кода второго потомка ---
        } else {
            // --- Код родительского процесса после создания обоих потомков ---
            std::cout << "Родительский процесс: Создан второй потомок с PID = " << pid_child2 << std::endl;
            std::cout << "Родительский процесс: Ожидание завершения первого потомка (PID=" << pid_child1 << ")..." << std::endl;

            // Ожидаем завершения ПЕРВОГО потомка
            pid_t terminated_pid1 = waitpid(pid_child1, &status1, 0);
            if (terminated_pid1 == pid_child1) {
                std::cout << "Родительский процесс: Первый потомок (PID=" << pid_child1 << ") завершился";
                if (WIFEXITED(status1)) {
                    std::cout << " с кодом " << WEXITSTATUS(status1) << std::endl;
                } else {
                    std::cout << " аварийно." << std::endl;
                }
            } else {
                perror("Ошибка ожидания первого потомка");
            }

            std::cout << "Родительский процесс: Ожидание завершения второго потомка (PID=" << pid_child2 << ")..." << std::endl;
// Ожидаем завершения ВТОРОГО потомка
pid_t terminated_pid2 = waitpid(pid_child2, &status2, 0);
if (terminated_pid2 == pid_child2) {
   std::cout << "Родительский процесс: Второй потомок (PID=" << pid_child2 << ") завершился";
    if (WIFEXITED(status2)) {
       std::cout << " с кодом " << WEXITSTATUS(status2) << std::endl;
   } else {
       std::cout << " аварийно." << std::endl;
   }
} else {
    perror("Ошибка ожидания второго потомка");
}

std::cout << "Родительский процесс: Оба потомка завершены. Завершение родительского процесса." << std::endl;
}
}

return EXIT_SUCCESS;
}
