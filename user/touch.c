#include <lib.h>

void touch(char *path) {
    int fd;
    char abs_path[MAXPATHLEN];
    if (resolve_path(path, abs_path) < 0) {
    	user_panic("failed to resolve path for %s\n",path);
	return;
    }
    if ((fd = open(abs_path, O_RDONLY)) >= 0) {
        close(fd);
        return;
    }
    fd = open(abs_path, O_CREAT);
    if (fd == -10) {
        user_panic("touch: cannot touch '%s': No such file or directory\n", path);
    } else if (fd < 0) {
        user_panic("when touch '%s', error code is '%d'\n", path, fd);
    } else {
        close(fd);
    }
    return;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        user_panic("no file to touch\n");
    } else {
        for (int i = 1; i < argc; ++i) {
            touch(argv[i]);
        }
    }
    return 0;
}
                        
