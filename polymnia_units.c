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




/*
 *  line    every line                                 (total into line)
 *  empt                                               (total into empt)
 *  stru    structure  #>/PREP/SCRP/COND + SECT/GROUP/Ï>----´/ (total into code)
 *  data    file/append/appvis/system/code             
 *  code    exec/local/global                          (total into code)
 *  veri    echo/get                                   (total into dbug)
 *
 * break out data into programs for table data
 *
 *
 *
 *
 */

static int s_empty     =   0;


/*====================------------------------------------====================*/
/*===----                     function unit tests                      ----===*/
/*====================------------------------------------====================*/
static void  o___FUNCTION________o () { return; }

/*> char                                                                                        <* 
 *> poly_units_by_func      (void)                                                              <* 
 *> {                                                                                           <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                                 <* 
 *>    char        rce         =  -10;           /+ return code for errors         +/           <* 
 *>    int         rc          =    0;           /+ generic return code            +/           <* 
 *>    char        x_recd      [LEN_RECD];      /+ input record                   +/            <* 
 *>    char        x_verb      [LEN_LABEL];                                                     <* 
 *>    char        x_name      [LEN_TITLE];                                                     <* 
 *>    tFUNC      *x_func      = NULL;                                                          <* 
 *>    int         x_test      =    0;                                                          <* 
 *>    int         x_scrp      =    0;                                                          <* 
 *>    /+---(header)-------------------------+/                                                 <* 
 *>    DEBUG_INPT   yLOG_enter   (__FUNCTION__);                                                <* 
 *>    /+---(quick calloff)------------------+/                                                 <* 
 *>    DEBUG_INPT   yLOG_char    ("g_unit"    , my.g_unit);                                     <* 
 *>    if (my.g_unit != 'y') {                                                                  <* 
 *>       DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                             <* 
 *>       return 0;                                                                             <* 
 *>    }                                                                                        <* 
 *>    /+---(prepare)------------------------+/                                                 <* 
 *>    rc = poly_shared_open ('u', NULL);                                                       <* 
 *>    DEBUG_INPT   yLOG_value   ("create"    , rc);                                            <* 
 *>    --rce;  if (rc < 0) {                                                                    <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                        <* 
 *>       return rce;                                                                           <* 
 *>    }                                                                                        <* 
 *>    /+---(walk tags)----------------------+/                                                 <* 
 *>    while (1) {                                                                              <* 
 *>       /+---(read)------------------------+/                                                 <* 
 *>       rc = poly_shared_read ('u', NULL, x_recd, NULL);                                      <* 
 *>       DEBUG_INPT   yLOG_value   ("read"      , rc);                                         <* 
 *>       if (rc < 0)  {                                                                        <* 
 *>          DEBUG_INPT   yLOG_note    ("reading of line failed or eof");                       <* 
 *>          break;                                                                             <* 
 *>       }                                                                                     <* 
 *>       /+> printf ("%4d[%s]\n", strlen (x_recd), x_recd);                              <+/   <* 
 *>       /+---(parse)-----------------------+/                                                 <* 
 *>       rc = poly_shared_parse_unit (x_recd, x_verb, x_name);                                 <* 
 *>       DEBUG_INPT   yLOG_value   ("read"      , rc);                                         <* 
 *>       if (rc < 0)  {                                                                        <* 
 *>          DEBUG_INPT   yLOG_note    ("reading of line failed or eof");                       <* 
 *>          break;                                                                             <* 
 *>       }                                                                                     <* 
 *>       /+> printf ("%4d[%s]\n", strlen (x_name), x_name);                              <+/   <* 
 *>       /+---(test change)-----------------+/                                                 <* 
 *>       if (strncmp (x_verb, "PREP", 4) == 0) {                                               <* 
 *>          DEBUG_INPT   yLOG_note    ("increment tests, continue");                           <* 
 *>          ++x_test;                                                                          <* 
 *>          continue;                                                                          <* 
 *>       }                                                                                     <* 
 *>       if (strncmp (x_verb, "SCRP", 4) == 0) {                                               <* 
 *>          DEBUG_INPT   yLOG_note    ("increment scripts, continue");                         <* 
 *>          ++x_scrp;                                                                          <* 
 *>          continue;                                                                          <* 
 *>       }                                                                                     <* 
 *>       /+---(idenfify function)-----------+/                                                 <* 
 *>       rc = FUNCS_by_name     (x_name, &x_func, NULL, NULL, NULL);                           <* 
 *>       DEBUG_INPT   yLOG_point   ("x_func"    , x_func);                                     <* 
 *>       if (x_func == NULL) {                                                                 <* 
 *>          DEBUG_INPT   yLOG_note    ("could not find function");                             <* 
 *>          continue;                                                                          <* 
 *>       }                                                                                     <* 
 *>       DEBUG_INPT   yLOG_info    ("function"  , x_func->c_name);                             <* 
 *>       DEBUG_INPT   yLOG_point   ("project"   , x_func->c_file->i_proj);                     <* 
 *>       DEBUG_INPT   yLOG_point   ("g_proj"    , my.g_proj);                                  <* 
 *>       /+---(verify the right project)-------+/                                              <* 
 *>       while (x_func->c_file->i_proj != my.g_proj) {                                         <* 
 *>          DEBUG_INPT   yLOG_note    ("project does not match, next function");               <* 
 *>          rc = FUNCS_by_cursor  ('>', &x_func, NULL, NULL, NULL);                            <* 
 *>          DEBUG_INPT   yLOG_point   ("x_func"    , x_func);                                  <* 
 *>          if (rc < 0)                              break;                                    <* 
 *>          if (x_func == NULL)                     { rc = -1;  break; }                       <* 
 *>          DEBUG_INPT   yLOG_info    ("name"      , x_func->c_name);                          <* 
 *>          if (strcmp (x_name, x_func->c_name) != 0) { rc = -2;  break; }                     <* 
 *>       }                                                                                     <* 
 *>       if (rc < 0 || x_func == NULL) {                                                       <* 
 *>          DEBUG_INPT   yLOG_note    ("could not find function in right project");            <* 
 *>          continue;                                                                          <* 
 *>       }                                                                                     <* 
 *>       /+> if (x_func->c_work == NULL) {                                               <*    <* 
 *>        *>    DEBUG_INPT   yLOG_note    ("function does not have WORK setup");         <*    <* 
 *>        *>    continue;                                                                <*    <* 
 *>        *> }                                                                           <+/   <* 
 *>       /+---(update counter)-----------------+/                                              <* 
 *>       /+> if (x_test != x_func->WORK_TSAVE) {                                         <*    <* 
 *>        *>    DEBUG_INPT   yLOG_note    ("new unit file");                             <*    <* 
 *>        *>    ++x_func->WORK_TUNIT;                                                    <*    <* 
 *>        *>    x_func->WORK_TSAVE = x_test;                                             <*    <* 
 *>        *> }                                                                           <+/   <* 
 *>       /+> if (x_scrp != x_func->WORK_SSAVE) {                                         <*    <* 
 *>        *>    DEBUG_INPT   yLOG_note    ("new script");                                <*    <* 
 *>        *>    ++x_func->WORK_SUNIT;                                                    <*    <* 
 *>        *>    x_func->WORK_SSAVE = x_scrp;                                             <*    <* 
 *>        *> }                                                                           <+/   <* 
 *>       /+> ++x_func->WORK_NUNIT;                                                       <+/   <* 
 *>       DEBUG_INPT   yLOG_note    ("incrementing unit test count");                           <* 
 *>       /+---(done)------------------------+/                                                 <* 
 *>    }                                                                                        <* 
 *>    /+---(wrapup)-------------------------+/                                                 <* 
 *>    rc = poly_shared_close ('u');                                                            <* 
 *>    DEBUG_INPT   yLOG_value   ("cleanup"   , rc);                                            <* 
 *>    /+> printf ("poly_shared_close %d\n", rc);                                         <+/   <* 
 *>    --rce;  if (rc < 0) {                                                                    <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                        <* 
 *>       return rce;                                                                           <* 
 *>    }                                                                                        <* 
 *>    /+---(complete)-----------------------+/                                                 <* 
 *>    DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                                <* 
 *>    return 0;                                                                                <* 
 *> }                                                                                           <*/

