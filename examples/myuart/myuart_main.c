#include <nuttx/config.h>
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    printf("inside ");
    int fd;
    char ch[3];

    fd = open("/dev/ttyS1", O_RDWR);
    if (fd < 0)
    {
        printf("Failed to open UART\n");
        return -1;
    }

    write(fd, "bc", 2);

    read(fd, ch, 2);

    printf("sent:");
    ch[2] = '\0';
    printf("Got back: %s\n", ch);
    close(fd);
    return 0;
}
                                                                                                                                                        