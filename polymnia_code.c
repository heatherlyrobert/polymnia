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



static FILE *s_file = NULL;           /* source file */
static char  s_name [LEN_RECD] = "";  /* source file name */



/*====================------------------------------------====================*/
/*===----                       source file processing                 ----===*/
/*====================------------------------------------====================*/
static void  o___HANDLER_________o () { return; }

char
CODE__function_header   (tFUNC *a_func, char *a_recd, char *a_prev)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char       *p           = NULL;
   int        x_len        =    0;
   char       x_single     =  '-';
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_DATA   yLOG_point   ("a_func"    , a_func);
   --rce;  if (a_func == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_point   ("a_recd"    , a_recd);
   --rce;  if (a_recd == NULL) {
      a_func->c_ready = 'e';
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(return)-------------------------*/
   rc = LINE_function    (a_func, a_prev, a_recd, a_func->c_name, &x_single, NULL, NULL, NULL);
   --rce;  if (rc < 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(purpose)------------------------*/
   --rce;  if (x_single != 'y') {
      p  = strstr (a_prev, "/*");
      if (p != NULL) {
         x_len = p - a_prev;
         rc = LINE_purpose      (a_func, a_prev + x_len, NULL, a_func->c_purpose, &(a_func->c_ready));
         if (rc < 0) {
            DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
            return rce;
         }
      }
   } else {
      rc = LINE_purpose      (a_func, "", NULL, a_func->c_purpose, &(a_func->c_ready));
   }
   /*---(parameters)---------------------*/
   rc = LINE_params      (a_func, a_recd, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL);
   --rce;  if (rc < 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 0;
}



/*====================------------------------------------====================*/
/*===----                        helpers                               ----===*/
/*====================------------------------------------====================*/
static void  o___HELPERS_________o () { return; }

char
CODE_next_func          (tFILE *a_file, tFUNC **b_func)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_senter  (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_DATA   yLOG_spoint  (a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_DATA   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_spoint  (b_func);
   --rce;  if (b_func == NULL) {
      DEBUG_DATA   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_spoint  (*b_func);
   /*---(first time)---------------------*/
   --rce;  if (*b_func == NULL) {
      DEBUG_DATA   yLOG_snote   ("first");
      *b_func = a_file->i_chead;
   }
   /*---(next time)----------------------*/
   else { 
      DEBUG_DATA   yLOG_snote   ("next");
      *b_func = (*b_func)->c_next;
   }
   /*---(trouble)-------------------------------*/
   DEBUG_DATA   yLOG_spoint  (*b_func);
   --rce;  if (*b_func == NULL) {
      DEBUG_DATA   yLOG_snote   ("first/next is null");
      DEBUG_DATA   yLOG_sexitr  (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)------------------------------*/
   DEBUG_DATA   yLOG_sexit   (__FUNCTION__);
   return 1;
}

char
CODE__before            (tFILE *a_file, int a_line, tFUNC **b_func, char *a_curr, char *a_prev)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_full      [LEN_RECD]  = "";
   uchar       x_single    =  '-';
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("->i_name"  , a_file->i_name);
   DEBUG_INPT   yLOG_point   ("b_func"    , b_func);
   --rce;  if (b_func == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_point   ("*b_func"   , *b_func);
   /*---(check function)--------------*/
   rc = FUNCS_by_file_code (a_file, a_line, b_func);
   DEBUG_INPT   yLOG_value   ("find func" , rc);
   /*> if (*b_func == NULL) {                                                         <* 
    *>    rc = CODE_next_func     (a_file, b_func);                                   <* 
    *> }                                                                              <* 
    *> /+---(advance as needed)-----------+/                                          <* 
    *> if (*b_func != NULL && (*b_func)->c_end > 0) {                                 <* 
    *>    rc = CODE_next_func     (a_file, b_func);                                   <* 
    *> }                                                                              <*/
   DEBUG_INPT   yLOG_point   ("*b_func"   , *b_func);
   /*---(found header)----------------*/
   if (*b_func != NULL) {
      DEBUG_INPT   yLOG_value   ("line"      , (*b_func)->c_line);
      if (a_line == (*b_func)->c_line) {
         DEBUG_INPT   yLOG_note    ("FUNCTION HEADER FOUND");
         ystrlcpy   (x_full, a_curr   , LEN_RECD);
         ystrltrim  (x_full, ySTR_BOTH, LEN_RECD);
         DEBUG_INPT   yLOG_info    ("x_full"    , x_full);
         CODE__function_header (*b_func, x_full, a_prev);
      }
   }
   /*---(check single line)-----------*/
   if (*b_func != NULL) {
      x_single = ySCORE_stats_value (my.s_yscore, (*b_func)->c_stats, "SINGLE"  );
      if (x_single == 'y') {
         DEBUG_DATA   yLOG_note    ("single liner entry");
         FUNCS_enter     (*b_func, a_line);  /* exit comes in CODE__after()  */
      }
   }
   /*---(check end of function)-------*/
   if (*b_func != NULL && (*b_func)->c_end <=  0) {
      if (a_curr [0] == '}') {
         DEBUG_INPT   yLOG_note    ("multi-line end brace");
         rc = FUNCS_exit     (*b_func, a_line);
         DEBUG_INPT   yLOG_value   ("exit"      , rc);
         *b_func == NULL;
         /*> poly_vars_summary (a_func, '-');                                         <*/
         /*> --(a_func->c_nlines);                                                    <*/
         /*> --(a_func->c_ncode);                                                     <*/
      }
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
CODE__current           (tFILE *a_file, int a_line, tFUNC *a_func, char a_curr [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        rc_final    =    0;
   char        x_full      [LEN_RECD]  = "";
   char        x_recd      [LEN_RECD]  = "";
   tPROJ      *x_proj      = NULL;
   tFUNC      *x_func      = NULL;
   char        x_inside    =  '-';
   uchar       x_single    =  '-';
   char        x_label     [LEN_TERSE] = "";
   char        x_note      [LEN_TERSE] = "";
   char        X_DMACRO    =  '-';
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("->i_name"  , a_file->i_name);
   x_proj = a_file->i_proj;
   DEBUG_INPT   yLOG_point   ("x_proj"    , x_proj);
   DEBUG_INPT   yLOG_info    ("->j_name"  , x_proj->j_name);
   DEBUG_INPT   yLOG_value   ("a_line"    , a_line);
   DEBUG_INPT   yLOG_point   ("a_curr"    , a_curr);
   --rce;  if (a_curr == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("a_curr"    , a_curr);
   /*---(prepare)---------------------*/
   ystrlcpy   (x_full, a_curr   , LEN_RECD);
   ystrltrim  (x_full, ySTR_BOTH, LEN_RECD);
   DEBUG_INPT   yLOG_info    ("x_full"    , x_full);
   ystrlcpy   (x_recd, a_curr   , LEN_RECD);
   ystrlunall (x_recd, LEN_RECD);
   DEBUG_INPT   yLOG_info    ("x_recd"    , x_recd);
   /*---(display)---------------------*/
   if (a_func == NULL) {
      DEBUG_INPT   yLOG_info    ("NEAR func" , "no function(s) in file");
   } else {
      x_single = ySCORE_stats_value (my.s_yscore, a_func->c_stats, "SINGLE"  );
      if (x_single == 0)  x_single = '-';
      x_inside = FUNCS_inside     (a_func);
      DEBUG_INPT   yLOG_complex ("NEAR func" , "%4d] %-20.20s %4d %c %4d %4d -- %4d %4d", a_line, a_func->c_name, a_func->c_line, x_single, a_func->c_beg, a_func->c_end, a_func->c_beg, a_func->c_end);
      DEBUG_INPT   yLOG_value   ("x_inside"  , x_inside);
      if (x_inside == 0) {
         DEBUG_INPT   yLOG_note    ("outside all functions, but including headers and { } outside braces");
         x_func = NULL;
      } else {
         DEBUG_INPT   yLOG_note    ("inside function code, but not outside braces");
         x_func = a_func;
         X_DMACRO = ySCORE_stats_value (my.s_yscore, a_func->c_stats, "DMACRO"  );
         DEBUG_INPT   yLOG_char    ("DMACRO"    , X_DMACRO);
      }
   }
   /*---(outside)---------------------*/
   if (rc == 0)  rc = LINE_count_all      (a_file, x_func        , x_inside, NULL, NULL, NULL, NULL);
   if (rc == 0)  { strcpy (x_label, "empty");  rc = LINE_count_empty    (a_file, x_func, x_full, x_inside, NULL, NULL, NULL, NULL); }
   if (rc == 0)  { strcpy (x_label, "docs" );  rc = LINE_count_docs     (a_file, x_func, x_full, x_inside, NULL, NULL, NULL, NULL, NULL, x_note); }
   if (rc == 0)  { strcpy (x_label, "debug");  rc = LINE_count_debug    (a_file, x_func, x_full, x_inside, NULL, NULL, NULL, NULL, x_note, NULL, NULL, NULL, NULL, NULL); }
   if (rc == 0)  { strcpy (x_label, "debug");  rc = LINE_count_unguard  (a_file, x_func, x_full, x_inside, NULL, NULL, NULL, NULL, x_note, NULL, NULL); }
   if (rc == 0)  { strcpy (x_label, "code" );  
      rc_final = 1;
      rc = LINE_count_code     (a_file, x_func        , x_inside, NULL, &(x_proj->j_ncode ), &(a_file->i_ncode ), NULL);
      DEBUG_INPT   yLOG_value   ("code"      , rc);
      rc = LINE_count_slocl    (a_file, x_func, x_full, x_inside, &(my.g_nslocl), &(x_proj->j_nslocl), &(a_file->i_nslocl), NULL, x_note);
      DEBUG_INPT   yLOG_value   ("slocl"     , rc);
      if (x_inside == 1) {
         rc_final = 2;
         rc = LINE_exit        (x_func, a_curr, 1, NULL, NULL);
         DEBUG_INPT   yLOG_value   ("exit"      , rc);
         rc = LINE_choice      (x_func, a_curr, 1, NULL);
         DEBUG_INPT   yLOG_value   ("choice"    , rc);
         rc = LINE_loop        (x_func, a_curr, 1, NULL, NULL, NULL, NULL, NULL);
         DEBUG_INPT   yLOG_value   ("loop"      , rc);
         rc = LINE_indent      (x_func, a_curr, 1, NULL);
         DEBUG_INPT   yLOG_value   ("indent"    , rc);
      }
   }
   /*---(DEBUG)--------------------------*/
   /*> ystrlcpy (unit_answer, ystrl4quick ((double) a_line, '>', ',', 0, '-', '.', '´', '-',  5), LEN_RECD);                    <* 
    *> ystrlcat (unit_answer, "  ", LEN_RECD);                                                                                  <* 
    *> ystrlcat (unit_answer, ystrlpadquick  (x_label, '<', '.',  5), LEN_RECD);                                                <* 
    *> ystrlcat (unit_answer, "  ", LEN_RECD);                                                                                  <* 
    *> ystrlcat (unit_answer, ystrlpadquick  (x_note , '<', '.', 10), LEN_RECD);                                                <* 
    *> ystrlcat (unit_answer, "  ", LEN_RECD);                                                                                  <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_file->i_nlines, '>', ',', 0, '-', '.', '´', '-',  7), LEN_RECD);          <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_file->i_nempty, '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);          <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_file->i_ndocs , '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);          <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_file->i_ndebug, '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);          <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_file->i_ncode , '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);          <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_file->i_nslocl, '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);          <* 
    *> ystrlcat (unit_answer, "  ", LEN_RECD);                                                                                  <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_file->i_ndocs_multi  , '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);   <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_file->i_ndocs_single , '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);   <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_file->i_ndocs_temp   , '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);   <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_file->i_ndocs_stemp  , '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);   <* 
    *> ystrlcat (unit_answer, "  ", LEN_RECD);                                                                                  <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_file->i_ndocs_partial, '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);   <* 
    *> ystrlcat (unit_answer, "  ", LEN_RECD);                                                                                  <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_file->i_ndocs_depr   , '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);   <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_file->i_ndocs_testing, '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);   <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_file->i_ndocs_metis  , '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);   <* 
    *> ystrlcat (unit_answer, "  ", LEN_RECD);                                                                                  <* 
    *> ystrlcat (unit_answer, x_full, LEN_RECD);                                                                                <* 
    *> printf ("%s\n", unit_answer);                                                                                            <*/
   /*> /+ TESTING +/ printf ("%4d  %-5.5s  %-10.10s"    , a_line, x_label, x_note);                                                                                      <* 
    *> /+ TESTING +/ printf ("  %4d %3d %3d %3d %3d %3d", a_file->i_nlines, a_file->i_nempty, a_file->i_ndocs , a_file->i_ndebug, a_file->i_ncode , a_file->i_nslocl);   <* 
    *> /+ TESTING +/ printf ("  %3d %3d %3d %3d"        , a_file->i_ndocs_multi, a_file->i_ndocs_single, a_file->i_ndocs_temp, a_file->i_ndocs_stemp);                   <* 
    *> /+ TESTING +/ printf ("  %3d"                    , a_file->i_ndocs_partial);                                                                                      <* 
    *> /+ TESTING +/ printf ("  %3d %3d %3d"            , a_file->i_ndocs_depr, a_file->i_ndocs_testing, a_file->i_ndocs_metis);                                         <* 
    *> /+ TESTING +/ printf ("  %s\n"                   , x_full);                                                                                                       <*/
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_value   ("rc_final"  , rc_final);
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return rc_final;
}

char
CODE__after             (tFILE *a_file, int a_line, tFUNC *a_func, char *a_curr)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_recd      [LEN_RECD];
   uchar       x_single    =  '-';
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_point   ("a_line"    , a_line);
   --rce;  if (a_line == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_point   ("a_func"    , a_func);
   if (a_func == NULL) {
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(single line exit)------------*/
   x_single = ySCORE_stats_value (my.s_yscore, a_func->c_stats, "SINGLE"  );
   if (x_single == 'y') {
      DEBUG_DATA   yLOG_note    ("single liner exit");
      FUNCS_exit      (a_func, a_line);  /* enter came in CODE__before()  */
      /*> poly_vars_summary (a_func, '-');                                            <*/
   }
   /*---(normal enter)----------------*/
   else if (a_func->c_beg <=  0) {
      if (a_curr [0] == '{') {
         DEBUG_INPT   yLOG_note    ("multi-line beg brace");
         rc = FUNCS_enter     (a_func, a_line);
         DEBUG_INPT   yLOG_value   ("enter"     , rc);
      }
   }
   /*---(normal exit)-----------------*/
   /*> else if (a_func->c_end <=  0) {                                                          <* 
    *>    if (a_curr [0] == '}') {                                                              <* 
    *>       DEBUG_INPT   yLOG_note    ("multi-line end brace");                                <* 
    *>       rc = FUNCS_exit     (a_func, a_line);                                              <* 
    *>       DEBUG_INPT   yLOG_value   ("exit"      , rc);                                      <* 
    *>       /+> poly_vars_summary (a_func, '-');                                         <+/   <* 
    *>       --(a_func->c_nlines);                                                              <* 
    *>       --(a_func->c_ncode);                                                               <* 
    *>    }                                                                                     <* 
    *> }                                                                                        <*/
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
CODE_from_file          (tPROJ *a_proj, tFILE *a_file, char a_ftype, char c_vars)
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   int         rc          =    0;
   FILE       *f           = NULL;
   char        x_curr      [LEN_RECD]  = "";
   char        x_prev      [LEN_RECD]  = "";
   char        x_fixed     [LEN_RECD]  = "";
   int         x_len       =    0;          /* length of input record         */
   int         x_line      =    0;
   tFUNC      *x_func      = NULL;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_proj"    , a_proj);
   --rce;  if (a_proj == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("->j_name"  , a_proj->j_name);
   DEBUG_INPT   yLOG_info    ("->j_dir"   , a_file->i_proj->j_dir);
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("->i_name"  , a_file->i_name);
   /*---(variable definitions)-----------*/
   rc = VARS_from_file (a_proj, a_file);
   DEBUG_INPT   yLOG_value   ("vars"       , rc);
   /*---(open file)----------------------*/
   rc = yENV_open (a_proj->j_dir, a_file->i_name, 'r', &f);
   DEBUG_INPT   yLOG_value   ("open"       , rc);
   DEBUG_INPT   yLOG_point   ("f"          , f);
   --rce;  if (rc < 0 || f == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(walk)---------------------------*/
   --rce;  while (rc >= 0) {
      /*---(read record)-----------------*/
      rc = yENV_read (f, 'y', 'y', '-', &x_line, NULL, x_curr, x_prev);
      DEBUG_INPT   yLOG_value   ("read"       , rc);
      if (rc < 0) {
         rc = yENV_close (&f);
         DEBUG_INPT   yLOG_value   ("close"      , rc);
         DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
         return  rce;
      }
      if (rc == 0) {
         DEBUG_INPT   yLOG_note    ("hit end-of-file");
         break;
      }
      /*---(check headers)---------------*/
      switch (a_file->i_type) {
      case POLY_HEAD :
         DEBUG_INPT   yLOG_note    ("header file (h) line");
         rc = CODE__current      (a_file, x_line, NULL  , x_curr);
         DEBUG_INPT   yLOG_value   ("current"    , rc);
         break;
      case POLY_CODE : case POLY_UVER : case POLY_MUNIT :
         DEBUG_INPT   yLOG_note    ("source file (c) line");
         rc = CODE__before       (a_file, x_line, &x_func, x_curr, x_prev);
         DEBUG_INPT   yLOG_value   ("before"     , rc);
         rc = CODE__current      (a_file, x_line, x_func , x_curr);
         DEBUG_INPT   yLOG_value   ("current"    , rc);
         if (rc > 0) {
            rc = VARS_used          (a_file, x_line, x_func , x_curr);
            DEBUG_INPT   yLOG_value   ("used"       , rc);
         }
         rc = CODE__after        (a_file, x_line, x_func, x_curr);
         DEBUG_INPT   yLOG_value   ("after"      , rc);
         break;
      case POLY_UNIT : case POLY_SUNIT :
         DEBUG_INPT   yLOG_note    ("unit-test file (u) line");
         rc = UNITS_current      (a_file, x_line, &x_func, x_curr);
         DEBUG_INPT   yLOG_value   ("current"    , rc);
         break;
      }
      /*---(done)------------------------*/
   }
   /*---(close file)---------------------*/
   rc = yENV_close (&f);
   DEBUG_INPT   yLOG_value   ("close"      , rc);
   DEBUG_INPT   yLOG_point   ("f"          , f);
   --rce;  if (rc < 0 || f != NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}


char CODE_gather             (tPROJ *a_proj, char c_vars) {
   char        rc          =    0;
   rc = FILES_run_for_project (a_proj, CODE_from_file, c_vars);
   /*---(DEBUG)--------------------------*/
   /*> printf ("\n\n");                                                                                                         <* 
    *> ystrlcpy (unit_answer, ystrlpadquick  ("TOTALS"     , '<', '.', 24), LEN_RECD);                                          <* 
    *> ystrlcat (unit_answer, "  ", LEN_RECD);                                                                                  <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_proj->j_nlines, '>', ',', 0, '-', '.', '´', '-',  7), LEN_RECD);          <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_proj->j_nempty, '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);          <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_proj->j_ndocs , '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);          <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_proj->j_ndebug, '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);          <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_proj->j_ncode , '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);          <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_proj->j_nslocl, '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);          <* 
    *> ystrlcat (unit_answer, "  ", LEN_RECD);                                                                                  <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_proj->j_ndocs_multi  , '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);   <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_proj->j_ndocs_single , '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);   <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_proj->j_ndocs_temp   , '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);   <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_proj->j_ndocs_stemp  , '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);   <* 
    *> ystrlcat (unit_answer, "  ", LEN_RECD);                                                                                  <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_proj->j_ndocs_partial, '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);   <* 
    *> ystrlcat (unit_answer, "  ", LEN_RECD);                                                                                  <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_proj->j_ndocs_depr   , '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);   <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_proj->j_ndocs_testing, '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);   <* 
    *> ystrlcat (unit_answer, " ", LEN_RECD);                                                                                   <* 
    *> ystrlcat (unit_answer, ystrl4quick ((double) a_proj->j_ndocs_metis  , '>', ',', 0, '-', '.', '´', '-',  6), LEN_RECD);   <* 
    *> printf ("%s\n", unit_answer);                                                                                            <*/
   return rc;
}



/*====================------------------------------------====================*/
/*===----                         unit testing                         ----===*/
/*====================------------------------------------====================*/
static void  o___UNITTEST________o () { return; }

char*        /*-> tbd --------------------------------[ light  [us.JC0.271.X1]*/ /*-[01.0000.00#.!]-*/ /*-[--.---.---.--]-*/
poly_code__unit         (char *a_question, int i)
{
   /*---(locals)-----------+-----------+-*/
   char        t           [LEN_RECD] = "[]";
   char        r           [LEN_RECD] = "";
   char        s           [LEN_LABEL]= "";
   tFUNC      *u           = NULL;
   /*---(defense)------------------------*/
   snprintf (unit_answer, LEN_RECD, "CODE unit        : function number unknown");
   if (strcmp (a_question, "work"      )     == 0) {
      FUNCS_by_index     (i, &u, NULL, NULL, NULL);
      if (u != NULL) {
         sprintf  (t, "[%.20s]", u->c_name);
         if (u->WORK_CHOICE > 0)  sprintf (s, " %3dc", u->WORK_CHOICE);
         else                     sprintf (s, "   ·c");
         ystrlcat (r, s, LEN_RECD);
         if (u->WORK_LOOP   > 0)  sprintf (s, " %3dl", u->WORK_LOOP);
         else                     sprintf (s, "   ·l");
         ystrlcat (r, s, LEN_RECD);
         if (u->WORK_RETURN > 0)  sprintf (s, " %3dr", u->WORK_RETURN);
         else                     sprintf (s, "   ·r");
         ystrlcat (r, s, LEN_RECD);
         if (u->WORK_RCE    > 0)  sprintf (s, " %3de", u->WORK_RCE);
         else                     sprintf (s, "   ·e");
         ystrlcat (r, s, LEN_RECD);
         if (u->WORK_INDENT > 0)  sprintf (s, " %3di", u->WORK_INDENT);
         else                     sprintf (s, "   ·i");
         ystrlcat (r, s, LEN_RECD);
         snprintf (unit_answer, LEN_RECD, "CODE work   (%2d) : %-22.22s  %s", i, t, r);
      }  else
         snprintf (unit_answer, LEN_RECD, "CODE work   (%2d) : %-22.22s    -c   -l   -r   -e   -i", i, t);
   }
   else if (strcmp (a_question, "file"      )     == 0) {
      if (s_file != NULL)  sprintf  (t, "[%.20s]", s_name);
      snprintf (unit_answer, LEN_RECD, "CODE file        : %c  %-10p  %s", (s_file == NULL) ? '-' : 'y', s_file, t);
      return unit_answer;
   }
   /*---(complete)-----------------------*/
   return unit_answer;
}
