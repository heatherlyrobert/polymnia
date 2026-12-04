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



/*====================------------------------------------====================*/
/*===----                      create data file                        ----===*/
/*====================------------------------------------====================*/
static void  o___CREATE__________o () { return; }

char
CFLOW__generate         (tFILE *a_file, char r_output [LEN_PATH])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   char        rc          =    0;
   int         rci         =    0;
   char        x_source    [LEN_PATH]  = "";
   char        x_base      [LEN_HUND]  = "";
   char        x_output    [LEN_PATH]  = "";
   char        x_cmd       [LEN_RECD]  = "";
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_output != NULL)  strcpy (r_output, "");
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   sprintf (x_source, "%s", a_file->i_name);
   DEBUG_INPT   yLOG_info    ("x_source"  , x_source);
   /*---(pre-check)----------------------*/
   rc = yENV_exists (x_source);
   DEBUG_INPT   yLOG_char    ("exists"     , rc);
   --rce;  if (rc != 'r') {
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return rce;
   }
   /*---(get file base name)-------------*/
   rc = yENV_name_detail (x_source, NULL, NULL, NULL, NULL, x_base, NULL, NULL, NULL);
   DEBUG_INPT   yLOG_value   ("ystrlcbase", rc);
   --rce;  if (rc < 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("x_base"    , x_base);
   /*---(create output name)-------------*/
   sprintf (x_output, "%s/%s.cflow", a_file->i_proj->j_dir, x_base);
   DEBUG_INPT   yLOG_info    ("x_output"  , x_output);
   /*---(handle)-------------------------*/
   sprintf (x_cmd, "cflow  -x $(ls -1 %s 2> /dev/null | grep -vx unit) > %s  2> /dev/null", x_source, x_output);
   DEBUG_INPT   yLOG_info    ("x_cmd"     , x_cmd);
   rci = system (x_cmd);
   DEBUG_INPT   yLOG_value   ("system"    , rci);
   --rce;  if (rci < 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(save-back)----------------------*/
   if (r_output != NULL)  ystrlcpy (r_output, x_output, LEN_PATH);
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
CFLOW__parse            (char a_curr [LEN_RECD], char r_funcname [LEN_TITLE], char *r_defn, char r_filename [LEN_TITLE], int *r_line)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_recd      [LEN_RECD]  = "";
   char       *p           = NULL;
   char       *q           = " :";
   char       *r           = NULL;
   char       *s           = NULL;
   char        x_funcname  [LEN_TITLE] = "";
   char        x_defn      =  '-';
   char        x_filename  [LEN_TITLE] = "";
   int         x_line      =    0;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_funcname != NULL)  strcpy (r_funcname, "");
   if (r_defn     != NULL)  *r_defn = '-';
   if (r_filename != NULL)  strcpy (r_filename, "");
   if (r_line     != NULL)  *r_line = -1;
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_curr"    , a_curr);
   --rce;  if (a_curr == NULL || a_curr [0] == '\0') {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("a_curr"    , a_curr);
   /*---(prepare)---------------------*/
   ystrlcpy (x_recd, a_curr, LEN_RECD);
   /*---(get function)-------------------*/
   p = strtok_r (x_recd, q, &s);
   --rce;  if (p == NULL) {
      DEBUG_INPT   yLOG_note    ("can not find any fields, SKIP");
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   ystrlcpy (x_funcname, p, LEN_TITLE);
   DEBUG_INPT   yLOG_info    ("x_funcname", x_funcname);
   /*---(get if definition)-----------*/
   p = strtok_r (NULL  , q, &s);
   DEBUG_INPT   yLOG_point   ("p"         , p);
   --rce;  if (p == NULL) {
      DEBUG_INPT   yLOG_note    ("can not a another field, SKIP");
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_char    ("def mark"  , p [0]);
   --rce;  if (p [0] == '*') {
      x_defn = p [0];
      p = strtok_r (NULL  , q, &s);
      DEBUG_INPT   yLOG_point   ("p"         , p);
      if (p == NULL) {
         DEBUG_INPT   yLOG_note    ("can not a another field, SKIP");
         DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(get file)-----------------------*/
   r = strrchr (p, '/');
   if (r == NULL) {
      r = p;
      DEBUG_INPT   yLOG_note    ("no directory portion found");
   } else {
      ++r;
   }
   ystrlcpy (x_filename, r, LEN_TITLE);
   DEBUG_INPT   yLOG_info    ("x_filename"  , x_filename);
   /*---(line)---------------------------*/
   p = strtok_r (NULL  , q, &s);
   DEBUG_INPT   yLOG_point   ("p"         , p);
   --rce;  if (p == NULL) {
      DEBUG_INPT   yLOG_note    ("can not find another field, SKIP");
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   x_line = atoi (p);
   DEBUG_INPT   yLOG_value   ("x_line"    , x_line);
   if (x_line <= 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(save-back)----------------------*/
   if (r_funcname != NULL)  ystrlcpy (r_funcname, x_funcname, LEN_TITLE);
   if (r_defn     != NULL)  *r_defn = x_defn;
   if (r_filename != NULL)  ystrlcpy (r_filename, x_filename, LEN_TITLE);
   if (r_line     != NULL)  *r_line = x_line;
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
CFLOW__pointers         (tFILE *a_file, char a_funcname [LEN_TITLE], char a_filename [LEN_TITLE], int a_line, tFUNC **r_source, tFUNC **r_target, tEXTERN **r_extern)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   tPROJ      *x_proj      = NULL;
   tFUNC      *x_source    = NULL;
   tFUNC      *x_target    = NULL;
   tEXTERN    *x_extern    = NULL;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_source != NULL)  *r_source = NULL;
   if (r_target != NULL)  *r_target = NULL;
   if (r_extern != NULL)  *r_extern = NULL;
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file     == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("->i_name"  , a_file->i_name);
   DEBUG_INPT   yLOG_point   ("a_filename", a_filename);
   --rce;  if (a_filename == NULL || a_filename [0] == '\0') {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("a_filename", a_filename);
   --rce;  if (strcmp (a_filename, a_file->i_name) != 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_point   ("a_funcname", a_funcname);
   --rce;  if (a_funcname == NULL || a_funcname [0] == '\0') {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("a_funcname", a_funcname);
   /*---(project)------------------------*/
   x_proj = a_file->i_proj;
   DEBUG_INPT   yLOG_point   ("x_proj"    , x_proj);
   DEBUG_INPT   yLOG_info    ("->j_name"  , x_proj->j_name);
   /*---(source function)----------------*/
   rc = FUNCS_by_file_line    (a_file, a_line, &x_source);
   DEBUG_INPT   yLOG_value   ("by_line"   , rc);
   DEBUG_INPT   yLOG_point   ("x_source"  , x_source);
   --rce;  if (rc < 0 || x_source == NULL) {
      DEBUG_INPT   yLOG_note    ("source in file (by line) not found");
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("->c_name"  , x_source->c_name);
   /*---(target function)----------------*/
   rc = FUNCS_in_proj_by_name (x_proj, a_funcname, &x_target);
   DEBUG_INPT   yLOG_value   ("by_name"   , rc);
   DEBUG_INPT   yLOG_point   ("x_target"  , x_target);
   if (x_target != NULL) {
      DEBUG_INPT   yLOG_info    ("->c_name"  , x_target->c_name);
      rc = GRAPH_add (x_source, a_line, x_target, NULL);
      DEBUG_INPT   yLOG_value   ("graph"     , rc);
   } else {
      DEBUG_INPT   yLOG_note    ("target in project not found");
   }
   /*---(extern)-------------------------*/
   --rce;  if (x_target == NULL) {
      rc = EXTERN_by_name  (a_funcname, &x_extern, NULL);
      DEBUG_INPT   yLOG_value   ("extern"    , rc);
      DEBUG_INPT   yLOG_point   ("x_extern"  , x_extern);
      if (rc < 0 || x_extern == NULL) {
         DEBUG_INPT   yLOG_note    ("neither target in project or external found");
         /*> printf ("MYSTRY extern a å%sæ\n", a_funcname);                           <*/
         rc = ySCORE_stats_inc   (my.s_yscore, x_source->c_stats, "CALLTO"  );
         DEBUG_INPT   yLOG_value   ("CALLTO"    , rc);
         rc = ySCORE_stats_inc   (my.s_yscore, x_source->c_stats, "MYSTRY"  );
         DEBUG_INPT   yLOG_value   ("MYSTRY"    , rc);
         DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
   }
   /*---(save-back)----------------------*/
   if (r_source != NULL)  *r_source = x_source;
   if (r_target != NULL)  *r_target = x_target;
   if (r_extern != NULL)  *r_extern = x_extern;
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                      characterize results                    ----===*/
/*====================------------------------------------====================*/
static void  o___CHARACTERIZE____o () { return; }

char
CFLOW__scope            (tFUNC *a_source, tFUNC *a_target, tEXTERN *a_extern)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_source"  , a_source);
   --rce;  if (a_source   == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_point   ("c_name"    , a_source->c_name);
   /*---(always)-------------------------*/
   rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "CALLTO"  );
   DEBUG_INPT   yLOG_value   ("CALLTO"    , rc);
   /*---(check target)-------------------*/
   DEBUG_INPT   yLOG_point   ("a_target"  , a_target);
   DEBUG_INPT   yLOG_point   ("a_extern"  , a_extern);
   if (a_target   == NULL && a_extern == NULL) {
      DEBUG_INPT   yLOG_note    ("unknown call");
      /*> printf ("MYSTRY extern b å%sæ\n", a_source->c_name);                        <*/
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "MYSTRY"  );
      DEBUG_INPT   yLOG_value   ("MYSTRY"    , rc);
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   if (a_target == NULL) {
      DEBUG_INPT   yLOG_note    ("external call");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "XFUNC"   );
      DEBUG_INPT   yLOG_value   ("XFUNC"     , rc);
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(if target)----------------------*/
   rc = ySCORE_stats_inc   (my.s_yscore, a_target->c_stats, "CALLBY"  );
   DEBUG_INPT   yLOG_value   ("CALLBY"    , rc);
   /*---(recursive)----------------------*/
   if (a_source == a_target) {
      DEBUG_INPT   yLOG_note    ("call is recursive");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "RECURS"  );
      DEBUG_INPT   yLOG_value   ("RECURS"    , rc);
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 1;
   }
   /*---(file/local)---------------------*/
   if (a_source->c_file == a_target->c_file) {
      DEBUG_INPT   yLOG_note    ("call is local, within a single file");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "LFUNC"   );
      DEBUG_INPT   yLOG_value   ("LFUNC"     , rc);
      rc = ySCORE_stats_inc   (my.s_yscore, a_target->c_stats, "LCALL"   );
      DEBUG_INPT   yLOG_value   ("LCALL"     , rc);
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 2;
   }
   /*---(global/project)-----------------*/
   if (a_source->c_file->i_proj == a_target->c_file->i_proj) {
      DEBUG_INPT   yLOG_note    ("call is global, within the same project");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "GFUNC"   );
      DEBUG_INPT   yLOG_value   ("GFUNC"     , rc);
      rc = ySCORE_stats_inc   (my.s_yscore, a_target->c_stats, "GCALL"   );
      DEBUG_INPT   yLOG_value   ("GCALL"     , rc);
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 3;
   }
   /*---(external)-----------------------*/
   DEBUG_INPT   yLOG_note    ("call is outside project");
   rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "XFUNC"   );
   DEBUG_INPT   yLOG_value   ("XFUNC"     , rc);
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
CFLOW__debug            (tFUNC *a_source, char a_cat, char a_sub)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rc          =   "";
   char        x_style     =  '-';
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(grab style)---------------------*/
   x_style = ySCORE_stats_value (my.s_yscore, a_source->c_stats, "DSTYLE"  );
   /*---(handle category)----------------*/
   DEBUG_INPT   yLOG_char    ("a_cat"     , a_cat);
   switch (a_cat) {
   case 'D' :
      DEBUG_INPT   yLOG_note    ("debug long-style extern");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "DLONG"   );
      switch (x_style) {
      case  0  :  case '·' :  case '²' :  case 'l' :
         ySCORE_stats_set   (my.s_yscore, a_source->c_stats, "DSTYLE"  , 'l');
         break;
      case 's' :
         ySCORE_stats_set   (my.s_yscore, a_source->c_stats, "DSTYLE"  , '°');
         break;
      }
      break;
   case 'd' :
      DEBUG_INPT   yLOG_note    ("debug short-style extern");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "DSHORT"  );
      switch (x_style) {
      case  0  :  case '·' :  case '²' :  case 's' :
         ySCORE_stats_set   (my.s_yscore, a_source->c_stats, "DSTYLE"  , 's');
         break;
      case 'l' :
         ySCORE_stats_set   (my.s_yscore, a_source->c_stats, "DSTYLE"  , '°');
         break;
      }
      break;
      break;
   case 'ë' :
      DEBUG_INPT   yLOG_note    ("debug configuration extern");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "DCONF"   );
      break;
   case 'U' :
      DEBUG_INPT   yLOG_note    ("yURG extern");
      break;
   default  :
      DEBUG_INPT   yLOG_note    ("not a debug call, exiting");
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 0;
      break;
   }
   /*---(always)-------------------------*/
   rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "DFUNC"   );
   DEBUG_INPT   yLOG_value   ("DFUNC"     , rc);
   rc = ySCORE_stats_dec   (my.s_yscore, a_source->c_stats, "XFUNC"   );
   DEBUG_INPT   yLOG_value   ("XFUNC"     , rc);
   /*---(handle debug subs)--------------*/
   DEBUG_INPT   yLOG_char    ("a_sub"     , a_sub);
   if (strchr ("Ddë", a_cat) != NULL) {
      switch (a_sub) {
      case 'e' :
         DEBUG_INPT   yLOG_note    ("debug function entry");
         rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "DENTER"  );
         break;
      case 'x' :
         DEBUG_INPT   yLOG_note    ("debug function exit (normal)");
         rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "DEXIT"   );
         break;
      case 'r' :
         DEBUG_INPT   yLOG_note    ("debug function exit (warning)");
         rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "DEXITR"  );
         break;
      }
   }
   /*---(handle debug subs)--------------*/
   else {
      switch (a_sub) {
      case 'u' :
         DEBUG_INPT   yLOG_note    ("yURG system messages");
         rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "UMSG"    );
         break;
      case 'U' :
         DEBUG_INPT   yLOG_note    ("yURG system warnings");
         rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "UERR"    );
         break;
      case 'û' :
         DEBUG_INPT   yLOG_note    ("yURG configuration");
         rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "UCONF"   );
         break;
      default  :
         DEBUG_INPT   yLOG_note    ("not specificiall recordable");
         break;
      }
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
CFLOW__group            (tFUNC *a_source, char a_group)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rc          =   "";
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(handle category)----------------*/
   DEBUG_INPT   yLOG_char    ("a_group"   , a_group);
   switch (a_group) {
   case 'a' :
      DEBUG_INPT   yLOG_note    ("standard ansi-c");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "CSTD"    );
      break;
   case 'p' :
      DEBUG_INPT   yLOG_note    ("standard posix-c");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "POSIX"   );
      break;
   case 'x' :
      DEBUG_INPT   yLOG_note    ("extended-c");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "EXTEND"  );
      break;
   case 's' :
      DEBUG_INPT   yLOG_note    ("security related");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "SECURE"  );
      break;
   case 'C' :
      DEBUG_INPT   yLOG_note    ("heatherly core");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "CORE"    );
      break;
   case 'V' :
      DEBUG_INPT   yLOG_note    ("heatherly vi-keys");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "VIKEYS"  );
      break;
   case 'G' :
      DEBUG_INPT   yLOG_note    ("heatherly visual graphics");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "GRAPH"   );
      break;
   case 'O' :
      DEBUG_INPT   yLOG_note    ("heatherly other ylib");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "YLIB"    );
      break;
   case '~' :
      DEBUG_INPT   yLOG_note    ("heatherly solo libraries");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "SOLO"    );
      break;
   case '!' :
      DEBUG_INPT   yLOG_note    ("alien, third-party libraries");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "ALIEN"   );
      break;
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 0;
}

