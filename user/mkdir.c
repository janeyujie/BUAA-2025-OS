#include<lib.h>

void mkdir(char *path, int flag) {
    int fd;
    if (flag == 0) { //不带参数选项的
        if ((fd = open(path, O_RDONLY)) >= 0) {
            close(fd);
            user_panic("mkdir: cannot create directory '%s': File exists\n", path);
            return ;
        }
        fd = open(path, O_MKDIR);
        if (fd == -10) {
            user_panic("mkdir: cannot create directory '%s': No such file or directory", path);
        } else if (fd < 0) {
            user_panic("when mkdir '%s', error code is '%d'\n", path, fd);
        } else {
            close(fd);
        }
        return ;
    } else { // 带参数选项的
        // 如果目录已存在直接退出
        if ((fd = open(path, O_RDONLY)) >= 0) {
            close(fd);
            return ;
        }
        int size = 0;
        char filename[1024];
        for (int i = 0; path[i] != '\0'; ++i) {
            if (path[i] == '/') {
                filename[size] = '\0';
                if ((fd = open(filename, O_MKDIR)) >= 0) {
                    close(fd);
                    //size = 0;
                } else {
                    user_panic("mkdir %s, error %d", filename, fd);
                }
            }
            filename[size++] = path[i];
        }
        filename[size] = '\0';
        if ((fd = open(filename, O_MKDIR)) >= 0) {
            close(fd);
            //size = 0;
        } else {
            user_panic("mkdir %s, error %d", filename, fd);
        }
    }
}

int main(int argc, char **argv) {
    int flag = 0;
    if (argc < 2) {
        user_panic("no directory to create\n");
    } else {
        for (int i = 1; i < argc; ++i) {
            if (strcmp(argv[i], "-p") == 0) {
                flag = 1;
                continue;
            }
            mkdir(argv[i], flag);
        }
    }
    return 0;
}
