/*===================---beg-of-source---============================*/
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



typedef     struct     cSTRUC     tSTRUC;
struct cSTRUC {
   char        s_name      [LEN_TITLE];     /* name of structure              */
   tFILE      *s_file;
   int         s_line;                      /* line in source file            */
   int         s_nmember;                   /* count of members               */
};
static tSTRUC   s_strucs   [LEN_TITLE];
static char     s_nstruc   = 0;



#define     MAX_VARS     1000
static tVARS        s_vars        [MAX_VARS];
static int          s_nvar        = 0;


static short    s_nmember      =  0;
static short    s_nglobal      =  0;
static short    s_nfile        =  0;
static short    s_nlocal       =  0;



static char *s_bad       = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_";
static char *s_macro     = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";

/*
 *
 * ystrlcpy   (x_work, x_recd, LEN_RECD);
 * ystrlclean (x_recd, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_", LEN_RECD);
 * p = strtok_r   (x_work, "°", &r);
 * while (p != NULL) {
 *    ->> check variable list <<-
 *    strtok_r  (NULL, "°", &r);
 * }
 *
 *
 */


static char  s_smacros   [LEN_RECD] = "";       /* all macros identified      */
static int   s_nmacros   = 0;                   /* count of all               */
static char  s_macros    [LEN_RECD] = "";       /* all macros identified      */
static int   s_nextern   = 0;                   /* count of all               */
static char  s_sextern   [LEN_RECD] = "";       /* list of unique             */
static char  s_extern    [LEN_RECD] = "";       /* list of unique             */
static int   s_nintern   = 0;                   /* count of all               */
static char  s_sintern   [LEN_RECD] = "";       /* list of unique             */
static char  s_intern    [LEN_RECD] = "";       /* list of unique             */

static char  s_vhide     [LEN_RECD] = "";
static int   s_vnhide    = 0;
static char  s_mhide     [LEN_RECD] = "";
static int   s_mnhide    = 0;



/*====================------------------------------------====================*/
/*===----                     structure tracking                       ----===*/
/*====================------------------------------------====================*/
static void  o___STRUC___________o () { return; }

