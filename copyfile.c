#include <stdio.h>   // printf, scanf, perror
#include <unistd.h>  // read, write, close
#include <fcntl.h>   // open

int main(void) {
    char in_name[256];
    char out_name[256];
    int in_fd, out_fd;
    char buf[1024];
    int n;

    printf("Enter input file name : ");
    scanf("%255s", in_name);

    printf("Enter output file name: ");
    scanf("%255s", out_name);

    in_fd = open(in_name, O_RDONLY);
    if (in_fd < 0) {
        perror("cannot open input file");
        return 1;
    }

    out_fd = open(out_name, O_WRONLY | O_CREAT | O_EXCL, 0644);
    if (out_fd < 0) {
        perror("cannot create output file");
        close(in_fd);
        return 1;
    }

    while ((n = read(in_fd, buf, sizeof(buf))) > 0) {
        write(out_fd, buf, n);
    }

    close(in_fd);
    close(out_fd);

    printf("Copy finished.\n");
    return 0;
}
