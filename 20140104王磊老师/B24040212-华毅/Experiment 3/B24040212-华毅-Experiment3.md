# Experiment 3　C 程序设计实验报告

学号：B24040212　　姓名：华毅　　实验日期：2026-12-17

## 一、实验目的（Objective）

通过编写和调试三个 C 程序，巩固 C 语言的基本语法，掌握标准 I/O、目录遍历和工作目录切换的用法，理解编译与链接的区别。

## 二、实验要求（Requirement）

1. 采用标准 I/O 库显示指定文本文件的内容。
2. 显示当前目录下的所有文件名，包括隐藏文件。
3. 改变当前进程的工作目录，输出切换前后的路径。

三个程序均使用 make 构建。每个源文件先编译成 .o 文件，再链接成可执行文件。Makefile 还需提供清理中间文件的功能。

## 三、实验环境

| 项目 | 内容 |
| --- | --- |
| 宿主机 | Windows，VMware Workstation（NAT 模式） |
| 客户机 | Ubuntu 26.04 LTS，7.0.0-38-generic x86_64 |
| 登录方式 | 通过 SSH 登录 vip@192.168.140.128 |
| Shell | GNU Bash 5.3.9(1)-release |
| 编译与构建工具 | GCC 15.2.0，GNU Make 4.4.1 |
| 实验目录 | /home/vip/exp3/src |

### 程序清单

| 源文件 | 中间文件 | 运行示例 |
| --- | --- | --- |
| showfile.c | showfile.o | ./showfile sample.txt |
| listdir.c | listdir.o | ./listdir |
| chdir_demo.c | chdir_demo.o | ./chdir_demo .. |

源文件、Makefile 和测试文本 sample.txt 放在 src 目录下。图 1 至图 5 是将 Ubuntu 虚拟机的实际运行记录在 Windows 终端回放后截取的画面。

## 四、实验步骤与结果

### （1）用 make 分步编译与链接

在 `src` 目录下执行 `make`，默认目标 `all` 构建三个程序。也可以执行 `make showfile`、`make listdir` 或 `make chdir_demo`，分别构建对应的程序。

[Makefile](src/Makefile)

~~~makefile
CC = gcc
CFLAGS = -std=c17 -Wall -Wextra -Wpedantic
PROGRAMS = showfile listdir chdir_demo
OBJECTS = $(addsuffix .o,$(PROGRAMS))

.PHONY: all clean
all: $(PROGRAMS)

$(PROGRAMS): %: %.o
	$(CC) $(LDFLAGS) -o $@ $< $(LDLIBS)

%.o: %.c
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

clean:
	$(RM) $(OBJECTS)
~~~

~~~console
vip@ubuntu:~/exp3/src$ whoami; hostname; date +%F
vip
ubuntu
2026-12-17
vip@ubuntu:~/exp3/src$ gcc --version | head -1
gcc (Ubuntu 15.2.0-16ubuntu1) 15.2.0
vip@ubuntu:~/exp3/src$ make --version | head -1
GNU Make 4.4.1
vip@ubuntu:~/exp3/src$ make
gcc  -std=c17 -Wall -Wextra -Wpedantic -c showfile.c -o showfile.o
gcc  -o showfile showfile.o
gcc  -std=c17 -Wall -Wextra -Wpedantic -c listdir.c -o listdir.o
gcc  -o listdir listdir.o
gcc  -std=c17 -Wall -Wextra -Wpedantic -c chdir_demo.c -o chdir_demo.o
gcc  -o chdir_demo chdir_demo.o
vip@ubuntu:~/exp3/src$ ls *.o
chdir_demo.o  listdir.o  showfile.o
vip@ubuntu:~/exp3/src$ make
make: Nothing to be done for 'all'.
vip@ubuntu:~/exp3/src$ exit
~~~

![图 1　三个程序的编译、链接及再次执行 make 的结果](images/exp3-1-build.png)

*图 1　三个程序的编译、链接及再次执行 make 的结果*

以 `showfile` 为例，`gcc` 加上 `-c` 后先生成 `showfile.o`，下一条 `gcc` 命令将它链接成 `showfile`。规则中的 `$<` 表示第一个依赖文件，`$@` 表示当前目标。三个 `.o` 文件均可见，未修改源码时再次执行 `make`，无需重新构建。

### （2）用标准 I/O 显示文本文件

