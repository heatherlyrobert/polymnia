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
   "polymnia_funcs.c is focused on creating, organizing, and maintaining one or¦"     \
   "more code functions per source code file with an extensive set of data, and¦"     \
   "acting as the primary organizing point for all analytical details"

/*-----  ----------------  ·········1·········2·········3·········4·········5·········*/
#define  P_IMPORTANCE     "H (high)     all data must ultimately connect to a function"
#define  P_COMPLEXITY     "m (moderate) important, but relatively simple data structure"



static char s_print     [LEN_RECD] = "";


/*===[[ cFUNC data dictionary ]]==============================================*/
/*
 *  c_type (char)  == function types
 *     f   normal function      FUNCS_add
 *     _   separator            o___SAMPLE__________o
 *     s   unit test script     SCRP   [0a/·]
 *     S   unit test share      SHARED [0a/·], GLOBAL [0a/·], CONFIG [0a/·]
 *     p   prototype            char FUNCS_add      (void);
 */



/*====================------------------------------------====================*/
/*===----                     small supporters                         ----===*/
/*====================------------------------------------====================*/
static void  o___SUPPORT_________o () { return; }

/*> char                                                                                   <* 
 *> poly_func__hint         (int n, char *a_label)                                         <* 
 *> {                                                                                      <* 
 *>    /+---(locals)-----------+-----------+-+/                                            <* 
 *>    char        rce         = -10;           /+ return code for errors         +/       <* 
 *>    char       *x_1st       = "abcdefghijklmnopqrstuvwxyz";                             <* 
 *>    int         x_1len      = strlen (x_1st);                                           <* 
 *>    char       *x_2nd       = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";   <* 
 *>    int         x_2len      = strlen (x_2nd);                                           <* 
 *>    --rce;  if (a_label == NULL)  return rce;                                           <* 
 *>    ystrlcpy (a_label, "··", LEN_LABEL);                                                 <* 
 *>    --rce;  if (n < 0)            return rce;                                           <* 
 *>    --rce;  if (n > 1351)         return rce;                                           <* 
 *>    a_label [0] = x_1st [n / x_2len];                                                   <* 
 *>    a_label [1] = x_2nd [n % x_2len];                                                   <* 
 *>    a_label [2] = '\0';                                                                 <* 
 *>    return 0;                                                                           <* 
 *> }                                                                                      <*/

