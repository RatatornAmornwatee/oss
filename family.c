#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

int main(void) {
    /* เปิด line buffering เพื่อให้เอาต์พุตแสดงทันทีแม้เปลี่ยนทิศทาง */
    setvbuf(stdout, NULL, _IOLBF, 0);

    pid_t pid_child = fork();
    if (pid_child < 0) {
        perror("fork child");
        return 1;
    }

    if (pid_child == 0) {
        /* โพรเซสลูก (รุ่นที่ 2) */
        pid_t pid_grandchild = fork();
        if (pid_grandchild < 0) {
            perror("fork grandchild");
            _exit(1);
        }

        if (pid_grandchild == 0) {
            /* โพรเซสหลาน (รุ่นที่ 3) */
            printf("[grandchild] PID=%d PPID=%d\n", getpid(), getppid());
            sleep(30);
            printf("[grandchild] PID=%d exiting\n", getpid());
            _exit(0);
        }

        /* โพรเซสลูกพิมพ์ PID และ PPID แล้วรอหลานจบก่อนจึงจบเอง */
        printf("[child]      PID=%d PPID=%d (child of grandchild=%d)\n",
               getpid(), getppid(), pid_grandchild);
        sleep(30);

        int status = 0;
        if (waitpid(pid_grandchild, &status, 0) < 0) {
            perror("waitpid grandchild");
            _exit(1);
        }
        printf("[child]      PID=%d reaped grandchild=%d, exiting\n",
               getpid(), pid_grandchild);
        _exit(0);
    }

    /* โพรเซสแม่ (รุ่นที่ 1) พิมพ์ PID และ PPID แล้วรอลูกจบก่อนจึงจบเอง */
    printf("[parent]     PID=%d PPID=%d (parent of child=%d)\n",
           getpid(), getppid(), pid_child);
    sleep(30);

    int status = 0;
    if (waitpid(pid_child, &status, 0) < 0) {
        perror("waitpid child");
        return 1;
    }
    printf("[parent]     PID=%d reaped child=%d, exiting\n",
           getpid(), pid_child);

    return 0;
}