用 `fopen` 以只读方式打开文件，循环调用 `fgetc` 和 `putchar`。用 `int` 保存返回值，便于区分字节值和 `EOF`。循环结束后用 `ferror` 检查是否发生了读错误。

[showfile.c](src/showfile.c)

~~~c
#include <stdio.h>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s FILE\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror(argv[1]);
        return 1;
    }

    int ch;
    while ((ch = fgetc(fp)) != EOF) {
        if (putchar(ch) == EOF) {
            perror("putchar");
            fclose(fp);
            return 1;
        }
    }
    if (ferror(fp)) {
        perror("fgetc");
        fclose(fp);
        return 1;
    }
    if (fclose(fp) == EOF || fflush(stdout) == EOF) {
        perror("fclose/fflush");
        return 1;
    }
    return 0;
}
~~~

~~~console
vip@ubuntu:~/exp3/src$ ./showfile sample.txt
B24040212  华毅
Experiment 3: C programming
使用标准 I/O 读取文本文件。
vip@ubuntu:~/exp3/src$ ./showfile sample.txt | cmp - sample.txt && echo MATCH
MATCH
vip@ubuntu:~/exp3/src$ ./showfile /dev/null | wc -c
0
vip@ubuntu:~/exp3/src$ ./showfile missing.txt
missing.txt: No such file or directory
vip@ubuntu:~/exp3/src$ echo $?
1
vip@ubuntu:~/exp3/src$ exit
~~~

![图 2　显示中英文文本，核对输出并测试空输入与无效路径](images/exp3-2-showfile.png)

*图 2　显示中英文文本，核对输出并测试空输入与无效路径*

`cmp` 逐字节比较输出和 `sample.txt`，结果为 `MATCH`。读取 `/dev/null` 时输出 0 字节。打开不存在的 `missing.txt` 时，程序给出错误提示并返回 1。

### （3）显示当前目录下的所有文件名

用 `opendir(".")` 打开当前目录，逐项读取并输出 `d_name`。每次调用 `readdir` 前把 `errno` 清零，返回 `NULL` 时可据此区分读完和出错。最后调用 `closedir` 关闭目录流。

[listdir.c](src/listdir.c)

~~~c
#include <dirent.h>
#include <errno.h>
#include <stdio.h>

int main(void)
{
    DIR *dir = opendir(".");
    if (dir == NULL) {
        perror("opendir");
        return 1;
    }

    int status = 0;
    for (;;) {
        errno = 0;
        struct dirent *entry = readdir(dir);
        if (entry == NULL) {
            if (errno != 0) {
                perror("readdir");
                status = 1;
            }
            break;
        }
        if (puts(entry->d_name) == EOF) {
            perror("puts");
            status = 1;
            break;
        }
    }
    if (closedir(dir) == -1 || fflush(stdout) == EOF) {
        perror("closedir/fflush");
        status = 1;
    }
    return status;
}
~~~

~~~console
vip@ubuntu:~/exp3/src$ mkdir -p demo/subdir
vip@ubuntu:~/exp3/src$ cd demo
vip@ubuntu:~/exp3/src/demo$ touch .hidden note.txt "two words.txt"
vip@ubuntu:~/exp3/src/demo$ ../listdir | sort
.
..
.hidden
note.txt
subdir
two words.txt
vip@ubuntu:~/exp3/src/demo$ diff <(../listdir | sort) <(ls -1a | sort)
vip@ubuntu:~/exp3/src/demo$ echo $?
0
vip@ubuntu:~/exp3/src/demo$ exit
~~~

![图 3　将目录遍历结果与 ls -1a 的输出排序后比较](images/exp3-3-listdir.png)

*图 3　将目录遍历结果与 ls -1a 的输出排序后比较*

在 `demo` 中读到了 6 个目录项，包括 `.`、`..`、隐藏文件 `.hidden` 和子目录 `subdir`。带空格的 `two words.txt` 完整占一行。排序后 `diff` 没有输出，退出状态为 0。

### （4）改变当前进程的工作目录

程序先用 `getcwd` 取得起始路径，再用 `chdir` 切换到参数指定的目录。切换成功后，再次调用 `getcwd` 显示新路径。在 Shell 中用两次 `pwd` 对照程序运行前后的目录。

[chdir_demo.c](src/chdir_demo.c)

