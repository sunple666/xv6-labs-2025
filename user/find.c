#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"
#include "kernel/fs.h"
#include "kernel/fcntl.h"
#include "kernel/param.h"

int exec_mode = 0;
char **exec_args;
int exec_argc;

void run_command(char *path)
{
  char *args[MAXARG];
  int i;
  int pid;

  // 把 -exec 后的原始命令参数复制进 args
  for(i = 0; i < exec_argc; i++){
    args[i] = exec_args[i];
  }

  // 把找到的文件路径追加到最后
  args[i] = path;

  args[i + 1] = 0;

  pid = fork();

  if(pid == 0){
    exec(args[0], args);
  }
  else if(pid > 0){
    wait(0);
  }
  else {
    fprintf(2, "find: fork failed\n");
  }
}

void find(char *path, char *name)
{
  char buf[512];
  char *p;
  int fd;
  struct dirent de;
  struct stat st;

  fd = open(path, O_RDONLY);
  if(fd < 0){
    return;
  }

  if(fstat(fd, &st) < 0){
    close(fd);
    return;
  }

  // 如果不是目录，就不继续寻找
  if(st.type != T_DIR){
    close(fd);
    return;
  }

  strcpy(buf, path);
  p = buf + strlen(buf);
  *p++ = '/';

  while(read(fd, &de, sizeof(de)) == sizeof(de)){
    if(de.inum == 0){
      continue;
    }

    memmove(p, de.name, DIRSIZ);
    p[DIRSIZ] = '\0';

    if(strcmp(p, ".") == 0 || strcmp(p, "..") == 0){
      continue;
    }

    if(stat(buf, &st) < 0){
      continue;
    }

    if(st.type == T_DIR){
      find(buf, name);
    }
    else {
      if(strcmp(p, name) == 0){
        if(exec_mode==0){
          printf("%s\n", buf);
        }
        else{
          run_command(buf);
        }
      }
    }
  }

  close(fd);
}

int main(int argc, char *argv[])
{
  if(argc == 3){
    exec_mode=0;
  }
  else if(argc >= 5 && strcmp(argv[3], "-exec") == 0){
    exec_mode = 1;
    exec_args = &argv[4];
    exec_argc = argc - 4;
  }
  else {
    fprintf(2, "usage: find path name [-exec command ...]\n");
    exit(1);
  }
  find(argv[1], argv[2]);
}