char
UNITS__empty            (char a_recd [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         l           =    0;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_recd"    , a_recd);
   --rce;  if (a_recd == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("a_recd"    , a_recd);
   /*---(filter)-------------------------*/
   l = strlen (a_recd);
   DEBUG_DATA   yLOG_value   ("l"         , l);
   if (l > 0) {
      DEBUG_DATA   yLOG_note    ("NOPE");
      DEBUG_DATA   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(catch)--------------------------*/
   s_empty += 1;
   DEBUG_DATA   yLOG_value   ("s_empty"   , s_empty);
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
UNITS__empty_save       (tFILE *a_file, tFUNC *a_scrp)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         l           =    0;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("->i_name"  , a_file->i_name);
   /*---(save empty)---------------------*/
   DEBUG_INPT   yLOG_value   ("s_empty"   , s_empty);
   a_file->i_proj->j_nlines += s_empty;
   a_file->i_proj->j_nempty += s_empty;
   a_file->i_nlines         += s_empty;
   a_file->i_nempty         += s_empty;
   DEBUG_INPT   yLOG_point   ("a_scrp"    , a_scrp);
   if (a_scrp != NULL) {
      DEBUG_INPT   yLOG_info    ("->c_name"  , a_scrp->c_name);
      a_scrp->c_nlines  += s_empty;
      a_scrp->c_nempty  += s_empty;
   }
   /*---(clear)--------------------------*/
   s_empty = 0;
   DEBUG_INPT   yLOG_value   ("s_empty"   , s_empty);
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

char*
UNITS__title            (tFILE *a_file, char a_type, char a_recd [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   static char x_label     [LEN_TITLE] = "";
   tFUNC      *x_func      = NULL;
   char        x_nfield    =    0;
   int         x_pos       =    0;
   static int  x_nmajor    =    0;
   static int  x_nscrp     =    0;
   char        x_max       =    0;
   char        x_place     =    0;
   char        x_note      [LEN_TERSE] = "";
   char        x_ref       [LEN_SHORT] = "··";
   char        t           [LEN_TITLE] = "";
   static tFILE *x_save    = NULL;
   int         l           =    0;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_char    ("a_type"    , a_type);
   --rce;  if (a_type == 0 || strchr ("PCSG", a_type) == NULL) {
      DEBUG_INPT   yLOG_note    ("not a recognized ftype");
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return "(bad type)";
   }
   DEBUG_INPT   yLOG_point   ("a_recd"    , a_recd);
   --rce;  if (a_recd == NULL || a_recd [0] == '\0') {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return "(null)";
   }
   DEBUG_INPT   yLOG_info    ("a_recd"    , a_recd);
   /*---(prepare)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   DEBUG_INPT   yLOG_point   ("x_save"    , x_save);
   if (a_file != x_save) {
      x_nmajor = 0;
      x_save = a_file;
      x_nscrp = 0;
   }
   ++x_nmajor;
   DEBUG_INPT   yLOG_complex ("seq"       , "x_nmajor=%2d, x_nscrp=%2d", x_nmajor, x_nscrp);
   l = strlen (a_recd);
   DEBUG_INPT   yLOG_value   ("l"         , l);
   /*---(prep)---------------------------*/
   if (a_type == 'P') {
      DEBUG_INPT   yLOG_note    ("PREP type");
      sprintf  (x_label, "[___prep_______]···%02d", x_nmajor);
      DEBUG_INPT   yLOG_info    ("x_label"   , x_label);
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return x_label;
   }
   /*---(sect)---------------------------*/
   if (a_type == 'C') {
      DEBUG_INPT   yLOG_note    ("SECT type");
      sprintf (x_label, "[___sect_______]···%02d", x_nmajor);
      DEBUG_INPT   yLOG_info    ("x_label"   , x_label);
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return x_label;
   }
   /*---(get field count)----------------*/
   x_nfield = ystrldcnt (a_recd, '', LEN_RECD);
   DEBUG_INPT   yLOG_value   ("x_nfield"  , x_nfield);
   /*---(scrp)---------------------------*/
   if (a_type == 'S') {
      DEBUG_INPT   yLOG_note    ("SCRP type");
      x_max   = 7;
      x_place = 2;
      strcpy (x_note, "(scrp)");
      if (a_recd [ 6] == '[' && a_recd [11] == ']') {
         sprintf (x_ref, "%c%c", a_recd [7], a_recd [8]);
      }
      ++x_nscrp;
   }
   /*---(shared)-------------------------*/
   if (a_type == 'G') {
      DEBUG_INPT   yLOG_note    ("SHARED type");
      x_max   = 5;
      x_place = 1;
      strcpy (x_note, "(share)");
      strcpy (x_ref , "¢");
      if (a_recd [ 9] == '-' && a_recd [11] == '-') {
         sprintf (x_ref, "%c·", a_recd [10]);
      }
   }
   /*---(make label)---------------------*/
   DEBUG_INPT   yLOG_complex ("params"    , "%d %d %2s å%sæ", x_max, x_place, x_ref, x_note);
   if (x_nfield == x_max) {  /* new format with terse label */
      x_pos = ystrldpos (a_recd, '', x_place, LEN_RECD);
      DEBUG_INPT   yLOG_value   ("x_pos"     , x_pos);
      if (x_pos +  5 <= l) {
         sprintf (t, "%-14.14s", a_recd + x_pos + 2);
         ystrldchg (t, '', '\0', LEN_LABEL);
         ystrltrim (t, ySTR_BOTH, LEN_LABEL);
      }
   }
   DEBUG_INPT   yLOG_info    ("t"         , t);
   if (strcmp (t, "") == 0 || strcmp (t, "·") == 0) {
      strcpy (t, x_note);
   }
   DEBUG_INPT   yLOG_info    ("t"         , t);
   if (a_type == 'S') {
      if (strcmp (x_ref, "··") == 0) sprintf (x_label, "%-10.10s·%02d······%02d" , yconv_pad_direct (t, 14, '<', '.', '*'), x_nscrp, x_nmajor);
      else                           sprintf (x_label, "%-10.10s·%02d/%-2.2s···%02d" , yconv_pad_direct (t, 14, '<', '.', '*'), x_nscrp, x_ref, x_nmajor);
   }
   else                sprintf (x_label, "%-1.1s>·%-12.12s····%02d", x_ref, yconv_pad_direct (t, 14, '<', '.', '*'), x_nmajor);
   ystrldchg (x_label, ' ', '_', LEN_LABEL);
   DEBUG_INPT   yLOG_info    ("x_label"   , x_label);
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return x_label;
}

char
UNITS__major            (tFILE *a_file, int a_line, tFUNC **b_scrp, char a_recd [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;           /* return code for errors         */
   int         rc          =    0;           /* generic return code            */
   char        x_type      =  '-';
   char        x_ftype     =  '-';
   char        x_label     [LEN_TITLE] = "";
   char        x_dup       [LEN_TITLE] = "";
   tFUNC      *x_scrp      = NULL;
   static int  c           =    0;
   static tFILE *x_save    = NULL;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("->i_name"  , a_file->i_name);
   DEBUG_INPT   yLOG_point   ("a_recd"    , a_recd);
   --rce;  if (a_recd == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(prepare)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   DEBUG_INPT   yLOG_point   ("x_save"    , x_save);
   if (a_file != x_save) {
      c = 0;
      x_save = a_file;
   }
   ++c;
   DEBUG_INPT   yLOG_value   ("c"         , c);
   /*---(filter)-------------------------*/
   if      (strncmp (a_recd, "PREP "  , 5) == 0)       {  x_type = 'P'; x_ftype = 's'; }
   else if (strncmp (a_recd, "SECT "  , 5) == 0)       {  x_type = 'C'; x_ftype = '_'; }
   else if (strncmp (a_recd, "SCRP "  , 5) == 0)       {  x_type = 'S'; x_ftype = 's'; }
   else if (strncmp (a_recd, "SHARED ", 7) == 0)       {  x_type = 'G'; x_ftype = 'S'; }
   else if (strncmp (a_recd, "GLOBAL ", 7) == 0)       {  x_type = 'G'; x_ftype = 'S'; }
   else if (strncmp (a_recd, "CONFIG ", 7) == 0)       {  x_type = 'G'; x_ftype = 'S'; }
   else {
      DEBUG_INPT   yLOG_note    ("not a major verb");
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   DEBUG_INPT   yLOG_char    ("x_type"    , x_type);
   DEBUG_INPT   yLOG_char    ("x_ftype"   , x_ftype);
   /*---(default)------------------------*/
   if (b_scrp != NULL)  *b_scrp = NULL;
   /*---(get label)----------------------*/
   ystrlcpy (x_label, UNITS__title (a_file, x_type, a_recd), LEN_TITLE);
   DEBUG_INPT   yLOG_info    ("x_label"   , x_label);
   /*---(handle)-------------------------*/
   rc = FUNCS_add   (a_file, x_label, x_ftype, a_line, &x_scrp);
   DEBUG_INPT   yLOG_value   ("add"       , rc);
   DEBUG_INPT   yLOG_point   ("x_scrp"    , x_scrp);
   --rce;  if (rc < 0 || x_scrp == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("->c_name"  , x_scrp->c_name);
   /*---(populate)-----------------------*/
   x_scrp->c_beg    = a_line;
   x_scrp->c_def    = a_line;
   x_scrp->c_end    = a_line;
   /*---(add to lines)-------------------*/
   ++(a_file->i_proj->j_nlines);
   ++(a_file->i_nlines);
   ++(x_scrp->c_nlines);
   /*---(add to code)--------------------*/
   ++(a_file->i_proj->j_ncode);
   ++(a_file->i_ncode);
   ++(x_scrp->c_ncode);
   /*---(add to slocl)-------------------*/
   ++(a_file->i_proj->j_nslocl);
   ++(a_file->i_nslocl);
   ++(x_scrp->c_nslocl);
   /*---(save-empty)---------------------*/
   rc = UNITS__empty_save (a_file, NULL);
   DEBUG_INPT   yLOG_value   ("save"      , rc);
   /*---(save-back)----------------------*/
   if (b_scrp != NULL)  *b_scrp = x_scrp;
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
UNITS__docs             (tFILE *a_file, int a_line, tFUNC *a_func, char a_recd [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(filter)-------------------------*/
   if (a_recd [0] != '#' && a_recd [0] == 'Ï') {
      DEBUG_INPT   yLOG_note    ("not documentation");
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(add to totals)------------------*/
   ++(a_file->i_proj->j_ndocs);
   ++(a_file->i_ndocs);
   if (a_func != NULL) ++(a_func->c_ndocs);
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
UNITS__cond             (tFILE *a_file, int a_line, tFUNC *a_scrp, char a_recd [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_recd      [LEN_RECD] = "";
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("->i_name"  , a_file->i_name);
   /*> DEBUG_INPT   yLOG_point   ("b_func"    , b_func);                              <*/
   /*> --rce;  if (b_func == NULL) {                                                  <* 
    *>    DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                              <* 
    *>    return rce;                                                                 <* 
    *> }                                                                              <*/
   DEBUG_INPT   yLOG_point   ("a_recd"    , a_recd);
   --rce;  if (a_recd == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("a_recd"    , a_recd);
   /*---(filter)-------------------------*/
   if (strncmp (a_recd, "COND "  , 5) != 0) {
      DEBUG_INPT   yLOG_note    ("not a COND");
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(save-empty)---------------------*/
   rc = UNITS__empty_save (a_file, a_scrp);
   DEBUG_INPT   yLOG_value   ("save"      , rc);
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
UNITS__vars             (tFILE *a_file, int a_line, tFUNC **b_func, char a_recd [LEN_RECD])
{
}

char
UNITS_current           (tFILE *a_file, int a_line, tFUNC **b_func, char a_recd [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;           /* return code for errors         */
   int         rc          =    0;           /* generic return code            */
   char        s           [LEN_LABEL] = "";
   char        t           [LEN_LABEL] = "";
   static int  c           =    1;
   static int  d           =    1;
   static int  e           =    1;
   tFUNC      *x_curr      = NULL;
   char        x_recd      [LEN_RECD] = "";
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
   DEBUG_INPT   yLOG_point   ("a_recd"    , a_recd);
   --rce;  if (a_recd == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("a_recd"    , a_recd);
   /*---(prepare)------------------------*/
   ystrlcpy  (x_recd, a_recd   , LEN_RECD);
   ystrltrim (x_recd, ySTR_BOTH, LEN_RECD);
   DEBUG_DATA   yLOG_info    ("x_recd"    , a_recd);
   /*---(handle majors)------------------*/
   rc = UNITS__major    (a_file, a_line, b_func, x_recd);
   DEBUG_INPT   yLOG_value   ("major"     , rc);
   rc = UNITS__cond     (a_file, a_line, *b_func, x_recd);
   DEBUG_INPT   yLOG_value   ("major"     , rc);
   /*> else if (strncmp (a_recd, "global " , 7) == 0)  rc = UNITS__vars  (a_file, a_line, b_func, a_recd);   <*/
   /*> else if (strncmp (a_recd, "local "  , 6) == 0)  rc = UNITS__vars  (a_file, a_line, b_func, a_recd);   <*/
   /*> else if (strncmp (a_recd, "COND "   , 6) == 0)  rc = UNITS__cond  (a_file, a_line, b_func, a_recd);   <*/
   /*> else if (strncmp (a_recd, "#"       , 1) == 0)  rc = UNITS__docs  (a_file, a_line, b_func, a_recd);   <*/
   /*> else if (strncmp (a_recd, "Ï>----´ ", 8) == 0)  rc = UNITS__docs  (a_file, a_line, b_func, a_recd);   <*/
   /*> else if (strcmp  (a_recd, ""           ) == 0)  rc = UNITS__empty (a_file, a_line, b_func, a_recd);   <*/
   if (rc == 0) {
      rc = UNITS__empty    (a_recd);
      DEBUG_INPT   yLOG_value   ("empty"     , rc);
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return rc;
}

char
UNITS__classify         (tFILE *a_file, tFUNC *a_func, int a_line, char *a_recd)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;           /* return code for errors         */
   int         rc          =    0;           /* generic return code            */
   char        g           =  '-';
   int         l           =    0;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_point   ("a_func"    , a_func);
   DEBUG_INPT   yLOG_point   ("a_recd"    , a_recd);
   --rce;  if (a_recd == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("a_recd"    , a_recd);
   l = strlen (a_recd);
   /*---(add a line)------------------*/
   DEBUG_INPT   yLOG_note    ("found empty");
   ++(my.g_nlines);
   ++(a_file->i_proj->j_nlines);
   ++(a_file->i_nlines);
   if (a_func != NULL)  ++(a_func->c_nlines);
   /*---(tag verbs)-------------------*/
   if (l > 10) {
      if      (strncmp (a_recd, "PREP "   , 5) == 0)  g = 'y';
      else if (strncmp (a_recd, "SECT "   , 5) == 0)  g = 'y';
      else if (strncmp (a_recd, "SHARED " , 7) == 0)  g = 'y';
      else if (strncmp (a_recd, "GROUP "  , 6) == 0)  g = 'y';
      else if (strncmp (a_recd, "SCRP "   , 5) == 0)  g = 'y';
      else if (strncmp (a_recd, "COND "   , 5) == 0)  g = 'y';
      else if (strncmp (a_recd, "WAVE "   , 5) == 0)  g = 'y';
      else if (strncmp (a_recd, "stage "  , 6) == 0)  g = 'y';
   }
   DEBUG_INPT   yLOG_char    ("g"         , g);
   /*---(empties)---------------------*/
   if (l <= 0) {
      DEBUG_INPT   yLOG_note    ("found empty");
      ++my.g_nempty;
      ++(a_file->i_proj->j_nempty);
      ++(a_file->i_nempty);
      if (a_func != NULL)  ++(a_func->c_nempty);
   }
   /*---(comments)--------------------*/
   else if (a_recd [0] == '#') {
      DEBUG_INPT   yLOG_note    ("found comment");
      ++(my.g_ndocs);
      ++(a_file->i_proj->j_ndocs);
      ++(a_file->i_ndocs);
      if (a_func != NULL)  ++(a_func->c_ndocs);
   }
   /*---(breaks/debugging)------------*/
   else if (g == 'y') {
      DEBUG_INPT   yLOG_note    ("found debugging");
      ++(my.g_ndebug);
      ++(a_file->i_proj->j_ndebug);
      ++(a_file->i_ndebug);
      if (a_func != NULL)  ++(a_func->c_ndebug);
   }
   /*---(others)----------------------*/
   else {
      DEBUG_INPT   yLOG_note    ("found code");
      ++(my.g_ncode);
      ++(a_file->i_proj->j_ncode);
      ++(a_file->i_ncode);
      if (a_func != NULL)  ++(a_func->c_ncode);
      ++(my.g_nslocl);
      ++(a_file->i_proj->j_nslocl);
      ++(a_file->i_nslocl);
      if (a_func != NULL)  ++(a_func->c_nslocl);
   }
   /*---(update lines)-------------------*/
   if (a_func != NULL && a_line > a_func->c_end) {
      a_func->c_end      = a_line;
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 0;
}

/*> char                                                                                  <* 
 *> poly_units_inventory    (tFILE *a_file)                                               <* 
 *> {                                                                                     <* 
 *>    /+---(locals)-----------+-----+-----+-+/                                           <* 
 *>    char        rce         =  -10;           /+ return code for errors         +/     <* 
 *>    int         rc          =    0;           /+ generic return code            +/     <* 
 *>    char        x_recd      [LEN_RECD];      /+ input record                   +/      <* 
 *>    char        x_name      [LEN_TITLE];                                               <* 
 *>    int         x_line      =    0;                                                    <* 
 *>    char        x_type      =  '-';                                                    <* 
 *>    int         x_len       =    0;             /+ length of input record         +/   <* 
 *>    char        t           [LEN_TITLE];                                               <* 
 *>    int         c           =    0;                                                    <* 
 *>    int         d           =    0;                                                    <* 
 *>    tFUNC      *x_curr      = NULL;                                                    <* 
 *>    /+---(header)-------------------------+/                                           <* 
 *>    DEBUG_INPT   yLOG_enter   (__FUNCTION__);                                          <* 
 *>    /+---(quick calloff)------------------+/                                           <* 
 *>    DEBUG_INPT   yLOG_char    ("g_unit"    , my.g_unit);                               <* 
 *>    if (my.g_unit != 'y') {                                                            <* 
 *>       DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                       <* 
 *>       return 0;                                                                       <* 
 *>    }                                                                                  <* 
 *>    /+---(defense)------------------------+/                                           <* 
 *>    DEBUG_INPT   yLOG_point   ("a_file"    , a_file);                                  <* 
 *>    --rce;  if (a_file == NULL) {                                                      <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                  <* 
 *>       return  rce;                                                                    <* 
 *>    }                                                                                  <* 
 *>    /+---(prepare)------------------------+/                                           <* 
 *>    rc = poly_shared_open ('s', a_file->i_name);                                       <* 
 *>    DEBUG_INPT   yLOG_value   ("open"      , rc);                                      <* 
 *>    --rce;  if (rc < 0) {                                                              <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                  <* 
 *>       return  rce;                                                                    <* 
 *>    }                                                                                  <* 
 *>    /+---(walk tags)----------------------+/                                           <* 
 *>    while (1) {                                                                        <* 
 *>       /+---(read)------------------------+/                                           <* 
 *>       rc = poly_shared_read ('s', &x_line, x_recd, NULL);                             <* 
 *>       DEBUG_INPT   yLOG_value   ("read"      , rc);                                   <* 
 *>       if (rc < 0)  {                                                                  <* 
 *>          DEBUG_INPT   yLOG_note    ("reading of line failed or eof");                 <* 
 *>          break;                                                                       <* 
 *>       }                                                                               <* 
 *>       ystrltrim (x_recd, ySTR_BOTH, LEN_RECD);                                        <* 
 *>       /+---(function-like)---------------+/                                           <* 
 *>       rc = UNITS__scripts   (a_file, x_line, x_recd, &x_curr);                        <* 
 *>       rc = UNITS__classify  (a_file, x_curr, x_line, x_recd);                         <* 
 *>       /+---(done)------------------------+/                                           <* 
 *>    }                                                                                  <* 
 *>    /+---(wrapup)-------------------------+/                                           <* 
 *>    rc = poly_shared_close ('s');                                                      <* 
 *>    DEBUG_INPT   yLOG_value   ("close"     , rc);                                      <* 
 *>    --rce;  if (rc < 0) {                                                              <* 
 *>       DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                                  <* 
 *>       return  rce;                                                                    <* 
 *>    }                                                                                  <* 
 *>    /+---(summary)------------------------+/                                           <* 
 *>    DEBUG_INPT   yLOG_value   ("count"     , FUNCS_count     ());                      <* 
 *>    /+---(complete)-----------------------+/                                           <* 
 *>    DEBUG_INPT   yLOG_exit    (__FUNCTION__);                                          <* 
 *>    return 0;                                                                          <* 
 *> }                                                                                     <*/

