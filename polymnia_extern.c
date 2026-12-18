/*============================----beg-of-source---============================*/
#include  "polymnia.h"



/*===[[ GNU GENERAL PUBLIC LICENSE (GPL) ]]===================================*/
/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */

#define  P_COPYRIGHT   \
   "copyright (c) 2019 robert.s.heatherly at balsashrike at gmail dot com"

#define  P_LICENSE     \
   "the only place you could have gotten this code is my github, my website,¦"   \
   "or illegal sharing. given that, you should be aware that this is GPL licensed."

#define  P_COPYLEFT    \
   "the GPL COPYLEFT REQUIREMENT means any modifications or derivative works¦"   \
   "must be released under the same GPL license, i.e, must be free and open."

#define  P_INCLUDE     \
   "the GPL DOCUMENTATION REQUIREMENT means that you must include the original¦" \
   "copyright notice and the full licence text with any resulting anything."

#define  P_AS_IS       \
   "the GPL NO WARRANTY CLAUSE means the software is provided without any¦"      \
   "warranty and the author cannot be held liable for damages."

#define  P_THEFT    \
   "if you knowingly violate the spirit of these ideas, i suspect you might¦"    \
   "find any number of freedom-minded hackers may take it quite personally ;)"

/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */
/*===[[ GNU GENERAL PUBLIC LICENSE (GPL) ]]===================================*/



/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */
#define  P_OBJECTIVE   \
   "polymnia_extern.c is focused on evaluating the integration of functions with¦"    \
   "local, global, and external elements in terms of those needed and those that¦"    \
   "are in turn provided for." 

/*-----  ----------------  ·········1·········2·········3·········4·········5·········*/
#define  P_IMPORTANCE     "m (moderate) added to already existing structures"
#define  P_COMPLEXITY     "´ (simple)   just parsing data and assigning values"


static char  *s_inputs  = " getc getchar gets ungetc scanf vscanf scanf vscanf ";
static char  *s_readers = " fopen freopen fclose fgetc fgets fscanf vfscanf ftell stello fseek fseeko fgetpos fsetpos rewind ";
static char  *s_outputs = " putc putchar puts printf vprintf printf vprintf ";
static char  *s_writers = " fflush fputc fputs fprintf vfprintf fprintf vfprintf ";
static char  *s_breads  = " fread ";
static char  *s_bwrites = " fwrite ";
static char  *s_memory  = " malloc calloc realloc free memset memcpy memmove memcmp memchr ";
static char  *s_filesys = " remove rename tmpfile tmpnam dup dup2 getwd lockf read readlink stat lstat fstat access chmod chown ";
static char  *s_systems = " getenv system gedgroups gethostid getlogin getlogin_r getopt getpgid pipe pread pwrite ";
static char  *s_process = " execl execle execlp execv execve execvp fork vfork nice pause wait waitpid waitid kill clone signal sigaction wait4 getpgid getpgrp getegid geteuid getgid getpid getppid getsid getuid setegid seteuid setgid setpgid setpgrp setregid setreuid setsid ";

static char  *s_uid     = " getuid geteuid getresuid getpwuid getpwuid_r setuid seteuid setreuid setresuid   euidaccess ";
static char  *s_gid     = " getgid getegid getresgid getgrgid getgrgid_r setgid setegid setregid setresgid   getpgid group_member initgroups getgrouplist getgroups setgroups ";
static char  *s_secure  = " chown chmod fchown fchownat fchmod lchown lchmod chroot ";

/*>                                                                                   <* 
 *> #define     P_DEPSTDC   "stdio,stdlib,string,math"                  (a)           <* 
 *> #define     P_DEPPOSIX  "unistd,dirent,sys/stat"                    (p)           <* 
 *> #define     P_DEPSECURE "´"                                         (s)           <* 
 *> #define     P_DEPEXTEND "´"                                         (x)           <* 
 *> #define     P_DEPCORE   "yLOG,yURG,ySTR,yENV"                       (C)           <* 
 *> #define     P_DEPVIKEY  "´"                                         (V)           <* 
 *> #define     P_DEPGRAPH  "´"                                         (G)           <* 
 *> #define     P_DEPOTHER  "ySORT,yJOBS,ySCORE,yAUDIT,yREGEX"          (O)           <* 
 *> #define     P_DEPSOLO   "yDLST_solo,yEXEC_solo"                     (~)           <* 
 *> #define     P_DEPALIEN  "´"                                         (!)           <* 
 *>                                                                                   <*/

static char   s_print         [LEN_RECD] = "";

static tELIB  *s_head   = NULL;
static int     s_count  = 0;


static struct {
   char        h_name      [LEN_LABEL];
   char        h_group;                 /* as categorized in P_headers */
   char        h_cat;
} s_libs [LEN_FULL] = {
   /*---(ansi 89/90)---------------------*/
   { "assert.h"           , 'a' , 'C'  },
   { "ctype.h"            , 'a' , 'C'  },
   { "errno.h"            , 'a' , 'C'  },
   { "float.h"            , 'a' , 'C'  },
   { "limits.h"           , 'a' , 'C'  },
   { "locale.h"           , 'a' , 'C'  },
   { "math.h"             , 'a' , 'C'  },
   { "setjmp.h"           , 'a' , 'C'  },
   { "signal.h"           , 'a' , 'C'  },
   { "stdarg.h"           , 'a' , 'C'  },
   { "stddef.h"           , 'a' , 'C'  },
   { "stdio.h"            , 'a' , 'C'  },
   { "stdlib.h"           , 'a' , 'C'  },
   { "string.h"           , 'a' , 'C'  },
   { "time.h"             , 'a' , 'C'  },
   /*---(posix 95/99)--------------------*/
   { "complex.h"          , 'p' , 'C'  },
   { "fenv.h"             , 'p' , 'C'  },
   { "inttypes.h"         , 'p' , 'C'  },
   { "iso646.h"           , 'p' , 'C'  },
   { "stdbool.h"          , 'p' , 'C'  },
   { "stdint.h"           , 'p' , 'C'  },
   { "tgmath.h"           , 'p' , 'C'  },
   { "wchar.h"            , 'p' , 'C'  },
   { "wctype.h"           , 'p' , 'C'  },
   /*---(posix 11/23)--------------------*/
   { "stdalign.h"         , 'p' , 'C'  },
   { "stdatomic.h"        , 'p' , 'C'  },
   { "stdbit.h"           , 'p' , 'C'  },
   { "stdckdint.h"        , 'p' , 'C'  },
   { "stdnoreturn.h"      , 'p' , 'C'  },
   { "threads.h"          , 'p' , 'C'  },
   { "uchar.h"            , 'p' , 'C'  },
   /*---(posix other)--------------------*/
   { "unistd.h"           , 'p' , 'C'  },
   { "pthread.h"          , 'p' , 'C'  },
   { "fcntl.h"            , 'p' , 'C'  },
   { "dirent.h"           , 'p' , 'C'  },
   { "sys/socket.h"       , 'p' , 'C'  },
   { "sys/mman.h"         , 'p' , 'C'  },
   { "semaphore.h"        , 'p' , 'C'  },
   { "regex.h"            , 'p' , 'C'  },
   { "dlfcn.h"            , 'p' , 'C'  },
   { "sys/stat.h"         , 'p' , 'C'  },
   { "utime.h"            , 'p' , 'C'  },
   /*---(other)--------------------------*/
   { "arpa/inet.h"        , 'x' , 'C'  },
   { "cpio.h"             , 'x' , 'C'  },
   { "devctl.h"           , 'x' , 'C'  },
   { "endian.h"           , 'x' , 'C'  },
   { "fmtmsg.h"           , 'x' , 'C'  },
   { "ftw.h"              , 'x' , 'C'  },
   { "glob.h"             , 'x' , 'C'  },
   { "iconv.h"            , 'x' , 'C'  },
   { "langinfo.h"         , 'x' , 'C'  },
   { "libgen.h"           , 'x' , 'C'  },
   { "libintl.h"          , 'x' , 'C'  },
   { "monetary.h"         , 'x' , 'C'  },
   { "mqueue.h"           , 'x' , 'C'  },
   { "ndbm.h"             , 'x' , 'C'  },
   { "net/if.h"           , 'x' , 'C'  },
   { "netdb.h"            , 'x' , 'C'  },
   { "netinet/in.h"       , 'x' , 'C'  },
   { "netinet/tcp.h"      , 'x' , 'C'  },
   { "nl_types.h"         , 'x' , 'C'  },
   { "poll.h"             , 'x' , 'C'  },
   { "sched.h"            , 'x' , 'C'  },
   { "search.h"           , 'x' , 'C'  },
   { "spawn.h"            , 'x' , 'C'  },
   { "strings.h"          , 'x' , 'C'  },
   { "stdopts.h"          , 'x' , 'C'  },
   { "sys/ipc.h"          , 'x' , 'C'  },
   { "sys/msg.h"          , 'x' , 'C'  },
   { "sys/resource.h"     , 'x' , 'C'  },
   { "sys/select.h"       , 'x' , 'C'  },
   { "sys/sem.h"          , 'x' , 'C'  },
   { "sys/shm.h"          , 'x' , 'C'  },
   { "sys/statvfs.h"      , 'x' , 'C'  },
   { "sys/time.h"         , 'x' , 'C'  },
   { "sys/times.h"        , 'x' , 'C'  },
   { "sys/types.h"        , 'x' , 'C'  },
   { "sys/uio.h"          , 'x' , 'C'  },
   { "sys/un.h"           , 'x' , 'C'  },
   { "sys/utsname.h"      , 'x' , 'C'  },
   { "sys/wait.h"         , 'x' , 'C'  },
   { "syslog.h"           , 'x' , 'C'  },
   { "tar.h"              , 'x' , 'C'  },
   { "termios.h"          , 'x' , 'C'  },
   { "trace.h"            , 'x' , 'C'  },
   { "ucontext.h"         , 'x' , 'C'  },
   { "ulimit.h"           , 'x' , 'C'  },
   { "wordexp.h"          , 'x' , 'C'  },
   { "net/if.h"           , 'x' , 'C'  },
   /*---(security)-----------------------*/
   { "pwd.h"              , 's' , 'C'  },
   { "grp.h"              , 's' , 'C'  },
   { "utmpx.h"            , 's' , 'C'  },
   { "yENV.h"             , 's' , 'y'  },
   { "ySEC.h"             , 's' , 'y'  },
   { "yAUDIT.h"           , 's' , 'y'  },
   /*---(heatherly core)-----------------*/
   { "yLOG.h"             , 'C' , '*'  },
   { "yURG.h"             , 'C' , '*'  },
   { "yVAR.h"             , 'C' , 'y'  },
   { "ySTR.h"             , 'C' , 'y'  },
   { "ySTR_solo.h"        , '~' , 'y'  },
   { "ySTR_uver.h"        , '~' , 'y'  },
   { "yENV.h"             , 'C' , 'y'  },
   { "yENV_solo.h"        , '~' , 'y'  },
   { "yENV_uver.h"        , '~' , 'y'  },
   /*---(heatherly vikey)----------------*/
   { "yMODE.h"            , 'V' , 'V'  },
   { "yKEYS.h"            , 'V' , 'V'  },
   { "yFILE.h"            , 'V' , 'V'  },
   { "yVIEW.h"            , 'V' , 'V'  },
   { "yMAP.h"             , 'V' , 'V'  },
   { "yCMD.h"             , 'V' , 'V'  },
   { "yMACRO.h"           , 'V' , 'V'  },
   { "ySRC.h"             , 'V' , 'V'  },
   { "yMARK.h"            , 'V' , 'V'  },
   /*---(graphics)-----------------------*/
   { "yVIHUB.h"           , 'G' , 'V'  },
   { "yVIHUB_solo.h"      , '~' , 'V'  },
   { "curses.h"           , 'G' , 'N'  },
   { "ncurses.h"          , 'G' , 'N'  },
   { "yVICURSES.h"        , 'G' , 'V'  },
   { "X.h"                , 'G' , 'X'  },
   { "Xlib.h"             , 'G' , 'X'  },
   { "Xutil.h"            , 'G' , 'X'  },
   { "Xatom.h"            , 'G' , 'X'  },
   { "keysym.h"           , 'G' , 'X'  },
   { "yX11.h"             , 'G' , 'Y'  },
   { "gl.h"               , 'G' , 'O'  },
   { "glx.h"              , 'G' , 'O'  },
   { "glu.h"              , 'G' , 'O'  },
   { "yVIOPENGL.h"        , 'G' , 'V'  },
   { "yCOLOR.h"           , 'G' , 'Y'  },
   { "yCOLOR_solo.h"      , '~' , 'Y'  },
   { "yFONT.h"            , 'G' , 'Y'  },
   { "yGLTEX.h"           , 'G' , 'Y'  },
   { "yGOD.h"             , 'G' , 'Y'  },
   /*---(heatherly other)----------------*/
   { "yASCII.h"           , 'O' , 'y'  },
   { "yCALC.h"            , 'O' , 'y'  },
   { "yDLST.h"            , 'O' , 'y'  },
   { "yDLST_solo.h"       , '~' , 'y'  },
   { "yEXEC.h"            , 'O' , 'y'  },
   { "yEXEC_solo.h"       , 'O' , 'y'  },
   { "yEXEC_uver.h"       , 'O' , 'y'  },
   { "yGOLEM.h"           , 'O' , 'y'  },
   { "yHUBLIN.h"          , 'O' , 'y'  },
   { "yJOBS.h"            , 'O' , 'y'  },
   { "yKINE.h"            , 'O' , 'y'  },
   { "yPARSE.h"           , 'O' , 'y'  },
   { "yREGEX.h"           , 'O' , 'y'  },
   { "yRPN.h"             , 'O' , 'y'  },
   { "ySCHED.h"           , 'O' , 'y'  },
   { "ySCORE.h"           , 'O' , 'y'  },
   { "ySHELL.h"           , 'O' , 'y'  },
   { "ySORT.h"            , 'O' , 'y'  },
   { "yTSAE.h"            , 'O' , 'y'  },
   { "yUNIT.h"            , 'O' , 'y'  },
   { "yWORLD.h"           , 'O' , 'y'  },
   /*---(end-of-list)--------------------*/
   { "end-of-list"        ,  0  , '-'  },
};



/*====================------------------------------------====================*/
/*===----                      library names                           ----===*/
/*====================------------------------------------====================*/
static void  o___LIBS____________o () { return; }

char
EXTERN__find_lib        (char a_header [LEN_LABEL], char *r_group, char *r_cat)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         i           =    0;
   /*---(default)------------------------*/
   if (r_group  != NULL)  *r_group  = '¢';
   if (r_cat    != NULL)  *r_cat    = '¢';
   /*---(defense)------------------------*/
   --rce;  if (a_header == NULL || a_header [0] == '\0')  return rce;
   /*---(walk table)---------------------*/
   for (i = 0; i < LEN_FULL; ++i) {
      /*---(filter)-------------------------*/
      if (s_libs [i].h_group  == 0)                   break;
      if (strcmp (s_libs [i].h_name, a_header) != 0)  continue;
      /*---(save-back)----------------------*/
      if (r_group  != NULL)  *r_group  = s_libs [i].h_group;
      if (r_cat    != NULL)  *r_cat    = s_libs [i].h_cat;
      /*---(complete)--------------------*/
      return 1;
      /*---(done)------------------------*/
   }
   /*---(trouble)------------------------*/
   return --rce;
}

