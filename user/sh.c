#include <args.h>
#include <lib.h>

#define WHITESPACE " \t\r\n"
#define SYMBOLS "<|>&;()"

/* Overview:
 *   Parse the next token from the string at s.
 *
 * Post-Condition:
 *   Set '*p1' to the beginning of the token and '*p2' to just past the token.
 *   Return:
 *     - 0 if the end of string is reached.
 *     - '<' for < (stdin redirection).
 *     - '>' for > (stdout redirection).
 *     - '|' for | (pipe).
 *     - 'w' for a word (command, argument, or file name).
 *
 *   The buffer is modified to turn the spaces after words into zero bytes ('\0'), so that the
 *   returned token is a null-terminated string.
 */
int _gettoken(char *s, char **p1, char **p2) {
	*p1 = 0;
	*p2 = 0;
	if (s == 0) {
		return 0;
	}

	while (strchr(WHITESPACE, *s)) {
		*s++ = 0;
	}
	if (*s == 0) {
		return 0;
	}

	if (strchr(SYMBOLS, *s)) {
		int t = *s;
		*p1 = s;
		*s++ = 0;
		*p2 = s;
		return t;
	}

	*p1 = s;
	while (*s && !strchr(WHITESPACE SYMBOLS, *s)) {
		s++;
	}
	*p2 = s;
	return 'w';
}

int gettoken(char *s, char **p1) {
	static int c, nc;
	static char *np1, *np2;

	if (s) {
		nc = _gettoken(s, &np1, &np2);
		return 0;
	}
	c = nc;
	*p1 = np1;
	nc = _gettoken(np2, &np1, &np2);
	return c;
}

static int do_pwd(int argc, char **argv) {
	if (argc != 1) {
        	printf("pwd: expected 0 arguments; got %d\n", argc - 1);
        	return 2;
   	}

    	char cwd_buf[256];
    	if (syscall_get_cwd(cwd_buf, sizeof(cwd_buf)) < 0) {
        	printf("pwd: error retrieving current directory\n");
       		return 1;
    	}

    	printf("%s\n", cwd_buf);
    	return 0;
}

// 在 user/sh.c 中，你可能需要一个路径解析函数。这是一个简化的版本。
// "a/b/../c" -> "a/c", "/a/b/./" -> "/a/b"
/*void normalize_path(char *path) {
    char *p = path, *q = path;
    if (path[0] == '/') {
        p++;
        q++;
    }
    char *start = path;
    while (*q) {
        if (q[0] == '/') {
            q++;
            continue;
        }
        char *component = q;
        while (*q && *q != '/') {
            q++;
        }
        if (q - component == 1 && component[0] == '.') {
            // "a/./b" -> "a/b"
            continue;
        }
        if (q - component == 2 && component[0] == '.' && component[1] == '.') {
            // "a/b/../c" -> "a/c"
            while (p > start && *--p != '/');
            if (p == start && start[0] == '/') p++;
            continue;
        }
        if (p > start && *(p - 1) != '/') {
            *p++ = '/';
        }
        memcpy(p, component, q - component);
        p += q - component;
    }
    if (p == start) *p++ = '/';
    *p = '\0';
}*/

static int do_cd(int argc, char **argv) {
    if (argc > 2) {
        printf("Too many args for cd command\n");
        return 1;
    }

    const char *target_path = (argc == 1) ? "/" : argv[1];
    char original_input[MAXPATHLEN];
    if (argc > 1) strcpy(original_input, argv[1]);

    char resolved_path[MAXPATHLEN];
    
    // 1. 将目标路径解析为绝对路径
    if (target_path[0] == '/') {
        strcpy(resolved_path, target_path);
    } else {
        char current_cwd[256];
        syscall_get_cwd(current_cwd, sizeof(current_cwd));
        strcpy(resolved_path, current_cwd);
	if (strcmp(current_cwd, "/") != 0) {
        	strcat(resolved_path, "/");
	}
	strcat(resolved_path, target_path);
    }
	printf("cd:path = %s\n", resolved_path);
    // 2. 规格化路径 (处理 . 和 ..)
    normalize_path(resolved_path);
	printf("cd : normalized_path = %s\n", resolved_path);
    // 3. 验证路径
    struct Stat st;
    if ((stat(resolved_path, &st)) < 0) {
        printf("cd: The directory '%s' does not exist\n", (argc == 1) ? "/" : original_input);
        return 1;
    }
	if (st.st_isdir == 0) {
        printf("cd: '%s' is not a directory\n", (argc == 1) ? "/" : original_input);
     
        return 1;
    }

    // 4. 更新 CWD
    if (syscall_set_cwd(resolved_path) < 0) {
        printf("cd: failed to set new directory\n");
        return 1;
    }

    return 0;
}