~~~c
#define _POSIX_C_SOURCE 200809L
#include <limits.h>
#include <stdio.h>
#include <unistd.h>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s DIRECTORY\n", argv[0]);
        return 1;
    }

    char path[PATH_MAX];
    if (getcwd(path, sizeof path) == NULL) {
        perror("getcwd");
        return 1;
    }
    printf("Before: %s\n", path);
    if (chdir(argv[1]) == -1) {
        perror(argv[1]);
        return 1;
    }
    if (getcwd(path, sizeof path) == NULL) {
        perror("getcwd");
        return 1;
    }
    printf("After:  %s\n", path);
    return 0;
}
~~~

~~~console
vip@ubuntu:~/exp3/src$ pwd
/home/vip/exp3/src
vip@ubuntu:~/exp3/src$ ./chdir_demo demo
Before: /home/vip/exp3/src
After:  /home/vip/exp3/src/demo
vip@ubuntu:~/exp3/src$ pwd
/home/vip/exp3/src
vip@ubuntu:~/exp3/src$ ./chdir_demo /tmp
Before: /home/vip/exp3/src
After:  /tmp
vip@ubuntu:~/exp3/src$ ./chdir_demo missing
Before: /home/vip/exp3/src
missing: No such file or directory
vip@ubuntu:~/exp3/src$ echo $?
1
vip@ubuntu:~/exp3/src$ exit
~~~

![图 4　分别测试相对路径、绝对路径和不存在的目录](images/exp3-4-chdir.png)

*图 4　分别测试相对路径、绝对路径和不存在的目录*

传入 `demo` 后，程序进入 `/home/vip/exp3/src/demo`。传入绝对路径 `/tmp` 也能成功。两次 `pwd` 均输出 `/home/vip/exp3/src`，说明子进程切换目录不影响父 Shell。传入 `missing` 时，`chdir` 失败，程序返回 1。

### （5）清理中间文件并复测

执行 `make clean` 前先列出 `.o` 文件，清理后用 `find` 统计剩余数量，再运行三个程序。`clean` 声明为伪目标，即使出现名为 `clean` 的文件也会执行清理命令。

~~~console
vip@ubuntu:~/exp3/src$ ls *.o
chdir_demo.o  listdir.o  showfile.o
vip@ubuntu:~/exp3/src$ make clean
rm -f showfile.o listdir.o chdir_demo.o
vip@ubuntu:~/exp3/src$ find . -name '*.o' | wc -l
0
vip@ubuntu:~/exp3/src$ ls -l showfile listdir chdir_demo
-rwxrwxr-x 1 vip vip 16208 Dec 17 18:23 chdir_demo
-rwxrwxr-x 1 vip vip 16272 Dec 17 18:23 listdir
-rwxrwxr-x 1 vip vip 16344 Dec 17 18:23 showfile
vip@ubuntu:~/exp3/src$ ./showfile sample.txt | cmp - sample.txt && echo MATCH
MATCH
vip@ubuntu:~/exp3/src$ diff <(./listdir | sort) <(ls -1a | sort)
vip@ubuntu:~/exp3/src$ echo $?
0
vip@ubuntu:~/exp3/src$ ./chdir_demo ..
Before: /home/vip/exp3/src
After:  /home/vip/exp3
vip@ubuntu:~/exp3/src$ exit
~~~

![图 5　清理后 .o 文件数为 0，三个可执行文件仍能运行](images/exp3-5-clean.png)

*图 5　清理后 .o 文件数为 0，三个可执行文件仍能运行*

清理命令只删除 `OBJECTS` 中列出的三个文件。复测时文本比较仍输出 `MATCH`，目录比较返回 0，`chdir_demo ..` 成功进入 `/home/vip/exp3`。

| 补充测试 | 实际结果 |
| --- | --- |
| 空文件、末行无换行符的文本 | 与原文件逐字节比较，均一致。 |
| 把目录传给 showfile | 读操作报错，退出状态非零。 |
| 把普通文件传给 chdir_demo | 切换失败，程序报告路径类型错误。 |
| 分别构建单个目标后清理 | 对应的 .o 被删除，可执行文件保留。 |

## 五、实验小结

这次实验中，单看终端输出很难判断文件末尾是否多了一个换行。把 showfile 的输出送给 cmp 逐字节比较，就能发现这类差异。目录项的返回顺序则没有保证，所以比较文件名时要先将两组结果排序。

程序内的 getcwd 和 Shell 中的 pwd 给出了不同的路径，因为它们查询的是各自进程的工作目录。要让当前 Shell 留在新目录，需要在这个 Shell 中执行内建命令 cd。