char
EXTERN_find_lib         (char a_header [LEN_HUND], char r_header [LEN_LABEL], char *r_group, char *r_cat)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char       *p           = NULL;
   char       *pp          = NULL;
   char        x_header    [LEN_HUND]  = "";
   char        x_final     [LEN_LABEL] = "";
   char        x_group     =  '¢';
   char        x_cat       =  '¢';
   /*---(begin)--------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_header != NULL)  strcpy (r_header, "");
   if (r_group  != NULL)  *r_group  = '¢';
   if (r_cat    != NULL)  *r_cat    = '¢';
   /*---(defense)------------------------*/
   DEBUG_DATA   yLOG_point   ("a_header"  , a_header);
   --rce;  if (a_header == NULL || a_header [0] == '\0') {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_info    ("a_header"  , a_header);
   DEBUG_DATA   yLOG_point   ("r_header"  , a_header);
   --rce;  if (a_header == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_point   ("r_group"   , r_group);
   --rce;  if (r_group == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(search for divider)-------------*/
   ystrlcpy (x_header, a_header, LEN_HUND);
   p  = strrchr (x_header, '/');
   DEBUG_DATA   yLOG_point   ("p"         , p);
   DEBUG_DATA   yLOG_info    ("p"         , p);
   DEBUG_DATA   yLOG_point   ("x_header"  , x_header);
   DEBUG_DATA   yLOG_info    ("x_header"  , x_header);
   /*---(check for longer)---------------*/
   if (p  != NULL && p > x_header) {
      p [0] = '\0';
      DEBUG_DATA   yLOG_note    ("room for pp prefix");
      DEBUG_DATA   yLOG_info    ("x_header"  , x_header);
      pp = strrchr (x_header, '/');
      DEBUG_DATA   yLOG_point   ("pp"        , pp);
      DEBUG_DATA   yLOG_info    ("pp"        , pp);
      p [0] = '/';
      if (pp != NULL) ++pp;
      else            pp = x_header;
      ++p;
   }
   DEBUG_DATA   yLOG_point   ("p"         , p);
   DEBUG_DATA   yLOG_info    ("p"         , p);
   DEBUG_DATA   yLOG_point   ("pp"        , pp);
   DEBUG_DATA   yLOG_info    ("pp"        , pp);
   /*---(no prefixes)--------------------*/
   if (p == NULL) {
      DEBUG_DATA   yLOG_note    ("no prefix option only");
      ystrlcpy (r_header, a_header, LEN_LABEL);
      rc = EXTERN__find_lib (a_header, r_group, r_cat);
      DEBUG_DATA   yLOG_exit    (__FUNCTION__);
      return 1;
   }
   /*---(bare prefix)--------------------*/
   if (pp != NULL) {
      DEBUG_DATA   yLOG_note    ("attempt prefixed option");
      DEBUG_DATA   yLOG_info    ("pp"        , pp);
      ystrlcpy (x_final, pp, LEN_LABEL);
      rc = EXTERN__find_lib (x_final, &x_group, &x_cat);
      DEBUG_DATA   yLOG_info    ("x_final"   , x_final);
      DEBUG_DATA   yLOG_char    ("x_group"   , x_group);
   }
   /*---(bare prefix)--------------------*/
   if (strchr ("-¢", x_group) != NULL) {
      DEBUG_DATA   yLOG_note    ("if not, use unprefixed option");
      DEBUG_DATA   yLOG_info    ("p"         , p);
      ystrlcpy (x_final, p , LEN_LABEL);
      rc = EXTERN__find_lib (x_final, &x_group, &x_cat);
      DEBUG_DATA   yLOG_info    ("x_final"   , x_final);
      DEBUG_DATA   yLOG_char    ("x_group"   , x_group);
   }
   /*---(save-back)----------------------*/
   if (r_header != NULL)  ystrlcpy (r_header, x_final, LEN_LABEL);
   if (r_group  != NULL)  *r_group  = x_group;
   if (r_cat    != NULL)  *r_cat    = x_cat;
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                     small supporters                         ----===*/
/*====================------------------------------------====================*/
static void  o___SUPPORT_________o () { return; }

char
EXTERN__wipe             (tEXTERN *a_dst)
{
   if (a_dst == NULL)  return -1;
   DEBUG_DATA   yLOG_snote   ("wipe");
   /*---(master)------------*/
   a_dst->t_header [0] = '\0';
   a_dst->t_group      = '-';
   a_dst->t_name   [0] = '\0';
   a_dst->t_type       = '-';
   a_dst->t_cat        = '-';
   a_dst->t_sub        = '-';
   /*---(usage)-------------*/
   a_dst->t_total      = 0;
   a_dst->t_proj       = 0;
   a_dst->t_file       = 0;
   /*---(btree)-------------*/
   a_dst->t_btree      = NULL;
   /*---(done)--------------*/
   return 1;
}

char*
EXTERN__memory          (tEXTERN *a_ext)
{
   /*---(master)-------------------------*/
   yENV_check_beg    ();
   yENV_check_str    (a_ext->t_header);
   yENV_check_char   (a_ext->t_group);
   yENV_check_str    (a_ext->t_name);
   yENV_check_char   (a_ext->t_type);
   yENV_check_char   (a_ext->t_cat);
   yENV_check_char   (a_ext->t_sub);
   yENV_check_spacer ();
   yENV_check_num    (a_ext->t_total);
   yENV_check_num    (a_ext->t_proj);
   yENV_check_num    (a_ext->t_file);
   yENV_check_spacer ();
   yENV_check_ptr    (a_ext->t_btree);
   yENV_check_end    ();
   /*---(complete)-----------------------*/
   return yENV_check ();
}

char*
EXTERN__rando           (tEXTERN *a_dst)
{
   char        rce         =  -10;
   --rce;  if (a_dst == NULL)  return rce;
   /*---(master)-------------------------*/
   strcpy (a_dst->t_header     , "header");
   a_dst->t_group     = 's';
   strcpy (a_dst->t_name       , "name");
   a_dst->t_type      = 'a';
   a_dst->t_cat       = 'b';
   a_dst->t_sub       = 'd';
   /*---(usage)--------------------------*/
   a_dst->t_total     =   4;
   a_dst->t_proj      =   5;
   a_dst->t_file      =   6;
   /*---(btree)--------------------------*/
   a_dst->t_btree     = 0x07;
   /*---(complete)-----------------------*/
   return 0;
}



/*====================------------------------------------====================*/
/*===----                       memory allccation                      ----===*/
/*====================------------------------------------====================*/
static void  o___MEMORY__________o () { return; }

char EXTERN__new   (tEXTERN **r_new) { return yENV_new  ("ext" , sizeof (tEXTERN), r_new, NULL, '-', EXTERN__wipe); }
char EXTERN_force  (tEXTERN **r_new) { return yENV_new  ("ext" , sizeof (tEXTERN), r_new, NULL, 'y', EXTERN__wipe); }
char EXTERN__free  (tEXTERN **r_old) { return yENV_free ("ext" , r_old, NULL); }



/*====================------------------------------------====================*/
/*===----                       basic support                          ----===*/
/*====================------------------------------------====================*/
static void  o___ELIB____________o () { return; }

char
EXTERN__add             (char a_header [LEN_HUND], char a_name [LEN_TITLE], char a_type)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   tEXTERN    *x_new       = NULL;
   int         x_tries     =    0;
   /*---(begin)--------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_DATA   yLOG_point   ("a_header"  , a_header);
   --rce;  if (a_header == NULL || a_header [0] == '\0') {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_info    ("a_header"  , a_header);
   DEBUG_DATA   yLOG_point   ("a_name"    , a_name);
   --rce;  if (a_name   == NULL || a_name [0]   == '\0') {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_info    ("a_name"    , a_name);
   /*---(create file)--------------------*/
   rc = EXTERN__new (&x_new);
   DEBUG_DATA   yLOG_point   ("x_new"     , x_new);
   --rce;  if (x_new == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(populate)-----------------------*/
   DEBUG_DATA   yLOG_note    ("populate");
   EXTERN_find_lib (a_header, x_new->t_header, &(x_new->t_group), &(x_new->t_cat));
   ystrlcpy (x_new->t_name  , a_name  , LEN_TITLE);
   x_new->t_type   = a_type;
   EXTERN_set_sub  (x_new->t_header, x_new->t_name, &(x_new->t_cat), &(x_new->t_sub));
   /*---(into btree)---------------------*/
   rc = ySORT_hook (B_EXTERN, x_new, x_new->t_name, &x_new->t_btree);
   DEBUG_DATA   yLOG_value   ("btree"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
EXTERN_ctags_handler    (tFILE *a_file, char a_name [LEN_TITLE], char a_type, char a_scope, int a_line, char a_fname [LEN_TITLE], char a_detail [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;           /* return code for errors         */
   int         rc          =    0;           /* generic return code            */
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(add function)-------------------*/
   rc = EXTERN__add (a_fname, a_name, a_type);
   DEBUG_INPT   yLOG_value   ("add"       , rc);
   --rce;  if (rc < 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
EXTERN_load             (char a_name [LEN_PATH])
{
   int         rc          =    0;           /* generic return code            */
   int         i           =    0;
   tEXTERN    *x_extern    = NULL;
   char        x_entry     [LEN_RECD]  = "";
   int         c           =    0;
   EXTERN_purge ();
   rc = CTAGS_driver (NULL, 'X', EXTERN_ctags_handler, a_name);
   /*---(prepare for use)----------------*/
   ySORT_prepare   (B_EXTERN);
   EXTERN_by_cursor ('[', &x_extern, x_entry);
   while (x_extern != NULL) {
      /*> printf ("%4d) %s\n", c, x_entry);                                           <*/
      EXTERN_by_cursor ('>', &x_extern, x_entry);
      ++c;
   }
   return rc;
}



/*====================------------------------------------====================*/
/*===----                    clasifying externals                      ----===*/
/*====================------------------------------------====================*/
static void  o___CLASSIFY________o () { return; }

char
EXTERN_set_sub          (char a_header [LEN_LABEL], char a_name [LEN_TITLE], char *b_cat, char *r_sub)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        x_cat       =  '-';
   char        x_sub       =  '-';
   char        t           [LEN_HUND]  = "";
   /*---(begin)--------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (b_cat    != NULL)   x_cat    = *b_cat;
   if (r_sub    != NULL)  *r_sub    = '-';
   /*---(defense)------------------------*/
   DEBUG_DATA   yLOG_point   ("a_header"  , a_header);
   --rce;  if (a_header == NULL || a_header [0] == '\0') {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_info    ("a_header"  , a_name);
   DEBUG_DATA   yLOG_point   ("a_name"    , a_name);
   --rce;  if (a_name   == NULL || a_name   [0] == '\0') {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_info    ("a_name"    , a_name);
   /*---(yLOG)---------------------------*/
   if (strcmp  (a_header, "yLOG.h"       ) == 0) {
      if      (strncmp (a_name, "yLOG_s"  ,  6) == 0)  x_cat = 'd';
      else if (strcmp  (a_name, "yLOGS_begin"  ) == 0) x_cat = 'ë';
      else if (strcmp  (a_name, "yLOGS_end"    ) == 0) x_cat = 'ë';
      else if (strcmp  (a_name, "yLOGS_mute"   ) == 0) x_cat = 'ë';
      else if (strcmp  (a_name, "yLOGS_unmute" ) == 0) x_cat = 'ë';
      else if (strcmp  (a_name, "yLOGS_track"  ) == 0) x_cat = 'ë';
      else if (strcmp  (a_name, "yLOGS_untrack") == 0) x_cat = 'ë';
      else if (strncmp (a_name, "yLOG_"   ,  5) == 0)  x_cat = 'D';
      if      (strstr  (a_name, "enter") != NULL)      x_sub = 'e';
      else if (strstr  (a_name, "exitr") != NULL)      x_sub = 'r';
      else if (strstr  (a_name, "exit" ) != NULL)      x_sub = 'x';
   }
   /*---(yURG)---------------------------*/
   else if (strcmp  (a_header, "yURG.h"       ) == 0) {
      x_cat = 'U';
      if      (strcmp  (a_name, "yURG_logger" ) == 0)  x_sub = 'û';
      else if (strcmp  (a_name, "yURG_urgs"   ) == 0)  x_sub = 'û';
      else if (strncmp (a_name, "yURG_by_",  8) == 0)  x_sub = 'û';
      else if (strstr  (a_name, "_tmp"     ) != NULL)  x_sub = 'û';
      else if (strstr  (a_name, "_atmp"    ) != NULL)  x_sub = 'û';
      else if (strstr  (a_name, "_std"     ) != NULL)  x_sub = 'û';
      else if (strstr  (a_name, "_none"    ) != NULL)  x_sub = 'û';
      else if (strstr  (a_name, "_mute"    ) != NULL)  x_sub = 'û';
      else if (strstr  (a_name, "_live"    ) != NULL)  x_sub = 'û';
      else if (strstr  (a_name, "_off"     ) != NULL)  x_sub = 'û';
      else if (strstr  (a_name, "_custom"  ) != NULL)  x_sub = 'û';
      else if (strncmp (a_name, "yURG_msg",  8) == 0)  x_sub = 'u';
      else if (strncmp (a_name, "yURG_err",  8) == 0)  x_sub = 'U';
      else                                             x_sub = '-';
   }
   /*---(standard)-----------------------*/
   else if (strchr ("apsx", x_cat) != NULL) {
      sprintf (t, " %s ", a_name);
      if      (strstr  (s_inputs  , t) != NULL)        x_sub = 'i';
      else if (strstr  (s_readers , t) != NULL)        x_sub = 'r';
      else if (strstr  (s_breads  , t) != NULL)        x_sub = 'R';
      else if (strstr  (s_outputs , t) != NULL)        x_sub = 'o';
      else if (strstr  (s_writers , t) != NULL)        x_sub = 'w';
      else if (strstr  (s_bwrites , t) != NULL)        x_sub = 'W';
      else if (strstr  (s_memory  , t) != NULL)        x_sub = 'm';
      else if (strstr  (s_filesys , t) != NULL)        x_sub = 'f';
      else if (strstr  (s_systems , t) != NULL)        x_sub = 's';
      else if (strstr  (s_process , t) != NULL)        x_sub = 'p';
      else if (strstr  (s_uid     , t) != NULL)        x_sub = 'u';
      else if (strstr  (s_gid     , t) != NULL)        x_sub = 'g';
      else if (strstr  (s_secure  , t) != NULL)        x_sub = 'S';
      else if (strncmp ("pthread_", a_name, 8) == 0)   x_sub = 't';
   }
   /*---(save-back)----------------------*/
   if (b_cat    != NULL)  *b_cat    = x_cat;
   if (r_sub    != NULL)  *r_sub    = x_sub;
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 1;
}

/*> char         /+-> categorize external functions ---------------[ ´········· ]-+/ /+-åfc·´·3á3··á···´F·8´1A·´1·#1·á·æ¬å1á1···´#·#á··#····´···´····æ¬å·····´2···2··´····´····æ-+/   <* 
 *> EXTERN__mark             (tEXTERN *a_curr, char a_header [LEN_LABEL], char a_name [LEN_TITLE])                                                                                    <* 
 *> {                                                                                                                                                                                 <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                                                                                                       <* 
 *>    char        t           [LEN_HUND]  = "";                                                                                                                                      <* 
 *>    /+---(default)------------------------+/                                                                                                                                       <* 
 *>    a_curr->t_cat  = '-';                                                                                                                                                          <* 
 *>    a_curr->t_sub  = '-';                                                                                                                                                          <* 
 *>    /+---(ncurses)------------------------+/                                                                                                                                       <* 
 *>    if      (strcmp  (a_header, "curses.h"     ) == 0)   a_curr->t_cat = 'N';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "ncurses.h"    ) == 0)   a_curr->t_cat = 'N';                                                                                                      <* 
 *>    /+---(opengl)-------------------------+/                                                                                                                                       <* 
 *>    else if (strcmp  (a_header, "gl.h"         ) == 0)   a_curr->t_cat = 'O';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "glx.h"        ) == 0)   a_curr->t_cat = 'O';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "glu.h"        ) == 0)   a_curr->t_cat = 'O';                                                                                                      <* 
 *>    /+---(xwindows)-----------------------+/                                                                                                                                       <* 
 *>    else if (strcmp  (a_header, "X.h"          ) == 0)   a_curr->t_cat = 'X';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "Xlib.h"       ) == 0)   a_curr->t_cat = 'X';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "Xutil.h"      ) == 0)   a_curr->t_cat = 'X';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "Xatom.h"      ) == 0)   a_curr->t_cat = 'X';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "keysym.h"     ) == 0)   a_curr->t_cat = 'X';                                                                                                      <* 
 *>    /+---(core libraries)-----------------+/                                                                                                                                       <* 
 *>    else if (strcmp  (a_header, "ySTR.h"       ) == 0)   a_curr->t_cat = 'y';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "ySTR_solo.h"  ) == 0)   a_curr->t_cat = 'y';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "yVAR.h"       ) == 0)   a_curr->t_cat = 'y';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "yLOG.h"       ) == 0) {                                                                                                                           <* 
 *>       if (strncmp (a_name, "yLOG_s"  ,  6) == 0)   a_curr->t_cat = 'd';                                                                                                           <* 
 *>       else                                         a_curr->t_cat = 'D';                                                                                                           <* 
 *>       if      (strstr (a_name, "enter") != NULL)   a_curr->t_sub = 'e';                                                                                                           <* 
 *>       else if (strstr (a_name, "exitr") != NULL)   a_curr->t_sub = 'r';                                                                                                           <* 
 *>       else if (strstr (a_name, "exit" ) != NULL)   a_curr->t_sub = 'x';                                                                                                           <* 
 *>    }                                                                                                                                                                              <* 
 *>    else if (strcmp  (a_header, "yURG.h"       ) == 0)   a_curr->t_cat = 'D';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "yDLST.h"      ) == 0)   a_curr->t_cat = 'y';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "yDLST_solo.h" ) == 0)   a_curr->t_cat = 'y';                                                                                                      <* 
 *>    /+---(vi-keys core)-------------------+/                                                                                                                                       <* 
 *>    else if (strcmp  (a_header, "yMODE.h"      ) == 0)   a_curr->t_cat = 'V';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "yKEYS.h"      ) == 0)   a_curr->t_cat = 'V';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "yFILE.h"      ) == 0)   a_curr->t_cat = 'V';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "yVIEW.h"      ) == 0)   a_curr->t_cat = 'V';                                                                                                      <* 
 *>    /+---(vi-keys core)-------------------+/                                                                                                                                       <* 
 *>    else if (strcmp  (a_header, "yMAP.h"       ) == 0)   a_curr->t_cat = 'V';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "yCMD.h"       ) == 0)   a_curr->t_cat = 'V';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "yMACRO.h"     ) == 0)   a_curr->t_cat = 'V';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "ySCR.h"       ) == 0)   a_curr->t_cat = 'V';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "yMARK.h"      ) == 0)   a_curr->t_cat = 'V';                                                                                                      <* 
 *>    /+---(vi-keys overall)----------------+/                                                                                                                                       <* 
 *>    else if (strcmp  (a_header, "yVIHUB.h"     ) == 0)   a_curr->t_cat = 'V';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "yVIOPENGL.h"  ) == 0)   a_curr->t_cat = 'V';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "yVICURSES.h"  ) == 0)   a_curr->t_cat = 'V';                                                                                                      <* 
 *>    /+---(custom libraries)---------------+/                                                                                                                                       <* 
 *>    else if (strcmp  (a_header, "yFONT.h"      ) == 0)   a_curr->t_cat = 'Y';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "yGLTEX.h"     ) == 0)   a_curr->t_cat = 'Y';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "yCOLOR.h"     ) == 0)   a_curr->t_cat = 'Y';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "yCOLOR_solo.h") == 0)   a_curr->t_cat = 'Y';                                                                                                      <* 
 *>    else if (strcmp  (a_header, "yX11.h"       ) == 0)   a_curr->t_cat = 'Y';                                                                                                      <* 
 *>    else if (a_header [0] == 'y' && strchr (YSTR_UPPER, a_header [1]) != NULL)  a_curr->t_cat = 'y';                                                                               <* 
 *>    /+---(standard)-----------------------+/                                                                                                                                       <* 
 *>    else {                                                                                                                                                                         <* 
 *>       sprintf (t, " %s ", a_name);                                                                                                                                                <* 
 *>       a_curr->t_cat = 'C';                                                                                                                                                        <* 
 *>       if      (strstr (s_inputs  , t) != NULL)          a_curr->t_sub = 'i';                                                                                                      <* 
 *>       else if (strstr (s_readers , t) != NULL)          a_curr->t_sub = 'r';                                                                                                      <* 
 *>       else if (strstr (s_breads  , t) != NULL)          a_curr->t_sub = 'R';                                                                                                      <* 
 *>       else if (strstr (s_outputs , t) != NULL)          a_curr->t_sub = 'o';                                                                                                      <* 
 *>       else if (strstr (s_writers , t) != NULL)          a_curr->t_sub = 'w';                                                                                                      <* 
 *>       else if (strstr (s_bwrites , t) != NULL)          a_curr->t_sub = 'W';                                                                                                      <* 
 *>       else if (strstr (s_memory  , t) != NULL)          a_curr->t_sub = 'm';                                                                                                      <* 
 *>       else if (strstr (s_filesys , t) != NULL)          a_curr->t_sub = 'f';                                                                                                      <* 
 *>       else if (strstr (s_systems , t) != NULL)          a_curr->t_sub = 's';                                                                                                      <* 
 *>       else if (strstr (s_process , t) != NULL)          a_curr->t_sub = 'p';                                                                                                      <* 
*>       else if (strncmp ("pthread_", a_name, 8) == 0)    a_curr->t_sub = 'T';                                                                                                      <* 
*>    }                                                                                                                                                                              <* 
*>    /+---(complete)-----------------------+/                                                                                                                                       <* 
*>    return 0;                                                                                                                                                                      <* 
*> }                                                                                                                                                                                 <*/



/*====================------------------------------------====================*/
/*===----                       basic support                          ----===*/
/*====================------------------------------------====================*/
/*> static void  o___CLI_____________o () { return; }                                 <*/

/*> char                                                                                                                           <* 
  poly_extern_cli         (char *a_name, char a_loud)                                                                            <* 
 *> {                                                                                                                              <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                                                    <* 
 *>    char        rce         =  -10;                                                                                             <* 
 *>    char        x_recd      [LEN_RECD]  = "";                                                                                   <* 
 *>    int         l           =    0;                                                                                             <* 
 *>    char       *x_valid     = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_/.";                              <* 
 *>    int         i           =    0;                                                                                             <* 
 *>    /+---(header)-------------------------+/                                                                                    <* 
 *>    DEBUG_FILE   yLOG_enter   (__FUNCTION__);                                                                                   <* 
 *>    /+---(defense)------------------------+/                                                                                    <* 
 *>    DEBUG_ARGS  yLOG_point   ("a_name"    , a_name);                                                                            <* 
 *>    --rce;  if (a_name == NULL) {                                                                                               <* 
 *>       if (a_loud == 'y')  yURG_err (YURG_FATAL, "external <name>, name can not be null");                                      <* 
 *>       DEBUG_PROG  yLOG_exitr (__FUNCTION__, rce);                                                                              <* 
 *>       return rce;                                                                                                              <* 
 *>    }                                                                                                                           <* 
 *>    DEBUG_ARGS  yLOG_info    ("a_name"    , a_name);                                                                            <* 
 *>    ystrlcpy (x_recd, a_name, LEN_RECD);                                                                                        <* 
 *>    /+---(check length)-------------------+/                                                                                    <* 
 *>    l = strlen (x_recd);                                                                                                        <* 
 *>    DEBUG_ARGS  yLOG_value   ("l"         , l);                                                                                 <* 
 *>    --rce;  if (l <= 0) {                                                                                                       <* 
 *>       if (a_loud == 'y')  yURG_err (YURG_FATAL, "external <name>, name can not be blank/empty");                               <* 
 *>       DEBUG_PROG  yLOG_exitr (__FUNCTION__, rce);                                                                              <* 
 *>       return rce;                                                                                                              <* 
 *>    }                                                                                                                           <* 
 *>    /+---(check characters)---------------+/                                                                                    <* 
 *>    --rce;  for (i = 0; i < l; ++i) {                                                                                           <* 
 *>       if (strchr (x_valid, x_recd [i]) != NULL)  continue;                                                                     <* 
 *>       if (a_loud == 'y')  yURG_err (YURG_FATAL, "external <name>, name can not have a <%c> at character %d", x_recd [i], i);   <* 
 *>       DEBUG_PROG  yLOG_char  ("bad char"  , x_recd [i]);                                                                       <* 
 *>       DEBUG_PROG  yLOG_exitr (__FUNCTION__, rce);                                                                              <* 
 *>       return rce;                                                                                                              <* 
 *>    }                                                                                                                           <* 
 *>    /+---(check extension)----------------+/                                                                                    <* 
 *>    if (l >= 5 && strcmp (x_recd + l - 4, ".txt") != 0) {                                                                       <* 
 *>       ystrlcat (x_recd, ".txt", LEN_RECD);                                                                                     <* 
 *>       DEBUG_ARGS  yLOG_info    ("fixed"     , x_recd);                                                                         <* 
 *>    }                                                                                                                           <* 
 *>    /+---(copy)---------------------------+/                                                                                    <* 
 *>    ystrlcpy (my.n_extern, x_recd, LEN_RECD);                                                                                   <* 
 *>    DEBUG_ARGS  yLOG_info    ("external"  , my.n_extern);                                                                       <* 
 *>    /+---(complete)-----------------------+/                                                                                    <* 
 *>    DEBUG_FILE   yLOG_exit    (__FUNCTION__);                                                                                   <* 
 *>    return 0;                                                                                                                   <* 
 *> }                                                                                                                              <*/


/*====================------------------------------------====================*/
/*===----                   hooking and unhooking                      ----===*/
/*====================------------------------------------====================*/
/*> static void  o___HOOKING_________o () { return; }                                 <*/

/*> char                                                                                        <* 
 *> poly_extern_hook         (tELIB *a_elib, tEXTERN *a_ext)                                    <* 
 *> {                                                                                           <* 
 *>    char        rce         =  -10;                                                          <* 
 *>    /+---(header)-------------------------+/                                                 <* 
 *>    /+> DEBUG_DATA   yLOG_senter  (__FUNCTION__);                                      <+/   <* 
 *>    DEBUG_DATA   yLOG_enter  (__FUNCTION__);                                                 <* 
 *>    /+---(defense)------------------------+/                                                 <* 
 *>    DEBUG_DATA   yLOG_point  ("a_elib", a_elib);                                             <* 
 *>    --rce;  if (a_elib == NULL) {                                                            <* 
 *>       /+> DEBUG_DATA   yLOG_sexitr  (__FUNCTION__, rce);                              <+/   <* 
 *>       DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                                        <* 
 *>       return rce;                                                                           <* 
 *>    }                                                                                        <* 
 *>    /+> DEBUG_DATA   yLOG_spoint  (a_file);                                            <+/   <* 
 *>    DEBUG_DATA   yLOG_point  ("a_ext", a_ext);                                               <* 
 *>    --rce;  if (a_ext == NULL) {                                                             <* 
 *>       /+> DEBUG_DATA   yLOG_sexitr  (__FUNCTION__, rce);                              <+/   <* 
 *>       DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                                        <* 
 *>       return rce;                                                                           <* 
 *>    }                                                                                        <* 
 *>    /+> DEBUG_DATA   yLOG_spoint  (a_ext->proj);                                      <+/    <* 
 *>    DEBUG_DATA   yLOG_point  ("->proj", a_ext->elib);                                        <* 
 *>    --rce;  if (a_ext->elib != NULL) {                                                       <* 
 *>       /+> DEBUG_DATA   yLOG_sexitr  (__FUNCTION__, rce);                              <+/   <* 
 *>       DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                                        <* 
 *>       return rce;                                                                           <* 
 *>    }                                                                                        <* 
 *>    /+> DEBUG_DATA   yLOG_snote   (a_ext->name);                                      <+/    <* 
 *>    DEBUG_DATA   yLOG_note   (a_ext->name);                                                  <* 
 *>    /+---(into linked list)---------------+/                                                 <* 
 *>    /+> DEBUG_DATA   yLOG_sint    (a_ext->elib->count);                               <*     <* 
 *>     *> DEBUG_DATA   yLOG_spoint  (a_elib->head);                                      <*    <* 
 *>     *> DEBUG_DATA   yLOG_spoint  (a_elib->tail);                                      <+/   <* 
 *>    DEBUG_DATA   yLOG_value   ("count", a_elib->count);                                      <* 
 *>    DEBUG_DATA   yLOG_point  ("head" , a_elib->head);                                        <* 
 *>    DEBUG_DATA   yLOG_point  ("tail", a_elib->tail);                                         <* 
 *>    if (a_elib->head == NULL) {                                                              <* 
 *>       /+> DEBUG_DATA   yLOG_snote   ("first");                                        <+/   <* 
 *>       DEBUG_DATA   yLOG_note   ("first");                                                   <* 
 *>       a_elib->head = a_elib->tail = a_ext;                                                  <* 
 *>    } else {                                                                                 <* 
 *>       /+> DEBUG_DATA   yLOG_snote   ("append");                                       <+/   <* 
 *>       DEBUG_DATA   yLOG_note   ("append");                                                  <* 
 *>       a_ext->l_prev         = a_elib->tail;                                                 <* 
 *>       a_elib->tail->l_next  = a_ext;                                                        <* 
 *>       a_elib->tail          = a_ext;                                                        <* 
 *>    }                                                                                        <* 
 *>    /+---(tie file back to elib)----------+/                                                 <* 
 *>    a_ext->elib  = a_elib;                                                                   <* 
 *>    /+---(update count)-------------------+/                                                 <* 
 *>    ++a_elib->count;                                                                         <* 
 *>    DEBUG_DATA   yLOG_value   ("count", a_elib->count);                                      <* 
 *>    /+---(complete)------------------------------+/                                          <* 
 *>    /+> DEBUG_DATA   yLOG_sexit   (__FUNCTION__);                                      <+/   <* 
 *>    DEBUG_DATA   yLOG_exit   (__FUNCTION__);                                                 <* 
 *>    return 0;                                                                                <* 
 *> }                                                                                           <*/

/*> char                                                                              <* 
 *> poly_extern_unhook        (tEXTERN *a_ext)                                        <* 
 *> {                                                                                 <* 
 *>    /+---(header)-------------------------+/                                       <* 
 *>    DEBUG_DATA   yLOG_senter  (__FUNCTION__);                                      <* 
 *>    /+---(defense)------------------------+/                                       <* 
 *>    DEBUG_DATA   yLOG_spoint  (a_ext);                                             <* 
 *>    if (a_ext == NULL) {                                                           <* 
 *>       DEBUG_DATA   yLOG_sexitr  (__FUNCTION__, -1);                               <* 
 *>       return -1;                                                                  <* 
 *>    }                                                                              <* 
 *>    DEBUG_DATA   yLOG_spoint  (a_ext->elib);                                       <* 
 *>    if (a_ext->elib == NULL) {                                                     <* 
 *>       DEBUG_DATA   yLOG_sexitr  (__FUNCTION__, -2);                               <* 
 *>       return -2;                                                                  <* 
 *>    }                                                                              <* 
 *>    DEBUG_DATA   yLOG_snote   (a_ext->name);                                       <* 
 *>    /+---(out of linked list)-------------+/                                       <* 
 *>    DEBUG_DATA   yLOG_sint    (a_ext->elib->count);                                <* 
 *>    DEBUG_DATA   yLOG_spoint  (a_ext->elib->head);                                 <* 
 *>    DEBUG_DATA   yLOG_spoint  (a_ext->elib->tail);                                 <* 
 *>    DEBUG_DATA   yLOG_snote   ("unlink");                                          <* 
 *>    if (a_ext->l_next != NULL)  a_ext->l_next->l_prev = a_ext->l_prev;             <* 
 *>    else                        a_ext->elib->tail     = a_ext->l_prev;             <* 
 *>    if (a_ext->l_prev != NULL)  a_ext->l_prev->l_next = a_ext->l_next;             <* 
 *>    else                        a_ext->elib->head     = a_ext->l_next;             <* 
 *>    /+---(update count)-------------------+/                                       <* 
 *>    --(a_ext->elib->count);                                                        <* 
 *>    DEBUG_DATA   yLOG_sint    (a_ext->elib->count);                                <* 
 *>    /+---(ground pointers)----------------+/                                       <* 
 *>    a_ext->elib   = NULL;                                                          <* 
 *>    a_ext->l_prev = NULL;                                                          <* 
 *>    a_ext->l_next = NULL;                                                          <* 
 *>    /+---(complete)------------------------------+/                                <* 
 *>    DEBUG_DATA   yLOG_sexit   (__FUNCTION__);                                      <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/



/*====================------------------------------------====================*/
/*===----                     creation/destruction                     ----===*/
/*====================------------------------------------====================*/
static void  o___EXISTANCE_______o () { return; }

/*> char                                                                              <* 
 *> poly_extern_remove       (tEXTERN *a_old)                                         <* 
 *> {                                                                                 <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                       <* 
 *>    char        rce         =  -10;                                                <* 
 *>    char        rc          =    0;                                                <* 
 *>    /+---(begin)--------------------------+/                                       <* 
 *>    DEBUG_DATA   yLOG_enter   (__FUNCTION__);                                      <* 
 *>    /+---(defense)------------------------+/                                       <* 
 *>    DEBUG_DATA   yLOG_point   ("a_old"     , a_old);                               <* 
 *>    --rce;  if (a_old == NULL) {                                                   <* 
 *>       DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                              <* 
 *>       return rce;                                                                 <* 
 *>    }                                                                              <* 
 *>    /+---(btree)--------------------------+/                                       <* 
 *>    rc = ySORT_unhook (&a_old->t_btree);                                           <* 
 *>    DEBUG_DATA   yLOG_value   ("unhook"    , rc);                                  <* 
 *>    --rce;  if (rc < 0) {                                                          <* 
 *>       DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                              <* 
 *>       return rce;                                                                 <* 
 *>    }                                                                              <* 
 *>    /+---(free)---------------------------+/                                       <* 
 *>    poly_extern__free (&a_old);                                                    <* 
 *>    DEBUG_DATA   yLOG_point   ("a_old"     , a_old);                               <* 
 *>    --rce;  if (a_old == NULL) {                                                   <* 
 *>       DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                              <* 
 *>       return rce;                                                                 <* 
 *>    }                                                                              <* 
 *>    /+---(complete)-----------------------+/                                       <* 
 *>    DEBUG_DATA   yLOG_exit    (__FUNCTION__);                                      <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/

/*> char                                                                                        <* 
 *> EXTERN_load             (char a_name [LEN_PATH])                                            <* 
 *> {                                                                                           <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                 <* 
 *>    char        rce         =  -10;          /+ return code for errors         +/            <* 
 *>    char        rc          =    0;          /+ generic return code            +/            <* 
 *>    FILE       *f           = NULL;                                                          <* 
 *>    char        x_recd      [LEN_RECD];                                                      <* 
 *>    int         x_len       =    0;                                                          <* 
 *>    char        x_efunc     [LEN_TITLE] = "";                                                <* 
 *>    char        x_type      [LEN_TERSE] = "";                                                <* 
 *>    int         x_line      =    0;                                                          <* 
 *>    char        x_header    [LEN_TITLE] = "";                                                <* 
 *>    char       *p           = NULL;                                                          <* 
 *>    char       *q           = NULL;                                                          <* 
 *>    char       *r           = NULL;                                                          <* 
 *>    /+---(header)-------------------------+/                                                 <* 
 *>    DEBUG_INPT   yLOG_enter   (__FUNCTION__);                                                <* 
 *>    /+---(defense)------------------------+/                                                 <* 
 *>    DEBUG_DATA   yLOG_point   ("a_name"     , a_name);                                       <* 
 *>    --rce;  if (a_name == NULL || a_name [0] = '\0') {                                       <* 
 *>       DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                                        <* 
 *>       return rce;                                                                           <* 
 *>    }                                                                                        <* 
 *>    DEBUG_DATA   yLOG_point   ("a_name"     , a_name);                                       <* 
 *>    /+---(open ctags file)----------------+/                                                 <* 
 *>    rc = yENV_open ("extern", a_name, 'r', &f);                                              <* 
 *>    DEBUG_INPT   yLOG_value   ("open"       , rc);                                           <* 
 *>    DEBUG_INPT   yLOG_point   ("f"          , f);                                            <* 
 *>    --rce;  if (rc < 0 || f == NULL) {                                                       <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                        <* 
 *>       return  rce;                                                                          <* 
 *>    }                                                                                        <* 
 *>    /+---(purge existing)-----------------+/                                                 <* 
 *>    rc = ySORT_purge (B_EXTERN);                                                             <* 
 *>    DEBUG_INPT   yLOG_value   ("purge"      , rc);                                           <* 
 *>    /+---(process file)-------------------+/                                                 <* 
 *>    --rce;  while (1) {                                                                      <* 
 *>       /+---(read record)-----------------+/                                                 <* 
 *>       rc = yENV_read (f, '-', '-', '-', '-', &x_read, NULL, x_recd, NULL, NULL);                       <* 
 *>       DEBUG_INPT   yLOG_value   ("read"       , rc);                                        <* 
 *>       if (rc < 0) {                                                                         <* 
 *>          rc = yENV_close (&f);                                                              <* 
 *>          DEBUG_INPT   yLOG_value   ("close"      , rc);                                     <* 
 *>          DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                     <* 
 *>          return  rce;                                                                       <* 
 *>       }                                                                                     <* 
 *>       if (rc == RC_DONE) {                                                                        <* 
 *>          DEBUG_INPT   yLOG_note    ("hit end-of-file");                                     <* 
 *>          break;                                                                             <* 
 *>       }                                                                                     <* 
 *>       /+---(parse record)----------------+/                                                 <* 
 *>       rc = FILES__ctags_parse (x_recd, x_efunc, x_type, &x_line, x_header);                 <* 
 *>       DEBUG_INPT   yLOG_value   ("parse"      , rc);                                        <* 
 *>       if (rc < 0) {                                                                         <* 
 *>          rc = yENV_close (&f);                                                              <* 
 *>          DEBUG_INPT   yLOG_value   ("close"      , rc);                                     <* 
 *>          DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                     <* 
 *>          return  rce;                                                                       <* 
 *>       }                                                                                     <* 
 *>       /+---(save)------------------------+/                                                 <* 
 *>       rc = EXTERN__add (x_header, x_efunc, x_type [0]);                                     <* 
 *>       DEBUG_INPT   yLOG_value   ("add"        , rc);                                        <* 
 *>       /+---(done)------------------------+/                                                 <* 
 *>    }                                                                                        <* 
 *>    /+---(close ctags file)---------------+/                                                 <* 
 *>    rc = yENV_close (&f);                                                                    <* 
 *>    DEBUG_INPT   yLOG_value   ("close"      , rc);                                           <* 
 *>    DEBUG_INPT   yLOG_point   ("f"          , f);                                            <* 
 *>    --rce;  if (rc < 0 || f != NULL) {                                                       <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                        <* 
*>       return  rce;                                                                          <* 
*>    }                                                                                        <* 
*>    /+---(check count)--------------------+/                                                 <* 
*>    DEBUG_INPT   yLOG_value   ("count"     , EXTERN_count      ());                          <* 
*>    --rce;  if (EXTERN_count      () <= 0) {                                                 <* 
   *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                        <* 
      *>       return  rce;                                                                          <* 
      *>    }                                                                                        <* 
      *>    /+---(prepare for use)----------------+/                                                 <* 
      *>    rc = ySORT_prepare   (B_EXTERN);                                                         <* 
      *>    DEBUG_INPT   yLOG_value   ("btree"      , rc);                                           <* 
      *>    --rce;  if (rc < 0) {                                                                    <* 
         *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                        <* 
            *>       return rce;                                                                           <* 
            *>    }                                                                                        <* 
            *>    /+---(debugging)----------------------+/                                                 <* 
            *>    /+> poly_extern_dump ();                                                           <+/   <* 
            *>    /+---(complete)-----------------------+/                                                 <* 
            *>    DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                                <* 
            *>    return 0;                                                                                <* 
            *> }                                                                                           <*/



            /*====================------------------------------------====================*/
            /*===----                        program level                         ----===*/
            /*====================------------------------------------====================*/
            static void  o___PROGRAM_________o () { return; }

char
EXTERN_init             (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(initialize)---------------------*/
   rc = ySORT_btree (B_EXTERN, "externals");
   DEBUG_PROG   yLOG_value   ("init"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
EXTERN_purge            (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(purge existing)-----------------*/
   rc = ySORT_purge (B_EXTERN);
   DEBUG_INPT   yLOG_value   ("purge"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(initialize)---------------------*/
   rc = ySORT_btree (B_EXTERN, "externals");
   DEBUG_PROG   yLOG_value   ("init"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 1;
}

/*> char                                                                              <* 
 *> poly_extern__purge      (void)                                                    <* 
 *> {                                                                                 <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                       <* 
 *>    char        rce         =  -10;                                                <* 
 *>    char        rc          =    0;                                                <* 
 *>    tEXTERN    *u           = NULL;                                                <* 
 *>    /+---(header)-------------------------+/                                       <* 
 *>    DEBUG_PROG   yLOG_enter   (__FUNCTION__);                                      <* 
 *>    /+---(prepare)------------------------+/                                       <* 
 *>    DEBUG_PROG   yLOG_value   ("count"     , EXTERN_count      ());                <* 
 *>    /+---(walk through list)--------------+/                                       <* 
 *>    rc = ySORT_by_cursor (B_EXTERN, YDLST_HEAD, &u, NULL);                         <* 
 *>    DEBUG_PROG   yLOG_point   ("u"          , u);                                  <* 
 *>    while (u != NULL) {                                                            <* 
 *>       DEBUG_PROG   yLOG_value   ("extern"    , u->name);                          <* 
 *>       rc = poly_extern_remove (u);                                                <* 
 *>       DEBUG_PROG   yLOG_value   ("remove"    , rc);                               <* 
 *>       if (rc < 0) {                                                               <* 
 *>          DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rc);                            <* 
 *>          return rc;                                                               <* 
 *>       }                                                                           <* 
 *>       rc = ySORT_by_cursor (B_EXTERN, YDLST_HEAD, &u, NULL);                      <* 
 *>    }                                                                              <* 
 *>    /+---(check)--------------------------+/                                       <* 
 *>    DEBUG_PROG   yLOG_value   ("count"     , EXTERN_count      ());                <* 
 *>    /+---(complete)-----------------------+/                                       <* 
 *>    DEBUG_PROG   yLOG_exit    (__FUNCTION__);                                      <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/

char
EXTERN_clear_uses       (void)
{
   /*> /+---(locals)-----------+-----+-----+-+/                                       <* 
    *> char        rce         =  -10;                                                <* 
    *> char        rc          =    0;                                                <* 
    *> tEXTERN    *u           = NULL;                                                <* 
    *> /+---(header)-------------------------+/                                       <* 
    *> DEBUG_PROG   yLOG_enter   (__FUNCTION__);                                      <* 
    *> /+---(prepare)------------------------+/                                       <* 
    *> DEBUG_PROG   yLOG_value   ("count"     , EXTERN_count      ());                <* 
    *> /+---(walk through list)--------------+/                                       <* 
    *> rc = ySORT_by_cursor (B_EXTERN, YDLST_HEAD, &u, NULL);                         <* 
    *> DEBUG_PROG   yLOG_point   ("u"          , u);                                  <* 
    *> while (u != NULL) {                                                            <* 
    *>    DEBUG_PROG   yLOG_value   ("extern"    , u->name);                          <* 
    *>    u->wuse = 0;                                                                <* 
    *>    rc = ySORT_by_cursor (B_EXTERN, YDLST_NEXT, &u, NULL);                      <* 
    *> }                                                                              <* 
    *> /+---(complete)-----------------------+/                                       <* 
    *> DEBUG_PROG   yLOG_exit    (__FUNCTION__);                                      <* 
    *> return 0;                                                                      <*/
}

char
EXTERN_wrap             (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(purge existing)-----------------*/
   rc = ySORT_purge (B_EXTERN);
   DEBUG_INPT   yLOG_value   ("purge"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                        searching                             ----===*/
/*====================------------------------------------====================*/
static void  o___SEARCH__________o () { return; }

int  EXTERN_count            (void)  { return ySORT_count     (B_EXTERN); }

char
EXTERN_by_name          (uchar a_name [LEN_TITLE], tEXTERN **r_ext, char d_entry [LEN_RECD])
{
   char        rc          =    0;
   rc = ySORT_by_name   (B_EXTERN, a_name , r_ext, NULL);
   if (r_ext != NULL && d_entry != NULL)  ystrlcpy (d_entry, EXTERN_entry (*r_ext), LEN_RECD);
   return rc;
}

char
EXTERN_by_index         (int   a_index           , tEXTERN **r_ext, char d_entry [LEN_RECD])
{
   char        rc          =    0;
   rc = ySORT_by_index  (B_EXTERN, a_index, r_ext, NULL);
   if (r_ext != NULL && d_entry != NULL)  ystrlcpy (d_entry, EXTERN_entry (*r_ext), LEN_RECD);
   return rc;
}

char
EXTERN_by_cursor        (char  a_dir             , tEXTERN **r_ext, char d_entry [LEN_RECD])
{
   char        rc          =    0;
   rc = ySORT_by_cursor (B_EXTERN, a_dir  , r_ext, NULL);
   if (r_ext != NULL && d_entry != NULL)  ystrlcpy (d_entry, EXTERN_entry (*r_ext), LEN_RECD);
   return rc;
}

char
EXTERN_by_tree          (uchar a_name [LEN_TITLE], tEXTERN **r_ext, char d_entry [LEN_RECD])
{
   char        rc          =    0;
   rc = ySORT_by_tree   (B_EXTERN, a_name , r_ext, NULL);
   if (r_ext != NULL && d_entry != NULL)  ystrlcpy (d_entry, EXTERN_entry (*r_ext), LEN_RECD);
   return rc;
}


/*> char                                                                                                                                        <* 
 *> poly_extern_dump         (void)                                                                                                             <* 
 *> {                                                                                                                                           <* 
 *>    tEXTERN    *x_ext       = NULL;                                                                                                          <* 
 *>    EXTERN_by_cursor      (YDLST_HEAD, &x_ext);                                                                                              <* 
 *>    while (x_ext != NULL) {                                                                                                                  <* 
 *>       printf ("%-20.20s  %-30.30s  %4d  %c  %c  %c\n", x_ext->elib->name, x_ext->name, x_ext->line, x_ext->type, x_ext->cat, x_ext->sub);   <* 
 *>       EXTERN_by_cursor      (YDLST_NEXT, &x_ext);                                                                                           <* 
 *>    }                                                                                                                                        <* 
 *>    return 0;                                                                                                                                <* 
 *> }                                                                                                                                           <*/


/*====================------------------------------------====================*/
/*===----                        mass actions                          ----===*/
/*====================------------------------------------====================*/
static void  o___MASS____________o () { return; }


/*> char                                                                              <* 
 *> poly_extern__testing    (void)                                                    <* 
 *> {                                                                                 <* 
 *>    poly_extern__testing ();                                                       <* 
 *> }                                                                                 <*/

/*> char                                                                                                                                                        <* 
 *> poly_extern__debug      (cchar a_cat, cchar a_sub, int *r_ecount, int *r_dfuncs, int *r_dlong, int *r_dshort, int *r_denter, int *r_dexitr, int *r_dexit)   <* 
 *> {                                                                                                                                                           <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                                                                                 <* 
 *>    char        rce         =  -10;                                                                                                                          <* 
 *>    /+---(header)-------------------------+/                                                                                                                 <* 
 *>    DEBUG_INPT   yLOG_senter  (__FUNCTION__);                                                                                                                <* 
 *>    /+---(defense)------------------------+/                                                                                                                 <* 
 *>    DEBUG_INPT   yLOG_schar   (a_cat);                                                                                                                       <* 
 *>    --rce;  if (a_cat == 0 || strchr ("Dd", a_cat) == NULL) {                                                                                                <* 
 *>       DEBUG_INPT   yLOG_sexitr  (__FUNCTION__, rce);                                                                                                        <* 
 *>       return rce;                                                                                                                                           <* 
 *>    }                                                                                                                                                        <* 
 *>    DEBUG_INPT   yLOG_schar   (a_sub);                                                                                                                       <* 
 *>    /+---(all)----------------------------+/                                                                                                                 <* 
 *>    if (r_ecount != NULL)  ++(*r_ecount);                                                                                                                    <* 
 *>    if (r_dfuncs != NULL)  ++(*r_dfuncs);                                                                                                                    <* 
 *>    /+---(format)-------------------------+/                                                                                                                 <* 
 *>    switch (a_cat) {                                                                                                                                         <* 
 *>    case 'D' :                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("long");                                                                                                                   <* 
 *>       if (r_dlong  != NULL)  ++(*r_dlong );                                                                                                                 <* 
 *>       break;                                                                                                                                                <* 
 *>    case 'd' :                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("short");                                                                                                                  <* 
 *>       if (r_dshort != NULL)  ++(*r_dshort);                                                                                                                 <* 
 *>       break;                                                                                                                                                <* 
 *>    }                                                                                                                                                        <* 
 *>    /+---(function)-----------------------+/                                                                                                                 <* 
 *>    switch (a_sub) {                                                                                                                                         <* 
 *>    case 'e' :                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("enter");                                                                                                                  <* 
 *>       if (r_denter != NULL)  ++(*r_denter);                                                                                                                 <* 
 *>       break;                                                                                                                                                <* 
 *>    case 'r' :                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("exitr");                                                                                                                  <* 
 *>       if (r_dexitr != NULL)  ++(*r_dexitr);                                                                                                                 <* 
 *>       break;                                                                                                                                                <* 
 *>    case 'x' :                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("exit");                                                                                                                   <* 
 *>       if (r_dexit  != NULL)  ++(*r_dexit );                                                                                                                 <* 
 *>       break;                                                                                                                                                <* 
 *>    default  :                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("non-recordable");                                                                                                         <* 
 *>       break;                                                                                                                                                <* 
 *>    }                                                                                                                                                        <* 
 *>    /+---(complete)-----------------------+/                                                                                                                 <* 
 *>    DEBUG_INPT   yLOG_sexit   (__FUNCTION__);                                                                                                                <* 
 *>    return 1;                                                                                                                                                <* 
 *> }                                                                                                                                                           <*/

/*> char                                                                                                                                                                                                        <* 
 *> poly_extern__cstd       (cchar a_cat, cchar a_sub, int *r_ecount, int *r_cstd, int *r_in, int *r_tin, int *r_bin, int *r_out, int *r_tout, int *r_bout, int *r_mem, int *r_proc, int *r_file, int *r_ops)   <* 
 *> {                                                                                                                                                                                                           <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                                                                                                                                 <* 
 *>    char        rce         =  -10;                                                                                                                                                                          <* 
 *>    /+---(header)-------------------------+/                                                                                                                                                                 <* 
 *>    DEBUG_INPT   yLOG_senter  (__FUNCTION__);                                                                                                                                                                <* 
 *>    /+---(defense)------------------------+/                                                                                                                                                                 <* 
 *>    DEBUG_INPT   yLOG_schar   (a_cat);                                                                                                                                                                       <* 
 *>    --rce;  if (a_cat != 'C') {                                                                                                                                                                              <* 
 *>       DEBUG_INPT   yLOG_sexitr  (__FUNCTION__, rce);                                                                                                                                                        <* 
 *>       return rce;                                                                                                                                                                                           <* 
 *>    }                                                                                                                                                                                                        <* 
 *>    DEBUG_INPT   yLOG_schar   (a_sub);                                                                                                                                                                       <* 
 *>    /+---(all)----------------------------+/                                                                                                                                                                 <* 
 *>    if (r_ecount != NULL)  ++(*r_ecount);                                                                                                                                                                    <* 
 *>    if (r_cstd   != NULL)  ++(*r_cstd  );                                                                                                                                                                    <* 
 *>    DEBUG_INPT   yLOG_snote   ("added to cstd");                                                                                                                                                             <* 
 *>    /+---(function)-----------------------+/                                                                                                                                                                 <* 
 *>    switch (a_sub) {                                                                                                                                                                                         <* 
 *>    case 'i' :                                                                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("stdin");                                                                                                                                                                  <* 
 *>       if (r_in     != NULL)  ++(*r_in    );                                                                                                                                                                 <* 
 *>       break;                                                                                                                                                                                                <* 
 *>    case 'r' :                                                                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("text read");                                                                                                                                                              <* 
 *>       if (r_tin    != NULL)  ++(*r_tin   );                                                                                                                                                                 <* 
 *>       break;                                                                                                                                                                                                <* 
 *>    case 'R' :                                                                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("binary read");                                                                                                                                                            <* 
 *>       if (r_bin    != NULL)  ++(*r_bin   );                                                                                                                                                                 <* 
 *>       break;                                                                                                                                                                                                <* 
 *>    case 'o' :                                                                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("stdout");                                                                                                                                                                 <* 
 *>       if (r_out    != NULL)  ++(*r_out   );                                                                                                                                                                 <* 
 *>       break;                                                                                                                                                                                                <* 
 *>    case 'w' :                                                                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("text write");                                                                                                                                                             <* 
 *>       if (r_tout   != NULL)  ++(*r_tout  );                                                                                                                                                                 <* 
 *>       break;                                                                                                                                                                                                <* 
 *>    case 'W' :                                                                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("binary write");                                                                                                                                                           <* 
 *>       if (r_bout   != NULL)  ++(*r_bout  );                                                                                                                                                                 <* 
 *>       break;                                                                                                                                                                                                <* 
 *>    case 'm' :                                                                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("direct memory");                                                                                                                                                          <* 
 *>       if (r_mem    != NULL)  ++(*r_mem   );                                                                                                                                                                 <* 
 *>       break;                                                                                                                                                                                                <* 
 *>    case 'p' :                                                                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("proc call");                                                                                                                                                              <* 
 *>       if (r_proc   != NULL)  ++(*r_proc  );                                                                                                                                                                 <* 
 *>       break;                                                                                                                                                                                                <* 
 *>    case 'f' :                                                                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("filesys call");                                                                                                                                                           <* 
 *>       if (r_file   != NULL)  ++(*r_file  );                                                                                                                                                                 <* 
 *>       break;                                                                                                                                                                                                <* 
 *>    case 's' :                                                                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("opsys call");                                                                                                                                                             <* 
 *>       if (r_ops    != NULL)  ++(*r_ops   );                                                                                                                                                                 <* 
 *>       break;                                                                                                                                                                                                <* 
 *>    default  :                                                                                                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_snote   ("sub is non-recordable");                                                                                                                                                  <* 
 *>       break;                                                                                                                                                                                                <* 
 *>    }                                                                                                                                                                                                        <* 
 *>    /+---(complete)-----------------------+/                                                                                                                                                                 <* 
 *>    DEBUG_INPT   yLOG_sexit   (__FUNCTION__);                                                                                                                                                                <* 
 *>    return 1;                                                                                                                                                                                                <* 
 *> }                                                                                                                                                                                                           <*/

/*> char                                                                                                                                                                  <* 
 *> poly_extern__outside    (cchar a_cat, cchar a_sub, int *r_ecount, int *r_ofunc, int *r_ncurse, int *r_opengl, int *r_window, int *r_myx, int *r_ylib, int *r_vikey)   <* 
 *> {                                                                                                                                                                     <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                                                                                           <* 
 *>    char        rce         =  -10;                                                                                                                                    <* 
 *>    /+---(header)-------------------------+/                                                                                                                           <* 
 *>    DEBUG_INPT   yLOG_senter  (__FUNCTION__);                                                                                                                          <* 
 *>    /+---(defense)------------------------+/                                                                                                                           <* 
 *>    DEBUG_INPT   yLOG_schar   (a_cat);                                                                                                                                 <* 
 *>    DEBUG_INPT   yLOG_schar   (a_sub);                                                                                                                                 <* 
 *>    /+---(all)----------------------------+/                                                                                                                           <* 
 *>    if (r_ecount != NULL)  ++(*r_ecount);                                                                                                                              <* 
 *>    /+---(function)-----------------------+/                                                                                                                           <* 
 *>    switch (a_cat) {                                                                                                                                                   <* 
 *>    case 'N' :                                                                                                                                                         <* 
 *>       DEBUG_INPT   yLOG_snote   ("curses");                                                                                                                           <* 
 *>       if (r_ofunc  != NULL)  ++(*r_ofunc );                                                                                                                           <* 
 *>       if (r_ncurse != NULL)  ++(*r_ncurse);                                                                                                                           <* 
 *>       break;                                                                                                                                                          <* 
 *>    case 'O' :                                                                                                                                                         <* 
 *>       DEBUG_INPT   yLOG_snote   ("opengl");                                                                                                                           <* 
 *>       if (r_ofunc  != NULL)  ++(*r_ofunc );                                                                                                                           <* 
 *>       if (r_opengl != NULL)  ++(*r_opengl);                                                                                                                           <* 
 *>       break;                                                                                                                                                          <* 
 *>    case 'X' :                                                                                                                                                         <* 
 *>       DEBUG_INPT   yLOG_snote   ("windows");                                                                                                                          <* 
 *>       if (r_ofunc  != NULL)  ++(*r_ofunc );                                                                                                                           <* 
 *>       if (r_window != NULL)  ++(*r_window);                                                                                                                           <* 
 *>       break;                                                                                                                                                          <* 
 *>    case 'y' :                                                                                                                                                         <* 
 *>       DEBUG_INPT   yLOG_snote   ("core ylibs");                                                                                                                       <* 
 *>       if (r_ylib   != NULL)  ++(*r_ylib  );                                                                                                                           <* 
 *>       break;                                                                                                                                                          <* 
 *>    case 'Y' :                                                                                                                                                         <* 
 *>       DEBUG_INPT   yLOG_snote   ("graph ylibs");                                                                                                                      <* 
 *>       if (r_myx    != NULL)  ++(*r_myx   );                                                                                                                           <* 
 *>       if (r_ylib   != NULL)  ++(*r_ylib  );                                                                                                                           <* 
 *>       break;                                                                                                                                                          <* 
 *>    case 'V' :                                                                                                                                                         <* 
 *>       DEBUG_INPT   yLOG_snote   ("vi-keys");                                                                                                                          <* 
 *>       if (r_vikey  != NULL)  ++(*r_vikey );                                                                                                                           <* 
 *>       break;                                                                                                                                                          <* 
 *>    case '-' :                                                                                                                                                         <* 
 *>       DEBUG_INPT   yLOG_snote   ("misc");                                                                                                                             <* 
 *>       if (r_ofunc  != NULL)  ++(*r_ofunc );                                                                                                                           <* 
 *>       break;                                                                                                                                                          <* 
 *>    default  :                                                                                                                                                         <* 
 *>       DEBUG_INPT   yLOG_snote   ("non-recordable");                                                                                                                   <* 
 *>       break;                                                                                                                                                          <* 
 *>    }                                                                                                                                                                  <* 
 *>    /+---(complete)-----------------------+/                                                                                                                           <* 
 *>    DEBUG_INPT   yLOG_sexit   (__FUNCTION__);                                                                                                                          <* 
 *>    return 1;                                                                                                                                                          <* 
 *> }                                                                                                                                                                     <*/

/*> char                                                                                                                                                                                                                                                                                                                                       <* 
 *> poly_extern__tally      (tFUNC *a_src, tFUNC *a_dst, tEXTERN *a_ext, int a_line)                                                                                                                                                                                                                                                           <* 
 *> {                                                                                                                                                                                                                                                                                                                                          <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                                                                                                                                                                                                                                                                <* 
 *>    char        rce         =  -10;                                                                                                                                                                                                                                                                                                         <* 
 *>    char        rc          =    0;                                                                                                                                                                                                                                                                                                         <* 
 *>    char        x_recd      [LEN_RECD]  = "";                                                                                                                                                                                                                                                                                               <* 
 *>    char       *p           = NULL;                                                                                                                                                                                                                                                                                                         <* 
 *>    char       *q           = " :";                                                                                                                                                                                                                                                                                                         <* 
 *>    char       *s           = NULL;                                                                                                                                                                                                                                                                                                         <* 
 *>    tFILE      *x_file      = NULL;                                                                                                                                                                                                                                                                                                         <* 
 *>    char        x_cat       =  '-';                                                                                                                                                                                                                                                                                                         <* 
 *>    char        x_sub       =  '-';                                                                                                                                                                                                                                                                                                         <* 
 *>    char        x_recurse   =    0;                                                                                                                                                                                                                                                                                                         <* 
 *>    char        x_local     =    0;                                                                                                                                                                                                                                                                                                         <* 
 *>    char        x_global    =    0;                                                                                                                                                                                                                                                                                                         <* 
 *>    /+---(header)-------------------------+/                                                                                                                                                                                                                                                                                                <* 
 *>    DEBUG_INPT   yLOG_enter   (__FUNCTION__);                                                                                                                                                                                                                                                                                               <* 
 *>    /+---(defense)------------------------+/                                                                                                                                                                                                                                                                                                <* 
 *>    DEBUG_INPT   yLOG_point   ("a_src"     , a_src);                                                                                                                                                                                                                                                                                        <* 
 *>    --rce;  if (a_src == NULL) {                                                                                                                                                                                                                                                                                                            <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                                                                                                                                                                                                                       <* 
 *>       return rce;                                                                                                                                                                                                                                                                                                                          <* 
 *>    }                                                                                                                                                                                                                                                                                                                                       <* 
 *>    DEBUG_INPT   yLOG_point   ("a_dst"     , a_dst);                                                                                                                                                                                                                                                                                        <* 
 *>    DEBUG_INPT   yLOG_point   ("a_ext"     , a_ext);                                                                                                                                                                                                                                                                                        <* 
 *>    --rce;  if (a_dst == NULL && a_ext == NULL) {                                                                                                                                                                                                                                                                                           <* 
 *>       ++a_src->WORK_FUNCS;                                                                                                                                                                                                                                                                                                                 <* 
 *>       ++a_src->WORK_MYSTRY;                                                                                                                                                                                                                                                                                                                <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                                                                                                                                                                                                                       <* 
 *>       return rce;                                                                                                                                                                                                                                                                                                                          <* 
 *>    }                                                                                                                                                                                                                                                                                                                                       <* 
 *>    if (a_ext != NULL) {                                                                                                                                                                                                                                                                                                                    <* 
 *>       DEBUG_INPT   yLOG_info    ("EXT"       , a_ext->name);                                                                                                                                                                                                                                                                               <* 
 *>       x_cat = a_ext->cat;                                                                                                                                                                                                                                                                                                                  <* 
 *>       DEBUG_INPT   yLOG_char    ("x_cat"     , x_cat);                                                                                                                                                                                                                                                                                     <* 
 *>       x_sub = a_ext->sub;                                                                                                                                                                                                                                                                                                                  <* 
 *>       DEBUG_INPT   yLOG_char    ("x_sub"     , x_sub);                                                                                                                                                                                                                                                                                     <* 
 *>    }                                                                                                                                                                                                                                                                                                                                       <* 
 *>    /+> --rce;  if (a_dst != NULL && a_ext != NULL) {                                            <*                                                                                                                                                                                                                                         <* 
 *>     *>    /+> DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                              <+/   <*                                                                                                                                                                                                                                         <* 
 *>     *>    /+> return 0;                                                                   <+/   <*                                                                                                                                                                                                                                         <* 
 *>     *>    a_ext = NULL;                                                                         <*                                                                                                                                                                                                                                         <* 
 *>     *>    DEBUG_INPT   yLOG_note    ("nulled out a_ext");                                       <*                                                                                                                                                                                                                                         <* 
 *>     *> }                                                                                        <+/                                                                                                                                                                                                                                        <* 
 *>                                                                                                                                                                                                                                                                                                                                            <* 
 *>    /+---(intra-project)------------------+/                                                                                                                                                                                                                                                                                                <* 
 *>    if (a_dst != NULL) {                                                                                                                                                                                                                                                                                                                    <* 
 *>       x_recurse = (a_src == a_dst);                                                                                                                                                                                                                                                                                                        <* 
 *>       x_local   = (a_src->c_file == a_dst->c_file);                                                                                                                                                                                                                                                                                        <* 
 *>       x_global  = (a_src->c_file->i_proj == a_dst->c_file->i_proj);                                                                                                                                                                                                                                                                        <* 
 *>       rc = poly_extern__scope  (x_recurse, x_local, x_global, &(a_src->WORK_FUNCS), &(a_src->WORK_RECURS), &(a_dst->WORK_ACALLS), &(a_src->WORK_LFUNCS), &(a_dst->WORK_LCALLS), &(a_src->WORK_GFUNCS), &(a_dst->WORK_GCALLS));                                                                                                             <* 
 *>       DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                                                                                                                                                                                                                                                                            <* 
 *>       return rc;                                                                                                                                                                                                                                                                                                                           <* 
 *>    }                                                                                                                                                                                                                                                                                                                                       <* 
 *>    /+---(external)-----------------------+/                                                                                                                                                                                                                                                                                                <* 
 *>    rc = 0;                                                                                                                                                                                                                                                                                                                                 <* 
 *>    ++a_src->WORK_FUNCS;                                                                                                                                                                                                                                                                                                                    <* 
 *>    if (rc != 1)  rc = poly_extern__debug   (x_cat, x_sub, &(a_ext->count), &(a_src->WORK_DFUNCS), &(a_src->WORK_DLONG ), &(a_src->WORK_DSHORT), &(a_src->WORK_DENTER), &(a_src->WORK_DEXITR), &(a_src->WORK_DEXIT));                                                                                                                       <* 
 *>    if (rc != 1)  rc = poly_extern__cstd    (x_cat, x_sub, &(a_ext->count), &(a_src->WORK_CSTD  ), &(a_src->WORK_INPUT ), &(a_src->WORK_TREAD ), &(a_src->WORK_BREAD ), &(a_src->WORK_OUTPUT), &(a_src->WORK_TWRITE), &(a_src->WORK_BWRITE), &(a_src->WORK_MEMORY), &(a_src->WORK_PROCS ), &(a_src->WORK_FILESYS), &(a_src->WORK_OPSYS));   <* 
 *>    if (rc != 1)  rc = poly_extern__outside (x_cat, x_sub, &(a_ext->count), &(a_src->WORK_OFUNCS), &(a_src->WORK_NCURSE), &(a_src->WORK_OPENGL), &(a_src->WORK_WINDOW), &(a_src->WORK_MYX   ), &(a_src->WORK_YLIB  ), &(a_src->WORK_VIKEYS));                                                                                               <* 
 *>    if (x_sub == 'Y')  poly_ylib_add (a_src, a_ext, a_line, NULL);                                                                                                                                                                                                                                                                          <* 
 *>    /+---(complete)-----------------------+/                                                                                                                                                                                                                                                                                                <* 
 *>    DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                                                                                                                                                                                                                                                                               <* 
 *>    return 0;                                                                                                                                                                                                                                                                                                                               <* 
 *> }                                                                                                                                                                                                                                                                                                                                          <*/

/*> char                                                                                                               <* 
 *> EXTERN__cflow_generate  (tFILE *a_file, char r_output [LEN_PATH])                                                  <* 
 *> {                                                                                                                  <* 
 *>    /+---(locals)-----------+-----------+-+/                                                                        <* 
 *>    char        rce         =  -10;                                                                                 <* 
 *>    char        rc          =    0;                                                                                 <* 
 *>    int         rci         =    0;                                                                                 <* 
 *>    char        x_source    [LEN_PATH]  = "";                                                                       <* 
 *>    char        x_base      [LEN_HUND]  = "";                                                                       <* 
 *>    char        x_output    [LEN_PATH]  = "";                                                                       <* 
 *>    char        x_cmd       [LEN_RECD]  = "";                                                                       <* 
 *>    /+---(header)-------------------------+/                                                                        <* 
 *>    DEBUG_INPT   yLOG_enter   (__FUNCTION__);                                                                       <* 
 *>    /+---(default)------------------------+/                                                                        <* 
 *>    if (r_output != NULL)  strcpy (r_output, "");                                                                   <* 
 *>    /+---(defense)------------------------+/                                                                        <* 
 *>    DEBUG_INPT   yLOG_point   ("a_file"    , a_file);                                                               <* 
 *>    --rce;  if (a_file == NULL) {                                                                                   <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                               <* 
 *>       return rce;                                                                                                  <* 
 *>    }                                                                                                               <* 
 *>    sprintf (x_source, "%s", a_file->i_name);                                                                       <* 
 *>    DEBUG_INPT   yLOG_info    ("x_source"  , x_source);                                                             <* 
 *>    /+---(pre-check)----------------------+/                                                                        <* 
 *>    rc = yENV_exists (x_source);                                                                                    <* 
 *>    DEBUG_INPT   yLOG_char    ("exists"     , rc);                                                                  <* 
 *>    --rce;  if (rc != 'r') {                                                                                        <* 
 *>       DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                                                    <* 
 *>       return rce;                                                                                                  <* 
 *>    }                                                                                                               <* 
 *>    /+---(get file base name)-------------+/                                                                        <* 
 *>    rc = yENV_name_detail (x_source, NULL, NULL, NULL, NULL, x_base, NULL, NULL, NULL);                             <* 
 *>    DEBUG_INPT   yLOG_value   ("ystrlcbase", rc);                                                                   <* 
 *>    --rce;  if (rc < 0) {                                                                                           <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                               <* 
 *>       return rce;                                                                                                  <* 
 *>    }                                                                                                               <* 
 *>    DEBUG_INPT   yLOG_info    ("x_base"    , x_base);                                                               <* 
 *>    /+---(create output name)-------------+/                                                                        <* 
 *>    sprintf (x_output, "%s/%s.cflow", a_file->i_proj->j_dir, x_base);                                               <* 
 *>    DEBUG_INPT   yLOG_info    ("x_output"  , x_output);                                                             <* 
 *>    /+---(handle)-------------------------+/                                                                        <* 
 *>    sprintf (x_cmd, "cflow  -x $(ls -1 %s 2> /dev/null | grep -vx unit) > %s  2> /dev/null", x_source, x_output);   <* 
 *>    DEBUG_INPT   yLOG_info    ("x_cmd"     , x_cmd);                                                                <* 
 *>    rci = system (x_cmd);                                                                                           <* 
 *>    DEBUG_INPT   yLOG_value   ("system"    , rci);                                                                  <* 
 *>    --rce;  if (rci < 0) {                                                                                          <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                               <* 
 *>       return  rce;                                                                                                 <* 
 *>    }                                                                                                               <* 
 *>    /+---(save-back)----------------------+/                                                                        <* 
 *>    if (r_output != NULL)  ystrlcpy (r_output, x_output, LEN_PATH);                                                 <* 
 *>    /+---(complete)-----------------------+/                                                                        <* 
 *>    DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                                                       <* 
 *>    return 1;                                                                                                       <* 
 *> }                                                                                                                  <*/

/*> char                                                                                                                                    <* 
 *> EXTERN__cflow_parse     (char a_curr [LEN_RECD], char r_funcname [LEN_TITLE], char *r_defn, char r_filename [LEN_TITLE], int *r_line)   <* 
 *> {                                                                                                                                       <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                                                             <* 
 *>    char        rce         =  -10;                                                                                                      <* 
 *>    char        rc          =    0;                                                                                                      <* 
 *>    char        x_recd      [LEN_RECD]  = "";                                                                                            <* 
 *>    char       *p           = NULL;                                                                                                      <* 
 *>    char       *q           = " :";                                                                                                      <* 
 *>    char       *r           = NULL;                                                                                                      <* 
 *>    char       *s           = NULL;                                                                                                      <* 
 *>    char        x_funcname  [LEN_TITLE] = "";                                                                                            <* 
 *>    char        x_defn      =  '-';                                                                                                      <* 
 *>    char        x_filename  [LEN_TITLE] = "";                                                                                            <* 
 *>    int         x_line      =    0;                                                                                                      <* 
 *>    /+---(header)-------------------------+/                                                                                             <* 
 *>    DEBUG_INPT   yLOG_enter   (__FUNCTION__);                                                                                            <* 
 *>    /+---(default)------------------------+/                                                                                             <* 
 *>    if (r_funcname != NULL)  strcpy (r_funcname, "");                                                                                    <* 
 *>    if (r_defn     != NULL)  *r_defn = '-';                                                                                              <* 
 *>    if (r_filename != NULL)  strcpy (r_filename, "");                                                                                    <* 
 *>    if (r_line     != NULL)  *r_line = -1;                                                                                               <* 
 *>    /+---(defense)------------------------+/                                                                                             <* 
 *>    DEBUG_INPT   yLOG_point   ("a_curr"    , a_curr);                                                                                    <* 
 *>    --rce;  if (a_curr == NULL || a_curr [0] == '\0') {                                                                                  <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                    <* 
 *>       return rce;                                                                                                                       <* 
 *>    }                                                                                                                                    <* 
 *>    DEBUG_INPT   yLOG_info    ("a_curr"    , a_curr);                                                                                    <* 
 *>    /+---(prepare)---------------------+/                                                                                                <* 
 *>    ystrlcpy (x_recd, a_curr, LEN_RECD);                                                                                                 <* 
 *>    /+---(get function)-------------------+/                                                                                             <* 
 *>    p = strtok_r (x_recd, q, &s);                                                                                                        <* 
 *>    --rce;  if (p == NULL) {                                                                                                             <* 
 *>       DEBUG_INPT   yLOG_note    ("can not find any fields, SKIP");                                                                      <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                    <* 
 *>       return rce;                                                                                                                       <* 
 *>    }                                                                                                                                    <* 
 *>    ystrlcpy (x_funcname, p, LEN_TITLE);                                                                                                 <* 
 *>    DEBUG_INPT   yLOG_info    ("x_funcname", x_funcname);                                                                                <* 
 *>    /+---(get if definition)-----------+/                                                                                                <* 
 *>    p = strtok_r (NULL  , q, &s);                                                                                                        <* 
 *>    DEBUG_INPT   yLOG_point   ("p"         , p);                                                                                         <* 
 *>    --rce;  if (p == NULL) {                                                                                                             <* 
 *>       DEBUG_INPT   yLOG_note    ("can not a another field, SKIP");                                                                      <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                    <* 
 *>       return rce;                                                                                                                       <* 
 *>    }                                                                                                                                    <* 
 *>    DEBUG_INPT   yLOG_char    ("def mark"  , p [0]);                                                                                     <* 
 *>    --rce;  if (p [0] == '*') {                                                                                                          <* 
 *>       x_defn = p [0];                                                                                                                   <* 
 *>       p = strtok_r (NULL  , q, &s);                                                                                                     <* 
 *>       DEBUG_INPT   yLOG_point   ("p"         , p);                                                                                      <* 
 *>       if (p == NULL) {                                                                                                                  <* 
 *>          DEBUG_INPT   yLOG_note    ("can not a another field, SKIP");                                                                   <* 
 *>          DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                 <* 
 *>          return rce;                                                                                                                    <* 
 *>       }                                                                                                                                 <* 
 *>    }                                                                                                                                    <* 
 *>    /+---(get file)-----------------------+/                                                                                             <* 
 *>    r = strrchr (p, '/');                                                                                                                <* 
 *>    if (r == NULL) {                                                                                                                     <* 
 *>       r = p;                                                                                                                            <* 
 *>       DEBUG_INPT   yLOG_note    ("no directory portion found");                                                                         <* 
 *>    } else {                                                                                                                             <* 
 *>       ++r;                                                                                                                              <* 
 *>    }                                                                                                                                    <* 
 *>    ystrlcpy (x_filename, r, LEN_TITLE);                                                                                                 <* 
 *>    DEBUG_INPT   yLOG_info    ("x_filename"  , x_filename);                                                                              <* 
 *>    /+---(line)---------------------------+/                                                                                             <* 
 *>    p = strtok_r (NULL  , q, &s);                                                                                                        <* 
 *>    DEBUG_INPT   yLOG_point   ("p"         , p);                                                                                         <* 
 *>    --rce;  if (p == NULL) {                                                                                                             <* 
 *>       DEBUG_INPT   yLOG_note    ("can not find another field, SKIP");                                                                   <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                    <* 
 *>       return rce;                                                                                                                       <* 
 *>    }                                                                                                                                    <* 
 *>    x_line = atoi (p);                                                                                                                   <* 
 *>    DEBUG_INPT   yLOG_value   ("x_line"    , x_line);                                                                                    <* 
 *>    if (x_line <= 0) {                                                                                                                   <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                    <* 
 *>       return rce;                                                                                                                       <* 
 *>    }                                                                                                                                    <* 
 *>    /+---(save-back)----------------------+/                                                                                             <* 
 *>    if (r_funcname != NULL)  ystrlcpy (r_funcname, x_funcname, LEN_TITLE);                                                               <* 
 *>    if (r_defn     != NULL)  *r_defn = x_defn;                                                                                           <* 
 *>    if (r_filename != NULL)  ystrlcpy (r_filename, x_filename, LEN_TITLE);                                                               <* 
 *>    if (r_line     != NULL)  *r_line = x_line;                                                                                           <* 
 *>    /+---(complete)-----------------------+/                                                                                             <* 
 *>    DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                                                                            <* 
 *>    return 1;                                                                                                                            <* 
 *> }                                                                                                                                       <*/

/*> char                                                                                                                                                                    <* 
 *> EXTERN__cflow_pointers  (tFILE *a_file, char a_funcname [LEN_TITLE], char a_filename [LEN_TITLE], int a_line, tFUNC **r_source, tFUNC **r_target, tEXTERN **r_extern)   <* 
 *> {                                                                                                                                                                       <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                                                                                             <* 
 *>    char        rce         =  -10;                                                                                                                                      <* 
 *>    char        rc          =    0;                                                                                                                                      <* 
 *>    tPROJ      *x_proj      = NULL;                                                                                                                                      <* 
 *>    tFUNC      *x_source    = NULL;                                                                                                                                      <* 
 *>    tFUNC      *x_target    = NULL;                                                                                                                                      <* 
 *>    tEXTERN    *x_extern    = NULL;                                                                                                                                      <* 
 *>    /+---(header)-------------------------+/                                                                                                                             <* 
 *>    DEBUG_INPT   yLOG_enter   (__FUNCTION__);                                                                                                                            <* 
 *>    /+---(default)------------------------+/                                                                                                                             <* 
 *>    if (r_source != NULL)  *r_source = NULL;                                                                                                                             <* 
 *>    if (r_target != NULL)  *r_target = NULL;                                                                                                                             <* 
 *>    if (r_extern != NULL)  *r_extern = NULL;                                                                                                                             <* 
 *>    /+---(defense)------------------------+/                                                                                                                             <* 
 *>    DEBUG_INPT   yLOG_point   ("a_file"    , a_file);                                                                                                                    <* 
 *>    --rce;  if (a_file     == NULL) {                                                                                                                                    <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                                                    <* 
 *>       return rce;                                                                                                                                                       <* 
 *>    }                                                                                                                                                                    <* 
 *>    DEBUG_INPT   yLOG_info    ("->i_name"  , a_file->i_name);                                                                                                            <* 
 *>    DEBUG_INPT   yLOG_point   ("a_filename", a_filename);                                                                                                                <* 
 *>    --rce;  if (a_filename == NULL || a_filename [0] == '\0') {                                                                                                          <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                                                    <* 
 *>       return rce;                                                                                                                                                       <* 
 *>    }                                                                                                                                                                    <* 
 *>    DEBUG_INPT   yLOG_info    ("a_filename", a_filename);                                                                                                                <* 
 *>    --rce;  if (strcmp (a_filename, a_file->i_name) != 0) {                                                                                                              <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                                                    <* 
 *>       return rce;                                                                                                                                                       <* 
 *>    }                                                                                                                                                                    <* 
 *>    DEBUG_INPT   yLOG_point   ("a_funcname", a_funcname);                                                                                                                <* 
 *>    --rce;  if (a_funcname == NULL || a_funcname [0] == '\0') {                                                                                                          <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                                                    <* 
 *>       return rce;                                                                                                                                                       <* 
 *>    }                                                                                                                                                                    <* 
 *>    DEBUG_INPT   yLOG_info    ("a_funcname", a_funcname);                                                                                                                <* 
 *>    /+---(project)------------------------+/                                                                                                                             <* 
 *>    x_proj = a_file->i_proj;                                                                                                                                             <* 
 *>    DEBUG_INPT   yLOG_point   ("x_proj"    , x_proj);                                                                                                                    <* 
 *>    DEBUG_INPT   yLOG_info    ("->j_name"  , x_proj->j_name);                                                                                                            <* 
 *>    /+---(source function)----------------+/                                                                                                                             <* 
 *>    rc = FUNCS_by_file_line    (a_file, a_line, &x_source);                                                                                                              <* 
 *>    DEBUG_INPT   yLOG_value   ("by_line"   , rc);                                                                                                                        <* 
 *>    DEBUG_INPT   yLOG_point   ("x_source"  , x_source);                                                                                                                  <* 
 *>    --rce;  if (rc < 0 || x_source == NULL) {                                                                                                                            <* 
 *>       DEBUG_INPT   yLOG_note    ("source in file (by line) not found");                                                                                                 <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                                                    <* 
 *>       return rce;                                                                                                                                                       <* 
 *>    }                                                                                                                                                                    <* 
 *>    DEBUG_INPT   yLOG_info    ("->c_name"  , x_source->c_name);                                                                                                          <* 
 *>    /+---(target function)----------------+/                                                                                                                             <* 
 *>    rc = FUNCS_in_proj_by_name (x_proj, a_funcname, &x_target);                                                                                                          <* 
 *>    DEBUG_INPT   yLOG_value   ("by_name"   , rc);                                                                                                                        <* 
 *>    DEBUG_INPT   yLOG_point   ("x_target"  , x_target);                                                                                                                  <* 
 *>    if (x_target != NULL) {                                                                                                                                              <* 
 *>       DEBUG_INPT   yLOG_info    ("->c_name"  , x_target->c_name);                                                                                                       <* 
 *>    } else {                                                                                                                                                             <* 
 *>       DEBUG_INPT   yLOG_note    ("target in project not found");                                                                                                        <* 
 *>    }                                                                                                                                                                    <* 
 *>    /+---(extern)-------------------------+/                                                                                                                             <* 
 *>    --rce;  if (x_target == NULL) {                                                                                                                                      <* 
 *>       rc = EXTERN_by_name  (a_funcname, &x_extern, NULL);                                                                                                               <* 
 *>       DEBUG_INPT   yLOG_value   ("extern"    , rc);                                                                                                                     <* 
 *>       DEBUG_INPT   yLOG_point   ("x_extern"  , x_extern);                                                                                                               <* 
 *>       if (rc < 0 || x_extern == NULL) {                                                                                                                                 <* 
 *>          DEBUG_INPT   yLOG_note    ("neither target in project or external found");                                                                                     <* 
 *>          /+> printf ("MYSTRY extern a å%sæ\n", a_funcname);                           <+/                                                                               <* 
 *>          rc = ySCORE_stats_inc   (my.s_yscore, x_source->c_stats, "CALLTO"  );                                                                                          <* 
 *>          DEBUG_INPT   yLOG_value   ("CALLTO"    , rc);                                                                                                                  <* 
 *>          rc = ySCORE_stats_inc   (my.s_yscore, x_source->c_stats, "MYSTRY"  );                                                                                          <* 
 *>          DEBUG_INPT   yLOG_value   ("MYSTRY"    , rc);                                                                                                                  <* 
 *>          DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                                                 <* 
 *>          return rce;                                                                                                                                                    <* 
 *>       }                                                                                                                                                                 <* 
 *>    }                                                                                                                                                                    <* 
 *>    /+---(save-back)----------------------+/                                                                                                                             <* 
 *>    if (r_source != NULL)  *r_source = x_source;                                                                                                                         <* 
 *>    if (r_target != NULL)  *r_target = x_target;                                                                                                                         <* 
 *>    if (r_extern != NULL)  *r_extern = x_extern;                                                                                                                         <* 
 *>    /+---(complete)-----------------------+/                                                                                                                             <* 
 *>    DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                                                                                                            <* 
 *>    return 1;                                                                                                                                                            <* 
 *> }                                                                                                                                                                       <*/

/*> char                                                                                        <* 
 *> EXTERN__cflow_scope     (tFUNC *a_source, tFUNC *a_target, tEXTERN *a_extern)               <* 
 *> {                                                                                           <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                 <* 
 *>    char        rce         =  -10;                                                          <* 
 *>    char        rc          =    0;                                                          <* 
 *>    /+---(header)-------------------------+/                                                 <* 
 *>    DEBUG_INPT   yLOG_enter   (__FUNCTION__);                                                <* 
 *>    /+---(defense)------------------------+/                                                 <* 
 *>    DEBUG_INPT   yLOG_point   ("a_source"  , a_source);                                      <* 
 *>    --rce;  if (a_source   == NULL) {                                                        <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                        <* 
 *>       return rce;                                                                           <* 
 *>    }                                                                                        <* 
 *>    DEBUG_INPT   yLOG_point   ("c_name"    , a_source->c_name);                              <* 
 *>    /+---(always)-------------------------+/                                                 <* 
 *>    rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "CALLTO"  );                    <* 
 *>    DEBUG_INPT   yLOG_value   ("CALLTO"    , rc);                                            <* 
 *>    /+---(check target)-------------------+/                                                 <* 
 *>    DEBUG_INPT   yLOG_point   ("a_target"  , a_target);                                      <* 
 *>    DEBUG_INPT   yLOG_point   ("a_extern"  , a_extern);                                      <* 
 *>    if (a_target   == NULL && a_extern == NULL) {                                            <* 
 *>       DEBUG_INPT   yLOG_note    ("unknown call");                                           <* 
 *>       /+> printf ("MYSTRY extern b å%sæ\n", a_source->c_name);                        <+/   <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "MYSTRY"  );                 <* 
 *>       DEBUG_INPT   yLOG_value   ("MYSTRY"    , rc);                                         <* 
 *>       DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                             <* 
 *>       return 0;                                                                             <* 
 *>    }                                                                                        <* 
 *>    if (a_target == NULL) {                                                                  <* 
 *>       DEBUG_INPT   yLOG_note    ("external call");                                          <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "XFUNC"   );                 <* 
 *>       DEBUG_INPT   yLOG_value   ("XFUNC"     , rc);                                         <* 
 *>       DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                             <* 
 *>       return 0;                                                                             <* 
 *>    }                                                                                        <* 
 *>    /+---(if target)----------------------+/                                                 <* 
 *>    rc = ySCORE_stats_inc   (my.s_yscore, a_target->c_stats, "CALLBY"  );                    <* 
 *>    DEBUG_INPT   yLOG_value   ("CALLBY"    , rc);                                            <* 
 *>    /+---(recursive)----------------------+/                                                 <* 
 *>    if (a_source == a_target) {                                                              <* 
 *>       DEBUG_INPT   yLOG_note    ("call is recursive");                                      <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "RECURS"  );                 <* 
 *>       DEBUG_INPT   yLOG_value   ("RECURS"    , rc);                                         <* 
 *>       DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                             <* 
 *>       return 1;                                                                             <* 
 *>    }                                                                                        <* 
 *>    /+---(file/local)---------------------+/                                                 <* 
 *>    if (a_source->c_file == a_target->c_file) {                                              <* 
 *>       DEBUG_INPT   yLOG_note    ("call is local, within a single file");                    <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "LFUNC"   );                 <* 
 *>       DEBUG_INPT   yLOG_value   ("LFUNC"     , rc);                                         <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_target->c_stats, "LCALL"   );                 <* 
 *>       DEBUG_INPT   yLOG_value   ("LCALL"     , rc);                                         <* 
 *>       DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                             <* 
 *>       return 2;                                                                             <* 
 *>    }                                                                                        <* 
 *>    /+---(global/project)-----------------+/                                                 <* 
 *>    if (a_source->c_file->i_proj == a_target->c_file->i_proj) {                              <* 
 *>       DEBUG_INPT   yLOG_note    ("call is global, within the same project");                <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "GFUNC"   );                 <* 
 *>       DEBUG_INPT   yLOG_value   ("GFUNC"     , rc);                                         <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_target->c_stats, "GCALL"   );                 <* 
 *>       DEBUG_INPT   yLOG_value   ("GCALL"     , rc);                                         <* 
 *>       DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                             <* 
 *>       return 3;                                                                             <* 
 *>    }                                                                                        <* 
 *>    /+---(external)-----------------------+/                                                 <* 
 *>    DEBUG_INPT   yLOG_note    ("call is outside project");                                   <* 
 *>    rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "XFUNC"   );                    <* 
 *>    DEBUG_INPT   yLOG_value   ("XFUNC"     , rc);                                            <* 
 *>    /+---(complete)-----------------------+/                                                 <* 
 *>    DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                                <* 
 *>    return 0;                                                                                <* 
 *> }                                                                                           <*/

/*> char                                                                              <* 
 *> EXTERN__cflow_debug     (tFUNC *a_source, char a_cat, char a_sub)                 <* 
 *> {                                                                                 <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                       <* 
 *>    char        rc          =   "";                                                <* 
 *>    char        x_style     =  '-';                                                <* 
 *>    /+---(header)-------------------------+/                                       <* 
 *>    DEBUG_INPT   yLOG_enter   (__FUNCTION__);                                      <* 
 *>    /+---(grab style)---------------------+/                                       <* 
 *>    x_style = ySCORE_stats_value (my.s_yscore, a_source->c_stats, "DSTYLE"  );     <* 
 *>    /+---(handle category)----------------+/                                       <* 
 *>    DEBUG_INPT   yLOG_char    ("a_cat"     , a_cat);                               <* 
 *>    switch (a_cat) {                                                               <* 
 *>    case 'D' :                                                                     <* 
 *>       DEBUG_INPT   yLOG_note    ("debug long-style extern");                      <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "DLONG"   );       <* 
 *>       switch (x_style) {                                                          <* 
 *>       case  0  :  case '·' :  case '²' :  case 'l' :                              <* 
 *>          ySCORE_stats_set   (my.s_yscore, a_source->c_stats, "DSTYLE"  , 'l');    <* 
 *>          break;                                                                   <* 
 *>       case 's' :                                                                  <* 
 *>          ySCORE_stats_set   (my.s_yscore, a_source->c_stats, "DSTYLE"  , '°');    <* 
 *>          break;                                                                   <* 
 *>       }                                                                           <* 
 *>       break;                                                                      <* 
 *>    case 'd' :                                                                     <* 
 *>       DEBUG_INPT   yLOG_note    ("debug short-style extern");                     <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "DSHORT"  );       <* 
 *>       switch (x_style) {                                                          <* 
 *>       case  0  :  case '·' :  case '²' :  case 's' :                              <* 
 *>          ySCORE_stats_set   (my.s_yscore, a_source->c_stats, "DSTYLE"  , 's');    <* 
 *>          break;                                                                   <* 
 *>       case 'l' :                                                                  <* 
 *>          ySCORE_stats_set   (my.s_yscore, a_source->c_stats, "DSTYLE"  , '°');    <* 
 *>          break;                                                                   <* 
 *>       }                                                                           <* 
 *>       break;                                                                      <* 
 *>       break;                                                                      <* 
 *>    case 'ë' :                                                                     <* 
 *>       DEBUG_INPT   yLOG_note    ("debug configuration extern");                   <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "DCONF"   );       <* 
 *>       break;                                                                      <* 
 *>    case 'U' :                                                                     <* 
 *>       DEBUG_INPT   yLOG_note    ("yURG extern");                                  <* 
 *>       break;                                                                      <* 
 *>    default  :                                                                     <* 
 *>       DEBUG_INPT   yLOG_note    ("not a debug call, exiting");                    <* 
 *>       DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                   <* 
 *>       return 0;                                                                   <* 
 *>       break;                                                                      <* 
 *>    }                                                                              <* 
 *>    /+---(always)-------------------------+/                                       <* 
 *>    rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "DFUNC"   );          <* 
 *>    DEBUG_INPT   yLOG_value   ("DFUNC"     , rc);                                  <* 
 *>    rc = ySCORE_stats_dec   (my.s_yscore, a_source->c_stats, "XFUNC"   );          <* 
 *>    DEBUG_INPT   yLOG_value   ("XFUNC"     , rc);                                  <* 
 *>    /+---(handle debug subs)--------------+/                                       <* 
 *>    DEBUG_INPT   yLOG_char    ("a_sub"     , a_sub);                               <* 
 *>    if (strchr ("Ddë", a_cat) != NULL) {                                           <* 
 *>       switch (a_sub) {                                                            <* 
 *>       case 'e' :                                                                  <* 
 *>          DEBUG_INPT   yLOG_note    ("debug function entry");                      <* 
 *>          rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "DENTER"  );    <* 
 *>          break;                                                                   <* 
 *>       case 'x' :                                                                  <* 
 *>          DEBUG_INPT   yLOG_note    ("debug function exit (normal)");              <* 
 *>          rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "DEXIT"   );    <* 
 *>          break;                                                                   <* 
 *>       case 'r' :                                                                  <* 
 *>          DEBUG_INPT   yLOG_note    ("debug function exit (warning)");             <* 
 *>          rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "DEXITR"  );    <* 
 *>          break;                                                                   <* 
 *>       }                                                                           <* 
 *>    }                                                                              <* 
 *>    /+---(handle debug subs)--------------+/                                       <* 
 *>    else {                                                                         <* 
 *>       switch (a_sub) {                                                            <* 
 *>       case 'u' :                                                                  <* 
 *>          DEBUG_INPT   yLOG_note    ("yURG system messages");                      <* 
 *>          rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "UMSG"    );    <* 
 *>          break;                                                                   <* 
 *>       case 'U' :                                                                  <* 
 *>          DEBUG_INPT   yLOG_note    ("yURG system warnings");                      <* 
 *>          rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "UERR"    );    <* 
 *>          break;                                                                   <* 
 *>       case 'û' :                                                                  <* 
 *>          DEBUG_INPT   yLOG_note    ("yURG configuration");                        <* 
 *>          rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "UCONF"   );    <* 
 *>          break;                                                                   <* 
 *>       default  :                                                                  <* 
 *>          DEBUG_INPT   yLOG_note    ("not specificiall recordable");               <* 
 *>          break;                                                                   <* 
 *>       }                                                                           <* 
 *>    }                                                                              <* 
 *>    /+---(complete)-----------------------+/                                       <* 
 *>    DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                      <* 
 *>    return 1;                                                                      <* 
 *> }                                                                                 <*/

/*> char                                                                              <* 
 *> EXTERN__cflow_group     (tFUNC *a_source, char a_group)                           <* 
 *> {                                                                                 <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                       <* 
 *>    char        rc          =   "";                                                <* 
 *>    /+---(header)-------------------------+/                                       <* 
 *>    DEBUG_INPT   yLOG_enter   (__FUNCTION__);                                      <* 
 *>    /+---(handle category)----------------+/                                       <* 
 *>    DEBUG_INPT   yLOG_char    ("a_group"   , a_group);                             <* 
 *>    switch (a_group) {                                                             <* 
 *>    case 'a' :                                                                     <* 
 *>       DEBUG_INPT   yLOG_note    ("standard ansi-c");                              <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "CSTD"    );       <* 
 *>       break;                                                                      <* 
 *>    case 'p' :                                                                     <* 
 *>       DEBUG_INPT   yLOG_note    ("standard posix-c");                             <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "POSIX"   );       <* 
 *>       break;                                                                      <* 
 *>    case 'x' :                                                                     <* 
 *>       DEBUG_INPT   yLOG_note    ("extended-c");                                   <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "EXTEND"  );       <* 
 *>       break;                                                                      <* 
 *>    case 's' :                                                                     <* 
 *>       DEBUG_INPT   yLOG_note    ("security related");                             <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "SECURE"  );       <* 
 *>       break;                                                                      <* 
 *>    case 'C' :                                                                     <* 
 *>       DEBUG_INPT   yLOG_note    ("heatherly core");                               <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "CORE"    );       <* 
 *>       break;                                                                      <* 
 *>    case 'V' :                                                                     <* 
 *>       DEBUG_INPT   yLOG_note    ("heatherly vi-keys");                            <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "VIKEYS"  );       <* 
 *>       break;                                                                      <* 
 *>    case 'G' :                                                                     <* 
 *>       DEBUG_INPT   yLOG_note    ("heatherly visual graphics");                    <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "GRAPH"   );       <* 
 *>       break;                                                                      <* 
 *>    case 'O' :                                                                     <* 
 *>       DEBUG_INPT   yLOG_note    ("heatherly other ylib");                         <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "YLIB"    );       <* 
 *>       break;                                                                      <* 
 *>    case '~' :                                                                     <* 
 *>       DEBUG_INPT   yLOG_note    ("heatherly solo libraries");                     <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "SOLO"    );       <* 
 *>       break;                                                                      <* 
 *>    case '!' :                                                                     <* 
 *>       DEBUG_INPT   yLOG_note    ("alien, third-party libraries");                 <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "ALIEN"   );       <* 
 *>       break;                                                                      <* 
 *>    }                                                                              <* 
 *>    /+---(complete)-----------------------+/                                       <* 
 *>    DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                      <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/

/*> char                                                                                        <* 
 *> EXTERN__cflow_cstd      (tFUNC *a_source, char a_cat, char a_sub)                           <* 
 *> {                                                                                           <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                 <* 
 *>    char        rc          =   "";                                                          <* 
 *>    /+---(header)-------------------------+/                                                 <* 
 *>    DEBUG_INPT   yLOG_enter   (__FUNCTION__);                                                <* 
 *>    /+---(check library)------------------+/                                                 <* 
 *>    if (a_cat != 'C') {                                                                      <* 
 *>       DEBUG_INPT   yLOG_note    ("not a core library extern call");                         <* 
 *>       DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                             <* 
 *>       return 0;                                                                             <* 
 *>    }                                                                                        <* 
 *>    /+---(handle inputs)------------------+/                                                 <* 
 *>    switch (a_sub) {                                                                         <* 
 *>    case 'i'  :                                                                              <* 
 *>       DEBUG_INPT   yLOG_note    ("input by stdin");                                         <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "INPUT"   );                 <* 
 *>       break;                                                                                <* 
 *>    case 'r'  :                                                                              <* 
 *>       DEBUG_INPT   yLOG_note    ("input by text stream/file");                              <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "INTXT"   );                 <* 
 *>       break;                                                                                <* 
 *>    case 'R'  :                                                                              <* 
 *>       DEBUG_INPT   yLOG_note    ("input by binary stream/file");                            <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "INBIN"   );                 <* 
 *>       break;                                                                                <* 
 *>    case 'ø'  :                                                                              <* 
 *>       DEBUG_INPT   yLOG_note    ("input by yPARSE");                                        <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "IPARSE"  );                 <* 
 *>       break;                                                                                <* 
 *>    }                                                                                        <* 
 *>    /+---(handle inputs)------------------+/                                                 <* 
 *>    switch (a_sub) {                                                                         <* 
 *>    case 'o'  :                                                                              <* 
 *>       DEBUG_INPT   yLOG_note    ("output by stdout/stderr");                                <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "OUTPUT"  );                 <* 
 *>       break;                                                                                <* 
 *>    case 'w'  :                                                                              <* 
 *>       DEBUG_INPT   yLOG_note    ("output by text stream/file");                             <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "OUTTXT"  );                 <* 
 *>       break;                                                                                <* 
 *>    case 'W'  :                                                                              <* 
 *>       DEBUG_INPT   yLOG_note    ("output by binary stream/file");                           <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "OUTBIN"  );                 <* 
 *>       break;                                                                                <* 
 *>    case 'ÿ'  :                                                                              <* 
 *>       DEBUG_INPT   yLOG_note    ("output by yPARSE");                                       <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "OPARSE"  );                 <* 
 *>       break;                                                                                <* 
 *>    }                                                                                        <* 
 *>    /+---(handle system)------------------+/                                                 <* 
 *>    switch (a_sub) {                                                                         <* 
 *>    case 'm'  :                                                                              <* 
 *>       DEBUG_INPT   yLOG_note    ("memory management");                                      <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "MEMORY"  );                 <* 
 *>       break;                                                                                <* 
 *>    case 'p'  :                                                                              <* 
 *>       DEBUG_INPT   yLOG_note    ("process management");                                     <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "PROCS"   );                 <* 
 *>       break;                                                                                <* 
 *>    case 's'  :                                                                              <* 
 *>       DEBUG_INPT   yLOG_note    ("operating-system calls");                                 <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "OPSYS"   );                 <* 
 *>       break;                                                                                <* 
 *>    case 'f'  :                                                                              <* 
 *>       DEBUG_INPT   yLOG_note    ("file-system management");                                 <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "FILSYS"  );                 <* 
 *>       break;                                                                                <* 
 *>    case 't'  :                                                                              <* 
 *>       DEBUG_INPT   yLOG_note    ("parallel execution");                                     <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "THREAD"  );                 <* 
 *>       break;                                                                                <* 
 *>    case 'u'  : case 'g'  : case 'S'  :                                                      <* 
 *>       DEBUG_INPT   yLOG_note    ("security-related");                                       <* 
 *>       /+> rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "SECURE"  );       <+/   <* 
 *>       break;                                                                                <* 
 *>    }                                                                                        <* 
 *>    /+---(complete)-----------------------+/                                                 <* 
 *>    DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                                <* 
 *>    return 1;                                                                                <* 
 *> }                                                                                           <*/

/*> char                                                                                        <* 
 *> EXTERN__cflow_biggies       (tFUNC *a_source, char a_cat, char a_sub)                       <* 
 *> {                                                                                           <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                 <* 
 *>    char        rc          =    0;                                                          <* 
 *>    /+---(header)-------------------------+/                                                 <* 
 *>    DEBUG_INPT   yLOG_enter   (__FUNCTION__);                                                <* 
 *>    /+---(biggies)------------------------+/                                                 <* 
 *>    DEBUG_INPT   yLOG_char    ("a_cat"     , a_cat);                                         <* 
 *>    switch (a_cat) {                                                                         <* 
 *>    case 'N' :                                                                               <* 
 *>       DEBUG_INPT   yLOG_note    ("curses (text interface) related");                        <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "NCURSE"  );                 <* 
 *>       break;                                                                                <* 
 *>    case 'X' :                                                                               <* 
 *>       DEBUG_INPT   yLOG_note    ("x-windows (graphic interface) related");                  <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "WINDOW"  );                 <* 
 *>       break;                                                                                <* 
 *>    case 'O' :                                                                               <* 
 *>       DEBUG_INPT   yLOG_note    ("opengl (graphic interface) related");                     <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "OPENGL"  );                 <* 
 *>       break;                                                                                <* 
 *>    case 'Y' :                                                                               <* 
 *>       DEBUG_INPT   yLOG_note    ("opengl (graphic libraries) related");                     <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "YGRAPH"  );                 <* 
 *>       break;                                                                                <* 
 *>    /+> case 'y' :                                                                     <*    <* 
 *>     *>    DEBUG_INPT   yLOG_note    ("general custome y-library related");            <*    <* 
 *>     *>    rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "YLIB"    );       <*    <* 
 *>     *>    break;                                                                      <+/   <* 
 *>    /+> case 'V' :                                                                     <*    <* 
 *>     *>    DEBUG_INPT   yLOG_note    ("vi-keys implementation library related");       <*    <* 
 *>     *>    rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "VIKEYS"  );       <*    <* 
 *>     *>    break;                                                                      <+/   <* 
 *>    default  :                                                                               <* 
 *>       DEBUG_INPT   yLOG_note    ("other library related");                                  <* 
 *>       rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "OFUNC"   );                 <* 
 *>       break;                                                                                <* 
 *>    }                                                                                        <* 
 *>    /+---(complete)-----------------------+/                                                 <* 
 *>    DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                                <* 
 *>    return 1;                                                                                <* 
 *> }                                                                                           <*/

/*> char                                                                                                                                                                  <* 
 *> poly_extern__outside    (cchar a_cat, cchar a_sub, int *r_ecount, int *r_ofunc, int *r_ncurse, int *r_opengl, int *r_window, int *r_myx, int *r_ylib, int *r_vikey)   <* 
 *> {                                                                                                                                                                     <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                                                                                           <* 
 *>    char        rce         =  -10;                                                                                                                                    <* 
 *>    /+---(header)-------------------------+/                                                                                                                           <* 
 *>    DEBUG_INPT   yLOG_senter  (__FUNCTION__);                                                                                                                          <* 
 *>    /+---(defense)------------------------+/                                                                                                                           <* 
 *>    DEBUG_INPT   yLOG_schar   (a_cat);                                                                                                                                 <* 
 *>    DEBUG_INPT   yLOG_schar   (a_sub);                                                                                                                                 <* 
 *>    /+---(all)----------------------------+/                                                                                                                           <* 
 *>    if (r_ecount != NULL)  ++(*r_ecount);                                                                                                                              <* 
 *>    /+---(function)-----------------------+/                                                                                                                           <* 
 *>    switch (a_cat) {                                                                                                                                                   <* 
 *>    case 'N' :                                                                                                                                                         <* 
 *>       DEBUG_INPT   yLOG_snote   ("curses");                                                                                                                           <* 
 *>       if (r_ofunc  != NULL)  ++(*r_ofunc );                                                                                                                           <* 
 *>       if (r_ncurse != NULL)  ++(*r_ncurse);                                                                                                                           <* 
 *>       break;                                                                                                                                                          <* 
 *>    case 'O' :                                                                                                                                                         <* 
 *>       DEBUG_INPT   yLOG_snote   ("opengl");                                                                                                                           <* 
 *>       if (r_ofunc  != NULL)  ++(*r_ofunc );                                                                                                                           <* 
 *>       if (r_opengl != NULL)  ++(*r_opengl);                                                                                                                           <* 
 *>       break;                                                                                                                                                          <* 
 *>    case 'X' :                                                                                                                                                         <* 
 *>       DEBUG_INPT   yLOG_snote   ("windows");                                                                                                                          <* 
 *>       if (r_ofunc  != NULL)  ++(*r_ofunc );                                                                                                                           <* 
 *>       if (r_window != NULL)  ++(*r_window);                                                                                                                           <* 
 *>       break;                                                                                                                                                          <* 
 *>    case 'y' :                                                                                                                                                         <* 
 *>       DEBUG_INPT   yLOG_snote   ("core ylibs");                                                                                                                       <* 
 *>       if (r_ylib   != NULL)  ++(*r_ylib  );                                                                                                                           <* 
 *>       break;                                                                                                                                                          <* 
 *>    case 'Y' :                                                                                                                                                         <* 
 *>       DEBUG_INPT   yLOG_snote   ("graph ylibs");                                                                                                                      <* 
 *>       if (r_myx    != NULL)  ++(*r_myx   );                                                                                                                           <* 
 *>       if (r_ylib   != NULL)  ++(*r_ylib  );                                                                                                                           <* 
 *>       break;                                                                                                                                                          <* 
 *>    case 'V' :                                                                                                                                                         <* 
 *>       DEBUG_INPT   yLOG_snote   ("vi-keys");                                                                                                                          <* 
 *>       if (r_vikey  != NULL)  ++(*r_vikey );                                                                                                                           <* 
 *>       break;                                                                                                                                                          <* 
 *>    case '-' :                                                                                                                                                         <* 
 *>       DEBUG_INPT   yLOG_snote   ("misc");                                                                                                                             <* 
 *>       if (r_ofunc  != NULL)  ++(*r_ofunc );                                                                                                                           <* 
 *>       break;                                                                                                                                                          <* 
 *>    default  :                                                                                                                                                         <* 
 *>       DEBUG_INPT   yLOG_snote   ("non-recordable");                                                                                                                   <* 
 *>       break;                                                                                                                                                          <* 
 *>    }                                                                                                                                                                  <* 
 *>    /+---(complete)-----------------------+/                                                                                                                           <* 
 *>    DEBUG_INPT   yLOG_sexit   (__FUNCTION__);                                                                                                                          <* 
 *>    return 1;                                                                                                                                                          <* 
 *> }                                                                                                                                                                     <*/

/*> char                                                                                                            <* 
 *> EXTERN__cflow_handler   (tFILE* a_file, char a_funcname [LEN_TITLE], char a_filename [LEN_TITLE], int a_line)   <* 
 *> {                                                                                                               <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                                     <* 
 *>    char        rce         =  -10;                                                                              <* 
 *>    int         rc          =    0;                                                                              <* 
 *>    tPROJ      *x_proj      = NULL;                                                                              <* 
 *>    tFUNC      *x_source    = NULL;                                                                              <* 
 *>    tFUNC      *x_target    = NULL;                                                                              <* 
 *>    /+---(header)-------------------------+/                                                                     <* 
 *>    DEBUG_INPT   yLOG_enter   (__FUNCTION__);                                                                    <* 
 *>    /+---(defense)------------------------+/                                                                     <* 
 *>    DEBUG_INPT   yLOG_point   ("a_file"    , a_file);                                                            <* 
 *>    --rce;  if (a_file == NULL) {                                                                                <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                            <* 
 *>       return rce;                                                                                               <* 
 *>    }                                                                                                            <* 
 *>    DEBUG_INPT   yLOG_info    ("->i_name"  , a_file->i_name);                                                    <* 
 *>    /+---(project)------------------------+/                                                                     <* 
 *>    x_proj = a_file->i_proj;                                                                                     <* 
 *>    DEBUG_INPT   yLOG_point   ("x_proj"    , x_proj);                                                            <* 
 *>    DEBUG_INPT   yLOG_info    ("->j_name"  , x_proj->j_name);                                                    <* 
 *>    /+---(source function)----------------+/                                                                     <* 
 *>    rc = FUNCS_by_file_line    (a_file, a_line, &x_source);                                                      <* 
 *>    DEBUG_INPT   yLOG_value   ("by_line"   , rc);                                                                <* 
 *>    DEBUG_INPT   yLOG_point   ("x_source"  , x_source);                                                          <* 
 *>    --rce;  if (rc < 0 || x_source == NULL) {                                                                    <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                            <* 
 *>       return rce;                                                                                               <* 
 *>    }                                                                                                            <* 
 *>    DEBUG_INPT   yLOG_point   ("->c_name"  , x_source->c_name);                                                  <* 
 *>    /+---(project)------------------------+/                                                                     <* 
 *>    rc = FUNCS_in_proj_by_name (x_proj, a_funcname, &x_target);                                                  <* 
 *>    DEBUG_INPT   yLOG_value   ("by_name"   , rc);                                                                <* 
 *>    DEBUG_INPT   yLOG_point   ("x_target"  , x_target);                                                          <* 
 *>    --rce;  if (x_source != NULL) {                                                                              <* 
 *>       DEBUG_INPT   yLOG_point   ("->c_name"  , x_target->c_name);                                               <* 
 *>    }                                                                                                            <* 
 *>                                                                                                                 <* 
 *>                                                                                                                 <* 
 *>                                                                                                                 <* 
 *>    return 1;                                                                                                    <* 
 *> }                                                                                                               <*/

/*> char                                                                                 <* 
 *> EXTERN_cflow            (tFILE *a_file)                                              <* 
 *> {                                                                                    <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                          <* 
 *>    char        rce         =  -10;                                                   <* 
 *>    int         rc          =    0;                                                   <* 
 *>    char        x_output    [LEN_PATH]  = "";                                         <* 
 *>    FILE       *f           = NULL;                                                   <* 
 *>    char        x_recd      [LEN_RECD]  = "";                                         <* 
 *>    int         x_read      =    0;                                                   <* 
 *>    char        x_funcname  [LEN_TITLE] = "";                                         <* 
 *>    char        x_defn      =   '-';                                                  <* 
 *>    char        x_filename  [LEN_TITLE] = "";                                         <* 
 *>    int         x_line      =    0;                                                   <* 
 *>    int         c           =    0;                                                   <* 
 *>    /+---(header)-------------------------+/                                          <* 
 *>    DEBUG_INPT   yLOG_enter   (__FUNCTION__);                                         <* 
 *>    /+---(generate ctags)-----------------+/                                          <* 
 *>    rc = EXTERN__cflow_generate (a_file, x_output);                                   <* 
 *>    DEBUG_INPT   yLOG_value   ("ctags"      , rc);                                    <* 
 *>    --rce;  if (rc < 0) {                                                             <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                 <* 
 *>       return  rce;                                                                   <* 
 *>    }                                                                                 <* 
 *>    DEBUG_INPT   yLOG_info    ("x_output"   , x_output);                              <* 
 *>    /+---(open ctags file)----------------+/                                          <* 
 *>    rc = yENV_open ("", x_output, 'r', &f);                                           <* 
 *>    DEBUG_INPT   yLOG_value   ("open"       , rc);                                    <* 
 *>    DEBUG_INPT   yLOG_point   ("f"          , f);                                     <* 
 *>    --rce;  if (rc < 0 || f == NULL) {                                                <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                 <* 
 *>       return  rce;                                                                   <* 
 *>    }                                                                                 <* 
 *>    /+---(process file)-------------------+/                                          <* 
 *>    --rce;  while (1) {                                                               <* 
 *>       /+---(read record)-----------------+/                                          <* 
 *>       rc = yENV_read (f, '-', '-', '-', '-', &x_read, NULL, x_recd, NULL, NULL);                <* 
 *>       DEBUG_INPT   yLOG_value   ("read"       , rc);                                 <* 
 *>       if (rc < 0) {                                                                  <* 
 *>          rc = yENV_close (&f);                                                       <* 
 *>          DEBUG_INPT   yLOG_value   ("close"      , rc);                              <* 
 *>          DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                              <* 
 *>          return  rce;                                                                <* 
 *>       }                                                                              <* 
 *>       if (rc == RC_DONE) {                                                                 <* 
 *>          DEBUG_INPT   yLOG_note    ("hit end-of-file");                              <* 
 *>          break;                                                                      <* 
 *>       }                                                                              <* 
 *>       /+---(parse record)----------------+/                                          <* 
 *>       rc = EXTERN__cflow_parse (x_recd, x_funcname, &x_defn, x_filename, &x_line);   <* 
 *>       DEBUG_INPT   yLOG_value   ("parse"      , rc);                                 <* 
 *>       if (rc     <  0)     continue;                                                 <* 
 *>       if (x_defn == '*')   continue;                                                 <* 
 *>                                                                                      <* 
 *>                                                                                      <* 
 *>       /+---(handle ctag)-----------------+/                                          <* 
 *>       ++c;                                                                           <* 
 *>       /+---(done)------------------------+/                                          <* 
 *>    }                                                                                 <* 
 *>    /+---(close ctags file)---------------+/                                          <* 
 *>    rc = yENV_close (&f);                                                             <* 
 *>    DEBUG_INPT   yLOG_value   ("close"      , rc);                                    <* 
 *>    DEBUG_INPT   yLOG_point   ("f"          , f);                                     <* 
 *>    --rce;  if (rc < 0 || f != NULL) {                                                <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                 <* 
 *>       return  rce;                                                                   <* 
 *>    }                                                                                 <* 
 *>    /+---(complete)-----------------------+/                                          <* 
 *>    DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                         <* 
 *>    if (c > 99)  c = 99;                                                              <* 
 *>    return c;                                                                         <* 
 *> }                                                                                    <*/

/*> char                                                                                                                                                                                                                                                                                                                                                    <* 
 *> EXTERN_from_file        (tPROJ *a_proj, tFILE *a_file, char a_ftype)                                                                                                                                                                                                                                                                                    <* 
 *> {                                                                                                                                                                                                                                                                                                                                                       <* 
 *>    /+---(locals)-----------+-----------+-+/                                                                                                                                                                                                                                                                                                             <* 
 *>    char        rce         =  -10;                                                                                                                                                                                                                                                                                                                      <* 
 *>    int         rc          =    0;                                                                                                                                                                                                                                                                                                                      <* 
 *>    char        x_output    [LEN_PATH]  = "";                                                                                                                                                                                                                                                                                                            <* 
 *>    FILE       *f           = NULL;                                                                                                                                                                                                                                                                                                                      <* 
 *>    char        x_recd      [LEN_RECD]  = "";                                                                                                                                                                                                                                                                                                            <* 
 *>    int         x_read      =    0;                                                                                                                                                                                                                                                                                                                      <* 
 *>    char        x_funcname  [LEN_TITLE] = "";                                                                                                                                                                                                                                                                                                            <* 
 *>    char        x_defn      =   '-';                                                                                                                                                                                                                                                                                                                     <* 
 *>    char        x_filename  [LEN_TITLE] = "";                                                                                                                                                                                                                                                                                                            <* 
 *>    int         x_line      =    0;                                                                                                                                                                                                                                                                                                                      <* 
 *>    tFUNC      *x_source    = NULL;                                                                                                                                                                                                                                                                                                                      <* 
 *>    tFUNC      *x_target    = NULL;                                                                                                                                                                                                                                                                                                                      <* 
 *>    tEXTERN    *x_extern    = NULL;                                                                                                                                                                                                                                                                                                                      <* 
 *>    int         c           =    0;                                                                                                                                                                                                                                                                                                                      <* 
 *>    /+---(header)-------------------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>    DEBUG_INPT   yLOG_enter   (__FUNCTION__);                                                                                                                                                                                                                                                                                                            <* 
 *>    /+---(defense)------------------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>    DEBUG_INPT   yLOG_point   ("a_proj"    , a_proj);                                                                                                                                                                                                                                                                                                    <* 
 *>    --rce;  if (a_proj == NULL) {                                                                                                                                                                                                                                                                                                                        <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                                                                                                                                                                                                                                    <* 
 *>       return rce;                                                                                                                                                                                                                                                                                                                                       <* 
 *>    }                                                                                                                                                                                                                                                                                                                                                    <* 
 *>    DEBUG_INPT   yLOG_info    ("->j_name"  , a_proj->j_name);                                                                                                                                                                                                                                                                                            <* 
 *>    DEBUG_INPT   yLOG_info    ("->j_dir"   , a_file->i_proj->j_dir);                                                                                                                                                                                                                                                                                     <* 
 *>    DEBUG_INPT   yLOG_point   ("a_file"    , a_file);                                                                                                                                                                                                                                                                                                    <* 
 *>    --rce;  if (a_file == NULL) {                                                                                                                                                                                                                                                                                                                        <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                                                                                                                                                                                                                                    <* 
 *>       return rce;                                                                                                                                                                                                                                                                                                                                       <* 
 *>    }                                                                                                                                                                                                                                                                                                                                                    <* 
 *>    DEBUG_INPT   yLOG_info    ("->i_name"  , a_file->i_name);                                                                                                                                                                                                                                                                                            <* 
 *>    /+---(generate ctags)-----------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>    rc = EXTERN__cflow_generate (a_file, x_output);                                                                                                                                                                                                                                                                                                      <* 
 *>    DEBUG_INPT   yLOG_value   ("ctags"      , rc);                                                                                                                                                                                                                                                                                                       <* 
 *>    --rce;  if (rc < 0) {                                                                                                                                                                                                                                                                                                                                <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                                                                                                                                                                                                                                    <* 
 *>       return  rce;                                                                                                                                                                                                                                                                                                                                      <* 
 *>    }                                                                                                                                                                                                                                                                                                                                                    <* 
 *>    DEBUG_INPT   yLOG_info    ("x_output"   , x_output);                                                                                                                                                                                                                                                                                                 <* 
 *>    /+---(open file)----------------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>    rc = yENV_open ("", x_output, 'r', &f);                                                                                                                                                                                                                                                                                                              <* 
 *>    DEBUG_INPT   yLOG_value   ("open"       , rc);                                                                                                                                                                                                                                                                                                       <* 
 *>    DEBUG_INPT   yLOG_point   ("f"          , f);                                                                                                                                                                                                                                                                                                        <* 
 *>    --rce;  if (rc < 0 || f == NULL) {                                                                                                                                                                                                                                                                                                                   <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                                                                                                                                                                                                                                    <* 
 *>       return  rce;                                                                                                                                                                                                                                                                                                                                      <* 
 *>    }                                                                                                                                                                                                                                                                                                                                                    <* 
 *>    /+---(process file)-------------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>    --rce;  while (1) {                                                                                                                                                                                                                                                                                                                                  <* 
 *>       /+---(read record)-----------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>       rc = yENV_read (f, '-', '-', '-', '-', &x_read, NULL, x_recd, NULL, NULL);                                                                                                                                                                                                                                                                                   <* 
 *>       DEBUG_INPT   yLOG_value   ("read"       , rc);                                                                                                                                                                                                                                                                                                    <* 
 *>       if (rc < 0) {                                                                                                                                                                                                                                                                                                                                     <* 
 *>          rc = yENV_close (&f);                                                                                                                                                                                                                                                                                                                          <* 
 *>          DEBUG_INPT   yLOG_value   ("close"      , rc);                                                                                                                                                                                                                                                                                                 <* 
 *>          DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                                                                                                                                                                                                                                 <* 
 *>          return  rce;                                                                                                                                                                                                                                                                                                                                   <* 
 *>       }                                                                                                                                                                                                                                                                                                                                                 <* 
 *>       if (rc == RC_DONE) {                                                                                                                                                                                                                                                                                                                                    <* 
 *>          DEBUG_INPT   yLOG_note    ("hit end-of-file");                                                                                                                                                                                                                                                                                                 <* 
 *>          break;                                                                                                                                                                                                                                                                                                                                         <* 
 *>       }                                                                                                                                                                                                                                                                                                                                                 <* 
 *>       /+---(parse record)----------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>       rc = EXTERN__cflow_parse (x_recd, x_funcname, &x_defn, x_filename, &x_line);                                                                                                                                                                                                                                                                      <* 
 *>       DEBUG_INPT   yLOG_value   ("parse"      , rc);                                                                                                                                                                                                                                                                                                    <* 
 *>       if (rc     <  0)     continue;                                                                                                                                                                                                                                                                                                                    <* 
 *>       if (x_defn == '*')   continue;                                                                                                                                                                                                                                                                                                                    <* 
 *>       /+---(get pointers)----------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>       rc = EXTERN__cflow_pointers  (a_file, x_funcname, x_filename, x_line, &x_source, &x_target, &x_extern);                                                                                                                                                                                                                                           <* 
 *>       DEBUG_INPT   yLOG_value   ("pointers"   , rc);                                                                                                                                                                                                                                                                                                    <* 
 *>       if (rc     <  0)     continue;                                                                                                                                                                                                                                                                                                                    <* 
 *>       rc = 0;                                                                                                                                                                                                                                                                                                                                           <* 
 *>       /+---(record scope)----------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>       if (rc == 0) {                                                                                                                                                                                                                                                                                                                                    <* 
 *>          rc = EXTERN__cflow_scope   (x_source, x_target, x_extern);                                                                                                                                                                                                                                                                                     <* 
 *>          DEBUG_INPT   yLOG_value   ("scope"      , rc);                                                                                                                                                                                                                                                                                                 <* 
 *>       }                                                                                                                                                                                                                                                                                                                                                 <* 
 *>       /+---(check debug)-----------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>       if (rc == 0) {                                                                                                                                                                                                                                                                                                                                    <* 
 *>          rc = EXTERN__cflow_debug   (x_source, x_extern->t_cat, x_extern->t_sub);                                                                                                                                                                                                                                                                       <* 
 *>          DEBUG_INPT   yLOG_value   ("debug"      , rc);                                                                                                                                                                                                                                                                                                 <* 
 *>       }                                                                                                                                                                                                                                                                                                                                                 <* 
 *>       /+---(record group)----------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>       if (rc == 0) {                                                                                                                                                                                                                                                                                                                                    <* 
 *>          rc = EXTERN__cflow_group   (x_source, x_extern->t_group);                                                                                                                                                                                                                                                                                      <* 
 *>          DEBUG_INPT   yLOG_value   ("scope"      , rc);                                                                                                                                                                                                                                                                                                 <* 
 *>       }                                                                                                                                                                                                                                                                                                                                                 <* 
 *>       /+---(check cstd)------------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>       if (rc == 0) {                                                                                                                                                                                                                                                                                                                                    <* 
 *>          rc = EXTERN__cflow_cstd    (x_source, x_extern->t_cat, x_extern->t_sub);                                                                                                                                                                                                                                                                       <* 
 *>          DEBUG_INPT   yLOG_value   ("cstd"       , rc);                                                                                                                                                                                                                                                                                                 <* 
 *>       }                                                                                                                                                                                                                                                                                                                                                 <* 
 *>       /+---(check other)-----------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>       if (rc == 0) {                                                                                                                                                                                                                                                                                                                                    <* 
 *>          rc = EXTERN__cflow_biggies (x_source, x_extern->t_cat, x_extern->t_sub);                                                                                                                                                                                                                                                                       <* 
 *>          DEBUG_INPT   yLOG_value   ("other"      , rc);                                                                                                                                                                                                                                                                                                 <* 
 *>       }                                                                                                                                                                                                                                                                                                                                                 <* 
 *>       /+---(update)----------------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>       if (rc    >   0)   ++c;                                                                                                                                                                                                                                                                                                                           <* 
 *>       /+---(done)------------------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>       /+> if (rc != 1)  rc = poly_extern__debug   (x_cat, x_sub, &(a_ext->count), &(a_src->WORK_DFUNCS), &(a_src->WORK_DLONG ), &(a_src->WORK_DSHORT), &(a_src->WORK_DENTER), &(a_src->WORK_DEXITR), &(a_src->WORK_DEXIT));                                                                                                                       <*    <* 
 *>        *> if (rc != 1)  rc = poly_extern__cstd    (x_cat, x_sub, &(a_ext->count), &(a_src->WORK_CSTD  ), &(a_src->WORK_INPUT ), &(a_src->WORK_TREAD ), &(a_src->WORK_BREAD ), &(a_src->WORK_OUTPUT), &(a_src->WORK_TWRITE), &(a_src->WORK_BWRITE), &(a_src->WORK_MEMORY), &(a_src->WORK_PROCS ), &(a_src->WORK_FILESYS), &(a_src->WORK_OPSYS));   <*    <* 
 *>        *> if (rc != 1)  rc = poly_extern__outside (x_cat, x_sub, &(a_ext->count), &(a_src->WORK_OFUNCS), &(a_src->WORK_NCURSE), &(a_src->WORK_OPENGL), &(a_src->WORK_WINDOW), &(a_src->WORK_MYX   ), &(a_src->WORK_YLIB  ), &(a_src->WORK_VIKEYS));                                                                                               <+/   <* 
 *>    }                                                                                                                                                                                                                                                                                                                                                    <* 
 *>    /+---(close ctags file)---------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>    rc = yENV_close (&f);                                                                                                                                                                                                                                                                                                                                <* 
 *>    DEBUG_INPT   yLOG_value   ("close"      , rc);                                                                                                                                                                                                                                                                                                       <* 
 *>    DEBUG_INPT   yLOG_point   ("f"          , f);                                                                                                                                                                                                                                                                                                        <* 
 *>    --rce;  if (rc < 0 || f != NULL) {                                                                                                                                                                                                                                                                                                                   <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                                                                                                                                                                                                                                                                                    <* 
 *>       return  rce;                                                                                                                                                                                                                                                                                                                                      <* 
 *>    }                                                                                                                                                                                                                                                                                                                                                    <* 
 *>    /+---(complete)-----------------------+/                                                                                                                                                                                                                                                                                                             <* 
 *>    DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                                                                                                                                                                                                                                                                                            <* 
 *>    if (c > 99)  c = 99;                                                                                                                                                                                                                                                                                                                                 <* 
 *>    return c;                                                                                                                                                                                                                                                                                                                                            <* 
 *> }                                                                                                                                                                                                                                                                                                                                                       <*/

/*> char                                                                              <* 
 *> EXTERN_gather           (tPROJ *a_proj)                                           <* 
 *> {                                                                                 <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                       <* 
 *>    int         rc          =    0;                                                <* 
 *>    rc = FILES_run_for_project (a_proj, EXTERN_from_file, '-');                    <* 
 *>    return rc;                                                                     <* 
 *> }                                                                                 <*/

/*> char                                                                                          <* 
 *> poly_extern_review      (void)                                                                <* 
 *> {                                                                                             <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                   <* 
 *>    char        rce         =  -10;          /+ return code for errors         +/              <* 
 *>    char        rc          =    0;          /+ generic return code            +/              <* 
 *>    char       *p           = NULL;                                                            <* 
 *>    char       *q           = NULL;                                                            <* 
 *>    char        x_recd      [LEN_RECD];                                                        <* 
 *>    char        x_name      [LEN_TITLE];                                                       <* 
 *>    char        x_lib       [LEN_TITLE];                                                       <* 
 *>    char        x_defn      =  '-';                                                            <* 
 *>    int         x_len       =    0;                                                            <* 
 *>    int         x_flen      =    0;                                                            <* 
 *>    int         x_line      =    0;                                                            <* 
 *>    tFILE      *x_file      =    0;                                                            <* 
 *>    tFUNC      *x_src       = NULL;                                                            <* 
 *>    tFUNC      *x_dst       = NULL;                                                            <* 
 *>    tEXTERN    *x_ext       = NULL;                                                            <* 
 *>    int         c           =    0;                                                            <* 
 *>    char        x_cat       =  ' ';                                                            <* 
 *>    int         x_ylibs     =    0;                                                            <* 
 *>    int         x_mystry    =    0;                                                            <* 
 *>    /+---(header)-------------------------+/                                                   <* 
 *>    DEBUG_INPT   yLOG_enter   (__FUNCTION__);                                                  <* 
 *>    /+---(prepare)------------------------+/                                                   <* 
 *>    rc = poly_shared_open ('f', NULL);                                                         <* 
 *>    DEBUG_INPT   yLOG_value   ("cflow"     , rc);                                              <* 
 *>    --rce;  if (rc < 0) {                                                                      <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                          <* 
 *>       return  rce;                                                                            <* 
 *>    }                                                                                          <* 
 *>    rc = poly_shared_open ('m', NULL);                                                         <* 
 *>    DEBUG_INPT   yLOG_value   ("mystry"    , rc);                                              <* 
 *>    --rce;  if (rc < 0) {                                                                      <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                          <* 
 *>       return  rce;                                                                            <* 
 *>    }                                                                                          <* 
 *>    /+---(walk)---------------------------+/                                                   <* 
 *>    while (1) {                                                                                <* 
 *>       /+---(read)------------------------+/                                                   <* 
 *>       rc = poly_shared_read ('f', NULL, x_recd, NULL);                                        <* 
 *>       DEBUG_INPT   yLOG_value   ("read"      , rc);                                           <* 
 *>       if (rc < 0) {                                                                           <* 
 *>          DEBUG_INPT   yLOG_note    ("end of file");                                           <* 
 *>          break;                                                                               <* 
 *>       }                                                                                       <* 
 *>       /+---(parse)-----------------------+/                                                   <* 
 *>       rc = poly_shared_parse_flow (x_recd, x_name, &x_defn, &x_line, x_lib);                  <* 
 *>       DEBUG_INPT   yLOG_value   ("parse"     , rc);                                           <* 
 *>       if (rc < 0)    continue;                                                                <* 
 *>       /+---(get pointers)----------------+/                                                   <* 
 *>       /+> rc = poly_extern__pointers (x_name, x_lib, x_line, &x_src, &x_dst, &x_ext);   <+/   <* 
 *>       DEBUG_INPT   yLOG_value   ("pointers"  , rc);                                           <* 
 *>       if (rc < 0)    continue;                                                                <* 
 *>       /+---(tally results)---------------+/                                                   <* 
 *>       /+> rc = poly_extern__tally (x_src, x_dst, x_ext, x_line);                      <+/     <* 
 *>       DEBUG_INPT   yLOG_value   ("tally"     , rc);                                           <* 
 *>       if (rc < 0)    continue;                                                                <* 
 *>       /+---(done)------------------------+/                                                   <* 
 *>    }                                                                                          <* 
 *>    /+---(wrapup)-------------------------+/                                                   <* 
 *>    rc = poly_shared_close ('f');                                                              <* 
 *>    DEBUG_INPT   yLOG_value   ("cflow"     , rc);                                              <* 
 *>    --rce;  if (rc < 0) {                                                                      <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                          <* 
 *>       return  rce;                                                                            <* 
 *>    }                                                                                          <* 
 *>    fprintf (my.f_mystry, "¦## done, finito, complete¦");                                      <* 
 *>    rc = poly_shared_close ('m');                                                              <* 
 *>    DEBUG_INPT   yLOG_value   ("mystry"    , rc);                                              <* 
*>    --rce;  if (rc < 0) {                                                                      <* 
   *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                          <* 
      *>       return  rce;                                                                            <* 
      *>    }                                                                                          <* 
      *>    /+---(complete)-----------------------+/                                                   <* 
      *>    DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                                  <* 
      *>    return 0;                                                                                  <* 
      *> }                                                                                             <*/

char*
EXTERN_entry           (tEXTERN *a_extern)
{
   char        t           [LEN_DESC]  = "(n/a)";
   if (a_extern == NULL) {
      return "´···················  ´  ´·····························  ´  ´  ´  ··´ ··´ ··´  Ï";
   }
   strcpy (unit_answer, "");
   ystrlcat (unit_answer, yconv_pad_direct  (a_extern->t_header, 20, '<', '.', '*'), LEN_RECD);
   sprintf (t, "  %c  ", a_extern->t_group);
   ystrlcat (unit_answer, t   , LEN_RECD);
   ystrlcat (unit_answer, yconv_pad_direct  (a_extern->t_name  , 30, '<', '.', '*'), LEN_RECD);
   sprintf (t, "  %c  %c  %c  ", a_extern->t_type, a_extern->t_cat, a_extern->t_sub);
   ystrlcat (unit_answer, t   , LEN_RECD);
   ystrlcat (unit_answer, yconv_4direct (NULL, (double) a_extern->t_total,  3, '>', 'F', '0', '?', '.', 'b', '?'), LEN_RECD);
   ystrlcat (unit_answer, " ", LEN_RECD);
   ystrlcat (unit_answer, yconv_4direct (NULL, (double) a_extern->t_proj ,  3, '>', 'F', '0', '?', '.', 'b', '?'), LEN_RECD);
   ystrlcat (unit_answer, " ", LEN_RECD);
   ystrlcat (unit_answer, yconv_4direct (NULL, (double) a_extern->t_file ,  3, '>', 'F', '0', '?', '.', 'b', '?'), LEN_RECD);
   ystrlcat (unit_answer, "  Ï", LEN_RECD);
   return unit_answer;
}


/*====================------------------------------------====================*/
/*===----                         unit testing                         ----===*/
/*====================------------------------------------====================*/
static void  o___UNITTEST________o () { return; }

/*> char                                                                              <* 
 *> poly_extern__unit_work  (char a_spc, char a_suf, char a_val, char *a_out)         <* 
 *> {                                                                                 <* 
 *>    char        s           [LEN_LABEL] = "";                                      <* 
 *>    if (a_spc == 'y')  sprintf (s, "   ");                                         <* 
 *>    else               sprintf (s, " ");                                           <* 
 *>    ystrlcat (a_out, s, LEN_RECD);                                                 <* 
 *>    if (a_val >  0)    sprintf (s, "%1d%c", a_val, a_suf);                         <* 
 *>    else               sprintf (s, "·%c"  ,        a_suf);                         <* 
 *>    ystrlcat (a_out, s, LEN_RECD);                                                 <* 
 *>    return 0;                                                                      <* 
 *> }                                                                                 <*/

/*> char*        /+-> tbd --------------------------------[ light  [us.JC0.271.X1]+/ /+-[01.0000.00#.!]-+/ /+-[--.---.---.--]-+/                                                             <* 
 *> poly_extern__unit       (char *a_question, int i)                                                                                                                                        <* 
 *> {                                                                                                                                                                                        <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                                                                                                              <* 
 *>    char        rc          =    0;                                                                                                                                                       <* 
 *>    char        x_exist     =  '-';                                                                                                                                                       <* 
 *>    tEXTERN    *u           = NULL;                                                                                                                                                       <* 
 *>    tFUNC      *v           = NULL;                                                                                                                                                       <* 
 *>    char        t           [LEN_RECD]  = "";                                                                                                                                             <* 
 *>    char        s           [LEN_RECD]  = "[]";                                                                                                                                           <* 
 *>    char        r           [LEN_RECD]  = "[]";                                                                                                                                           <* 
 *>    /+---(defense)------------------------+/                                                                                                                                              <* 
 *>    snprintf (unit_answer, LEN_RECD, "EXTERN unit      : tag number unknown");                                                                                                            <* 
 *>    if (i <  0)       return unit_answer;                                                                                                                                                 <* 
 *>    EXTERN_by_index      (i, &u);                                                                                                                                                         <* 
 *>    /+---(simple)-------------------------+/                                                                                                                                              <* 
 *>    if      (strcmp (a_question, "file"      )     == 0) {                                                                                                                                <* 
 *>       rc = yENV_exists (my.n_extern);                                                                                                                                                    <* 
 *>       if      (rc == 'r')  x_exist = 'y';                                                                                                                                                <* 
 *>       else                 x_exist = '-';                                                                                                                                                <* 
 *>       snprintf (unit_answer, LEN_RECD, "EXTERN file      : %c  %-10p  %c  %2d[%s]",                                                                                                      <* 
 *>             (my.f_extern == NULL) ? '-' : 'y', my.f_extern,                                                                                                                              <* 
 *>             x_exist, strlen (my.n_extern), my.n_extern);                                                                                                                                 <* 
 *>    }                                                                                                                                                                                     <* 
 *>    /+> if        (strcmp (a_question, "file"      )     == 0) {                       <*                                                                                                 <* 
 *>     *>    snprintf (unit_answer, LEN_RECD, "EXTERN file      : %s", my.n_extern);     <*                                                                                                 <* 
 *>     *> }                                                                              <+/                                                                                                <* 
 *>    if (u != NULL) sprintf  (s, "[%.20s]", u->name);                                                                                                                                      <* 
 *>    if        (strcmp (a_question, "count"     )     == 0) {                                                                                                                              <* 
 *>       snprintf (unit_answer, LEN_RECD, "EXTERN count     : %3d", EXTERN_count      ());                                                                                                  <* 
 *>    }                                                                                                                                                                                     <* 
 *>    else if   (strcmp (a_question, "entry"     )     == 0) {                                                                                                                              <* 
 *>       if (u != NULL)  sprintf  (r, "[%.20s]", u->elib->name);                                                                                                                            <* 
 *>       if (u != NULL)  sprintf  (t, "%2d%-22.22s   %2d%-22.22s   %4d   %c   %c   %c   %4d", strlen (u->elib->name), r, strlen (u->name), s, u->line, u->type, u->cat, u->sub, u->wuse);   <* 
 *>       else            sprintf  (t, "%2d%-22.22s   %2d%-22.22s   %4d   %c   %c   %c   %4d", 0, "[]", 0, "[]", 0, '-', '-', '-', 0);                                                       <* 
 *>       snprintf (unit_answer, LEN_RECD, "EXTERN entry(%2d) : %s", i, t);                                                                                                                  <* 
 *>    }                                                                                                                                                                                     <* 
 *>    else if   (strcmp (a_question, "work"      )     == 0) {                                                                                                                              <* 
 *>       FUNCS_by_index     (i, &v, NULL, NULL, NULL);                                                                                                                                      <* 
 *>       if (v != NULL) {                                                                                                                                                                   <* 
 *>          sprintf  (s, "[%.13s]", v->c_name);                                                                                                                                             <* 
 *>          sprintf  (unit_answer, "EXTERN work (%2d) : %-15.15s", i, s);                                                                                                                   <* 
 *>          poly_extern__unit_work ('y', 'e', v->WORK_ECALLS, unit_answer);                                                                                                                 <* 
 *>          poly_extern__unit_work ('-', 'g', v->WORK_GCALLS, unit_answer);                                                                                                                 <* 
 *>          poly_extern__unit_work ('-', 'n', v->WORK_LCALLS, unit_answer);                                                                                                                 <* 
 *>          poly_extern__unit_work ('-', 'r', v->WORK_RECURS, unit_answer);                                                                                                                 <* 
 *>          poly_extern__unit_work ('y', 'f', v->WORK_FUNCS , unit_answer);                                                                                                                 <* 
 *>          poly_extern__unit_work ('-', 'd', v->WORK_DFUNCS, unit_answer);                                                                                                                 <* 
 *>          poly_extern__unit_work ('-', 'n', v->WORK_LFUNCS, unit_answer);                                                                                                                 <* 
 *>          poly_extern__unit_work ('-', 'g', v->WORK_GFUNCS, unit_answer);                                                                                                                 <* 
 *>          poly_extern__unit_work ('-', 'c', v->WORK_CSTD  , unit_answer);                                                                                                                 <* 
 *>          poly_extern__unit_work ('-', 'y', v->WORK_YLIB  , unit_answer);                                                                                                                 <* 
 *>          poly_extern__unit_work ('-', 'o', v->WORK_OFUNCS, unit_answer);                                                                                                                 <* 
 *>          poly_extern__unit_work ('-', 'm', v->WORK_MYSTRY, unit_answer);                                                                                                                 <* 
 *>          poly_extern__unit_work ('y', 'r', v->WORK_INPUT  + v->WORK_TREAD  + v->WORK_BREAD  , unit_answer);                                                                              <* 
 *>          poly_extern__unit_work ('-', 'w', v->WORK_OUTPUT + v->WORK_TWRITE + v->WORK_BWRITE , unit_answer);                                                                              <* 
 *>          poly_extern__unit_work ('-', 's', v->WORK_PROCS  + v->WORK_OPSYS  + v->WORK_FILESYS, unit_answer);                                                                              <* 
 *>          poly_extern__unit_work ('y', 'n', v->WORK_NCURSE, unit_answer);                                                                                                                 <* 
 *>          poly_extern__unit_work ('-', 'o', v->WORK_OPENGL, unit_answer);                                                                                                                 <* 
 *>          poly_extern__unit_work ('-', 'w', v->WORK_WINDOW, unit_answer);                                                                                                                 <* 
 *>          poly_extern__unit_work ('-', 'y', v->WORK_MYX   , unit_answer);                                                                                                                 <* 
 *>       }  else                                                                                                                                                                            <* 
 *>          snprintf (unit_answer, LEN_RECD, "EXTERN work (%2d) : %-22.22s   ·e ·g ·l   ·f ·d ·n ·g ·c ·y ·o ·m   ·r ·w ·s   ·n ·o ·w ·y", i, t);                                           <* 
 *>    }                                                                                                                                                                                     <* 
 *>    /+---(complete)-----------------------+/                                                                                                                                              <* 
 *>    return unit_answer;                                                                                                                                                                   <* 
 *> }                                                                                                                                                                                        <*/