/*void resolve_path(const char* path, char* resolved_path) {
    if (path[0] == '/') {
        strcpy(resolved_path, path);
        return;
    }
    char current_cwd[MAXPATHLEN];
    syscall_get_cwd(current_cwd, sizeof(current_cwd));
    
    strcpy(resolved_path, current_cwd);
    if (strcmp(current_cwd, "/") != 0) {
        strcat(resolved_path, "/");
    }
    strcat(resolved_path, path);
    normalize_path(resolved_path);
}*/

#define MAXARGS 128

int parsecmd(char **argv, int *rightpipe) {
	int argc = 0;
	while (1) {
		char *t;
		int fd, r;
		int c = gettoken(0, &t);
		switch (c) {
		case 0:
			return argc;
		case 'w':
			if (argc >= MAXARGS) {
				debugf("too many arguments\n");
				exit();
			}
			argv[argc++] = t;
			break;
		case '<':
			if (gettoken(0, &t) != 'w') {
				debugf("syntax error: < not followed by word\n");
				exit();
			}
			// Open 't' for reading, dup it onto fd 0, and then close the original fd.
			// If the 'open' function encounters an error,
			// utilize 'debugf' to print relevant messages,
			// and subsequently terminate the process using 'exit'.
			/* Exercise 6.5: Your code here. (1/3) */
			fd = open(t, O_RDONLY);
			if (fd < 0) {
				debugf("failed to open '%s'\n", t);
				exit();
			}
			dup(fd, 0);
			close(fd);
			//user_panic("< redirection not implemented");

			break;
		case '>':
			if (gettoken(0, &t) != 'w') {
				debugf("syntax error: > not followed by word\n");
				exit();
			}
			// Open 't' for writing, create it if not exist and trunc it if exist, dup
			// it onto fd 1, and then close the original fd.
			// If the 'open' function encounters an error,
			// utilize 'debugf' to print relevant messages,
			// and subsequently terminate the process using 'exit'.
			/* Exercise 6.5: Your code here. (2/3) */
			fd = open(t, O_WRONLY | O_CREAT | O_TRUNC);
			if (fd < 0) {
				debugf("failed to open '%s'\n", t);
				exit();
			}
			dup(fd, 1);
			close(fd);
			//user_panic("> redirection not implemented");

			break;
		case '|':;
			/*
			 * First, allocate a pipe.
			 * Then fork, set '*rightpipe' to the returned child envid or zero.
			 * The child runs the right side of the pipe:
			 * - dup the read end of the pipe onto 0
			 * - close the read end of the pipe
			 * - close the write end of the pipe
			 * - and 'return parsecmd(argv, rightpipe)' again, to parse the rest of the
			 *   command line.
			 * The parent runs the left side of the pipe:
			 * - dup the write end of the pipe onto 1
			 * - close the write end of the pipe
			 * - close the read end of the pipe
			 * - and 'return argc', to execute the left of the pipeline.
			 */
			int p[2];
			/* Exercise 6.5: Your code here. (3/3) */
			r = pipe(p);
			if (r != 0) {
				debugf("pipeerr: %d\n", r);
				exit();
			}
			r = fork();
			if (r < 0) {
				debugf("forkerr: %d\n", r);
				exit();
			}
			*rightpipe = r;
			if (r == 0) {
				dup(p[0], 0);
				close(p[0]);
				close(p[1]);
				return parsecmd(argv, rightpipe);
			} else {
				dup(p[1], 1);
				close(p[1]);
				close(p[0]);
				return argc;
			}
			//user_panic("| not implemented");

			break;
		}
	}

	return argc;
}

