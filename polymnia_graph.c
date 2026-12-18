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
   "polymnia_graph.c is focused on creating and analyzing the local and global¦"       \
   "function calls within a program in order to understand the program flow¦"          \
   "and structure to aid design, testing, and repair."

/*-----  ----------------  ·········1·········2·········3·········4·········5·········*/
#define  P_IMPORTANCE     "m (moderate) useful, but can run without it"
#define  P_COMPLEXITY     "m (moderate) just creates a directed graph of calls"



#define   MAX_GRAPH       1000
/*--------- ----------- ----------- ----------- */
static      int         s_max       = -1;
static      int         s_total     =  0;
static      int         s_count     [MAX_GRAPH];
static      tGRAPH     *s_heads     [MAX_GRAPH];
static      tGRAPH     *s_tails     [MAX_GRAPH];



/*====================------------------------------------====================*/
/*===----                     small supporters                         ----===*/
/*====================------------------------------------====================*/
static void  o___SUPPORT_________o () { return; }

char
GRAPH__wipe             (tGRAPH *a_graph)
{
   /*---(defense)------------------------*/
   if (a_graph == NULL)  return -1;
   /*---(provide)------------------------*/
   a_graph->w_provide     = NULL;
   a_graph->w_pline       = 0;
   a_graph->w_pprev       = NULL;
   a_graph->w_pnext       = NULL;
   /*---(require)------------------------*/
   a_graph->w_require     = NULL;
   a_graph->w_rprev       = NULL;
   a_graph->w_rnext       = NULL;
   /*---(main list)----------------------*/
   a_graph->w_seq         = 0;
   a_graph->w_sort    [0] = '\0';
   a_graph->w_btree       = NULL;
   /*---(complete)-----------------------*/
   return 1;
}

char*
GRAPH__memory           (tGRAPH *a_graph)
{
   /*---(defense)------------------------*/
   if (a_graph == NULL)  return "(null file)";
   /*---(provide)------------------------*/
   yENV_check_beg    ();
   yENV_check_ptr    (a_graph->w_provide);
   yENV_check_num    (a_graph->w_pline);
   yENV_check_ptr    (a_graph->w_pprev);
   yENV_check_ptr    (a_graph->w_pnext);
   yENV_check_spacer ();
   /*---(require)------------------------*/
   yENV_check_ptr    (a_graph->w_require);
   yENV_check_ptr    (a_graph->w_rprev);
   yENV_check_ptr    (a_graph->w_rnext);
   yENV_check_spacer ();
   /*---(main list)----------------------*/
   yENV_check_num    (a_graph->w_seq);
   yENV_check_str    (a_graph->w_sort);
   yENV_check_ptr    (a_graph->w_btree);
   yENV_check_end    ();
   /*---(complete)-----------------------*/
   return yENV_check ();
}

char
GRAPH__rando            (tGRAPH *a_graph)
{
   /*---(defense)------------------------*/
   if (a_graph == NULL)  return -1;
   /*---(provide)------------------------*/
   a_graph->w_provide       = 0x01;
   a_graph->w_pline         =    2;
   a_graph->w_pprev         = 0x03;
   a_graph->w_pnext         = 0x04;
   /*---(require)------------------------*/
   a_graph->w_require       = 0x05;
   a_graph->w_rprev         = 0x06;
   a_graph->w_rnext         = 0x07;
   /*---(main list)----------------------*/
   a_graph->w_seq           = 0x08;
   strcpy (a_graph->w_sort, "sort");
   a_graph->w_btree         = 0x09;
   /*---(complete)-----------------------*/
   return 0;
}



/*====================------------------------------------====================*/
/*===----                       memory allccation                      ----===*/
/*====================------------------------------------====================*/
static void  o___MEMORY__________o () { return; }

char GRAPH__new  (tGRAPH **b_new) { return yENV_new  ("graph", sizeof (tGRAPH), b_new, NULL, '-', GRAPH__wipe); }
char GRAPH_force (tGRAPH **b_new) { return yENV_new  ("graph", sizeof (tGRAPH), b_new, NULL, 'y', GRAPH__wipe); }
char GRAPH__free (tGRAPH **b_old) { return yENV_free ("graph", b_old, NULL); }



/*====================------------------------------------====================*/
/*===----                     hooking and unhooking                    ----===*/
/*====================------------------------------------====================*/
static void  o___HOOKING_________o () { return; }

