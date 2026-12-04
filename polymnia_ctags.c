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

#define  P_THEFT       \
   "if you knowingly violate the spirit of these ideas, i suspect you might¦"    \
   "find any number of freedom-minded hackers may take it quite personally ;)"

/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */
/*===[[ GNU GENERAL PUBLIC LICENSE (GPL) ]]===================================*/



/*´´·········1·········2·········3·········4·········5·········6·········7·········8  */
#define  P_OBJECTIVE   \
   "polymnia_tags.c is focused on requesting and parsing output from specific¦"       \
   "ctags commands as used by several aspects of polymnia, including functions,¦"     \
   "extenals, prototypes, and variables."

/*-----  ----------------  ·········1·········2·········3·········4·········5·········*/
#define  P_IMPORTANCE     "m (moderate) creates source data for several areas"
#define  P_COMPLEXITY     "m (moderate) important, but not overly complex"


/*
 *  f = function definitions
 *  l = local variables
 *  v = file/static variables
 *  x = extern variable definitions
 *  d = macro definitions
 *  z = parameters/arguments
 *
 *  h = included header files
 *  s = structure names
 *  m = structure members
 *  t = typedefs
 *
 *
 */



/*====================------------------------------------====================*/
/*===----                      create data file                        ----===*/
/*====================------------------------------------====================*/
static void  o___CREATE__________o () { return; }