char
STRUC_clear             (void)
{
   int         i           =    0;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   for (i = 0; i < LEN_TITLE; ++i) {
      strcpy (s_strucs [i].s_name, "");
      s_strucs [i].s_file    = NULL;
      s_strucs [i].s_line    = 0;
      s_strucs [i].s_nmember = 0;
   }
   s_nstruc = 0;
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

char*
STRUC__by_cursor        (char a_dir)
{
   static int  x_curr      =    0;
   int         n           =    0;
   /*---(handle)-------------------------*/
   if (s_nstruc == 0)  return "(none)";
   n = x_curr;
   switch (a_dir) {
   case YDLST_HEAD  : n = 0;        break;
   case YDLST_NEXT  : ++n;          break;
   case YDLST_CURR  :               break;
   case YDLST_PREV  : --n;          break;
   case YDLST_TAIL  : n = s_nstruc; break;
   default          : return "(bad dir)";
   }
   if  (n <  0       )  return "(before head)";
   if  (n >= s_nstruc)  return "(after tail)";
   x_curr = n;
   strcpy   (unit_answer, "");
   ystrlcat (unit_answer, yconv_4direct (NULL, (double) n + 1                 ,  2, '>', 'F', '0', '?', '.', 'b', '?'), LEN_RECD);
   ystrlcat (unit_answer, " ", LEN_RECD);
   ystrlcat (unit_answer, yconv_pad_direct  (s_strucs [n].s_name         , 30, '<', '.', '*'), LEN_RECD);
   ystrlcat (unit_answer, " ", LEN_RECD);
   ystrlcat (unit_answer, yconv_pad_direct  (s_strucs [n].s_file->i_name , 30, '<', '.', '*'), LEN_RECD);
   ystrlcat (unit_answer, " ", LEN_RECD);
   ystrlcat (unit_answer, yconv_4direct (NULL, (double) s_strucs [n].s_line   ,  4, '>', 'F', '0', '?', '.', 'b', '?'), LEN_RECD);
   ystrlcat (unit_answer, " ", LEN_RECD);
   ystrlcat (unit_answer, yconv_4direct (NULL, (double) s_strucs [n].s_nmember,  3, '>', 'F', '0', '?', '.', 'b', '?'), LEN_RECD);
   ystrlcat (unit_answer, "  Ï", LEN_RECD);
   return unit_answer;
}

char
STRUC__find_by_line     (tFILE *a_file, int a_line, char r_struc [LEN_TITLE])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         rc          =    0;
   int         i           =    0;
   int         x_found     =   -1;
   int         x_gap       = 999999;
   int         a           =    0;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_struc  != NULL)  strcpy (r_struc, "");
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   DEBUG_INPT   yLOG_info    ("i_name"    , a_file->i_name);
   DEBUG_INPT   yLOG_value   ("a_line"    , a_line);
   --rce;  if (a_line < 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(search)-------------------------*/
   for (i = 0; i < s_nstruc; ++i) {
      if (a_file != s_strucs [i].s_file)  continue;
      if (a_line <= s_strucs [i].s_line)  continue;
      a = a_line - s_strucs [i].s_line;
      if (a > x_gap)                      continue;
      x_gap   = a;
      x_found = i;
   }
   DEBUG_INPT   yLOG_value   ("x_found"   , x_found);
   DEBUG_INPT   yLOG_value   ("x_gap"     , x_gap);
   /*---(trouble)------------------------*/
   --rce;  if (x_found < 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(save-back)----------------------*/
   s_strucs [x_found].s_nmember += 1;
   if (r_struc  != NULL)  ystrlcpy (r_struc, s_strucs [x_found].s_name, LEN_TITLE);
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
STRUC__ctags_handler    (tFILE *a_file, char a_name [LEN_TITLE], char a_type, char a_scope, int a_line, char a_fname [LEN_TITLE], char a_detail [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         rc          =    0;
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
   --rce;  if (a_type != 'S') {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   DEBUG_INPT   yLOG_value   ("a_line"    , a_line);
   --rce;  if (a_line <=  0 || a_line > 99999) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(add)----------------------------*/
   ystrlcpy (s_strucs [s_nstruc].s_name, a_name, LEN_TITLE);
   s_strucs [s_nstruc].s_file    = a_file;
   s_strucs [s_nstruc].s_line    = a_line;
   s_strucs [s_nstruc].s_nmember = 0;
   ++s_nstruc;
   DEBUG_INPT   yLOG_value   ("s_nstruc"  , s_nstruc);
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

char STRUC__from_file        (tPROJ *a_proj, tFILE *a_file, char a_ftype) {  return CTAGS_driver (a_file, 's', STRUC__ctags_handler, NULL); }

char STRUC_gather            (tPROJ *a_proj) { return FILES_run_for_project (a_proj, STRUC__from_file, '-'); }



/*====================------------------------------------====================*/
/*===----                   clearing and checking                      ----===*/
/*====================------------------------------------====================*/
static void  o___CLEARING________o () { return; }

char
VARS__wipe              (tVARS *a_var)
{
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(location)-----------------------*/
   a_var->v_scope       = '-';
   a_var->v_file        = NULL;
   a_var->v_line        = -1;
   a_var->v_func        = NULL;
   /*---(master)-------------------------*/
   a_var->v_type        = '-';
   a_var->v_struc [0]   = '\0';
   a_var->v_name  [0]   = '\0';
   /*---(uses)---------------------------*/
   a_var->v_used        = '-';
   a_var->v_times       = 0;
   /*---(sorting)------------------------*/
   a_var->v_sort  [0]   = '\0';
   a_var->v_btree       = NULL;
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 1;
}

char*
VARS__memory            (tVARS *a_var)
{
   /*---(header)-------------------------*/
   yENV_check_beg    ();
   /*---(location)-----------------------*/
   yENV_check_char   (a_var->v_scope);
   yENV_check_ptr    (a_var->v_file);
   yENV_check_num    (a_var->v_line);
   yENV_check_ptr    (a_var->v_func);
   yENV_check_spacer ();
   /*---(master)-------------------------*/
   yENV_check_char   (a_var->v_type);
   yENV_check_str    (a_var->v_struc);
   yENV_check_str    (a_var->v_name);
   yENV_check_spacer ();
   /*---(uses)---------------------------*/
   yENV_check_char   (a_var->v_used);
   yENV_check_num    (a_var->v_times);
   yENV_check_spacer ();
   /*---(sorting)------------------------*/
   yENV_check_str    (a_var->v_sort);
   yENV_check_ptr    (a_var->v_btree);
   yENV_check_end    ();
   /*---(complete)-----------------------*/
   return yENV_check ();
}

char
VARS__rando             (tVARS *a_var)
{
   char        rce         =  -10;
   --rce;  if (a_var == NULL)  return rce;
   /*---(location)-----------------------*/
   a_var->v_scope       = 'S';
   a_var->v_file        = 0x01;
   a_var->v_line        = 0x02;
   a_var->v_func        = 0x05;
   /*---(master)-------------------------*/
   a_var->v_type        = 'T';
   strcpy (a_var->v_struc  , "struc");
   strcpy (a_var->v_name   , "name");
   /*---(uses)---------------------------*/
   a_var->v_used        = 'U';
   a_var->v_times       = 0x03;
   /*---(sorting)------------------------*/
   a_var->v_sort  [0]   = 'S';
   a_var->v_btree       = 0x04;
   /*---(complete)-----------------------*/
   return 0;
}



/*====================------------------------------------====================*/
/*===----                       memory allccation                      ----===*/
/*====================------------------------------------====================*/
static void  o___MEMORY__________o () { return; }

char VARS__new   (tVARS **a_new) { return yENV_new  ("vars", sizeof (tVARS), a_new, NULL, '-', VARS__wipe); }
char VARS__force (tVARS **a_new) { return yENV_new  ("vars", sizeof (tVARS), a_new, NULL, 'y', VARS__wipe); }
char VARS__free  (tVARS **a_old) { return yENV_free ("vars", a_old, NULL); }



/*====================------------------------------------====================*/
/*===----                     creation/destruction                     ----===*/
/*====================------------------------------------====================*/
static void  o___EXISTANCE_______o () { return; }

char
VARS__purge             (char a_scope)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         rc          =    0;
   tVARS      *x_var       = NULL;
   char        x_rem       =  '-';
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(count)--------------------------*/
   DEBUG_PROG   yLOG_value   ("count"     , VARS_count ());
   /*---(walk through list)--------------*/
   DEBUG_PROG   yLOG_char    ("a_scope"   , a_scope);
   rc = VARS_by_cursor (']', &x_var);
   DEBUG_PROG   yLOG_point   ("x_var"     , x_var);
   while (x_var != NULL) {
      DEBUG_PROG   yLOG_complex ("x_var"     , "%c %c %-20.20s %4d %-20.20s %s", x_var->v_scope, x_var->v_type, x_var->v_file->i_name, x_var->v_line, x_var->v_name, x_var->v_struc);
      x_rem = '-';
      /*---(filter)----------------------*/
      if (x_var->v_scope == a_scope)  {
         /*---(counts)-------------------*/
         switch (x_var->v_scope) {
         case 'g' :  --s_nglobal;   break;
         case 'f' :  --s_nfile;     break;
         case '-' :  --s_nlocal;    break;
         }
         /*---(unhook)-------------------*/
         rc = ySORT_unhook (&(x_var->v_btree));
         DEBUG_PROG   yLOG_value   ("unhook"    , rc);
         /*---(free)---------------------*/
         if (rc >= 0) {
            rc = VARS__free (&x_var);
            DEBUG_PROG   yLOG_value   ("free"      , rc);
         }
         /*---(flag)---------------------*/
      }
      /*---(next)------------------------*/
      if (x_rem == 'y') rc = VARS_by_cursor (']', &x_var);
      else              rc = VARS_by_cursor ('<', &x_var);
      DEBUG_PROG   yLOG_point   ("x_var"     , x_var);
   }
   /*---(update)-------------------------*/
   rc = ySORT_prepare (B_VARS);
   --rce;  if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(count)--------------------------*/
   DEBUG_PROG   yLOG_complex ("scopes"    , "*=%4d, g=%4d, f=%4d, -=%4d", VARS_count (), s_nglobal, s_nfile, s_nlocal);
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
VARS__purge_all         (void)
{
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   VARS__purge ('-');
   VARS__purge ('f');
   VARS__purge ('g');
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
VARS_type               (char a_name [LEN_TITLE], char a_detail [LEN_RECD], char *r_numeric, char *r_struc, char *r_static)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        x_type      [LEN_DESC]  = "";
   char        x_name      [LEN_TITLE] = "";
   char        x_numeric   =  '-';
   char        x_struc     =  '-';
   char        x_static    =  '-';
   char       *p           = NULL;
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_numeric != NULL)  *r_numeric = x_numeric;
   if (r_struc   != NULL)  *r_struc   = x_struc;
   if (r_static  != NULL)  *r_static  = x_static;
   /*---(defense)------------------------*/
   DEBUG_DATA   yLOG_point   ("a_detail"  , a_detail);
   --rce;  if (a_detail == NULL || a_detail [0] == '\0') {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_info    ("a_detail"  , a_detail);
   /*---(prepare)------------------------*/
   ystrlcpy (x_type, a_detail, LEN_DESC);
   DEBUG_DATA   yLOG_info    ("x_type"    , x_type);
   /*---(clip name)----------------------*/
   DEBUG_DATA   yLOG_point   ("a_name"    , a_name);
   if (a_name != NULL && a_name [0] != '\0') {
      DEBUG_DATA   yLOG_note    ("variable name given");
      sprintf (x_name, " %s ", a_name);
      p = strstr (x_type, x_name);
      DEBUG_DATA   yLOG_point   ("p"         , p);
      if (p != NULL)  p [0] = '\0';
      DEBUG_DATA   yLOG_info    ("x_type"    , x_type);
   }
   /*---(type)---------------------------*/
   if      (strstr (x_type, "char"    ) != NULL)    ;
   else if (strstr (x_type, "short"   ) != NULL)    x_numeric = 'y';
   else if (strstr (x_type, "int"     ) != NULL)    x_numeric = 'y';
   else if (strstr (x_type, "long"    ) != NULL)    x_numeric = 'y';
   else if (strstr (x_type, "float"   ) != NULL)    x_numeric = 'y';
   else if (strstr (x_type, "double"  ) != NULL)    x_numeric = 'y';
   else if (strstr (x_type, "void"    ) != NULL)    ;
   else                                             x_struc   = 'y';
   DEBUG_DATA   yLOG_char    ("x_numeric" , x_numeric);
   DEBUG_DATA   yLOG_char    ("x_struc"   , x_struc);
   /*---(static)-------------------------*/
   if      (strstr (x_type, "static") != NULL)      x_static  = 'y';
   DEBUG_DATA   yLOG_char    ("x_static"  , x_static);
   /*---(save-back)----------------------*/
   if (r_numeric != NULL)  *r_numeric = x_numeric;
   if (r_struc   != NULL)  *r_struc   = x_struc;
   if (r_static  != NULL)  *r_static  = x_static;
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
VARS__local_names       (tFUNC *a_func, char a_name [LEN_TITLE])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   int         l           =    0;
   /*---(begin)--------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_func"    , a_func);
   --rce;  if (a_func == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   DEBUG_INPT   yLOG_info    ("->c_name"  , a_func->c_name);
   DEBUG_INPT   yLOG_point   ("a_name"    , a_name);
   --rce;  if (a_name == NULL || a_name [0] == '\0') {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   DEBUG_INPT   yLOG_info    ("a_name"    , a_name);
   /*---(prepare)------------------------*/
   l = strlen (a_name);
   /*---(single char)--------------------*/
   if (l == 1) {
      DEBUG_DATA   yLOG_note    ("single character variable name");
      DEBUG_INPT   yLOG_char    ("a_name"    , a_name [0]);
      if (strchr (YSTR_LOWER, a_name [0]) == NULL) {
         DEBUG_DATA   yLOG_note    ("not lower case");
         rc = ySCORE_stats_set   (my.s_yscore, a_func->c_stats, "LODD"    , (uchar) '°');
      }
   }
   /*---(short)--------------------------*/
   else {
      DEBUG_DATA   yLOG_note    ("multi character variable name (2+ chars)");
      if      (strcmp  (a_name, "rc"     ) == 0)  ;
      else if (strcmp  (a_name, "rce"    ) == 0)  ;
      else if (l > 3 && strncmp (a_name, "x_"  , 2) == 0)  ;
      else {
         DEBUG_DATA   yLOG_note    ("not lower case");
         rc = ySCORE_stats_set   (my.s_yscore, a_func->c_stats, "LODD"    , (uchar) '°');
      }
   }
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
VARS__ctags_handler     (tFILE *a_file, char a_name [LEN_TITLE], char a_type, char a_scope, int a_line, char a_fname [LEN_TITLE], char a_detail [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   tVARS      *x_new       = NULL;
   int         x_tries     =    0;
   int         x_len       =    0;
   char        x_one       =  'n';
   char        x_two       =  'c';
   tFUNC      *x_func      = NULL;
   char        x_struc     =  '-';
   char        x_static    =  '-';
   /*---(begin)--------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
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
   if (strncmp (a_name, "P_", 2) == 0) {  /* filter polymnia defines */
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   DEBUG_INPT   yLOG_value   ("a_line"    , a_line);
   --rce;  if (a_line <=  0 || a_line > 99999) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(handle types)-------------------*/
   DEBUG_INPT   yLOG_char    ("a_type"    , a_type);
   --rce;  if (strchr ("a·D·S>·Xvl", a_type) == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(structures)---------------------*/
   --rce;  if (a_type == 'S') {
      rc = STRUC__ctags_handler (a_file, a_name, a_type, a_scope, a_line, a_fname, a_detail);
      --rce;  if (rc < 0) {
         DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
         return  rce;
      }
      DEBUG_DATA   yLOG_exit    (__FUNCTION__);
      return 1;
   }
   /*---(create file)--------------------*/
   rc = VARS__new (&x_new);
   DEBUG_DATA   yLOG_point   ("x_new"     , x_new);
   --rce;  if (x_new == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(populate)-----------------------*/
   DEBUG_DATA   yLOG_note    ("populate");
   x_new->v_scope = a_scope;
   /*> if      (a_file->i_type == 'h')  x_new->v_scope  = 'g';  /+ global/extern +/                        <* 
    *> else if (a_type         == 'v')  x_new->v_scope  = 'f';  /+ file static   +/                        <* 
    *> else if (a_type         == 'd')  x_new->v_scope  = 'f';  /+ accessible from define on in  file +/   <* 
    *> else if (a_type         == 'm')  x_new->v_scope  = 'f';  /+ always outside function +/              <* 
    *> else                             x_new->v_scope  = '-';  /+ local         +/                        <*/
   DEBUG_DATA   yLOG_char    ("scope"     , x_new->v_scope);
   x_new->v_file   = a_file;
   x_new->v_line   = a_line;
   /*> if       (a_type        == 'd')  x_new->v_type   = 'd';  /+ DEFINE macros        +/   <* 
    *> else if  (a_type        == 'm')  x_new->v_type   = 'm';  /+ structure members    +/   <* 
    *> else if  (a_type        == 'p')  x_new->v_type   = 'p';  /+ parameter/argument   +/   <* 
    *> else                             x_new->v_type   = 'v';  /+ file variables       +/   <*/
   x_new->v_type  = a_type;
   if (a_type     == '>')  STRUC__find_by_line (a_file, a_line, x_new->v_struc);
   ystrlcpy (x_new->v_name, a_name, LEN_TITLE);
   /*---(counts)-------------------------*/
   switch (x_new->v_scope) {
   case 'g' :  ++s_nglobal;   break;
   case 'f' :  ++s_nfile;     break;
   case '-' :  ++s_nlocal;    break;
   }
   /*---(tie to function)----------------*/
   --rce;  if (x_new->v_scope == '-') {
      rc = FUNCS_by_file_locals (a_file, a_line, &x_func);
      DEBUG_DATA   yLOG_value   ("by_line"   , rc);
      DEBUG_DATA   yLOG_point   ("x_func"    , x_func);
      if (rc < 0 || x_func == NULL) {
         DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      DEBUG_DATA   yLOG_note    ("FOUND FUNCTION");
      DEBUG_DATA   yLOG_info    ("->c_name"  , x_func->c_name);
      x_new->v_func = x_func;
      /*---(update last def line)--------*/
      if (a_line > x_func->c_def && a_line <= x_func->c_def + 3)  x_func->c_def = a_line;
      /*---(done)------------------------*/
   }
   /*---(update function)----------------*/
   DEBUG_DATA   yLOG_point   ("v_func"    , x_new->v_func);
   DEBUG_INPT   yLOG_char    ("->v_type"  , x_new->v_type);
   if (x_new->v_func != NULL && x_new->v_type == 'l') {
      DEBUG_DATA   yLOG_note    ("local variable, updating function");
      rc = ySCORE_stats_inc   (my.s_yscore, x_new->v_func->c_stats, "LOCALS"  );
      DEBUG_DATA   yLOG_info    ("a_detail"  , a_detail);
      /*---(standard)--------------------*/
      if (strcmp (x_new->v_name, "rc" ) == 0)   ySCORE_stats_inc   (my.s_yscore, x_new->v_func->c_stats, "LSTD"    );
      if (strcmp (x_new->v_name, "rce") == 0)   ySCORE_stats_inc   (my.s_yscore, x_new->v_func->c_stats, "LSTD"    );
      /*---(special)---------------------*/
      rc = VARS_type (x_new->v_name, a_detail, NULL, &x_struc, &x_static);
      if (x_static == 'y') {
         DEBUG_DATA   yLOG_note    ("is static");
         ySCORE_stats_set   (my.s_yscore, x_new->v_func->c_stats, "LSTAT"   , x_static);
      }
      if (x_struc  == 'y') {
         DEBUG_DATA   yLOG_note    ("is structure");
         ySCORE_stats_set   (my.s_yscore, x_new->v_func->c_stats, "LSTRUC"  , x_struc);
      }
      /*---(name check)------------------*/
      VARS__local_names (x_new->v_func, x_new->v_name);
      /*---(done)------------------------*/
   }
   /*---(into btree)---------------------*/
   if (a_type == '>')  x_struc = 'y';
   else                x_struc = '-';
   switch (x_new->v_scope) {
   case 'g'  : sprintf (x_new->v_sort, "j=%-20.20s  i=%-30.30s  (%c)  c=%-30.30s  n=%s", a_file->i_proj->j_name, "*"           , x_struc, "*"           , x_new->v_name);  break;
   case 'f'  : sprintf (x_new->v_sort, "j=%-20.20s  i=%-30.30s  (%c)  c=%-30.30s  n=%s", a_file->i_proj->j_name, a_file->i_name, x_struc, "*"           , x_new->v_name);  break;
   case '-'  : sprintf (x_new->v_sort, "j=%-20.20s  i=%-30.30s  (%c)  c=%-30.30s  n=%s", a_file->i_proj->j_name, a_file->i_name, x_struc, x_func->c_name, x_new->v_name);  break;
   }
   DEBUG_DATA   yLOG_info    ("->v_sort"  , x_new->v_sort);
   rc = ySORT_hook (B_VARS, x_new, x_new->v_sort, &(x_new->v_btree));
   DEBUG_DATA   yLOG_value   ("btree"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(statistics)---------------------*/
   DEBUG_PROG   yLOG_complex ("scopes"    , "*=%4d, g=%4d, f=%4d, -=%4d", VARS_count (), s_nglobal, s_nfile, s_nlocal);
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
VARS_from_file          (tPROJ *a_proj, tFILE *a_file)
{
   char        rc          =    0;
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   VARS__purge ('f');
   VARS__purge ('-');
   rc = CTAGS_driver (a_file, 'V', VARS__ctags_handler, NULL);
   DEBUG_DATA   yLOG_value   ("ctags"     , rc);
   if (rc >= 0) {
      ySORT_prepare (B_VARS);
      DEBUG_DATA   yLOG_value   ("prepare"   , rc);
   }
   DEBUG_DATA   yLOG_value   ("count"     , VARS_count ());
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return rc;
}

char VARS_gather             (tPROJ *a_proj) { return FILES_run_for_project (a_proj, VARS_from_file, '-'); }

char
VARS_used               (tFILE *a_file, int a_line, tFUNC *a_func, char a_recd [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         rc          =    0;
   char        x_orig      [LEN_RECD]  = "";
   char        x_recd      [LEN_RECD]  = "";
   char       *p           = NULL;
   char       *q           =  "°";
   char       *r           = NULL;
   tVARS      *x_var       = NULL;
   char        x_continue  =  '-';
   char        t           [LEN_TITLE] = "";
   char       *x_ref       = NULL;
   char        x_save      [LEN_TITLE] = "";
   int         x_offset    =    0;
   char        x_ch        =  '-';
   char        x_struc     =  '-';
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   DEBUG_INPT   yLOG_info    ("i_name"    , a_file->i_name);
   DEBUG_INPT   yLOG_value   ("a_line"    , a_line);
   DEBUG_INPT   yLOG_point   ("a_func"    , a_func);
   --rce;  if (a_func == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   DEBUG_INPT   yLOG_info    ("c_name"    , a_func->c_name);
   if (a_line <= a_func->c_def) {
      DEBUG_INPT   yLOG_note    ("variable in definition area, skipping");
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   DEBUG_INPT   yLOG_point   ("a_recd"    , a_recd);
   --rce;  if (a_recd == NULL || a_recd [0] == '\0') {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   DEBUG_INPT   yLOG_info    ("a_recd"    , a_recd);
   /*---(prepare)------------------------*/
   ystrlcpy     (x_orig, a_recd, LEN_RECD);
   ystrlundoc   (x_orig, LEN_RECD);
   ystrlunquote (x_orig, LEN_RECD);
   ystrlcpy     (x_recd, x_orig, LEN_RECD);
   ystrlmark    (x_recd, "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_", LEN_RECD);
   DEBUG_INPT   yLOG_info    ("x_recd"    , x_recd);
   /*---(pull)---------------------------*/
   p = strtok_r (x_recd, q, &r);
   if (p != NULL) {
      if      (strncmp (p, "char"    , 4) == 0)   ;
      else if (strncmp (p, "uchar"   , 4) == 0)   ;
      else if (strncmp (p, "short"   , 5) == 0)   ;
      else if (strncmp (p, "int"     , 3) == 0)   ;
      else if (strncmp (p, "long"    , 4) == 0)   ;
      else if (strncmp (p, "llong"   , 4) == 0)   ;
      else if (strncmp (p, "float"   , 5) == 0)   ;
      else if (strncmp (p, "double"  , 6) == 0)   ;
      else if (strncmp (p, "void"    , 2) == 0)   ;
      else if (strncmp (p, "static"  , 6) == 0)   ;
      else x_continue = 'y';
   }
   /*---(walk)---------------------------*/
   while (x_continue == 'y' && p != NULL) {
      DEBUG_INPT   yLOG_info    ("(LOOP) p"  , p);
      /*---(filter)----------------------*/
      if (strcmp (p, "rc" ) == 0 || strcmp (p, "rce") == 0) {
         DEBUG_INPT   yLOG_note    ("found standard local variable reference");
         ySCORE_stats_inc   (my.s_yscore, a_func->c_stats, "SVARS"   );
         p = strtok_r (NULL, q, &r);
         strcpy (x_save, "");
         continue;
      }
      /*---(stucture member)-------------*/
      x_struc  = '-';
      x_offset = p - x_recd;
      DEBUG_INPT   yLOG_complex ("offset"    , "%-15ld - %-15ld = %d", (long) p, (long) x_recd, x_offset);
      if (x_offset > 0) {
         x_ch = x_orig [x_offset - 1];
         DEBUG_INPT   yLOG_char    ("-1"        , x_ch);
         if (x_ch == '.') {
            DEBUG_INPT   yLOG_note    ("found direct structure member");
            x_struc = 'y';
         } else if (x_ch == '>') {
            x_ch = x_orig [x_offset - 2];
            DEBUG_INPT   yLOG_char    ("-2"        , x_ch);
            if (x_ch == '-')  x_struc = 'y';
            DEBUG_INPT   yLOG_note    ("found indirect structure member");
         }
      }
      DEBUG_INPT   yLOG_char    ("x_struc"   , x_struc);
      /*---(find)------------------------*/
      rc = VARS_by_usage (a_file->i_proj->j_name, a_file->i_name, a_func->c_name, x_struc, p, &x_var);
      DEBUG_INPT   yLOG_value   ("by_tree"   , rc);
      if (rc == 0 && x_struc == 'y') {
         rc = VARS_by_usage (a_file->i_proj->j_name, a_file->i_name, a_func->c_name, '-', p, &x_var);
         DEBUG_INPT   yLOG_value   ("by_tree"   , rc);
      }
      /*---(handle)----------------------*/
      if (rc >= 1 && x_var != NULL) {
         DEBUG_INPT   yLOG_complex ("x_var"     , "%c %c %-20.20s %s", x_var->v_type, x_var->v_scope, x_var->v_name, x_var->v_struc);
         DEBUG_INPT   yLOG_info    ("x_save"    , x_save);
         /*---(arguments)----------------*/
         if (x_var->v_type == 'a') {
            DEBUG_INPT   yLOG_note    ("found parameter/argument reference");
            rc = ySCORE_stats_inc   (my.s_yscore, a_func->c_stats, "PVARS"   );
            DEBUG_INPT   yLOG_value   ("PVARS"     , rc);
         } 
         /*---(structure members)--------*/
         else if (x_var->v_type == '>') {
            if (strncmp (x_save, "my", 2) == 0) {
               DEBUG_INPT   yLOG_note    ("my global accessor member reference");
               rc = ySCORE_stats_inc   (my.s_yscore, a_func->c_stats, "AVARS"   );
               DEBUG_INPT   yLOG_value   ("AVARS"     , rc);
            }
            else {
               DEBUG_INPT   yLOG_note    ("found structure member reference");
               rc = ySCORE_stats_inc   (my.s_yscore, a_func->c_stats, "MVARS"   ); 
               DEBUG_INPT   yLOG_value   ("MVARS"     , rc);
            }
         }
         /*---(variables)----------------*/
         else if (strchr ("Xvl", x_var->v_type) != NULL) {
            switch (x_var->v_scope) {
            case '-' :  
               DEBUG_INPT   yLOG_note    ("found local variable reference");
               rc = ySCORE_stats_inc   (my.s_yscore, a_func->c_stats, "LVARS"   );
               DEBUG_INPT   yLOG_value   ("LVARS"     , rc);
               break;
            case 'f' :  
               DEBUG_INPT   yLOG_note    ("found file/static variable reference");
               rc = ySCORE_stats_inc   (my.s_yscore, a_func->c_stats, "FVARS"   );
               DEBUG_INPT   yLOG_value   ("FVARS"     , rc);
               break;
            case 'g' :  
               if (strncmp (x_var->v_name, "my", 2) == 0) {
                  DEBUG_INPT   yLOG_note    ("global accessor (my...) reference, leave out of global count");
               } else {
                  DEBUG_INPT   yLOG_note    ("found global variable reference");
                  rc = ySCORE_stats_inc   (my.s_yscore, a_func->c_stats, "GVARS"   );
                  DEBUG_INPT   yLOG_value   ("GVARS"     , rc);
               }
               break;
            }
         }
         /*---(defines as members)-------*/
         else if (x_var->v_type == 'D' && x_struc == 'y') {
            DEBUG_INPT   yLOG_note    ("check for defines as member reference");
            if (strncmp (x_save, "my", 2) == 0) {
               DEBUG_INPT   yLOG_note    ("found -> global accessor (my...) reference");
               rc = ySCORE_stats_inc   (my.s_yscore, a_func->c_stats, "AVARS"   );
               DEBUG_INPT   yLOG_value   ("AVARS"     , rc);
            } else {
               DEBUG_INPT   yLOG_note    ("found -> using define/other");
               rc = ySCORE_stats_inc   (my.s_yscore, a_func->c_stats, "DVARS"   );
               DEBUG_INPT   yLOG_value   ("DVARS"     , rc);
            }
         }
         /*---(done)---------------------*/
      }
      /*---(next)------------------------*/
      ystrlcpy (x_save, p, LEN_TITLE);
      p = strtok_r (NULL, q, &r);
      /*---(done)------------------------*/
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                        program level                         ----===*/
/*====================------------------------------------====================*/
static void  o___PROGRAM_________o () { return; }

char
VARS_init               (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(initialize)---------------------*/
   rc = ySORT_btree (B_VARS, "vars");
   DEBUG_PROG   yLOG_value   ("btree"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(old stuff)----------------------*/
   VARS__purge ('l');
   VARS__purge ('v');
   VARS__purge ('x');
   VARS__purge ('m');
   ystrlcpy (s_macros, "", LEN_RECD);
   ystrlcpy (s_smacros, "", LEN_RECD);
   s_nmacros = 0;
   ystrlcpy (s_extern, "", LEN_RECD);
   ystrlcpy (s_sextern, "", LEN_RECD);
   s_nextern = 0;
   ystrlcpy (s_intern, "", LEN_RECD);
   ystrlcpy (s_sintern, "", LEN_RECD);
   s_nintern = 0;
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
VARS_wrap               (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(walk through list)--------------*/
   rc = ySORT_purge (B_VARS);
   DEBUG_PROG   yLOG_value   ("purge"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                        searching                             ----===*/
/*====================------------------------------------====================*/
static void  o___SEARCH__________o () { return; }

int  VARS_count              (void)   { return ySORT_count     (B_VARS); }
char VARS_by_name            (char a_name [LEN_FULL], tVARS **r_var)    { return ySORT_by_name   (B_VARS, a_name , r_var, NULL); }
char VARS_by_index           (int  a_index          , tVARS **r_var)    { return ySORT_by_index  (B_VARS, a_index, r_var, NULL); }
char VARS_by_cursor          (char a_dir            , tVARS **r_var)    { return ySORT_by_cursor (B_VARS, a_dir  , r_var, NULL); }
char VARS_by_tree            (char a_name [LEN_FULL], tVARS **r_var)    { return ySORT_by_tree   (B_VARS, a_name , r_var, NULL); }

char
VARS_by_usage           (char a_proj [LEN_TITLE], char a_file [LEN_TITLE], char a_func [LEN_TITLE], char a_struc, char a_name [LEN_TITLE], tVARS **r_var)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_mask      =    0;
   char        x_key       [LEN_FULL]  = "";
   tVARS      *x_var       = NULL;
   tVARS      *x_final     = NULL;
   char        x_type      =  '-';
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_var != NULL)  *r_var = NULL;
   /*---(local first)--------------------*/
   --rce;  if (a_proj == NULL || a_proj [0] == '\0') {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (a_file == NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (a_func == NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(local first)--------------------*/
   sprintf (x_key, "j=%-20.20s  i=%-30.30s  (%c)  c=%-30.30s  n=%s", a_proj, a_file, a_struc, a_func, a_name);
   rc = VARS_by_tree (x_key, &x_var);
   if (rc == 1 && x_final == NULL)  x_final = x_var;
   if (rc == 1)  x_mask +=1;
   if (x_var != NULL)  x_type = x_var->v_type;
   else                x_type = '-';
   DEBUG_PROG   yLOG_complex ("local"     , "%-120.120s  %4d  %15ld  %c  %d", x_key, rc, x_final, x_type, x_mask);
   /*---(then file)----------------------*/
   sprintf (x_key, "j=%-20.20s  i=%-30.30s  (%c)  c=%-30.30s  n=%s", a_proj, a_file, a_struc, "*"   , a_name);
   rc = VARS_by_tree (x_key, &x_var);
   if (rc == 1 && x_final == NULL)  x_final = x_var;
   if (rc == 1)  x_mask +=2;
   if (x_var != NULL)  x_type = x_var->v_type;
   else                x_type = '-';
   DEBUG_PROG   yLOG_complex ("file"      , "%-120.120s  %4d  %15ld  %c  %d", x_key, rc, x_final, x_type, x_mask);
   /*---(then global)--------------------*/
   sprintf (x_key, "j=%-20.20s  i=%-30.30s  (%c)  c=%-30.30s  n=%s", a_proj, "*"   , a_struc, "*"   , a_name);
   rc = VARS_by_tree (x_key, &x_var);
   if (rc == 1 && x_final == NULL)  x_final = x_var;
   if (rc == 1)  x_mask +=4;
   if (x_var != NULL)  x_type = x_var->v_type;
   else                x_type = '-';
   DEBUG_PROG   yLOG_complex ("global"    , "%-120.120s  %4d  %15ld  %c  %d", x_key, rc, x_final, x_type, x_mask);
   /*---(save-back)----------------------*/
   if (r_var != NULL)  *r_var = x_final;
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return x_mask;
}