char
CFLOW__cstd             (tFUNC *a_source, char a_cat, char a_sub)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rc          =   "";
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(check library)------------------*/
   if (a_cat != 'C') {
      DEBUG_INPT   yLOG_note    ("not a core library extern call");
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(handle inputs)------------------*/
   switch (a_sub) {
   case 'i'  :
      DEBUG_INPT   yLOG_note    ("input by stdin");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "INPUT"   );
      break;
   case 'r'  :
      DEBUG_INPT   yLOG_note    ("input by text stream/file");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "INTXT"   );
      break;
   case 'R'  :
      DEBUG_INPT   yLOG_note    ("input by binary stream/file");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "INBIN"   );
      break;
   case 'ø'  :
      DEBUG_INPT   yLOG_note    ("input by yPARSE");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "IPARSE"  );
      break;
   }
   /*---(handle inputs)------------------*/
   switch (a_sub) {
   case 'o'  :
      DEBUG_INPT   yLOG_note    ("output by stdout/stderr");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "OUTPUT"  );
      break;
   case 'w'  :
      DEBUG_INPT   yLOG_note    ("output by text stream/file");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "OUTTXT"  );
      break;
   case 'W'  :
      DEBUG_INPT   yLOG_note    ("output by binary stream/file");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "OUTBIN"  );
      break;
   case 'ÿ'  :
      DEBUG_INPT   yLOG_note    ("output by yPARSE");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "OPARSE"  );
      break;
   }
   /*---(handle system)------------------*/
   switch (a_sub) {
   case 'm'  :
      DEBUG_INPT   yLOG_note    ("memory management");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "MEMORY"  );
      break;
   case 'p'  :
      DEBUG_INPT   yLOG_note    ("process management");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "PROCS"   );
      break;
   case 's'  :
      DEBUG_INPT   yLOG_note    ("operating-system calls");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "OPSYS"   );
      break;
   case 'f'  :
      DEBUG_INPT   yLOG_note    ("file-system management");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "FILSYS"  );
      break;
   case 't'  :
      DEBUG_INPT   yLOG_note    ("parallel execution");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "THREAD"  );
      break;
   case 'u'  : case 'g'  : case 'S'  :
      DEBUG_INPT   yLOG_note    ("security-related");
      /*> rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "SECURE"  );       <*/
      break;
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
CFLOW__biggies          (tFUNC *a_source, char a_cat, char a_sub)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rc          =    0;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(biggies)------------------------*/
   DEBUG_INPT   yLOG_char    ("a_cat"     , a_cat);
   switch (a_cat) {
   case 'N' :
      DEBUG_INPT   yLOG_note    ("curses (text interface) related");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "NCURSE"  );
      break;
   case 'X' :
      DEBUG_INPT   yLOG_note    ("x-windows (graphic interface) related");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "WINDOW"  );
      break;
   case 'O' :
      DEBUG_INPT   yLOG_note    ("opengl (graphic interface) related");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "OPENGL"  );
      break;
   case 'Y' :
      DEBUG_INPT   yLOG_note    ("opengl (graphic libraries) related");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "YGRAPH"  );
      break;
   default  :
      DEBUG_INPT   yLOG_note    ("other library related");
      rc = ySCORE_stats_inc   (my.s_yscore, a_source->c_stats, "OFUNC"   );
      break;
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                         main drivers                         ----===*/
/*====================------------------------------------====================*/
static void  o___DRIVER__________o () { return; }