char
CTAGS__generate         (char a_type, tFILE *a_file, char r_output [LEN_PATH], char c_file [LEN_PATH])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   int         rci         =    0;
   char       *x_valid     = "fvlxdpsmz";
   char       *p           = NULL;
   char        x_kind      [LEN_TERSE] = "";
   char        x_ext       [LEN_TERSE][LEN_TERSE] = { "funcs", "vars", "locals", "externs", "macros", "protos", "structs", "typedefs" };
   char        x_base      [LEN_HUND]  = "";
   char        x_source    [LEN_PATH]  = "";
   char        x_output    [LEN_PATH]  = "";
   char        x_cmd       [LEN_FULL]  = "";
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_output != NULL)  strcpy (r_output, "");
   /*---(quick-out)----------------------*/
   DEBUG_INPT   yLOG_char    ("a_type"    , a_type);
   if (a_type == 'X') {   /* global externals */
      DEBUG_INPT   yLOG_note    ("just set to global externals for load");
      if (r_output != NULL) {
         if (c_file == NULL)  ystrlcpy (r_output, F_EXTERN, LEN_PATH);
         else                 ystrlcpy (r_output, c_file  , LEN_PATH);
      }
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 1;
   }
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*> sprintf (x_source, "%s/%s", a_file->i_proj->j_dir, a_file->i_name);            <*/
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
   /*---(handle kind)--------------------*/
   DEBUG_INPT   yLOG_char    ("a_type"    , a_type);
   --rce;  if (a_type == 0) {
      DEBUG_INPT   yLOG_note    ("type null/zero");
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   if (a_type != 'V') {
      DEBUG_INPT   yLOG_info    ("x_valid"   , x_valid);
      p = strchr (x_valid, a_type);
      DEBUG_INPT   yLOG_point   ("p"         , p);
      --rce;  if (p == NULL) {
         DEBUG_INPT   yLOG_note    ("type not allowed");
         DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
         return rce;
      }
      sprintf (x_kind, "%c", a_type);
      sprintf (x_output, "%s/%s.%s", a_file->i_proj->j_dir, x_base, x_ext [p - x_valid]);
   } else {
      strcpy  (x_kind, "sxvmdlz");
      sprintf (x_output, "%s/%s.%s", a_file->i_proj->j_dir, x_base, "locals");
   }
   DEBUG_INPT   yLOG_info    ("x_kind"    , x_kind);
   DEBUG_INPT   yLOG_info    ("x_output"  , x_output);
   /*---(handle)-------------------------*/
   sprintf (x_cmd, "ctags  --language-force=c -x --sort=no --extras=+F --c-kinds=%s   %s > %s  2> /dev/null", x_kind, x_source, x_output);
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
CTAGS__parse            (char a_recd [LEN_RECD], char r_name [LEN_TITLE], char r_type [LEN_TERSE], int *r_line, char r_file [LEN_TITLE], char r_detail [LEN_RECD])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char        x_recd      [LEN_RECD]  = "";
   char        x_name      [LEN_TITLE] = "";
   char        x_type      [LEN_TERSE] = "";
   char        x_detail    [LEN_RECD]  = "";
   int         x_line      =    0;
   char        x_file      [LEN_TITLE] = "";
   char       *p           = NULL;
   char       *q           =  " ";
   char       *s           = NULL;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_name   != NULL)  strcpy (r_name  , "");
   if (r_type   != NULL)  strcpy (r_type  , "");
   if (r_line   != NULL)  *r_line = -1;
   if (r_file   != NULL)  strcpy (r_file  , "");
   if (r_detail != NULL)  strcpy (r_detail, "");
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_recd"    , a_recd);
   --rce;  if (a_recd == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(prepare)---------------------*/
   ystrlcpy (x_recd, a_recd, LEN_RECD);
   /*---(get function)-------------------*/
   p = strtok_r (x_recd, q, &s);
   DEBUG_INPT   yLOG_point   ("p (name)"  , p);
   --rce;  if (p == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   ystrlcpy (x_name, p, LEN_TITLE);
   DEBUG_INPT   yLOG_info    ("x_name"    , x_name);
   /*---(get type)-----------------------*/
   p = strtok_r (NULL  , q, &s);
   DEBUG_INPT   yLOG_point   ("p (type)"  , p);
   --rce;  if (p == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   ystrlcpy (x_type, p, LEN_TERSE);
   DEBUG_INPT   yLOG_info    ("x_type"    , x_type);
   /*---(line)---------------------------*/
   p = strtok_r (NULL  , q, &s);
   DEBUG_INPT   yLOG_point   ("p (line)"  , p);
   --rce;  if (p == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   x_line = atoi (p);
   DEBUG_INPT   yLOG_value   ("x_line"    , x_line);
   --rce;  if (x_line <= 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(get file)-----------------------*/
   p = strtok_r (NULL  , q, &s);
   DEBUG_INPT   yLOG_point   ("p (file)"  , p);
   --rce;  if (p == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   yENV_name_split (p, NULL, NULL, x_file);
   DEBUG_INPT   yLOG_info    ("x_file"    , x_file);
   /*---(get detail)---------------------*/
   p = strtok_r (NULL  , "", &s);
   DEBUG_INPT   yLOG_point   ("p (file)"  , p);
   --rce;  if (p == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   ystrlcpy (x_detail, p, LEN_RECD);
   DEBUG_INPT   yLOG_info    ("x_detail"  , x_detail);
   /*---(save-back)----------------------*/
   if (r_name   != NULL)  ystrlcpy (r_name  , x_name  , LEN_TITLE);
   if (r_type   != NULL)  ystrlcpy (r_type  , x_type  , LEN_TERSE);
   if (r_line   != NULL)  *r_line = x_line;
   if (r_file   != NULL)  ystrlcpy (r_file  , x_file  , LEN_TITLE);
   if (r_detail != NULL)  ystrlcpy (r_detail, x_detail, LEN_RECD);
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

/*> #define   POLY_CTAGS      "!Pa·D·S>·Xvl"                                          <*/
/*> #define   POLY_VARS       "a·D·S>·Xvl"                                            <*/

char
CTAGS__type             (char a_ftype, char a_type [LEN_TERSE], char a_detail [LEN_RECD], char *r_type, char *r_scope)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        x_type      =  '-';
   char        x_scope     =  '-';
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_type  != NULL)  *r_type  = x_type;
   if (r_scope != NULL)  *r_scope = x_scope;
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_char    ("a_ftype"   , a_ftype);
   --rce;  if (a_ftype  == 0    || strchr ("chvm", a_ftype) == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_point   ("a_type"    , a_type);
   --rce;  if (a_type   == NULL || a_type   [0] == '\0') {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("a_type"    , a_type);
   DEBUG_INPT   yLOG_point   ("a_detail"  , a_detail);
   --rce;  if (a_detail == NULL || a_detail [0] == '\0') {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("a_detail"  , a_detail);
   /*---(identify)-----------------------*/
   --rce;  switch (a_type [0]) {
   case 'f'  :
      DEBUG_INPT   yLOG_note    ("f) function type");
      /* ctags -f, "function"  function definition */
      if (strchr ("cvm", a_ftype) == NULL)  break;
      if      (strcmp (a_type, "function" ) == 0)  x_type = '!';
      break;
   case 'p'  :
      DEBUG_INPT   yLOG_note    ("p) prototype/parameter type");
      /* ctags -p, "prototype" function prototype definition */
      if      (strcmp (a_type, "prototype") == 0)  x_type = 'P';
      /* ctags -z, "parameter" function parameter/argument definition */
      else if (strcmp (a_type, "parameter") == 0) {
         if (strchr ("cvm", a_ftype) != NULL)  x_type = 'a';
      }
      break;
   case 'm'  :
      DEBUG_INPT   yLOG_note    ("m) macro/member type");
      /* ctags -d, "macro"     macro definitions */
      if      (strcmp (a_type, "macro"    ) == 0)  x_type = 'D';
      /* ctags -m, "member"    structure member definitions */
      else if (strcmp (a_type, "member"   ) == 0)  x_type = '>';
      break;
   case 's'  :
      DEBUG_INPT   yLOG_note    ("s) struct type");
      /* ctags -s, "struct"    structure definitions */
      if      (strcmp (a_type, "struct"   ) == 0)  x_type = 'S';
      break;
   case 'e'  :
      DEBUG_INPT   yLOG_note    ("e) external var type");
      /* ctags -x, "externvar" external variable definition */
      if (a_ftype != 'h')  break;
      if      (strcmp (a_type, "externvar") == 0)  x_type = 'X';
      break;
   case 'v'  :
      DEBUG_INPT   yLOG_note    ("e) file/static variable type");
      /* ctags -v, "variable"  file/static variable definition */
      if (strchr ("cvm", a_ftype) == NULL)  break;
      if      (strcmp (a_type, "variable" ) == 0) {
         if (strstr (a_detail, "static") != 0)     x_type = 'v';
      }
      break;
   case 'l'  :
      DEBUG_INPT   yLOG_note    ("l) local variable type");
      /* ctags -l, "local"     function/local variable definition */
      if (strchr ("cvm", a_ftype) == NULL)  break;
      if      (strcmp (a_type, "local"    ) == 0)  x_type = 'l';
      break;
   default   :
      DEBUG_INPT   yLOG_note    ("no type handler found");
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
      break;
   }
   /*---(trouble)------------------------*/
   DEBUG_INPT   yLOG_char    ("x_type"    , x_type);
   --rce;  if (strchr ("!PaD>SXvl", x_type) == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(assign scope)-------------------*/
   if      (strchr ("la", x_type) != NULL)  x_scope = '-';
   else if (a_ftype != 'h')                 x_scope = 'f';
   else                                     x_scope = 'g';
   DEBUG_INPT   yLOG_char    ("x_scope"   , x_scope);
   /*---(save-back)----------------------*/
   if (r_type  != NULL)  *r_type  = x_type;
   if (r_scope != NULL)  *r_scope = x_scope;
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                         main drivers                         ----===*/
/*====================------------------------------------====================*/
static void  o___DRIVER__________o () { return; }

char
CTAGS_driver            (tFILE *a_file, char a_type, void *e_handler (), char c_file [LEN_PATH])
{
   /*---(locals)-----------+-----+-----+-*/
   int         rc          =    0;
   char        rce         =  -10;
   char        x_output    [LEN_PATH]  = "";
   FILE       *f           = NULL;
   char        x_recd      [LEN_RECD]  = "";
   int         x_read      =    0;
   char        x_name      [LEN_TITLE] = "";
   char        x_dtype     [LEN_TERSE] = "";
   int         x_line      =    0;
   char        x_fname     [LEN_TITLE] = "";
   char        x_detail    [LEN_RECD]  = "";
   char        x_type      =  '-';
   char        x_scope     =  '-';
   char      (*x_handler)   (tFILE *a_file, char a_name [LEN_TITLE], char a_type, char a_scope, int a_line, char a_fname [LEN_TITLE], char a_detail [LEN_RECD]);
   int         c           =    0;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(generate ctags)-----------------*/
   rc = CTAGS__generate (a_type, a_file, x_output, c_file);
   DEBUG_INPT   yLOG_value   ("ctags"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   DEBUG_INPT   yLOG_info    ("x_output"   , x_output);
   /*---(open ctags file)----------------*/
   rc = yENV_open ("", x_output, 'r', &f);
   DEBUG_INPT   yLOG_value   ("open"       , rc);
   DEBUG_INPT   yLOG_point   ("f"          , f);
   --rce;  if (rc < 0 || f == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(prepare)------------------------*/
   x_handler = e_handler;
   DEBUG_INPT   yLOG_point   ("x_handler"  , x_handler);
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
      rc = CTAGS__parse (x_recd, x_name, x_dtype, &x_line, x_fname, x_detail);
      DEBUG_INPT   yLOG_value   ("parse"      , rc);
      if (rc < 0) {
         DEBUG_INPT   yLOG_note    ("unparseable, continue");
         continue;
      }
      /*---(detirmine type)--------------*/
      if (a_type != 'X')   rc = CTAGS__type (a_file->i_type, x_dtype, x_detail, &x_type, &x_scope);
      else                 rc = CTAGS__type ('h'           , x_dtype, x_detail, &x_type, &x_scope);
      DEBUG_INPT   yLOG_value   ("type"       , rc);
      if (rc < 0) {
         DEBUG_INPT   yLOG_note    ("type unknown, continue");
         continue;
      }
      /*---(handle ctag)-----------------*/
      if (x_handler != NULL) {
         rc = x_handler (a_file, x_name, x_type, x_scope, x_line, x_fname, x_detail);
         DEBUG_INPT   yLOG_value   ("handle"     , rc);
         ++c;
      } else {
         DEBUG_INPT   yLOG_note    ("no handler assigned");
      }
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

