#include <lib.h>

int flag_r;
int flag_f;

void rm(char *path) {
    int fd;
    struct Stat st;

    // --- 路径解析 ---
    char abs_path[MAXPATHLEN];
    if (resolve_path(path, abs_path) < 0) {
        user_panic("rm: failed to resolve path for '%s'\n", path);
        return;
    }
    // 从现在起，所有文件系统操作都使用 abs_path

    // 使用 abs_path 检查文件是否存在
    if ((fd = open(abs_path, O_RDONLY)) < 0) {
        if (!flag_f) {
            // 错误信息中仍然使用用户原始输入的 path，以提供更好的用户体验
            user_panic("rm: cannot remove '%s': No such file or directory\n", path);
        }
        return;
    }
    close(fd);

    // 使用 abs_path 获取文件状态
    stat(abs_path, &st);
    if (st.st_isdir && !flag_r) {
        user_panic("rm: cannot remove '%s': Is a directory\n", path);
    }

    // 使用 abs_path 删除文件
    remove(abs_path);
}

int main(int argc, char **argv) {

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-r") == 0) {
            argv[i] = 0;
            flag_r = 1;
        } else if (strcmp(argv[i], "-rf") == 0) {
            argv[i] = 0;
            flag_f = 1;
            flag_r = 1;
        }
    }

    if (argc < 2) {
        user_panic("nothing to rm\n");
    } else {
        for (int i = 1; i < argc; ++i) {
            if (argv[i] == 0) {
                continue;
            }
            rm(argv[i]);
        }
    }
}
