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



/*345678901-12345678901-12345678901-12345678901-12345678901-12345678901-123456*/
#define     MAX_PROTO   500
typedef     struct      cPROTO      tPROTO;
struct      cPROTO {
   char        scope;                       /* (g)lobal, (f)ile               */
   tFILE      *file;                        /* file pointer                   */
   int         line;                        /* line is source file            */
   char        len;                         /* name length                    */
   char        name        [LEN_TITLE];
   tFUNC      *func;                        /* back to actual function        */
};
static tPROTO      s_protos    [MAX_PROTO];
static int         s_nproto    =    0;
static int         s_nglobal   =    0;
static int         s_npriv     =    0;


char
PROTO__ctags_handler    (tFILE *a_file, char a_name [LEN_TITLE], char a_type, char a_scope, int a_line, char a_fname [LEN_TITLE], char a_detail [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;           /* return code for errors         */
   int         rc          =    0;           /* generic return code            */
   tPROJ      *x_proj      = NULL;
   tFUNC      *x_func      = NULL;
   char        x_curr      =  '-';
   char        x_targ      =  '-';
   char        x_new       =  '-';
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   DEBUG_INPT   yLOG_info    ("i_name"    , a_file->i_name);
   DEBUG_INPT   yLOG_point   ("a_name"    , a_name);
   --rce;  if (a_name == NULL || a_name [0] == '\0') {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   DEBUG_INPT   yLOG_info    ("a_name"    , a_name);
   DEBUG_INPT   yLOG_char    ("a_type"    , a_type);
   --rce;  if (a_type != 'P') {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   DEBUG_INPT   yLOG_value   ("a_line"    , a_line);
   --rce;  if (a_line <=  0 || a_line > 99999) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(find-project)-------------------*/
   x_proj = a_file->i_proj;
   DEBUG_INPT   yLOG_point   ("i_proj"    , x_proj);
   --rce;  if (x_proj == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   DEBUG_INPT   yLOG_info    ("j_name"    , x_proj->j_name);
   /*---(find-function)------------------*/
   rc = FUNCS_in_proj_by_name (x_proj, a_name, &x_func);
   DEBUG_INPT   yLOG_point   ("x_func"    , x_func);
   --rce;  if (x_func == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   DEBUG_INPT   yLOG_info    ("c_name"    , x_func->c_name);
   /*---(update function)----------------*/
   x_curr = ySCORE_stats_value (my.s_yscore, x_func->c_stats, "PROTO"   );
   if (x_curr == '\0')  x_curr = '²';
   if (x_curr == '·')   x_curr = '²';
   DEBUG_INPT   yLOG_char    ("x_curr"    , x_curr);
   /*---(set target)---------------------*/
   if      (a_file->i_type == 'c') {
      DEBUG_INPT   yLOG_note    ("found in c-source file");
      x_targ = 'f';       /* source file    */
   } else if (a_file->i_type == 'h') {
      if (strstr (a_file->i_name, "_priv.h") == NULL) {
         DEBUG_INPT   yLOG_note    ("found in private header");
         x_targ = 'P';    /* public header  */
      } else {
         DEBUG_INPT   yLOG_note    ("found in public header");
         x_targ = 'v';    /* private header */
      }
   } else {
      DEBUG_INPT   yLOG_note    ("not a c/h file");
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   DEBUG_INPT   yLOG_char    ("x_targ"    , x_targ);
   /*---(identify new value)-------------*/
   switch (x_curr) {
   case '3' :
      x_new = x_curr;
      break;
   case 'V' :
      if      (x_targ == 'f')  x_new = '3';
      else                     x_new = x_curr;
      break;
   case 'F' :
      if      (x_targ == 'v')  x_new = '3';
      else                     x_new = x_curr;
      break;
   case 'P' :
      if      (x_targ == 'v')  x_new = 'V';
      else if (x_targ == 'f')  x_new = 'F';
      else                     x_new = x_curr;
      break;
   case 'v' :
      if      (x_targ == 'P')  x_new = 'V';
      else if (x_targ == 'f')  x_new = '2';
      else                     x_new = x_curr;
      break;
   case 'f' :
      if      (x_targ == 'P')  x_new = 'F';
      else if (x_targ == 'v')  x_new = '2';
      else                     x_new = x_curr;
      break;
   default  :
      x_new = x_targ;
      break;
   }
   DEBUG_INPT   yLOG_char    ("x_new"     , x_new);
   /*---(set-value)----------------------*/
   rc = ySCORE_stats_set (my.s_yscore, x_func->c_stats, "PROTO", (ushort) x_new);
   DEBUG_INPT   yLOG_value   ("set"       , rc);
   --rce;  if (rc < 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}


char PROTO__from_file        (tPROJ *a_proj, tFILE *a_file, char a_ftype) {  return CTAGS_driver (a_file, 'p', PROTO__ctags_handler, NULL); }

char PROTO_gather            (tPROJ *a_proj) { return FILES_run_for_project (a_proj, PROTO__from_file, '-'); }




