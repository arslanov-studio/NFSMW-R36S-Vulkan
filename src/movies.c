// Optional PAL/NTSC fallback for the Linux game file loader.
// Only read requests for missing videos in the configured MOVIES directory.
// Never rename, rewrite or duplicate the user's game data.
#define _GNU_SOURCE
#include <fcntl.h>
#include <errno.h>
#include <sys/stat.h>
#include <stdarg.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <limits.h>
#include <dirent.h>
#include "movie_audio.h"

static int alternate(const char *path, int flags){
 const char *name=strrchr(path,'/');
 if(!name || !name[1])return -1;
 size_t length=strlen(++name);
 if(length<9||length>NAME_MAX||strcasecmp(name+length-4,".vp6"))return -1;
 const char *base=getenv("MW092_MOVIES");
 if(!base || base[0]!='/' || (size_t)(name-path-1)!=strlen(base) || strncmp(path,base,strlen(base)))return -1;
 const char *from="_ntsc.vp6", *to="_pal.vp6";
 if(strcasecmp(name+length-9,from)){
    if(strcasecmp(name+length-8,to))return -1;
    from="_pal.vp6";to="_ntsc.vp6";
 }
 size_t prefix=length-strlen(from);
 if(!prefix)return -1;
 DIR *d=opendir(base);if(!d)return -1;
 struct dirent *de;int fd=-1;
 while((de=readdir(d))){
    if(strncasecmp(name,de->d_name,prefix)||strcasecmp(de->d_name+prefix,to))continue;
    struct stat st;
    if(fstatat(dirfd(d),de->d_name,&st,AT_SYMLINK_NOFOLLOW) || !S_ISREG(st.st_mode) || st.st_size<32)continue;
    fd=openat(dirfd(d),de->d_name,flags|O_NOFOLLOW);
    if(fd>=0){fprintf(stderr,"[MW092] movie %s -> %s (%lld bytes)\n",name,de->d_name,(long long)st.st_size);break;}
 }
 closedir(d);return fd;
}
int open(const char *path,int flags,...){
 mode_t mode=0;
 if((flags&O_CREAT)||(flags&O_TMPFILE)==O_TMPFILE){
    va_list ap;va_start(ap,flags);mode=va_arg(ap,mode_t);va_end(ap);
 }
 if((flags&O_ACCMODE)==O_RDONLY && !(flags&(O_CREAT|O_TRUNC|O_EXCL|O_DIRECTORY|O_PATH|O_APPEND))){
    size_t n=strlen(path);
    if(n>4 && !strcasecmp(path+n-4,".vp6") && getenv("MW092_SKIP")){
       const char *base=getenv("MW092_MOVIES"),*name=strrchr(path,'/');
       if(base && base[0]=='/' && name && (size_t)(name-path)==strlen(base) && !strncmp(path,base,strlen(base))){
          fprintf(stderr,"[MW092] skip %s\n",name+1);
          errno=ENOENT;return -1;
       }
    }
 }
 int fd=openat(AT_FDCWD,path,flags,mode);
 if(fd<0 && errno==ENOENT && (flags&O_ACCMODE)==O_RDONLY &&
    !(flags&(O_CREAT|O_TRUNC|O_EXCL|O_DIRECTORY|O_PATH|O_APPEND))){
    fd=alternate(path,flags);
    if(fd<0)errno=ENOENT;
 }
 prefetch(fd,path,flags);
 return fd;
}