char
CFLOW_from_file         (tPROJ *a_proj, tFILE *a_file, char a_ftype)
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   int         rc          =    0;
   char        x_output    [LEN_PATH]  = "";
   FILE       *f           = NULL;
   char        x_recd      [LEN_RECD]  = "";
   int         x_read      =    0;
   char        x_funcname  [LEN_TITLE] = "";
   char        x_defn      =   '-';
   char        x_filename  [LEN_TITLE] = "";
   int         x_line      =    0;
   tFUNC      *x_source    = NULL;
   tFUNC      *x_target    = NULL;
   tEXTERN    *x_extern    = NULL;
   int         c           =    0;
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
   /*---(generate ctags)-----------------*/
   rc = CFLOW__generate (a_file, x_output);
   DEBUG_INPT   yLOG_value   ("ctags"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   DEBUG_INPT   yLOG_info    ("x_output"   , x_output);
   /*---(open file)----------------------*/
   rc = yENV_open ("", x_output, 'r', &f);
   DEBUG_INPT   yLOG_value   ("open"       , rc);
   DEBUG_INPT   yLOG_point   ("f"          , f);
   --rce;  if (rc < 0 || f == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(process file)-------------------*/
   --rce;  while (1) {
      /*---(read record)-----------------*/
      rc = yENV_read (f, '-', '-', '-', '-', &x_read, NULL, x_recd, NULL, NULL);
      DEBUG_INPT   yLOG_value   ("read"       , rc);
      if (rc < 0) {
         rc = yENV_close (&f);
         DEBUG_INPT   yLOG_value   ("close"      , rc);
         DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
         return  rce;
      }
      if (rc == RC_DONE) {
         DEBUG_INPT   yLOG_note    ("hit end-of-file");
         break;
      }
      /*---(parse record)----------------*/
      rc = CFLOW__parse (x_recd, x_funcname, &x_defn, x_filename, &x_line);
      DEBUG_INPT   yLOG_value   ("parse"      , rc);
      if (rc     <  0)     continue;
      if (x_defn == '*')   continue;
      /*---(get pointers)----------------*/
      rc = CFLOW__pointers  (a_file, x_funcname, x_filename, x_line, &x_source, &x_target, &x_extern);
      DEBUG_INPT   yLOG_value   ("pointers"   , rc);
      if (rc     <  0)     continue;
      rc = 0;
      /*---(record scope)----------------*/
      if (rc == 0) {
         rc = CFLOW__scope   (x_source, x_target, x_extern);
         DEBUG_INPT   yLOG_value   ("scope"      , rc);
      }
      /*---(check debug)-----------------*/
      if (rc == 0) {
         rc = CFLOW__debug   (x_source, x_extern->t_cat, x_extern->t_sub);
         DEBUG_INPT   yLOG_value   ("debug"      , rc);
      }
      /*---(record group)----------------*/
      if (rc == 0) {
         rc = CFLOW__group   (x_source, x_extern->t_group);
         DEBUG_INPT   yLOG_value   ("scope"      , rc);
      }
      /*---(check cstd)------------------*/
      if (rc == 0) {
         rc = CFLOW__cstd    (x_source, x_extern->t_cat, x_extern->t_sub);
         DEBUG_INPT   yLOG_value   ("cstd"       , rc);
      }
      /*---(check other)-----------------*/
      if (rc == 0) {
         rc = CFLOW__biggies (x_source, x_extern->t_cat, x_extern->t_sub);
         DEBUG_INPT   yLOG_value   ("other"      , rc);
      }
      /*---(update)----------------------*/
      if (rc    >   0)   ++c;
      /*---(done)------------------------*/
   }
   /*---(close ctags file)---------------*/
   rc = yENV_close (&f);
   DEBUG_INPT   yLOG_value   ("close"      , rc);
   DEBUG_INPT   yLOG_point   ("f"          , f);
   --rce;  if (rc < 0 || f != NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   if (c > 99)  c = 99;
   return c;
}

char
CFLOW_gather            (tPROJ *a_proj, char c_graph)
{
   /*---(locals)-----------+-----+-----+-*/
   int         rc          =    0;
   rc = FILES_run_for_project (a_proj, CFLOW_from_file, c_graph);
   if (c_graph == 'y')  GRAPH_complete ();
   return rc;
}