char
FUNCS_cli_by_hint       (char a_hint [LEN_SHORT], char a_loud)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         x_len       =    0;
   char       *x_valid     = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
   int         i           =    0;
   tFUNC      *x_func      = NULL;
   /*---(header)-------------------------*/
   DEBUG_ARGS   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   ystrlcpy (my.g_hint, "--", LEN_TERSE);
   /*---(defense)------------------------*/
   DEBUG_ARGS  yLOG_point   ("a_hint"    , a_hint);
   --rce;  if (a_hint == NULL) {
      if (a_loud == 'y')  yURG_err (YURG_FATAL, "hint <name>, name can not be null");
      DEBUG_ARGS  yLOG_exitr (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_ARGS  yLOG_info    ("a_hint"    , a_hint);
   /*---(check length)-------------------*/
   x_len = strlen (a_hint);
   DEBUG_ARGS  yLOG_value   ("x_len"     , x_len);
   --rce;  if (x_len != 2) {
      if (a_loud == 'y')  yURG_err (YURG_FATAL, "hint <name>, name must be two characters long");
      DEBUG_ARGS  yLOG_exitr (__FUNCTION__, rce);
      return rce;
   }
   /*---(check characters)---------------*/
   --rce;  for (i = 0; i < x_len; ++i) {
      if (strchr (x_valid, a_hint [i]) != NULL)  continue;
      if (a_loud == 'y')  yURG_err (YURG_FATAL, "hint <name>, name can not have a <%c> at character %d", a_hint [i], i);
      DEBUG_ARGS  yLOG_char  ("bad char"  , a_hint [i]);
      DEBUG_ARGS  yLOG_exitr (__FUNCTION__, rce);
      return rce;
   }
   /*---(find it)------------------------*/
   /*> DEBUG_ARGS  yLOG_point   ("g_proj"    , my.g_proj);                            <*/
   /*> --rce;  if (my.g_proj == NULL) {                                                         <* 
    *>    if (a_loud == 'y')  yURG_err (YURG_FATAL, "hint <name>, no current project set");      <* 
    *>    DEBUG_PROG  yLOG_exitr (__FUNCTION__, rce);                                           <* 
    *>    return rce;                                                                           <* 
    *> }                                                                                        <* 
    *> FUNCS_in_proj_by_hint (my.g_proj, x_recd, &x_found);                                         <* 
    *> DEBUG_ARGS  yLOG_point   ("x_found"   , x_found);                                        <* 
    *> --rce;  if (x_found == NULL) {                                                           <* 
    *>    if (a_loud == 'y')  yURG_err (YURG_FATAL, "hint <name>, name not found in project");   <* 
    *>    DEBUG_PROG  yLOG_exitr (__FUNCTION__, rce);                                           <* 
    *>    return rce;                                                                           <* 
    *> }                                                                                        <*/
   /*---(copy)---------------------------*/
   ystrlcpy (my.g_hint, a_hint, LEN_TERSE);
   DEBUG_ARGS  yLOG_info    ("g_hint"    , my.g_hint);
   /*---(complete)-----------------------*/
   DEBUG_ARGS   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
FUNCS_cli_by_name       (char *a_name, char a_loud)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         x_len       =    0;
   char       *x_valid     = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
   int         i           =    0;
   tFUNC      *x_func      = NULL;
   /*---(header)-------------------------*/
   DEBUG_ARGS   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   ystrlcpy (my.g_hint, "--", LEN_TERSE);
   /*---(defense)------------------------*/
   DEBUG_ARGS  yLOG_point   ("a_name"    , a_name);
   --rce;  if (a_name == NULL) {
      if (a_loud == 'y')  yURG_err (YURG_FATAL, "hint <name>, name can not be null");
      DEBUG_ARGS  yLOG_exitr (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_ARGS  yLOG_info    ("a_name"    , a_name);
   /*---(check length)-------------------*/
   /*> x_len = strlen (a_hint);                                                                         <* 
    *> DEBUG_ARGS  yLOG_value   ("x_len"     , x_len);                                                  <* 
    *> --rce;  if (x_len != 2) {                                                                        <* 
    *>    if (a_loud == 'y')  yURG_err (YURG_FATAL, "hint <name>, name must be two characters long");   <* 
    *>    DEBUG_ARGS  yLOG_exitr (__FUNCTION__, rce);                                                   <* 
    *>    return rce;                                                                                   <* 
    *> }                                                                                                <*/
   /*---(check characters)---------------*/
   /*> --rce;  for (i = 0; i < x_len; ++i) {                                                                                   <* 
    *>    if (strchr (x_valid, a_hint [i]) != NULL)  continue;                                                                 <* 
    *>    if (a_loud == 'y')  yURG_err (YURG_FATAL, "hint <name>, name can not have a <%c> at character %d", a_hint [i], i);   <* 
    *>    DEBUG_ARGS  yLOG_char  ("bad char"  , a_hint [i]);                                                                   <* 
    *>    DEBUG_ARGS  yLOG_exitr (__FUNCTION__, rce);                                                                          <* 
    *>    return rce;                                                                                                          <* 
    *> }                                                                                                                       <*/
   /*---(find it)------------------------*/
   /*> DEBUG_ARGS  yLOG_point   ("g_proj"    , my.g_proj);                            <*/
   /*> --rce;  if (my.g_proj == NULL) {                                                         <* 
    *>    if (a_loud == 'y')  yURG_err (YURG_FATAL, "hint <name>, no current project set");      <* 
    *>    DEBUG_PROG  yLOG_exitr (__FUNCTION__, rce);                                           <* 
    *>    return rce;                                                                           <* 
    *> }                                                                                        <* 
    *> FUNCS_in_proj_by_hint (my.g_proj, x_recd, &x_found);                                         <* 
    *> DEBUG_ARGS  yLOG_point   ("x_found"   , x_found);                                        <* 
    *> --rce;  if (x_found == NULL) {                                                           <* 
    *>    if (a_loud == 'y')  yURG_err (YURG_FATAL, "hint <name>, name not found in project");   <* 
    *>    DEBUG_PROG  yLOG_exitr (__FUNCTION__, rce);                                           <* 
    *>    return rce;                                                                           <* 
    *> }                                                                                        <*/
   /*---(copy)---------------------------*/
   ystrlcpy (my.g_funcname, a_name, LEN_DESC);
   DEBUG_ARGS  yLOG_info    ("funcname"  , my.g_funcname);
   /*---(complete)-----------------------*/
   DEBUG_ARGS   yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                   clearing and checking                      ----===*/
/*====================------------------------------------====================*/
static void  o___CLEARING________o () { return; }

char
FUNCS__wipe             (tFUNC *a_func)
{
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(master)-------------------------*/
   a_func->c_type        = '-';
   a_func->c_name    [0] = '\0';
   a_func->c_hint    [0] = '\0';
   a_func->c_rlong   [0] = '\0';
   a_func->c_purpose [0] = '\0';
   a_func->c_ready       = '-';
   /*---(location)-----------------------*/
   a_func->c_proto       =    0;
   a_func->c_file        = NULL;
   a_func->c_line        =    0;
   a_func->c_beg         =    0;
   a_func->c_def         =    0;
   a_func->c_end         =    0;
   /*---(statistics)---------------------*/
   a_func->c_stats       = NULL;
   a_func->c_score   [0] = '\0';
   a_func->c_anatomy [0] = '\0';
   a_func->c_match   [0] = '\0';
   /*---(lines)-------------*/
   a_func->c_nlines      =    0;
   a_func->c_nempty      =    0;
   a_func->c_ndocs       =    0;
   a_func->c_ndebug      =    0;
   a_func->c_ncode       =    0;
   a_func->c_nslocl      =    0;
   a_func->c_ndata       =    0;
   /*---(functions)----------------------*/
   a_func->c_prev        = NULL;
   a_func->c_next        = NULL;
   /*---(provides)-----------------------*/
   a_func->c_npro        =    0;
   a_func->c_phead       = NULL;
   a_func->c_ptail       = NULL;
   /*---(requires)-----------------------*/
   a_func->c_nreq        =    0;
   a_func->c_rhead       = NULL;
   a_func->c_rtail       = NULL;
   /*---(sorting)------------------------*/
   a_func->c_btree       = NULL;
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 1;
}

char*
FUNCS__memory           (tFUNC *a_func)
{
   /*---(header)-------------------------*/
   yENV_check_beg    ();
   /*---(master)-------------------------*/
   yENV_check_char   (a_func->c_type);
   yENV_check_str    (a_func->c_name);
   yENV_check_str    (a_func->c_hint);
   yENV_check_str    (a_func->c_rlong);
   yENV_check_str    (a_func->c_purpose);
   yENV_check_char   (a_func->c_ready);
   yENV_check_spacer ();
   /*---(location------------------------*/
   yENV_check_num    (a_func->c_proto);
   yENV_check_ptr    (a_func->c_file);
   yENV_check_num    (a_func->c_line);
   yENV_check_num    (a_func->c_beg);
   yENV_check_num    (a_func->c_def);
   yENV_check_num    (a_func->c_end);
   yENV_check_spacer ();
   /*---(statistics)---------------------*/
   yENV_check_ptr    (a_func->c_stats);
   yENV_check_str    (a_func->c_score);
   yENV_check_str    (a_func->c_anatomy);
   yENV_check_str    (a_func->c_match);
   yENV_check_spacer ();
   /*---(lines)--------------------------*/
   yENV_check_num    (a_func->c_nlines);
   yENV_check_num    (a_func->c_nempty);
   yENV_check_num    (a_func->c_ndocs);
   yENV_check_num    (a_func->c_ndebug);
   yENV_check_num    (a_func->c_ncode);
   yENV_check_num    (a_func->c_nslocl);
   yENV_check_num    (a_func->c_ndata);
   yENV_check_spacer ();
   /*---(functions)----------------------*/
   yENV_check_ptr    (a_func->c_prev);
   yENV_check_ptr    (a_func->c_next);
   yENV_check_spacer ();
   /*---(provides)-----------------------*/
   yENV_check_num    (a_func->c_npro);
   yENV_check_ptr    (a_func->c_phead);
   yENV_check_ptr    (a_func->c_ptail);
   yENV_check_spacer ();
   /*---(requires)-----------------------*/
   yENV_check_num    (a_func->c_nreq);
   yENV_check_ptr    (a_func->c_rhead);
   yENV_check_ptr    (a_func->c_rtail);
   yENV_check_spacer ();
   /*---(btree)--------------------------*/
   yENV_check_ptr    (a_func->c_btree);
   yENV_check_end    ();
   /*---(complete)-----------------------*/
   return yENV_check ();
}

char
FUNCS_rando             (tFUNC *a_func)
{
   char        rce         =  -10;
   --rce;  if (a_func == NULL)  return rce;
   /*---(master)-------------------------*/
   a_func->c_type        = 'Z';
   strcpy (a_func->c_name   , "name");
   strcpy (a_func->c_hint   , "hint");
   strcpy (a_func->c_rlong  , "rlong");
   strcpy (a_func->c_purpose, "purpose");
   a_func->c_ready       = 'x';
   /*---(location)-----------------------*/
   a_func->c_proto       = 0x01;
   a_func->c_file        = 0x02;
   a_func->c_line        = 0x03;
   a_func->c_beg         = 0x04;
   a_func->c_def         = 0x04;
   a_func->c_end         = 0x05;
   /*---(characterization)---------------*/
   a_func->c_stats       = 0xFF;
   strcpy (a_func->c_score  , "score");
   strcpy (a_func->c_anatomy, "anatomy");
   strcpy (a_func->c_match  , "match");
   /*---(lines)--------------------------*/
   a_func->c_nlines      =    6;
   a_func->c_nempty      =    7;
   a_func->c_ndocs       =    8;
   a_func->c_ndebug      =    9;
   a_func->c_ncode       =   10;
   a_func->c_nslocl      =   11;
   a_func->c_ndata       =   20;
   /*---(functions)----------------------*/
   a_func->c_prev        = 0x11;
   a_func->c_next        = 0x12;
   /*---(provides)-----------------------*/
   a_func->c_npro        =   21;
   a_func->c_phead       = 0x22;
   a_func->c_ptail       = 0x23;
   /*---(requires)-----------------------*/
   a_func->c_nreq        =   24;
   a_func->c_rhead       = 0x25;
   a_func->c_rtail       = 0x26;
   /*---(btree)--------------------------*/
   a_func->c_btree       = 0x17;
   /*---(complete)-----------------------*/
   return 0;
}

/*> char           /+ DEPRICATED SOON +/                                                        <* 
 *> WORK__wipe              (tWORK *a_work)                                                     <* 
 *> {                                                                                           <* 
 *>    int         i           =    0;                                                          <* 
 *>    /+---(header)-------------------------+/                                                 <* 
 *>    DEBUG_PROG   yLOG_enter   (__FUNCTION__);                                                <* 
 *>    /+---(positioning)--------------------+/                                                 <* 
 *>    a_work->beg      = -1;                                                                   <* 
 *>    a_work->end      = -1;                                                                   <* 
 *>    /+> for (i = 0; i < MAX_TEMPS; ++i)  a_work->temp [i] = 0;                         <+/   <* 
 *>    /+> a_work->temp [0]   = -1;  /+ params is special +/                              <+/   <* 
 *>    /+> a_work->locals [0] = '\0';                                                     <+/   <* 
 *>    /+---(complete)-----------------------+/                                                 <* 
 *>    DEBUG_PROG   yLOG_exit    (__FUNCTION__);                                                <* 
 *>    return 1;                                                                                <* 
 *> }                                                                                           <*/

/*> char*           /+ DEPRICATED SOON +/                                             <* 
 *> WORK__memory            (tWORK *a_work)                                           <* 
 *> {                                                                                 <* 
 *>    /+---(master)-------------------------+/                                       <* 
 *>    yENV_check_beg    ();                                                          <* 
 *>    yENV_check_num    (a_work->beg);                                               <* 
 *>    yENV_check_num    (a_work->end);                                               <* 
 *>    yENV_check_num    (a_work->temp [0]);                                          <* 
 *>    yENV_check_str    (a_work->locals);                                            <* 
 *>    yENV_check_end    ();                                                          <* 
 *>    /+---(complete)-----------------------+/                                       <* 
 *>    return yENV_check ();                                                          <* 
 *> }                                                                                 <*/



/*====================------------------------------------====================*/
/*===----                       memory allccation                      ----===*/
/*====================------------------------------------====================*/
static void  o___MEMORY__________o () { return; }

char FUNCS__new   (tFUNC **r_new) { return yENV_new  ("func", sizeof (tFUNC), r_new, NULL, '-', FUNCS__wipe); }
char FUNCS_force  (tFUNC **r_new) { return yENV_new  ("func", sizeof (tFUNC), r_new, NULL, 'y', FUNCS__wipe); }
char FUNCS__free  (tFUNC **b_old) { return yENV_free ("func", b_old, NULL); }

/* DEPRICATED SOON */
/*> char WORK__new    (tWORK **r_new) { return yENV_new  ("work", sizeof (tWORK), r_new, NULL, '-', WORK__wipe); }   <*/
/*> char WORK_force   (tWORK **r_new) { return yENV_new  ("work", sizeof (tWORK), r_new, NULL, 'y', WORK__wipe); }   <*/
/*> char WORK__free   (tWORK **b_old) { return yENV_free ("work", b_old, NULL); }     <*/



/*====================------------------------------------====================*/
/*===----                   hooking and unhooking                      ----===*/
/*====================------------------------------------====================*/
static void  o___HOOKING_________o () { return; }

char
FUNCS__hook             (tFILE *a_file, tFUNC *a_func)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_DATA   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_point   ("a_func"    , a_func);
   --rce;  if (a_func == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(into linked list)---------------*/
   DEBUG_DATA   yLOG_point   ("head"      , a_file->i_chead);
   DEBUG_DATA   yLOG_point   ("tail"      , a_file->i_ctail);
   if (a_file->i_chead  == NULL) {
      DEBUG_DATA   yLOG_note    ("first");
      a_file->i_chead  = a_file->i_ctail  = a_func;
   } else {
      DEBUG_DATA   yLOG_note    ("append");
      a_func->c_prev           = a_file->i_ctail;
      a_file->i_ctail->c_next  = a_func;
      a_file->i_ctail          = a_func;
   }
   /*---(tie function back to file)------*/
   DEBUG_DATA   yLOG_note    ("set file");
   a_func->c_file  = a_file;
   /*---(update count)-------------------*/
   DEBUG_DATA   yLOG_note    ("increment counts");
   ++(a_file->i_ccount);
   DEBUG_DATA   yLOG_value   ("ccount"    , a_file->i_ccount);
   DEBUG_DATA   yLOG_char    ("c_type"    , a_func->c_type);
   if (strchr ("!sS", a_func->c_type) != NULL)  {
      DEBUG_DATA   yLOG_note    ("real function");
      ++(a_file->i_nfunc);
      ++(a_file->i_proj->j_nfunc);
      ++(my.g_nfunc);
      DEBUG_DATA   yLOG_value   ("j_nfunc"   , a_file->i_proj->j_nfunc);
   } else if (a_func->c_type == '_') {
      DEBUG_DATA   yLOG_note    ("divider as function");
      ++(a_file->i_ndivs);
      ++(a_file->i_proj->j_ndivs);
      ++(my.g_ndivs);
      DEBUG_DATA   yLOG_value   ("j_ndivs"   , a_file->i_proj->j_ndivs);
   }
   /*---(complete)------------------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
FUNCS__unhook           (tFUNC *a_func)
{
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_senter  (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_DATA   yLOG_spoint  (a_func);
   if (a_func == NULL) {
      DEBUG_DATA   yLOG_sexitr  (__FUNCTION__, -1);
      return -1;
   }
   /*---(out of linked list)-------------*/
   DEBUG_DATA   yLOG_spoint  (a_func->c_file->i_chead);
   DEBUG_DATA   yLOG_spoint  (a_func->c_file->i_ctail);
   DEBUG_DATA   yLOG_note    ("unlink");
   if (a_func->c_next != NULL)   a_func->c_next->c_prev  = a_func->c_prev;
   else                          a_func->c_file->i_ctail = a_func->c_prev;
   if (a_func->c_prev != NULL)   a_func->c_prev->c_next  = a_func->c_next;
   else                          a_func->c_file->i_chead = a_func->c_next;
   /*---(update count)-------------------*/
   DEBUG_DATA   yLOG_note    ("decrement counts");
   --(a_func->c_file->i_ccount);
   DEBUG_DATA   yLOG_sint    (a_func->c_file->i_ccount);
   DEBUG_DATA   yLOG_schar   (a_func->c_type);
   if (strchr ("!sS", a_func->c_type) != NULL)  {
      DEBUG_DATA   yLOG_snote   ("real function");
      --(a_func->c_file->i_nfunc);
      --(a_func->c_file->i_proj->j_nfunc);
      --(my.g_nfunc);
      DEBUG_DATA   yLOG_value   ("j_nfunc"   , a_func->c_file->i_proj->j_nfunc);
   } else if (a_func->c_type == '_') {
      DEBUG_DATA   yLOG_note    ("divider as function");
      --(a_func->c_file->i_ndivs);
      --(a_func->c_file->i_proj->j_ndivs);
      --(my.g_ndivs);
      DEBUG_DATA   yLOG_value   ("j_nfunc"   , a_func->c_file->i_proj->j_nfunc);
   }
   /*---(untie func from file)-----------*/
   DEBUG_DATA   yLOG_snote   ("unset file");
   a_func->c_file  = NULL;
   /*---(complete)------------------------------*/
   DEBUG_DATA   yLOG_sexit   (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                    memory allocation                         ----===*/
/*====================------------------------------------====================*/
static void  o___EXISTANCE_______o () { return; }

char
FUNCS_add               (tFILE *a_file, char a_name [LEN_TITLE], char a_type, int a_line, tFUNC **r_new)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   tFUNC      *x_new       = NULL;
   int         x_tries     =    0;
   int         x_len       =    0;
   /*---(begin)--------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_DATA   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_point   ("a_name"    , a_name);
   --rce;  if (a_name == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_info    ("a_name"    , a_name);
   DEBUG_DATA   yLOG_char    ("a_type"    , a_type);
   --rce;  if (a_type == '\0' || strchr ("!_wsS", a_type) == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_value   ("a_line"    , a_line);
   --rce;  if (a_line <= 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(check return)-------------------*/
   DEBUG_DATA   yLOG_point   ("r_new"     , r_new);
   --rce;  if (r_new != NULL) {
      DEBUG_DATA   yLOG_point   ("*r_new"    , *r_new);
      if (*r_new != NULL) {
         DEBUG_DATA   yLOG_note    ("already set to a particular function");
         DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(defense on duplicate)-----------*/
   rc = FUNCS_in_file_by_name (a_file, a_name, &x_new, NULL, NULL, NULL);
   DEBUG_DATA   yLOG_value   ("by_name"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_DATA   yLOG_note    ("search failed");
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_point   ("dup"       , x_new);
   if (rc < 0 || x_new != NULL) {
      DEBUG_DATA   yLOG_note    ("already exists, exiting");
      if (r_new != NULL)  *r_new = x_new;
      DEBUG_DATA   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(create function)----------------*/
   rc = FUNCS__new     (&x_new);
   DEBUG_DATA   yLOG_point   ("x_new"     , x_new);
   --rce;  if (rc < 0 || x_new == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(create statistics)--------------*/
   rc = ySCORE_stats_new (&(x_new->c_stats));
   DEBUG_DATA   yLOG_point   ("->stats"   , x_new->c_stats);
   --rce;  if (rc < 0 || x_new->c_stats == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(DEPRICATED SOON)----------------*/
   /*> rc = WORK__new      (&(x_new->c_work));                                        <* 
    *> DEBUG_DATA   yLOG_point   ("->work"    , x_new->c_work);                       <* 
    *> --rce;  if (rc < 0 || x_new->c_work == NULL) {                                 <* 
    *>    DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);                              <* 
    *>    return rce;                                                                 <* 
    *> }                                                                              <*/
   /*---(populate)-----------------------*/
   DEBUG_DATA   yLOG_note    ("populate");
   ystrlcpy (x_new->c_name, a_name, LEN_TITLE);
   x_new->c_type   = a_type;
   x_new->c_line   = a_line;
   x_new->c_def    = a_line;
   /*---(into file list)-----------------*/
   rc = FUNCS__hook    (a_file, x_new);
   DEBUG_DATA   yLOG_value   ("hook"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(into btree)---------------------*/
   rc = ySORT_hook (B_FUNCS, x_new, x_new->c_name, &x_new->c_btree);
   DEBUG_DATA   yLOG_value   ("btree"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(update btree)-------------------*/
   rc = ySORT_prepare (B_FUNCS);
   if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(create hint)--------------------*/
   rc = yconv_hint (ySORT_count (B_FUNCS) - 1, "lA", NULL, x_new->c_hint);
   DEBUG_DATA   yLOG_value   ("hint"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_info    ("hint"      , x_new->c_hint);
   /*---(save)---------------------------*/
   if (r_new != NULL)  *r_new = x_new;
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
FUNCS_remove            (tFUNC **b_old)
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(beginning)----------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   DEBUG_DATA   yLOG_point   ("b_old"     , b_old);
   --rce;  if (b_old == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_point   ("*b_old"    , *b_old);
   --rce;  if (*b_old == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_note    ((*b_old)->c_name);
   /*---(purge ylib links)---------------*/
   /*> rc = poly_ylib_purge  (*b_old, '-');                                           <*/
   DEBUG_DATA   yLOG_value   ("purge ylib", rc);
   --rce;  if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(out of linked list)-------------*/
   rc = FUNCS__unhook    (*b_old);
   DEBUG_DATA   yLOG_value   ("unhook"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(btree)--------------------------*/
   rc = ySORT_unhook (&((*b_old)->c_btree));
   DEBUG_DATA   yLOG_value   ("un-btree"  , rc);
   --rce;  if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(free statistics)----------------*/
   rc = ySCORE_stats_free ((&(*b_old)->c_stats));
   DEBUG_DATA   yLOG_point   ("->stats"   , (*b_old)->c_stats);
   --rce;  if (rc < 0 || (*b_old)->c_stats != NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(free main)----------------------*/
   rc = FUNCS__free  (b_old);
   DEBUG_DATA   yLOG_value   ("free"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                        file position                         ----===*/
/*====================------------------------------------====================*/
static void  o___POSITION________o () { return; }

char
FUNCS_enter             (tFUNC *a_func, int a_line)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   /*---(defense)------------------------*/
   --rce;  if (a_func       == NULL)               return rce;
   /*---(self)---------------------------*/
   --rce;  if (a_func->c_beg    >  0)              return rce;
   --rce;  if (a_func->c_end    >  0)              return rce;
   --rce;  if (a_func->c_line   >  a_line)         return rce;
   /*---(sequence)-----------------------*/
   --rce;  if (a_func->c_prev != NULL) {
      if (a_func->c_prev->c_end    <= 0)           return rce;
      if (a_func->c_prev->c_end    >= a_line)      return rce;
   }
   --rce;  if (a_func->c_next != NULL) {
      if (a_func->c_next->c_beg    > 0)            return rce;
      if (a_func->c_next->c_line   <= a_line)      return rce;
   }
   /*---(update)-------------------------*/
   a_func->c_beg     = a_line;
   if (a_func->c_def < a_line)  a_func->c_def = a_line;
   /*---(complete)-----------------------*/
   return 0;
}

char
FUNCS_exit              (tFUNC *c_func, int a_line)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_note    (__FUNCTION__);
   /*---(defense)------------------------*/
   --rce;  if (c_func         == NULL)           return rce;
   /*---(self)---------------------------*/
   --rce;  if (c_func->c_beg    <= 0)            return rce;
   --rce;  if (c_func->c_end    >  0)            return rce;
   --rce;  if (c_func->c_beg    >  a_line)       return rce;
   /*---(sequence)-----------------------*/
   --rce;  if (c_func->c_prev != NULL) {
      if (c_func->c_prev->c_end    <= 0)         return rce;
   }
   --rce;  if (c_func->c_next != NULL) {
      if (c_func->c_next->c_beg    > 0)          return rce;
      if (c_func->c_next->c_line  <= a_line)     return rce;
   }
   /*---(update)-------------------------*/
   c_func->c_end     = a_line;
   /*---(complete)-----------------------*/
   return 0;
}

char
FUNCS_inside            (tFUNC *a_func)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_note    (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_DATA   yLOG_point   ("a_func"    , a_func);
   --rce;  if (a_func       == NULL)   return rce;
   /*---(filter)-------------------------*/
   DEBUG_DATA   yLOG_complex ("beg/end"   , "%3d, %3d", a_func->c_beg, a_func->c_end);
   --rce;  if (a_func->c_beg    <= 0)  return 0;
   --rce;  if (a_func->c_end    >  0)  return 0;
   /*---(complete)-----------------------*/
   return 1;
}



/*====================------------------------------------====================*/
/*===----                           searching                          ----===*/
/*====================------------------------------------====================*/
static void  o___SEARCH__________o () { return; }

static tFUNC *s_found = NULL;

char
FUNCS__by_default       (tFUNC **r_func, char d_func [LEN_RECD], char d_head [LEN_RECD], char d_ylib [LEN_RECD])
{
   if (r_func != NULL)  *r_func = NULL;
   if (d_func != NULL)  strcpy (d_func, "");
   if (d_head != NULL)  strcpy (d_head, "");
   if (d_ylib != NULL)  strcpy (d_ylib, "");
   return 0;
}

char
FUNCS__by_save_back     (char rc, tFUNC *a_func, tFUNC **r_func, char d_func [LEN_RECD], char d_head [LEN_RECD], char d_ylib [LEN_RECD])
{
   if (r_func != NULL)  *r_func = a_func;
   if (d_func != NULL)  ystrlcpy (d_func, FUNCS_entry  (a_func), LEN_RECD);
   if (d_head != NULL)  ystrlcpy (d_head, FUNCS_header (a_func), LEN_RECD);
   if (d_ylib != NULL)  ystrlcpy (d_ylib, ""                   , LEN_RECD);
   return 0;
}

int  FUNCS_count        (void)   { return ySORT_count     (B_FUNCS); }

char
FUNCS_by_name           (uchar a_name [LEN_TITLE], tFUNC **r_func, char d_func [LEN_RECD], char d_head [LEN_RECD], char d_ylib [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rc          =    0;
   tFUNC      *x_func      = NULL;
   /*---(find)---------------------------*/
   FUNCS__by_default   (r_func, d_func, d_head, d_ylib);
   rc = ySORT_by_name   (B_FUNCS, a_name , &x_func, NULL);
   FUNCS__by_save_back (rc, x_func, r_func, d_func, d_head, d_ylib);
   /*---(complete)-----------------------*/
   return rc;
}

char
FUNCS_by_index          (int   a_index           , tFUNC **r_func, char d_func [LEN_RECD], char d_head [LEN_RECD], char d_ylib [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rc          =    0;
   tFUNC      *x_func      = NULL;
   /*---(find)---------------------------*/
   FUNCS__by_default   (r_func, d_func, d_head, d_ylib);
   rc = ySORT_by_index  (B_FUNCS, a_index, &x_func, NULL);
   FUNCS__by_save_back (rc, x_func, r_func, d_func, d_head, d_ylib);
   /*---(complete)-----------------------*/
   return rc;
}
char
FUNCS_by_cursor         (char  a_dir             , tFUNC **r_func, char d_func [LEN_RECD], char d_head [LEN_RECD], char d_ylib [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rc          =    0;
   tFUNC      *x_func      = NULL;
   /*---(find)---------------------------*/
   FUNCS__by_default   (r_func, d_func, d_head, d_ylib);
   rc = ySORT_by_cursor (B_FUNCS, a_dir  , &x_func, NULL);
   FUNCS__by_save_back (rc, x_func, r_func, d_func, d_head, d_ylib);
   /*---(complete)-----------------------*/
   return rc;
}

char
FUNCS_by_tree           (uchar a_name [LEN_TITLE], tFUNC **r_func, char d_func [LEN_RECD], char d_head [LEN_RECD], char d_ylib [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rc          =    0;
   tFUNC      *x_func      = NULL;
   /*---(find)---------------------------*/
   FUNCS__by_default   (r_func, d_func, d_head, d_ylib);
   rc = ySORT_by_tree   (B_FUNCS, a_name , &x_func, NULL);
   FUNCS__by_save_back (rc, x_func, r_func, d_func, d_head, d_ylib);
   /*---(complete)-----------------------*/
   return rc;
}



/*====================------------------------------------====================*/
/*===----                           searching                          ----===*/
/*====================------------------------------------====================*/
static void  o___IN_FILE_________o () { return; }

int
FUNCS_in_file_count     (tFILE *a_file)
{
   char        rce         =  -10;
   if (a_file == NULL)  return rce;
   return a_file->i_ccount;
}

char
FUNCS__in_file          (tFILE *a_file, char a_type, char a_dir, char a_name [LEN_TITLE], int a_index, tFUNC **r_func, char d_func [LEN_RECD], char d_head [LEN_RECD], char d_ylib [LEN_RECD]) 
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   tFILE      *u           = NULL;
   tFUNC      *v           = NULL;
   int         c           =    0;
   char        x_found     =  '-';
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   FUNCS__by_default   (r_func, d_func, d_head, d_ylib);
   /*---(defense)------------------------*/
   DEBUG_PROG   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_PROG   yLOG_info    ("->i_name"  , a_file->i_name);
   DEBUG_PROG   yLOG_point   ("->i_chead" , a_file->i_chead);
   if (a_file->i_chead == NULL) {
      DEBUG_PROG   yLOG_note    ("no functions yet, so no duplicates possible");
      DEBUG_PROG   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   DEBUG_PROG   yLOG_char    ("a_type"    , a_type);
   DEBUG_PROG   yLOG_point   ("a_name"    , a_name);
   --rce;  if (a_type == 'n' && (a_name == NULL || a_name [0] == '\0')) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_PROG   yLOG_value   ("a_index"   , a_index);
   --rce;  if (a_type == 'i' && a_index <  0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(cursor)-------------------------*/
   if (a_type == 'c') {
      DEBUG_PROG   yLOG_note    ("processing cursor version (relative)");
      /*---(reset)-----------------------*/
      DEBUG_PROG   yLOG_point   ("s_found"   , s_found);
      if (s_found != NULL && a_file != s_found->c_file)   s_found = NULL;
      /*---(prepare)---------------------*/
      u = a_file;
      v = s_found;
      /*---(cursor)----------------------*/
      DEBUG_PROG   yLOG_char    ("a_dir"     , a_dir);
      --rce;  switch (a_dir) {
      case YDLST_HEAD  :
         DEBUG_PROG   yLOG_note    ("handle head");
         v = u->i_chead;
         break;
      case YDLST_NEXT  :
         DEBUG_PROG   yLOG_note    ("handle next");
         if (v != NULL)  v = v->c_next;
         break;
      case YDLST_CURR  :
         DEBUG_PROG   yLOG_note    ("handle curr");
         break;
      case YDLST_PREV  :
         DEBUG_PROG   yLOG_note    ("handle prev");
         if (v != NULL)  v = v->c_prev;
         break;
      case YDLST_TAIL  :
         DEBUG_PROG   yLOG_note    ("handle tail");
         v = u->i_ctail;
         break;
      default          :
         DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      /*---(done)------------------------*/
   }
   /*---(name/index)---------------------*/
   else {
      DEBUG_PROG   yLOG_note    ("processing index/name version (looping)");
      /*---(prepare)---------------------*/
      u = a_file;
      v = u->i_chead;
      /*---(walk)------------------------*/
      while (v != NULL) {
         DEBUG_PROG   yLOG_complex ("loop"      , "%2d) %s", c, v->c_name);
         /*---(filter)-------------------*/
         if      (a_type == 'n' && strcmp (v->c_name, a_name) == 0) { x_found = 'y';  break; }
         else if (a_type == 'i' && c == a_index)                    { x_found = 'y';  break; }
         /*---(miss)---------------------*/
         DEBUG_PROG   yLOG_note    ("FOUND");
         ++c;
         v = v->c_next;
         /*---(done)---------------------*/
      }
      if (x_found != 'y') {
         DEBUG_PROG   yLOG_exit    (__FUNCTION__);
         return 0;
      }
   }
   /*---(trouble)------------------------*/
   DEBUG_PROG   yLOG_point   ("v"         , v);
   --rce;  if (v == NULL) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)----------------------*/
   DEBUG_PROG   yLOG_note    ("save back");
   s_found = v;
   FUNCS__by_save_back (0, v, r_func, d_func, d_head, d_ylib);
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 1;
}


char
FUNCS_in_file_by_name   (tFILE *a_file, char a_name [LEN_TITLE], tFUNC **r_func, char d_func [LEN_RECD], char d_head [LEN_RECD], char d_ylib [LEN_RECD])
{
   return FUNCS__in_file (a_file, 'n', '-', a_name, -1, r_func, d_func, d_head, d_ylib);
}

char
FUNCS_in_file_by_index  (tFILE *a_file, int a_index, tFUNC **r_func, char d_func [LEN_RECD], char d_head [LEN_RECD], char d_ylib [LEN_RECD])
{
   return FUNCS__in_file (a_file, 'i', '-', NULL, a_index, r_func, d_func, d_head, d_ylib);
}

char
FUNCS_in_file_by_cursor (tFILE *a_file, char a_dir, tFUNC **r_func, char d_func [LEN_RECD], char d_head [LEN_RECD], char d_ylib [LEN_RECD])
{
   return FUNCS__in_file (a_file, 'c', a_dir, NULL, -1, r_func, d_func, d_head, d_ylib);
}

char
FUNCS_by_file_line      (tFILE *a_file, int a_line, tFUNC **r_func)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   tFUNC      *x_func      = NULL;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_senter  (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_func  != NULL)  *r_func = NULL;
   /*---(defense)------------------------*/
   --rce;  if (r_func  == NULL) {
      DEBUG_PROG   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (a_file  == NULL) {
      DEBUG_PROG   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_PROG   yLOG_sint    (a_line);
   /*---(locate)-------------------------*/
   x_func = a_file->i_chead;
   while (x_func != NULL) {
      DEBUG_PROG   yLOG_snote   (x_func->c_name);
      DEBUG_PROG   yLOG_sint    (x_func->c_beg);
      DEBUG_PROG   yLOG_sint    (x_func->c_end);
      /*---(filter enter)----------------*/
      if (x_func->c_beg    <= 0)         { x_func = x_func->c_next; continue; }
      if (x_func->c_beg    > a_line)     { x_func = x_func->c_next; continue; }
      /*---(filter exit)-----------------*/
      if (x_func->c_end    <= 0)         { x_func = x_func->c_next; continue; }
      if (x_func->c_end    < a_line)     { x_func = x_func->c_next; continue; }
      /*---(return positive)-------------*/
      DEBUG_PROG   yLOG_snote   ("match");
      *r_func = x_func;
      DEBUG_PROG   yLOG_sexit   (__FUNCTION__);
      return 0;
   }
   /*---(complete)-----------------------*/
   --rce;
   DEBUG_PROG   yLOG_snote   ("FAILED");
   DEBUG_PROG   yLOG_sexitr  (__FUNCTION__, rce);
   return rce;
}

char
FUNCS_by_file_locals    (tFILE *a_file, int a_line, tFUNC **r_func)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   tFUNC      *x_func      = NULL;
   tFUNC      *x_save      = NULL;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_senter  (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_func  != NULL)  *r_func = NULL;
   /*---(defense)------------------------*/
   --rce;  if (r_func  == NULL) {
      DEBUG_PROG   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (a_file  == NULL) {
      DEBUG_PROG   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_PROG   yLOG_sint    (a_line);
   /*---(locate)-------------------------*/
   x_func = a_file->i_chead;
   x_save = x_func;
   while (x_func != NULL) {
      DEBUG_PROG   yLOG_snote   (x_func->c_name);
      DEBUG_PROG   yLOG_sint    (x_func->c_line);
      /*---(filter line)-----------------*/
      if (x_func->c_line  <= a_line)     {
         x_save = x_func;
         x_func = x_func->c_next;
         continue;
      }
      /*---(return positive)-------------*/
      DEBUG_PROG   yLOG_snote   ("match");
      break;
   }
   /*---(return)-------------------------*/
   --rce;  if (x_save == NULL) {
      DEBUG_PROG   yLOG_snote   ("FAILED");
      DEBUG_PROG   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)----------------------*/
   *r_func = x_save;
   DEBUG_PROG   yLOG_snote   (x_save->c_name);
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_sexit   (__FUNCTION__);
   return 1;
}

char
FUNCS_by_file_code      (tFILE *a_file, int a_line, tFUNC **r_func)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   tFUNC      *x_func      = NULL;
   tFUNC      *x_save      = NULL;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_senter  (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_func  != NULL)  *r_func = NULL;
   /*---(defense)------------------------*/
   --rce;  if (r_func  == NULL) {
      DEBUG_PROG   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   --rce;  if (a_file  == NULL) {
      DEBUG_PROG   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_PROG   yLOG_sint    (a_line);
   /*---(locate)-------------------------*/
   x_func = a_file->i_chead;
   while (x_func != NULL) {
      DEBUG_PROG   yLOG_snote   (x_func->c_name);
      DEBUG_PROG   yLOG_sint    (x_func->c_line);
      /*---(filter line)-----------------*/
      if (x_func->c_line  <= a_line)     {
         x_save = x_func;
         x_func = x_func->c_next;
         continue;
      }
      /*---(return positive)-------------*/
      DEBUG_PROG   yLOG_snote   ("match");
      break;
   }
   /*---(return)-------------------------*/
   --rce;  if (x_save == NULL) {
      DEBUG_PROG   yLOG_snote   ("FAILED");
      DEBUG_PROG   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(check for closed)---------------*/
   if (x_save->c_end > 0 && x_save->c_end < a_line) {
      DEBUG_PROG   yLOG_snote   ("past c_end");
      DEBUG_PROG   yLOG_sexit   (__FUNCTION__);
      return 0;
   }
   /*---(save-back)----------------------*/
   *r_func = x_save;
   DEBUG_PROG   yLOG_snote   (x_save->c_name);
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_sexit   (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                           searching                          ----===*/
/*====================------------------------------------====================*/
static void  o___IN_PROJECT______o () { return; }

char
FUNCS_in_proj_by_name   (tPROJ *a_proj, char a_name [LEN_TITLE], tFUNC **r_func)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         x_len       =    0;
   tFILE      *x_file      = NULL;
   tFUNC      *x_func      = NULL;
   /*---(defense)------------------------*/
   --rce;  if (a_proj   == NULL)   return rce;
   --rce;  if (a_name   == NULL)   return rce;
   --rce;  if (r_func   == NULL)   return rce;
   x_len = strlen (a_name);
   --rce;  if (x_len    <= 2)      return rce;
   /*---(prepare)------------------------*/
   *r_func = NULL;
   /*---(walk files)---------------------*/
   x_file = a_proj->j_ihead;
   while (x_file != NULL) {
      /*---(walk functions)--------------*/
      x_func = x_file->i_chead;
      while (x_func != NULL) {
         if (strcmp (x_func->c_name, a_name) == 0) {
            *r_func = x_func;
            return 0;
         }
         x_func = x_func->c_next;
      }
      x_file = x_file->i_next;
   }
   /*---(complete)-----------------------*/
   --rce;  return rce;
}

char
FUNCS_in_proj_by_hint   (tPROJ *a_proj, char a_hint [LEN_SHORT], tFUNC **r_func)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         x_len       =    0;
   tFILE      *x_file      = NULL;
   tFUNC      *x_func      = NULL;
   /*---(defense)------------------------*/
   --rce;  if (a_proj   == NULL)   return rce;
   --rce;  if (a_hint   == NULL)   return rce;
   --rce;  if (r_func   == NULL)   return rce;
   x_len = strlen (a_hint);
   --rce;  if (x_len    != 2)      return rce;
   --rce;  if (a_hint [0] < 'a' || a_hint [0] > 'z')   return rce;
   --rce;  if (a_hint [1] < 'A' || a_hint [1] > 'z')   return rce;
   --rce;  if (a_hint [1] > 'Z' && a_hint [1] < 'a')   return rce;
   /*---(prepare)------------------------*/
   *r_func = NULL;
   /*---(walk files)---------------------*/
   x_file = a_proj->j_ihead;
   while (x_file != NULL) {
      /*---(walk functions)--------------*/
      x_func = x_file->i_chead;
      while (x_func != NULL) {
         if (strcmp (x_func->c_hint, a_hint) == 0) {
            *r_func = x_func;
            return 0;
         }
         x_func = x_func->c_next;
      }
      x_file = x_file->i_next;
   }
   /*---(complete)-----------------------*/
   --rce;  return rce;
}



/*====================------------------------------------====================*/
/*===----                        program level                         ----===*/
/*====================------------------------------------====================*/
static void  o___PROGRAM_________o () { return; }

char
FUNCS_init              (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(initialize)---------------------*/
   rc = ySORT_btree (B_FUNCS, "functions");
   DEBUG_PROG   yLOG_value   ("btree"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
FUNCS_purge             (tFILE *a_file, char a_update)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   tFUNC       *x_func     = NULL;
   tFUNC       *x_next     = NULL;
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_DATA   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(walk-through)-------------------*/
   DEBUG_DATA   yLOG_value   ("->count"   , a_file->i_ccount);
   x_func = a_file->i_chead;
   while (x_func != NULL) {
      x_next = x_func->c_next;
      DEBUG_DATA   yLOG_point   ("x_func"    , x_func);
      DEBUG_DATA   yLOG_info    ("->name"    , x_func->c_name);
      rc = FUNCS_remove (&x_func);
      x_func = x_next;
   }
   /*---(check)--------------------------*/
   DEBUG_DATA   yLOG_value   ("->count"   , a_file->i_ccount);
   --rce;  if (a_file->i_ccount > 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(update btrees)------------------*/
   --rce;  if (a_update == 'y') {
      rc = ySORT_prepare (B_FUNCS);
      if (rc < 0) {
         DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
FUNCS_wrap              (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(walk through list)--------------*/
   /*> rc = ySORT_purge (B_FUNCS);                                                <* 
    *> DEBUG_PROG   yLOG_value   ("purge"     , rc);                                  <* 
    *> --rce;  if (rc < 0) {                                                          <* 
    *>    DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);                              <* 
    *>    return rce;                                                                 <* 
    *> }                                                                              <*/
   /*---(complete)-----------------------*/
   DEBUG_PROG   yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                       yjob related                           ----===*/
/*====================------------------------------------====================*/
static void  o___YJOB____________o () { return; }

char
FUNCS__ctags_handler    (tFILE *a_file, char a_name [LEN_TITLE], char a_type, char a_scope, int a_line, char a_fname [LEN_TITLE], char a_detail [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;           /* return code for errors         */
   int         rc          =    0;           /* generic return code            */
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(identify type)------------------*/
   if (strncmp ("o___", a_name, 4) == 0)    a_type = '_';
   DEBUG_INPT   yLOG_char    ("a_type"    , a_type);
   --rce;  if (a_type == 0 || strchr ("!_", a_type) == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(add function)-------------------*/
   rc = FUNCS_add  (a_file, a_name, a_type, a_line, NULL);
   DEBUG_INPT   yLOG_value   ("add"       , rc);
   --rce;  if (rc < 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

char  FUNCS_gather   (tFILE *a_file) { return CTAGS_driver (a_file, 'f', FUNCS__ctags_handler, NULL); }



/*====================------------------------------------====================*/
/*===----                      data exposure                           ----===*/
/*====================------------------------------------====================*/
static void  o___EXPOSURE________o () { return; }

char*
FUNCS_in_file_list      (tFILE *a_file)
{
   tFILE      *u           = NULL;
   tFUNC      *v           = NULL;
   int         c           =    0;
   char        t           [LEN_LABEL] = "";
   /*---(default)------------------------*/
   strcpy (unit_answer, "");
   /*---(defense)------------------------*/
   if (a_file == NULL) return "(null file)";
   /*---(leader)-------------------------*/
   ystrlcat (unit_answer, yconv_pad_direct  (a_file->i_name, 30, '<', '.', '*'), LEN_RECD);
   ystrlcat (unit_answer, "  ", LEN_RECD);
   /*---(prepare)------------------------*/
   u = a_file;
   v = u->i_chead;
   if (v      == NULL) {
      ystrlcat (unit_answer, "(no funcs)", LEN_RECD);
      return unit_answer;
   }
   /*---(count)--------------------------*/
   c = u->i_ccount;
   ystrlcat (unit_answer, yconv_4direct (NULL, (double) c,  3, '>', 'F', '0', '?', '.', 'b', '?'), LEN_RECD);
   c = 0;
   /*---(walk)---------------------------*/
   while (v != NULL) {
      ystrlcat (unit_answer, "  ", LEN_RECD);
      ystrlcat (unit_answer, v->c_name, LEN_RECD);
      v = v->c_next;
      ++c;
   }
   /*---(trailer)------------------------*/
   if (c > 0) {
      ystrlcat (unit_answer, "  [", LEN_RECD);
      ystrlcat (unit_answer, yconv_4direct (NULL, (double) c,  3, '>', 'F', '0', '?', '.', 'b', '?'), LEN_RECD);
      ystrlcat (unit_answer, "]  Ï", LEN_RECD);
   }
   /*---(complete)-----------------------*/
   return unit_answer;
}

char*
FUNCS_entry             (tFUNC *a_func)
{
   /*---(locals)-----------+-----+-----+-*/
   tFUNC      *u           = NULL;
   tGRAPH     *v           = NULL;
   /*---(require)------------------------*/
   int         x_rcount    =    0;
   int         x_rfore     =    0;
   int         x_rback     =    0;
   char        x_rhead     [LEN_DESC]  = "(null)";
   char        x_rtail     [LEN_DESC]  = "(null)";
   /*---(provide)------------------------*/
   int         x_pcount    =    0;
   int         x_pfore     =    0;
   int         x_pback     =    0;
   char        x_phead     [LEN_DESC]  = "(null)";
   char        x_ptail     [LEN_DESC]  = "(null)";
   /*---(null)---------------------------*/
   if (a_func == NULL) {
      DATA__unit_format (
            /* master  */  "(n/a)", '-', "·", "·",
            /* objects */  -2, -2, -2, -2,
            /* lines   */  -2, -2, -2, -2, -2, -2, -2,
            /* contain */  -2, -2, -2, "·", "·",
            /* lines   */  -2, -2, -2, -2, -2,
            /* require */  -2, -2, -2, "·", "·",
            /* provide */  -2, -2, -2, "·", "·");
      return unit_answer;
   }
   /*---(function)-----------------------*/
   u = a_func;
   /*---(save provides)------------------*/
   x_rcount = u->c_npro;
   if (u->c_phead != NULL) {
      ystrlcpy (x_rhead, u->c_phead->w_provide->c_name, LEN_TITLE);
      ystrlcpy (x_rtail, u->c_ptail->w_provide->c_name, LEN_TITLE);
      v = u->c_phead;  while (v != NULL) { ++x_rfore; v = v->w_pnext; }
      v = u->c_ptail;  while (v != NULL) { ++x_rback; v = v->w_pprev; }
   }
   /*---(save requires)------------------*/
   x_pcount = u->c_nreq;
   if (u->c_rhead != NULL) {
      ystrlcpy (x_phead, u->c_rhead->w_require->c_name, LEN_TITLE);
      ystrlcpy (x_ptail, u->c_rtail->w_require->c_name, LEN_TITLE);
      v = u->c_rhead;  while (v != NULL) { ++x_pfore; v = v->w_rnext; }
      v = u->c_rtail;  while (v != NULL) { ++x_pback; v = v->w_rprev; }
   }
   /*---(display)------------------------*/
   DATA__unit_format (
         /* master  */  u->c_file->i_proj->j_name, u->c_file->i_type, u->c_file->i_name, u->c_name, 
         /* objects */  -1, -1, -1, -1,
         /* lines   */  u->c_nlines, u->c_nempty, u->c_ndocs , u->c_ndebug, u->c_ncode , u->c_nslocl, u->c_ndata ,
         /* contain */  -2, -2, -2, "·", "·",
         /* lines   */  u->c_proto, u->c_line, u->c_beg, u->c_def, u->c_end,
         /* require */  x_rcount, x_rfore, x_rback, x_rhead, x_rtail,
         /* provide */  x_pcount, x_pfore, x_pback, x_phead, x_ptail);
   /*---(complete)-----------------------*/
   return unit_answer;
}

char*
FUNCS_header            (tFUNC *a_func)
{
   tFUNC      *u           = NULL;
   if (a_func == NULL) {
      DATA__unit_prefix ("(n/a)", '-', "´", "´");
      ystrlcat (unit_answer, yconv_pad_direct  ("´", 144, '<', '.', '*'), LEN_RECD);
      ystrlcat (unit_answer, "  Ï", LEN_RECD);
      return unit_answer;
   }
   u = a_func;
   DATA__unit_prefix (u->c_file->i_proj->j_name, u->c_file->i_type, u->c_file->i_name, u->c_name);
   ystrlcpy (u->c_score, YSCORE_poly (u), LEN_FULL);
   ystrlcat (unit_answer, u->c_score, LEN_RECD);
   ystrlcat (unit_answer, "  Ï", LEN_RECD);
   return unit_answer;
}



/*====================------------------------------------====================*/
/*===----                       reporting support                      ----===*/
/*====================------------------------------------====================*/
static void  o___REPORTING_______o () { return; }

static char  *s_owner     = "---project----- § ---file------------- § line";
static char  *s_ends      = "-beg § -end";
static char  *s_all       = "prj § fil § fnc";
static char  *s_count     = "fnc";

char*
FUNCS__prefix           (tFUNC *a_func, char a_spec, int a, int b, int c)
{
   /*---(locals)-------------------------*/
   char        t           [LEN_RECD]  = "";
   char        s           [LEN_RECD]  = "";
   char        x_type      = '-';
   /*---(prepare)------------------------*/
   ystrlcpy (s_print, "", LEN_RECD);
   if (a_func == NULL)  x_type = 'h';
   if (a_spec == '\0')  return s_print;
   /*---(owner style)--------------------*/
   if (strchr ("AHOo", a_spec) != NULL) {
      switch (x_type) {
      case '-' :
         sprintf (t, "%-15.15s § %-20.20s § %4d § ", a_func->c_file->i_proj->j_name, a_func->c_file->i_name, a_func->c_line);
         break;
      case 'h' :
         sprintf (t, "%s § ", s_owner);
         break;
      }
      ystrlcat (s_print, t, LEN_RECD);
   }
   /*---(ends style)---------------------*/
   if (strchr ("AO", a_spec) != NULL) {
      switch (x_type) {
      case '-' :
         sprintf (t, "%4d § %4d § ", a_func->c_beg, a_func->c_end);
         break;
      case 'h' :
         sprintf (t, "%s § ", s_ends);
         break;
      }
      ystrlcat (s_print, t, LEN_RECD);
   }
   /*---(full counts)--------------------*/
   if (a_spec == 'N') {
      switch (x_type) {
      case '-' :
         sprintf (t, "%-3d § %-3d § %-3d § ", a + 1, b + 1, c + 1);
         break;
      case 'h' :
         sprintf (t, "%s § ", s_all);
         break;
      }
      ystrlcat (s_print, t, LEN_RECD);
   }
   /*---(function count)-----------------*/
   else if (a_spec == 'n') {
      switch (x_type) {
      case '-' :
         sprintf (t, "%-3d § ", c + 1);
         break;
      case 'h' :
         sprintf (t, "%s § ", s_count);
         break;
      }
      ystrlcat (s_print, t, LEN_RECD);
   }
   /*---(normal hint)--------------------*/
   if (strchr ("AHh", a_spec) != NULL) {
      switch (x_type) {
      case '-' :
         sprintf (t, "%-2.2s § ", a_func->c_hint);
         break;
      case 'h' :
         sprintf (t, "-- § ");
         break;
      }
      ystrlcat (s_print, t, LEN_RECD);
   }
   /*---(tag style)----------------------*/
   if (strchr ("t"  , a_spec) != NULL) {
      switch (x_type) {
      case '-' :
         /*> if (a_func->STATS_SINGLE == 'y') {                                                            <* 
          *>    if (strncmp (a_func->c_name, "o___", 4) == 0)   sprintf (t, "%-2.2s ·", a_func->c_hint);   <* 
          *>    else                                          sprintf (t, "%-2.2s á", a_func->c_hint);     <* 
          *> }                                                                                             <*/
         /*> else  sprintf (t, "%-2.2s  ", a_func->c_hint);                           <*/
         break;
      case 'h' :
         sprintf (t, "func");
         break;
      }
      ystrlcat (s_print, t, LEN_RECD);
   }
   /*---(complete)-----------------------*/
   return s_print;
}

static char  *s_name      = "---name------------------";
static char  *s_stats     = "files § funcs";
static char  *s_short     = "ylibs § --lines § --empty § ---docs § --debug § ---code § --slocl";

char*
FUNCS__core             (tFUNC *a_func, char a_spec, int c)
{
   /*---(locals)-------------------------*/
   char        t           [LEN_RECD]  = "";
   char        s           [LEN_RECD]  = "";
   char        x_type      = '-';
   /*---(prepare)------------------------*/
   if (a_func == NULL)  x_type = 'h';
   if (a_spec == '\0')  return s_print;
   /*---(tag entry)----------------------*/
   if (a_spec == 't') {
      switch (x_type) {
      case '-' :
         sprintf (t, "%-25.25s § ", a_func->c_name);
         break;
      case 'h' : 
         sprintf (t, "tion (%2d)                 § ", c);
         break;
      }
      ystrlcat (s_print, t, LEN_RECD);
   }
   /*---(normal name)--------------------*/
   if (strchr ("Ssn" , a_spec) != NULL) {
      switch (x_type) {
      case '-' :
         sprintf (t, "%-25.25s § ", a_func->c_name);
         break;
      case 'h' :  
         sprintf (t, "%s § "      , s_name);
         break;
      }
      ystrlcat (s_print, t, LEN_RECD);
   }
   /*---(standard stats)-----------------*/
   if (strchr ("S"   , a_spec) != NULL) {
      switch (x_type) {
      case '-' :
         sprintf (t, "    - §     - § ");
         break;
      case 'h' :
         sprintf (t, "%-s § "   , s_stats);
         break;
      }
      ystrlcat (s_print, t, LEN_RECD);
   }
   /*---(short stats)--------------------*/
   if (strchr ("Ss"  , a_spec) != NULL) {
      switch (x_type) {
      case '-' :
         sprintf (t, "%7d § %7d § %7d § %7d § %7d § %7d § ",
               a_func->c_nlines, a_func->c_nempty, a_func->c_ndocs ,
               a_func->c_ndebug, a_func->c_ncode , a_func->c_nslocl);
         break;
      case 'h' :
         sprintf (t, "%-s § "   , s_short);
         break;
      }
      ystrlcat (s_print, t, LEN_RECD);
   }
   /*---(complete)-----------------------*/
   return s_print;
}

/*---(details)------------------------*/
static char  *s_database  = "-  å-----------------------complexity------------------------æ å------------------integration-------------------æ å---------------watch-points----------------æ";
static char  *s_comment   = "å------------complexity-----------æ å--------integration--------æ å-----watch-points------æ";
static char  *s_file      = "line § ---file-name----------------------------";
static char  *s_purpose   = "---purpose------------------------------";

char*
FUNCS__suffix           (tFUNC *a_func, char a_spec)
{
   /*---(locals)-------------------------*/
   char        t           [LEN_RECD]  = "";
   char        x_type      = '-';
   /*---(prepare)------------------------*/
   if (a_func == NULL)  x_type = 'h';
   if (a_spec == '\0')  return s_print;
   /*---(database view)------------------*/
   if (strchr ("dt"  , a_spec) != NULL) {
      switch (x_type) {
      case '-' :
         /*> sprintf (t, "%-s § "   , poly_cats_database (a_func));                   <*/
         break;
      case 'h' :
         sprintf (t, "%-s § "   , s_database);
         break;
      }
      ystrlcat (s_print, t, LEN_RECD);
   }
   /*---(compressed view)----------------*/
   if (strchr ("ct"  , a_spec) != NULL) {
      switch (x_type) {
      case '-' :
         /*> sprintf (t, "%-s § "   , poly_cats_comment  (a_func));                   <*/
         break;
      case 'h' :
         sprintf (t, "%-s § "   , s_comment);
         break;
      }
      ystrlcat (s_print, t, LEN_RECD);
   }
   /*---(file view)----------------------*/
   if (strchr ("ft"  , a_spec) != NULL) {
      switch (x_type) {
      case '-' :
         sprintf (t, "%4d § %-40.40s § "   , a_func->c_line, a_func->c_file->i_name);
         break;
      case 'h' :
         sprintf (t, "%-s § "   , s_file);
         break;
      }
      ystrlcat (s_print, t, LEN_RECD);
   }
   /*---(purpose view)-------------------*/
   if (strchr ("pt"  , a_spec) != NULL) {
      switch (x_type) {
      case '-' :
         sprintf (t, "%-40.40s § %-10.10s § %-20.20s § %-20.20s §" , a_func->c_purpose, a_func->c_anatomy, a_func->c_rlong, a_func->c_match);
         break;
      case 'h' :
         sprintf (t, "%-s § %-s § %-s § %-s §"                     , s_purpose, "-anatomy--", "--full-return-type--", "---match-string-----");
         break;
      }
      ystrlcat (s_print, t, LEN_RECD);
   }
   /*---(complete)-----------------------*/
   return s_print;
}

char*
FUNCS_line              (tFUNC *a_func, char a_style, int a, int b, int c, char a_print)
{
   /*  n  name    , just the name
    *  s  stats   , short count, name, plus statistics
    *  a  all     , long count, name, plus statistics
    *  d  database, stats as shown in database format
    *  c  comment , stats as shown in function comment
    *  f  file    , name, file, and line
    *  p  purpse  , name and purpose
    */
   /*---(locals)-------------------------*/
   /*> char        t           [LEN_RECD]  = "";                                                                                                                        <* 
    *> char        s           [LEN_RECD]  = "";                                                                                                                        <* 
    *> char  *x_all       = "prj § fil § fnc";                                                                                                                          <* 
    *> char  *x_count     = "fnc";                                                                                                                                      <* 
    *> char  *x_name      = "---name------------------";                                                                                                                <* 
    *> char  *x_stats     = "files § funcs § ylibs § --lines § --empty § ---docs § --debug § ---code § --slocl";                                                        <* 
    *> char  *x_database  = "-  [------------complexity------------] [------------------integration------------------] [-----------------watch-points---------------]";   <* 
    *> char  *x_comment   = "[----complexity-----] [-------integration--------] [------watchpoints-------]";                                                             <*/
   switch (a_style) {
   case POLY_RPTG_HTAGS :
      FUNCS__prefix      (a_func, 't', a, b, c);
      FUNCS__core        (a_func, 't', c);
      FUNCS__suffix      (a_func, 't');
      break;
   case POLY_RPTG_DUMP  :
      FUNCS__prefix      (a_func, 'A', a, b, c);
      FUNCS__core        (a_func, 'S', c);
      FUNCS__suffix      (a_func, 't');
   }
   /*---(index)--------------------------*/
   /*> if (strchr ("aA", a_style) != NULL) {                                                <* 
    *>    switch (x_type) {                                                                 <* 
    *>    case '-' :   sprintf (t, "%-3d § %-3d § %-3d § ", a + 1, b + 1, c + 1);  break;   <* 
    *>    case 'h' :   sprintf (t, "%s § ", x_all);                        break;           <* 
    *>    }                                                                                 <* 
    *>    ystrlcat (s_print, t, LEN_RECD);                                                   <* 
    *> }                                                                                    <*/
   /*> if (strchr ("sL", a_style) != NULL) {                                          <* 
    *>    switch (x_type) {                                                           <* 
    *>    case '-' :   sprintf (t, "%-3d § ", c + 1);  break;                         <* 
    *>    case 'h' :   sprintf (t, "%s § ", x_count);              break;             <* 
    *>    }                                                                           <* 
    *>    ystrlcat (s_print, t, LEN_RECD);                                             <* 
    *> }                                                                              <*/
   /*---(name)---------------------------*/
   /*> if (strchr ("tT" , a_style) != NULL) {                                         <* 
    *>    switch (x_type) {                                                           <* 
    *>    case '-' :   sprintf (t, "%2s  %-25.25s § ",                                <* 
    *>                       a_func->c_hint, a_func->name);                             <* 
    *>                 break;                                                         <* 
    *>    case 'h' :   sprintf (t, "function (%2d)                 § ", c);           <* 
    *>                 break;                                                         <* 
    *>    }                                                                           <* 
    *> } else {                                                                       <* 
    *>    switch (x_type) {                                                           <* 
    *>    case '-' :   sprintf (t, "%-25.25s § ", a_func->name);      break;          <* 
    *>    case 'h' :   sprintf (t, "%s § "      , x_name);            break;          <* 
    *>    }                                                                           <* 
    *> }                                                                              <* 
    *> ystrlcat (s_print, t, LEN_RECD);                                                <*/
   /*---(statistics)---------------------*/
   /*> if (strchr ("sLaA", a_style) != NULL) {                                             <* 
    *>    switch (x_type) {                                                                <* 
    *>    case '-' : sprintf (t, "    - §     - § %7d § %7d § %7d § %7d § %7d § %7d § ",   <* 
    *>                     a_func->COUNT_LINES, a_func->COUNT_EMPTY,                       <* 
    *>                     a_func->COUNT_DOCS , a_func->COUNT_DEBUG,                       <* 
    *>                     a_func->COUNT_CODE , a_func->COUNT_SLOCL);                      <* 
    *>               break;                                                                <* 
    *>    case 'h' : sprintf (t, "%-s § "   , x_stats);            break;                  <* 
    *>    }                                                                                <* 
    *>    ystrlcat (s_print, t, LEN_RECD);                                                  <* 
    *> }                                                                                   <*/
   /*---(database view)------------------*/
   /*> if (strchr ("LAdT", a_style) != NULL) {                                        <* 
    *>    switch (x_type) {                                                           <* 
    *>    case '-' : sprintf (t, "%-s § "   , poly_cats_database (a_func)); break;    <* 
    *>    case 'h' : sprintf (t, "%-s § "   , x_database);         break;             <* 
    *>    }                                                                           <* 
    *>    ystrlcat (s_print, t, LEN_RECD);                                             <* 
    *> }                                                                              <*/
   /*---(compressed view)----------------*/
   /*> if (strchr ("LAcT", a_style) != NULL) {                                        <* 
    *>    switch (x_type) {                                                           <* 
    *>    case '-' : sprintf (t, "%-s § "   , poly_cats_comment  (a_func)); break;    <* 
    *>    case 'h' : sprintf (t, "%-s § "   , x_comment);          break;             <* 
    *>    }                                                                           <* 
    *>    ystrlcat (s_print, t, LEN_RECD);                                             <* 
    *> }                                                                              <*/
   /*---(file view)----------------------*/
   /*> if (strchr ("LAfT", a_style) != NULL) {                                        <* 
    *>    switch (x_type) {                                                           <* 
    *>    case '-' : sprintf (t, "%4d § %-40.40s § "   ,                              <* 
    *>                     a_func->c_line, a_func->file->i_name);                         <* 
    *>               break;                                                           <* 
    *>    case 'h' : sprintf (t, "%-s § "   , s_file);             break;             <* 
    *>    }                                                                           <* 
    *>    ystrlcat (s_print, t, LEN_RECD);                                             <* 
    *> }                                                                              <*/
   /*---(purpose view)-------------------*/
   /*> if (strchr ("LApT", a_style) != NULL) {                                        <* 
    *>    switch (x_type) {                                                           <* 
    *>    case '-' : sprintf (t, "%-40.40s § "   , a_func->c_purpose); break;           <* 
    *>    case 'h' : sprintf (t, "%-s § "   , s_purpose);            break;           <* 
    *>    }                                                                           <* 
    *>    ystrlcat (s_print, t, LEN_RECD);                                             <* 
    *> }                                                                              <*/
   /*---(newline)------------------------*/
   if (a_print == 'y')  printf ("%s\n", s_print);
   /*---(complete)-----------------------*/
   return s_print;
}



/*====================------------------------------------====================*/
/*===----                         unit testing                         ----===*/
/*====================------------------------------------====================*/
static void  o___UNITTEST________o () { return; }

char*        /*-> tbd --------------------------------[ light  [us.JC0.271.X1]*/ /*-[01.0000.00#.!]-*/ /*-[--.---.---.--]-*/
FUNCS__unit             (char *a_question, int i)
{
   /*---(locals)-----------+-----------+-*/
   char        t           [LEN_RECD]  = "[]";
   char        r           [LEN_HUND]  = "  -";
   char        s           [LEN_HUND]  = "  -";
   char        q           [LEN_HUND]  = "  -";
   tFUNC      *u           = NULL;
   /*---(defense)------------------------*/
   snprintf (unit_answer, LEN_RECD, "FUNC unit        : function number unknown");
   /*---(simple)-------------------------*/
   if  (strcmp (a_question, "count"     )     == 0) {
      snprintf (unit_answer, LEN_RECD, "FUNC count       : %3d", FUNCS_count     ());
      return unit_answer;
   }
   else if (strcmp (a_question, "print"     )     == 0) {
      snprintf (unit_answer, LEN_RECD, "FUNC print       : %4d[%-.400s]", strlen (s_print), s_print);;
      return unit_answer;
   }
   else if (strcmp (a_question, "hint"      )     == 0) {
      snprintf (unit_answer, LEN_RECD, "FUNC hint        : %s", my.g_hint);
      return unit_answer;
   }
   if (strncmp (unit_answer, "FUNC unit        :", 18) != 0)  return unit_answer;
   /*---(defense)------------------------*/
   snprintf (unit_answer, LEN_RECD, "FUNC unit        : question unknown");
   /*---(complex)------------------------*/
   if (strcmp (a_question, "head"      )     == 0) {
      FUNCS_by_index     (i, &u, NULL, NULL, NULL);
      if (u != NULL) {
         sprintf  (t, "[%.20s]", u->c_name);
         sprintf  (r, "[%.40s]", u->c_purpose);
         snprintf (unit_answer, LEN_RECD, "FUNC head   (%2d) : %-22.22s %2d%-42.42s  %c", i, t, strlen (u->c_purpose), r, u->c_ready);
      }  else
         snprintf (unit_answer, LEN_RECD, "FUNC head   (%2d) : []                     []         0[]                                          -", i);
   }
   else if (strcmp (a_question, "entry"     )     == 0) {
      /*> FUNCS_by_index     (i, &u, NULL, NULL, NULL);                                                                                                                              <* 
       *> if (u != NULL) {                                                                                                                                                           <* 
       *>    sprintf  (t, "[%.20s]", u->c_name);                                                                                                                                     <* 
       *>    if (u->c_work != NULL)  snprintf (unit_answer, LEN_RECD, "FUNC entry  (%2d) : %-22.22s %3d  %c  work   %3d  %3d", i, t, u->c_line, u->c_type, u->c_beg, u->WORK_END);   <* 
       *>    else                    snprintf (unit_answer, LEN_RECD, "FUNC entry  (%2d) : %-22.22s %3d  %c  non      -    -", i, t, u->c_line, u->c_type);                          <* 
       *> } else                     snprintf (unit_answer, LEN_RECD, "FUNC entry  (%2d) : %-22.22s   -  -  -        -    -", i, t);                                                 <*/
   }
   else if (strcmp (a_question, "stats"     )     == 0) {
      /*> FUNCS_by_index     (i, &u, NULL, NULL, NULL);                                                                                                                                                                                   <* 
       *> if (u != NULL) {                                                                                                                                                                                                                <* 
       *>    sprintf  (t, "[%.20s]", u->c_name);                                                                                                                                                                                          <* 
       *>    if (u->c_work != NULL) {                                                                                                                                                                                                     <* 
       *>       if (u->WORK_BEG    >= 0)  sprintf  (r, "%3d",     u->WORK_BEG);                                                                                                                                                           <* 
       *>       if (u->WORK_END    >= 0)  sprintf  (s, "%3d",     u->WORK_END);                                                                                                                                                           <* 
       *>       if (u->WORK_LVARS  >  0)  sprintf  (q, "%3d",     u->WORK_LVARS );                                                                                                                                                        <* 
       *>    }                                                                                                                                                                                                                            <* 
       *>    snprintf (unit_answer, LEN_RECD, "FUNC stats  (%2d) : %-22.22s     ·   ·   %3d %3d %3d %3d %3d %3d   %3d %s %s %s", i, t, u->c_nlines, u->c_nempty, u->c_ndocs, u->c_ndebug, u->c_ncode, u->c_nslocl, u->c_line, r, s, q);   <* 
       *> }  else                                                                                                                                                                                                                         <* 
       *>    snprintf (unit_answer, LEN_RECD, "FUNC stats  (%2d) : %-22.22s     ·   ·   -     -   -   -   -   -   -     -   -   -   -", i, t);                                                                                            <*/
   }
   else if (strcmp (a_question, "units"     )     == 0) {
      /*> FUNCS_by_index     (i, &u, NULL, NULL, NULL);                                                            <* 
       *> if (u != NULL) {                                                                                         <* 
       *>    sprintf  (t, "[%.20s]", u->c_name);                                                                   <* 
       *>    if (u->c_work != NULL) {                                                                              <* 
       *>       if (u->WORK_TUNIT  >  0)  sprintf  (r, "%3d",     u->WORK_TUNIT);                                  <* 
       *>       if (u->WORK_SUNIT  >  0)  sprintf  (s, "%3d",     u->WORK_SUNIT);                                  <* 
       *>       if (u->WORK_NUNIT  >  0)  sprintf  (q, "%3d",     u->WORK_NUNIT );                                 <* 
       *>    }                                                                                                     <* 
       *> }                                                                                                        <* 
       *> snprintf (unit_answer, LEN_RECD, "FUNC units  (%2d) : %-22.22s       %su   %ss   %sn", i, t, r, s, q);   <*/
   }
   /*---(complete)-----------------------*/
   return unit_answer;
}

