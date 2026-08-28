#include "kernel/types.h"
#include "kernel/fcntl.h"
#include "user/user.h"
#include "kernel/riscv.h"

static int
looks_like_secret(char *s)
{
  int i;

  if(s[0] == 0)
    return 0;
  for(i = 0; s[i]; i++){
    char c = s[i];
    if(!((c >= '0' && c <= '9') ||
         (c >= 'a' && c <= 'z') ||
         (c >= 'A' && c <= 'Z')))
      return 0;
  }
  return 1;
}

int
main(int argc, char *argv[])
{
  char *mem;
  char *end;
  const char *marker = "This may help.";

  mem = sbrk(64 * PGSIZE);
  if(mem == (char *)-1)
    exit(1);

  end = mem + 64 * PGSIZE;
  for(char *p = mem; p + 16 < end; p++){
    if(strcmp(p, marker) == 0 && looks_like_secret(p + 16)){
      printf("%s\n", p + 16);
      exit(0);
    }
  }

  exit(0);
}
