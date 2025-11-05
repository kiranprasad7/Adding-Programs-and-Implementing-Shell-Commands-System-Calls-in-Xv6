#include "types.h"
#include "stat.h"
#include "user.h"
#include "fs.h"

char*
fmtname(char *path, int type_of_file)
{
  static char buf[DIRSIZ+1];
  char *p;

  // Find first character after last slash.
  for(p=path+strlen(path); p >= path && *p != '/'; p--)
    ;
  p++;

  // Return blank-padded name.
  if(strlen(p) >= DIRSIZ)
    return p;
  memmove(buf, p, strlen(p));

  if(type_of_file==1)
  {
    memset(buf+strlen(p), ' ', DIRSIZ-strlen(p)-1);
    buf[strlen(p)] = '/';
  }
  else
  {
    memset(buf+strlen(p), ' ', DIRSIZ-strlen(p));
    buf[DIRSIZ] = '\0';
  }
  return buf;
}

void
ls(char *path,int hide)
{
  char buf[512], *p;
  int fd;
  struct dirent de;
  struct stat st;

  if((fd = open(path, 0)) < 0){
    printf(2, "ls: cannot open %s\n", path);
    return;
  }

  if(fstat(fd, &st) < 0){
    printf(2, "ls: cannot stat %s\n", path);
    close(fd);
    return;
  }

  switch(st.type){
  case T_FILE:
    printf(1, "%s %d %d %d\n", fmtname(path,0), st.type, st.ino, st.size);
    break;

  case T_DIR:
    if(strlen(path) + 1 + DIRSIZ + 1 > sizeof buf){
      printf(1, "ls: path too long\n");
      break;
    }
    strcpy(buf, path);
    p = buf+strlen(buf);
    *p++ = '/';
    while(read(fd, &de, sizeof(de)) == sizeof(de)){
      if(de.inum == 0)
        continue;
      memmove(p, de.name, DIRSIZ);
      p[DIRSIZ] = 0;
      if(stat(buf, &st) < 0){
        printf(1, "ls: cannot stat %s\n", buf);
        continue;
      }

   if(hide==1)
   {
       
       if(st.type==T_DIR)
         printf(1, "%s %d %d %d\n", fmtname(buf,1), st.type, st.ino, st.size);
       else
        printf(1, "%s %d %d %d\n", fmtname(buf,0), st.type, st.ino, st.size);
   }

  else if(hide == 0 && de.name[0]!='.')
  {

    if(st.type==T_DIR)
         printf(1, "%s %d %d %d\n", fmtname(buf,1), st.type, st.ino, st.size);
       else
        printf(1, "%s %d %d %d\n", fmtname(buf,0), st.type, st.ino, st.size);

  }
      //printf(1, "%s %d %d %d\n", fmtname(buf), st.type, st.ino, st.size);
    }
    break;
  }
  close(fd);
}

int
main(int argc, char *argv[])
{
  int i;

  if(argc < 2){
    ls(".",0);
    exit();
  }

  int tmp=1,hide=0;

  if(strcmp(argv[1],"-a")==0 && argc==2)
  {
    ls(".",1);
    exit();
  }
  else if(strcmp(argv[1],"-a")==0)
  {
    tmp=2;
    hide=1;
  }

  for(i=tmp; i<argc; i++)
  {
    printf(1,"%s:\n",argv[i]);
    ls(argv[i],hide);
    printf(1,"\n");
    
  }
  exit();
}

