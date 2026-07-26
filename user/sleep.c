#include "kernel/types.h"
#include "user.h"

int main(int argc, char** argv)
{
    if(argc != 2)
    {
        exit(1);
    }
    const char* s = argv[1];
    int ticks = 0;
    while(*s >= '0' && *s <= '9')
    {
        ticks = ticks * 10 + *s++ - '0';
    }
    int ret = sleep(ticks);

    exit(ret);
}