char
GRAPH__hook             (tGRAPH *a_graph, tFUNC *a_provides, tFUNC *a_requires)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(defense :: flow) ---------------*/
   DEBUG_DATA   yLOG_point   ("a_graph"   , a_graph);
   --rce;  if (a_graph == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(defense :: already hooked)------*/
   DEBUG_DATA   yLOG_point   ("->w_provid", a_graph->w_provide);
   --rce;  if (a_graph->w_provide != NULL) {
      DEBUG_DATA   yLOG_snote   ("provide already hooked");
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_point   ("->w_requir", a_graph->w_require);
   --rce;  if (a_graph->w_require != NULL) {
      DEBUG_DATA   yLOG_snote   ("require already hooked");
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(defense :: endpoints)-----------*/
   DEBUG_DATA   yLOG_point   ("a_provides", a_provides);
   --rce;  if (a_provides == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_info    ("->c_name"  , a_provides->c_name);
   DEBUG_DATA   yLOG_point   ("a_requires", a_requires);
   --rce;  if (a_requires == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_DATA   yLOG_info    ("->c_name"  , a_requires->c_name);
   /*---(into sources)-------------------*/
   DEBUG_DATA   yLOG_note    ("HOOK SOURCE SIDE");
   DEBUG_DATA   yLOG_value   ("c_nreq"    , a_provides->c_nreq);
   DEBUG_DATA   yLOG_point   ("c_rhead"   , a_provides->c_rhead);
   DEBUG_DATA   yLOG_point   ("c_rtail"   , a_provides->c_rtail);
   if (a_provides->c_rhead  == NULL) {
      DEBUG_DATA   yLOG_note   ("first");
      a_provides->c_rhead  = a_provides->c_rtail  = a_graph;
   } else {
      DEBUG_DATA   yLOG_note   ("append");
      a_graph->w_rprev            = a_provides->c_rtail;
      a_provides->c_rtail->w_rnext = a_graph;
      a_provides->c_rtail          = a_graph;
   }
   a_graph->w_provide  = a_provides;
   ++(a_provides->c_nreq);
   DEBUG_DATA   yLOG_value   ("c_nreq"    , a_provides->c_nreq);
   DEBUG_DATA   yLOG_point   ("c_rhead"   , a_provides->c_rhead);
   DEBUG_DATA   yLOG_point   ("c_rtail"   , a_provides->c_rtail);
   /*---(into targets)-------------------*/
   DEBUG_DATA   yLOG_note    ("HOOK TARGET SIDE");
   DEBUG_DATA   yLOG_value   ("c_npro"    , a_requires->c_npro);
   DEBUG_DATA   yLOG_point   ("c_phead"   , a_requires->c_phead);
   DEBUG_DATA   yLOG_point   ("c_ptail"   , a_requires->c_ptail);
   if (a_requires->c_phead  == NULL) {
      DEBUG_DATA   yLOG_note   ("first");
      a_requires->c_phead  = a_requires->c_ptail  = a_graph;
   } else {
      DEBUG_DATA   yLOG_note   ("append");
      a_graph->w_pprev            = a_requires->c_ptail;
      a_requires->c_ptail->w_pnext = a_graph;
      a_requires->c_ptail          = a_graph;
   }
   a_graph->w_require  = a_requires;
   ++(a_requires->c_npro);
   DEBUG_DATA   yLOG_value   ("c_npro"    , a_requires->c_npro);
   DEBUG_DATA   yLOG_point   ("c_phead"   , a_requires->c_phead);
   DEBUG_DATA   yLOG_point   ("c_ptail"   , a_requires->c_ptail);
   /*---(complete)------------------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
GRAPH__unhook           (tGRAPH *a_graph)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   tFUNC      *x_provide    = NULL;
   tFUNC      *x_require    = NULL;
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(defense :: flow) ---------------*/
   DEBUG_DATA   yLOG_point   ("a_graph"   , a_graph);
   --rce;  if (a_graph == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(defense :: not hooked)----------*/
   DEBUG_DATA   yLOG_point   ("->w_provid", a_graph->w_provide);
   --rce;  if (a_graph->w_provide == NULL) {
      DEBUG_DATA   yLOG_note   ("provide not hooked");
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   x_provide = a_graph->w_provide;
   DEBUG_DATA   yLOG_info    ("->c_name"  , x_provide->c_name);
   DEBUG_DATA   yLOG_point   ("->w_requir", a_graph->w_require);
   --rce;  if (a_graph->w_require == NULL) {
      DEBUG_DATA   yLOG_note   ("require not hooked");
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   x_require = a_graph->w_require;
   DEBUG_DATA   yLOG_info    ("->c_name"  , x_require->c_name);
   /*---(out of provide)-----------------*/
   DEBUG_DATA   yLOG_note    ("UNHOOK SOURCE SIDE");
   DEBUG_DATA   yLOG_value   ("c_npro"    , x_provide->c_npro);
   DEBUG_DATA   yLOG_point   ("c_phead"   , x_provide->c_phead);
   DEBUG_DATA   yLOG_point   ("c_ptail"   , x_provide->c_ptail);
   if (a_graph->w_pnext != NULL)  a_graph->w_pnext->w_pprev = a_graph->w_pprev;
   else                           x_provide->c_ptail        = a_graph->w_pprev;
   if (a_graph->w_pprev != NULL)  a_graph->w_pprev->w_pnext = a_graph->w_pnext;
   else                           x_provide->c_phead        = a_graph->w_pnext;
   --(x_provide->c_npro);
   DEBUG_DATA   yLOG_value   ("c_npro"    , x_provide->c_npro);
   a_graph->w_provide = NULL;
   /*---(out of require)-----------------*/
   DEBUG_DATA   yLOG_note    ("UNHOOK TARGET SIDE");
   DEBUG_DATA   yLOG_value   ("c_nreq"    , x_require->c_nreq);
   DEBUG_DATA   yLOG_point   ("c_phead"   , x_require->c_phead);
   DEBUG_DATA   yLOG_point   ("c_ptail"   , x_require->c_ptail);
   if (a_graph->w_pnext != NULL)  a_graph->w_pnext->w_pprev = a_graph->w_pprev;
   else                           x_require->c_ptail        = a_graph->w_pprev;
   if (a_graph->w_pprev != NULL)  a_graph->w_pprev->w_pnext = a_graph->w_pnext;
   else                           x_require->c_phead        = a_graph->w_pnext;
   --(x_require->c_nreq);
   DEBUG_DATA   yLOG_value   ("c_nreq"    , x_require->c_nreq);
   a_graph->w_require = NULL;
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                           existance                          ----===*/
/*====================------------------------------------====================*/
static void  o___EXISTANCE_______o () { return; }

char
GRAPH_add               (tFUNC *a_provides, int a_line, tFUNC *a_requires, tGRAPH **r_flow)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   tGRAPH     *x_new       = NULL;
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_flow  != NULL)  *r_flow = NULL;
   /*---(create)-------------------------*/
   rc = GRAPH__new (&x_new);
   DEBUG_DATA   yLOG_value   ("new"       , rc);
   DEBUG_DATA   yLOG_point   ("x_new"     , x_new);
   --rce;  if (rc < 0 || x_new == NULL) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(hook)---------------------------*/
   rc = GRAPH__hook (x_new, a_provides, a_requires);
   DEBUG_DATA   yLOG_value   ("hook"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(populate)-----------------------*/
   x_new->w_pline = a_line;
   x_new->w_seq   = ++s_total;
   /*---(sort key)-----------------------*/
   sprintf (x_new->w_sort, "%s%-s", yconv_pad_direct  (a_provides->c_name, 30, '<', '.', '*'), yconv_4direct (NULL, (double) a_provides->c_nreq ,  6, '<', 'F', '0', '?', '.', 'b', '?'));
   DEBUG_DATA   yLOG_info    ("sort key"  , x_new->w_sort);
   /*---(into btree)---------------------*/
   rc = ySORT_hook (B_GRAPH , x_new, x_new->w_sort, &x_new->w_btree);
   DEBUG_DATA   yLOG_value   ("btree"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)----------------------*/
   if (r_flow  != NULL)  *r_flow = x_new;
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                           existance                          ----===*/
/*====================------------------------------------====================*/
static void  o___PROGRAM_________o () { return; }

char
GRAPH_init              (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(initialize)---------------------*/
   rc = ySORT_btree (B_GRAPH, "graph");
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
GRAPH_complete          (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_DATA   yLOG_enter   (__FUNCTION__);
   /*---(update btree)-------------------*/
   rc = ySORT_prepare (B_GRAPH);
   if (rc < 0) {
      DEBUG_DATA   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_DATA   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
GRAPH_wrap              (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_PROG   yLOG_enter   (__FUNCTION__);
   /*---(walk through list)--------------*/
   rc = ySORT_purge (B_GRAPH);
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
/*===----                   debugging and reporting                    ----===*/
/*====================------------------------------------====================*/
static void  o___REPORT__________o () { return; }

char*
GRAPH__entry_detail     (int a_seq, char a_provides [LEN_TITLE], int a_pcount, char a_phead [LEN_TITLE], char a_ptail [LEN_TITLE], char a_requires [LEN_TITLE], int a_rcount, char a_rhead [LEN_TITLE], char a_rtail [LEN_TITLE])
{
   strcpy   (unit_answer, "");
   ystrlcat (unit_answer, yconv_4direct (NULL, (double) a_seq   ,  5, '<', 'F', '0', '?', '.', 'b', '?'), LEN_RECD);

   ystrlcat (unit_answer, "  Ï  PRO  ", LEN_RECD);
   ystrlcat (unit_answer, yconv_pad_direct  (a_provides, 20, '<', '.', '*'), LEN_RECD);
   ystrlcat (unit_answer, " #à", LEN_RECD);
   ystrlcat (unit_answer, yconv_4direct (NULL, (double) a_pcount,  3, '>', 'F', '0', '?', '.', 'b', '?'), LEN_RECD);
   ystrlcat (unit_answer, " [à", LEN_RECD);
   ystrlcat (unit_answer, yconv_pad_direct  (a_phead , 20, '<', '.', '*'), LEN_RECD);
   ystrlcat (unit_answer, " ]à", LEN_RECD);
   ystrlcat (unit_answer, yconv_pad_direct  (a_ptail , 20, '<', '.', '*'), LEN_RECD);

   ystrlcat (unit_answer, "  Ï  REQ  ", LEN_RECD);
   ystrlcat (unit_answer, yconv_pad_direct  (a_requires, 20, '<', '.', '*'), LEN_RECD);
   ystrlcat (unit_answer, " #à", LEN_RECD);
   ystrlcat (unit_answer, yconv_4direct (NULL, (double) a_rcount,  3, '>', 'F', '0', '?', '.', 'b', '?'), LEN_RECD);
   ystrlcat (unit_answer, " [à", LEN_RECD);
   ystrlcat (unit_answer, yconv_pad_direct  (a_rhead , 20, '<', '.', '*'), LEN_RECD);
   ystrlcat (unit_answer, " ]à", LEN_RECD);
   ystrlcat (unit_answer, yconv_pad_direct  (a_rtail , 20, '<', '.', '*'), LEN_RECD);

   ystrlcat (unit_answer, "  Ï", LEN_RECD);
   return unit_answer;
}


char*
GRAPH_entry             (tGRAPH *a_graph)
{
   /*---(locals)-----------+-----+-----+-*/
   tGRAPH     *u           = NULL;
   tFUNC      *v           = NULL;
   /*---(provide)------------------------*/
   char        x_provide   [LEN_LABEL] = "(null)";
   char        x_rhead     [LEN_LABEL] = "(null)";
   char        x_rtail     [LEN_LABEL] = "(null)";
   /*---(require)------------------------*/
   char        x_require   [LEN_LABEL] = "(null)";
   char        x_phead     [LEN_LABEL] = "(null)";
   char        x_ptail     [LEN_LABEL] = "(null)";
   /*---(prepare)------------------------*/
   strcpy   (unit_answer, "");
   /*---(null)---------------------------*/
   if (a_graph == NULL) {
      GRAPH__entry_detail (
            /* seq     */  -2,
            /* sources */  "(null)", -2, "´", "´", 
            /* targets */  "(null)", -2, "´", "´");
   }
   /*---(function)-----------------------*/
   u = a_graph;
   if (u->w_provide != NULL)  {
      ystrlcpy (x_provide, u->w_provide->c_name, LEN_LABEL);
      if (u->w_provide->c_rhead != NULL)  ystrlcpy (x_phead, u->w_provide->c_rhead->w_require->c_name, LEN_LABEL);
      if (u->w_provide->c_rtail != NULL)  ystrlcpy (x_ptail, u->w_provide->c_rtail->w_require->c_name, LEN_LABEL);
   }
   if (u->w_require != NULL)  {
      ystrlcpy (x_require, u->w_require->c_name, LEN_LABEL);
      if (u->w_require->c_phead != NULL)  ystrlcpy (x_rhead, u->w_require->c_phead->w_provide->c_name, LEN_LABEL);
      if (u->w_require->c_ptail != NULL)  ystrlcpy (x_rtail, u->w_require->c_ptail->w_provide->c_name, LEN_LABEL);
   }
   GRAPH__entry_detail (
         /* seq     */  u->w_seq,
         /* provide */  x_provide, u->w_provide->c_nreq, x_phead, x_ptail,
         /* require */  x_require, u->w_require->c_npro, x_rhead, x_rtail);
   /*---(complete)-----------------------*/
   return unit_answer;
}

char
GRAPH_top               (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rc          =    0;
   tFUNC      *x_func      = NULL;
   int         c           =    0;
   rc = FUNCS_by_cursor  ('[', &x_func, NULL, NULL, NULL);
   while (rc >= 0 && x_func != NULL) {
      if (x_func->c_npro == 0 && x_func->c_type == '!') {
         if      (strstr (x_func->c_name, "_unit" ) != NULL)  ;
         else {
            printf ("%s\n", FUNCS_entry (x_func));
            ++c;
         }
      }
      rc = FUNCS_by_cursor  ('>', &x_func, NULL, NULL, NULL);
   }
   return c;
}

