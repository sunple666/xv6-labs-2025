#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/fcntl.h"
#include "user/user.h"

/* 当前解析状态 */
enum {
  OUTSIDE,  // 位于分隔符之后
  NUMBER,   // 正在读取合法数字
  INVALID   // 当前字段包含非法字符
};

/* 判断并输出符合要求的数字 */
void check_number(int state, int value)
{
  if(state == NUMBER){
    if(value % 5 == 0 || value % 6 == 0){
        printf("%d\n",value);
    }
  }
}

/* 处理一个已经打开的文件 */
void sixfive(int fd)
{
  char c;
  int n;
  int state = OUTSIDE;
  int value = 0;

  while((n = read(fd, &c, 1)) > 0){

    /* 情况一：当前字符是合法分隔符 */
    if(strchr(" -\r\t\n./,", c) != 0){
      check_number(state,value);
      state = OUTSIDE;
      value = 0;
    }

    /* 情况二：当前字符是数字 */
    else if(c >= '0' && c <= '9'){

      if(state == OUTSIDE){
        state = NUMBER;
        value = c-'0';
      }
      else if(state == NUMBER){
        value = value *10 + c-'0';
      }

    }

    /* 情况三：字母等非法字符 */
    else {
      state = INVALID;
      value = 0;
    }
  }

  check_number(state,value);

  if(n < 0){
    exit(1);
  }
}

int main(int argc, char *argv[])
{
  int fd;
  int i;

  if(argc < 2){
    exit(1);
  }

  for(i = 1; i < argc; i++){
    fd = open(argv[i], O_RDONLY);

    if(fd < 0){
      exit(1);
    }

    sixfive(fd);
    close(fd);
  }

  exit(0);
}