#include <lib.h>

void mkdir(char *path, int flag) {
    int fd;

    // ---路径解析 ---
    char abs_path[MAXPATHLEN];
	printf("mkdir: path = %s\n",path);
	if (resolve_path(path, abs_path) < 0) {
        user_panic("mkdir: failed to resolve path for '%s'\n", path);
        return;
    }
	printf("mkdir: abs_path = %s\n",abs_path);
    if (flag == 0) { // 不带参数选项的
        // 使用 abs_path 而不是 path
        if ((fd = open(abs_path, O_RDONLY)) >= 0) {
            close(fd);
            user_panic("mkdir: cannot create directory '%s': File exists\n", path);
            return;
        }
        // 使用 abs_path 而不是 path
        fd = open(abs_path, O_MKDIR);
        if (fd == -10) {
            user_panic("mkdir: cannot create directory '%s': No such file or directory", path);
        } else if (fd < 0) {
            user_panic("when mkdir '%s', error code is '%d'\n", path, fd);
        } else {
            close(fd);
        }
        return;

    } else { // 带 -p 参数选项的
        // 使用 abs_path 而不是 path
        if ((fd = open(abs_path, O_RDONLY)) >= 0) {
            close(fd);
            return;
        }

        int size = 0;
        char filename[MAXPATHLEN];
        // 遍历 abs_path 而不是 path
        for (int i = 0; abs_path[i] != '\0'; ++i) {
            filename[size++] = abs_path[i];
            if (abs_path[i] == '/') {
                filename[size] = '\0';
                if ((fd = open(filename, O_RDONLY)) < 0) {
                    // 只有在目录不存在时才创建
                    if ((fd = open(filename, O_MKDIR)) < 0) {
                         user_panic("mkdir %s, error %d", filename, fd);
                    }
                }
                close(fd);
            }
        }
        filename[size] = '\0';
        if ((fd = open(filename, O_MKDIR)) >= 0) {
            close(fd);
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

