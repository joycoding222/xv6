#include "kernel/types.h"
#include "user.h"

int main(int argc, char *argv[])
{
    int fd1[2];
    int fd2[2];
    pipe(fd1);
    pipe(fd2);
    char c[1]= {'a'};
    char buf[1] = {0};

    int ret = fork();
    if (ret == 0)
    {
        // child
        int pid = getpid();
        close(fd1[1]);
        close(fd2[0]);

        read(fd1[0], buf, sizeof(buf));
        write(fd2[1], c, 1);
        printf("%d: received ping\n", pid);

        close(fd1[0]);
        close(fd2[1]);
        exit(0);
    }
    else
    {
        // parent
        int pid = getpid();
        close(fd1[0]);
        close(fd2[1]);

        write(fd1[1], c, 1);
        read(fd2[0], buf, 1);
        printf("%d: received pong\n", pid);

        close(fd1[1]);
        close(fd2[0]);
        exit(0);
    }
}