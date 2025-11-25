// mypipe.c - Tái tạo toán tử pipe "|" trong shell
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>

int main() {
    int pipefd[2];  // pipefd[0] = đầu đọc, pipefd[1] = đầu ghi
    pid_t pid1, pid2;

    // Bước 1: Tạo pipe
    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(1);
    }

    // Bước 2: Tạo tiến trình con thứ nhất (chạy ls -l)
    pid1 = fork();
    if (pid1 == -1) {
        perror("fork");
        exit(1);
    }

    if (pid1 == 0) {
        // === Trong tiến trình con 1 (ls -l) ===

        // Đóng đầu đọc của pipe (không dùng)
        close(pipefd[0]);

        // Chuyển stdout của tiến trình này → đầu ghi của pipe
        dup2(pipefd[1], STDOUT_FILENO);

        // Đóng đầu ghi sau khi đã dup2 (tránh rò rỉ)
        close(pipefd[1]);

        // Thực thi lệnh: ls -l
        execlp("ls", "ls", "-l", NULL);

        // Nếu execlp thất bại
        perror("execlp ls");
        exit(1);
    }

    // Bước 3: Tạo tiến trình con thứ hai (chạy wc -l)
    pid2 = fork();
    if (pid2 == -1) {
        perror("fork");
        exit(1);
    }

    if (pid2 == 0) {
        // === Trong tiến trình con 2 (wc -l) ===

        // Đóng đầu ghi của pipe (không dùng)
        close(pipefd[1]);

        // Chuyển stdin của tiến trình này ← đầu đọc của pipe
        dup2(pipefd[0], STDIN_FILENO);

        // Đóng đầu đọc sau khi dup2
        close(pipefd[0]);

        // Thực thi lệnh: wc -l
        execlp("wc", "wc", "-l", NULL);

        // Nếu thất bại
        perror("execlp wc");
        exit(1);
    }

    // === Chỉ còn lại tiến trình cha ===

    // Đóng cả hai đầu pipe trong cha (rất quan trọng!)
    close(pipefd[0]);
    close(pipefd[1]);

    // Đợi cả hai con hoàn thành
    wait(NULL);  // Đợi con 1
    wait(NULL);  // Đợi con 2

    // Không cần in gì cả → wc -l sẽ tự in kết quả ra màn hình
    // Kết quả sẽ giống hệt: ls -l | wc -l

    return 0;
}