void runcmd(char *s) {
	gettoken(s, 0);

	char *argv[MAXARGS];
	int rightpipe = 0;
	int argc = parsecmd(argv, &rightpipe);
	if (argc == 0) {
		return;
	}
	argv[argc] = 0;
	
	//////////
   	if (strcmp(argv[0], "pwd") == 0) {
		do_pwd(argc,argv);
		return;
	}
	
   	char resolved_cmd_path[MAXPATHLEN];
   	resolve_path(argv[0], resolved_cmd_path);
	////////////

	//int child = spawn(argv[0], argv);
	int child = spawn(resolved_cmd_path, argv);
	close_all();
	if (child >= 0) {
		wait(child);
	} else {
		debugf("spawn %s: %d\n", argv[0], child);
	}
	if (rightpipe) {
		wait(rightpipe);
	}
	exit();
}

void readline(char *buf, u_int n) {
	int r;
	for (int i = 0; i < n; i++) {
		if ((r = read(0, buf + i, 1)) != 1) {
			if (r < 0) {
				debugf("read error: %d\n", r);
			}
			exit();
		}
		if (buf[i] == '\b' || buf[i] == 0x7f) {
			if (i > 0) {
				i -= 2;
			} else {
				i = -1;
			}
			if (buf[i] != '\b') {
				printf("\b");
			}
		}
		if (buf[i] == '\r' || buf[i] == '\n') {
			buf[i] = 0;
			return;
		}
	}
	debugf("line too long\n");
	while ((r = read(0, buf, 1)) == 1 && buf[0] != '\r' && buf[0] != '\n') {
		;
	}
	buf[0] = 0;
}

char buf[1024];

void usage(void) {
	printf("usage: sh [-ix] [script-file]\n");
	exit();
}

int main(int argc, char **argv) {
	int r;
	int interactive = iscons(0);
	int echocmds = 0;
	printf("\n:::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n");
	printf("::                                                         ::\n");
	printf("::                     MOS Shell 2024                      ::\n");
	printf("::                                                         ::\n");
	printf(":::::::::::::::::::::::::::::::::::::::::::::::::::::::::::::\n");
	ARGBEGIN {
	case 'i':
		interactive = 1;
		break;
	case 'x':
		echocmds = 1;
		break;
	default:
		usage();
	}
	ARGEND

	if (argc > 1) {
		usage();
	}
	if (argc == 1) {
		close(0);
		if ((r = open(argv[0], O_RDONLY)) < 0) {
			user_panic("open %s: %d", argv[0], r);
		}
		user_assert(r == 0);
	}
	for (;;) {
		if (interactive) {
			printf("\n$ ");
		}
		readline(buf, sizeof buf);

		if (buf[0] == '#') {
			continue;
		}
		if (echocmds) {
			printf("# %s\n", buf);
		}

		char temp_buf[1024];
		char *p;
		strcpy(temp_buf, buf);
		gettoken(temp_buf, &p);
		if (gettoken(0,&p) != 'w') {
			continue;
		}

		char *argv_cmd[MAXARGS];
		
		if (strcmp(p, "cd") == 0) {
			int argc_cmd = 1;
			argv_cmd[0] = p;
			while(gettoken(0, &p) == 'w') {
				if (argc_cmd < MAXARGS - 1) {
					argv_cmd[argc_cmd++]= p;
				}
			}
			argv_cmd[argc_cmd] = NULL;
			do_cd(argc_cmd, argv_cmd);
			continue;
		}

		if ((r = fork()) < 0) {
			user_panic("fork: %d", r);
		}
		if (r == 0) {
			runcmd(buf);
			exit();
		} else {
			wait(r);
		}
		
	}
	return 0;
}
