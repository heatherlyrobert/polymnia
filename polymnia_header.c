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
   "polymnia_header.c is focused solely on gathering and reporting informational¦"    \
"header data from source code which provides primarily narritive, but critical,¦"  \
"information on the nature, scope, objective, and implementation of the project"

/*-----  ----------------  ·········1·········2·········3·········4·········5·········*/
#define  P_IMPORTANCE     "´ (low)      useful, but not required to run"
#define  P_COMPLEXITY     "´ (low)      primarily string data handling"



static tPROJ   s_place;
static tFILE   s_pfile;



const struct {
   uchar       h_abbr;
   char        h_name        [LEN_LABEL];
   char        h_label       [LEN_LABEL];
   char        h_desc        [LEN_DESC];
   char        h_where;                    /* P) priv header, h) headers-only, c) c-source-only, B) headers and source      */
   char        h_type;                     /* °) critical, ´) elsewhere, g/h) standard, ·/-) non-critical */
   long        h_offset;
   short       h_min;
   short       h_low;
   short       h_high;                     /* high is also the reporting width */
   short       h_max;
   short       h_store;
} static s_header [LEN_HUND] = {
   /*-------base------------label------------description-------------------------where--type--offset------------------------------------------------min--low--hig--max-store--------------*/
   { 'N' , "´"             , "proj_name"    , "project name"                    , 'P' , '°' , (long) &(s_place.j_name       [0]) - (long) &s_place,   1,   4,  15,  30, LEN_TITLE         },
   { 'D' , "´"             , "proj_dir"     , "project directory"               , 'P' , '°' , (long) &(s_place.j_dir        [0]) - (long) &s_place,   1,   4,  70, 100, LEN_HUND          },
   {  1  , ""              , ""             , ""                                , '·' , '·' , -1                                                  ,   0,   0,   0,   0, 0                 },
   /*-------master----------label------------description-------------------------where--type--offset------------------------------------------------min--low--hig--max-store--------------*/
   { 'f' , "P_FOCUS"       , "focus"        , "functional focus"                , 'P' , '°' , (long) &(s_place.j_focus      [0]) - (long) &s_place,   5,  10,  30,  50, LEN_DESC          },
   { 'n' , "P_NICHE"       , "niche"        , "niche within focus"              , 'P' , '°' , (long) &(s_place.j_niche      [0]) - (long) &s_place,   5,  10,  30,  50, LEN_DESC          },
   { 's' , "P_SUBJECT"     , "subject"      , "short purpose statement"         , 'P' , '°' , (long) &(s_place.j_subject    [0]) - (long) &s_place,  10,  20,  30,  50, LEN_DESC          },
   { 'p' , "P_PURPOSE"     , "purpose"      , "longer purpose statement"        , 'P' , '°' , (long) &(s_place.j_purpose    [0]) - (long) &s_place,  10,  30,  70, 100, LEN_HUND          },
   {  1  , ""              , ""             , ""                                , '·' , '·' , -1                                                  ,   0,   0,   0,   0, 0                 },
   /*-------greek-----------label------------description-------------------------where--type--offset------------------------------------------------min--low--hig--max-store--------------*/
   { 'ê' , "P_NAMESAKE"    , "namesake"     , "greek pantheon sponsor"          , 'P' , '°' , (long) &(s_place.j_namesake   [0]) - (long) &s_place,  10,  20,  40, 100, LEN_HUND          },
   { '÷' , "P_PRONOUNCE"   , "pronounce"    , "arapabet namesake guide"         , 'P' , '°' , (long) &(s_place.j_pronounce  [0]) - (long) &s_place,   0,   5,  30,  30, LEN_TITLE         },
   { 'î' , "P_HERITAGE"    , "heritage"     , "longer description of god"       , 'P' , '°' , (long) &(s_place.j_heritage   [0]) - (long) &s_place,  10,  30,  70, 100, LEN_HUND          },
   { 'é' , "P_BRIEFLY"     , "briefly"      , "short description of god"        , 'P' , '°' , (long) &(s_place.j_briefly    [0]) - (long) &s_place,   0,  20,  30,  30, LEN_TITLE         },
   { 'ð' , "P_IMAGERY"     , "imagery"      , "description of the god"          , 'P' , '°' , (long) &(s_place.j_imagery    [0]) - (long) &s_place,  10,  30,  70, 100, LEN_HUND          },
   { 'ø' , "P_REASON"      , "reason"       , "reason patronage makes sense"    , 'P' , '°' , (long) &(s_place.j_reason     [0]) - (long) &s_place,  10,  30,  70, 100, LEN_HUND          },
   {  1  , ""              , ""             , ""                                , '·' , '·' , -1                                                  ,   0,   0,   0,   0, 0                 },
   /*-------oneline---------label------------description-------------------------where--type--offset------------------------------------------------min--low--hig--max-store--------------*/
   { 'ö' , "P_ONELINE"     , "oneline"      , "reporting suppmary line"         , 'P' , '°' , (long) &(s_place.j_oneline    [0]) - (long) &s_place,  40,  50,  70, 100, LEN_HUND          },
   {  1  , ""              , ""             , ""                                , '·' , '·' , -1                                                  ,   0,   0,   0,   0, 0                 },
   /*-------location--------label------------description-------------------------where--type--offset------------------------------------------------min--low--hig--max-store--------------*/
   { 'd' , "P_HOMEDIR"     , "homedir"      , "project source directory"        , 'P' , '°' , (long) &(s_place.j_homedir    [0]) - (long) &s_place,   1,   4,  70, 100, LEN_HUND          },
   { 'b' , "P_BASENAME"    , "progname"     , "run-time executable name"        , 'P' , '°' , (long) &(s_place.j_progname   [0]) - (long) &s_place,   1,   4,  20,  30, LEN_TITLE         },
   { 'f' , "P_FULLPATH"    , "fullpath"     , "installed location"              , 'P' , '°' , (long) &(s_place.j_fullpath   [0]) - (long) &s_place,  10,  20,  70, 100, LEN_HUND          },
   { 's' , "P_SUFFIX"      , "suffix"       , "data file suffix"                , 'P' , '°' , (long) &(s_place.j_suffix     [0]) - (long) &s_place,   0,   3,   6,  20, LEN_LABEL         },
   { 'c' , "P_CONTENT"     , "content"      , "data file content description"   , 'P' , '°' , (long) &(s_place.j_content    [0]) - (long) &s_place,   0,  15,  30,  30, LEN_TITLE         },
   {  1  , ""              , ""             , ""                                , '·' , '·' , -1                                                  ,   0,   0,   0,   0, 0                 },
   /*-------chars-----------label------------description-------------------------where--type--offset------------------------------------------------min--low--hig--max-store--------------*/
   { 's' , "P_SYSTEM"      , "system"       , "operating systems required"      , 'P' , '°' , (long) &(s_place.j_systems    [0]) - (long) &s_place,   1,  10,  70, 100, LEN_HUND          },
   { 'l' , "P_LANGUAGE"    , "language"     , "computer programming language"   , 'P' , '°' , (long) &(s_place.j_language   [0]) - (long) &s_place,   1,  10,  70, 100, LEN_HUND          },
   { 'c' , "P_COMPILER"    , "compiler"     , "specific compiler version"       , 'P' , '°' , (long) &(s_place.j_compiler   [0]) - (long) &s_place,   0,   3,  20,  20, LEN_LABEL         },
   { 'z' , "P_CODESIZE"    , "codesize"     , "general size note"               , 'P' , '°' , (long) &(s_place.j_codesize   [0]) - (long) &s_place,  10,  10,  60, 100, LEN_HUND          },
   {  1  , ""              , ""             , ""                                , '·' , '·' , -1                                                  ,   0,   0,   0,   0, 0                 },
   /*-------depends---------label------------description-------------------------where--type--offset------------------------------------------------min--low--hig--max-store--------------*/
   { 'D' , "P_DEPSTDC"     , "dep_stdc"     , "standard-c libraries"            , 'P' , '°' , (long) &(s_place.j_dep_cstd   [0]) - (long) &s_place,   0,   0,  70, 100, LEN_HUND          },
   { 'P' , "P_DEPPOSIX"    , "dep_posix"    , "posix-c libraries"               , 'P' , '°' , (long) &(s_place.j_dep_posix  [0]) - (long) &s_place,   0,   0,  70, 100, LEN_HUND          },
   { 'X' , "P_DEPEXTEND"   , "dep_extend"   , "common extended libraries"       , 'P' , '°' , (long) &(s_place.j_dep_extend [0]) - (long) &s_place,   0,   0,  70, 100, LEN_HUND          },
   { 'S' , "P_DEPSECURE"   , "dep_secure"   , "linux/unix security related"     , 'P' , '°' , (long) &(s_place.j_dep_secure [0]) - (long) &s_place,   0,   0,  70, 100, LEN_HUND          },
   { 'C' , "P_DEPCORE"     , "dep_core"     , "heatherly core libraries"        , 'P' , '°' , (long) &(s_place.j_dep_core   [0]) - (long) &s_place,   0,   0,  70, 100, LEN_HUND          },
   { 'V' , "P_DEPVIKEY"    , "dep_vikey"    , "heatherly vi-keys libraries"     , 'P' , '°' , (long) &(s_place.j_dep_vikey  [0]) - (long) &s_place,   0,   0,  70, 100, LEN_HUND          },
   { 'O' , "P_DEPOTHER"    , "dep_other"    , "all other libraries"             , 'P' , '°' , (long) &(s_place.j_dep_other  [0]) - (long) &s_place,   0,   0,  70, 100, LEN_HUND          },
   { 'G' , "P_DEPGRAPH"    , "dep_graph"    , "heatherly visual libraries"      , 'P' , '°' , (long) &(s_place.j_dep_graph  [0]) - (long) &s_place,   0,   0,  70, 100, LEN_HUND          },
   { 'S' , "P_DEPSOLO"     , "dep_solo"     , "heatherly solo/uver libraries"   , 'P' , '°' , (long) &(s_place.j_dep_solo   [0]) - (long) &s_place,   0,   0,  70, 100, LEN_HUND          },
   { 'A' , "P_DEPALIEN"    , "dep_alien"    , "third-party libraries"           , 'P' , '°' , (long) &(s_place.j_dep_alien  [0]) - (long) &s_place,   0,   0,  70, 100, LEN_HUND          },
   {  1  , ""              , ""             , ""                                , '·' , '·' , -1                                                  ,   0,   0,   0,   0, 0                 },
   /*-------when------------label------------description-------------------------where--type--offset------------------------------------------------min--low--hig--max-store--------------*/
   { 'a' , "P_AUTHOR"      , "author"       , "primary programmer name"         , 'P' , '°' , (long) &(s_place.j_author     [0]) - (long) &s_place,   5,  10,  30,  30, LEN_TITLE         },
   { 'c' , "P_CREATED"     , "created"      , "data first created"              , 'P' , '°' , (long) &(s_place.j_created    [0]) - (long) &s_place,   4,   7,  20,  20, LEN_LABEL         },
   {  1  , ""              , ""             , ""                                , '·' , '·' , -1                                                  ,   0,   0,   0,   0, 0                 },
   /*-------version---------label------------description-------------------------where--type--offset------------------------------------------------min--low--hig--max-store--------------*/
   { 'x' , "P_VERMAJOR"    , "vermajor"     , "major version explanation"       , 'P' , '°' , (long) &(s_place.j_vermajor   [0]) - (long) &s_place,   4,  15,  70, 100, LEN_HUND          },
   { 'n' , "P_VERMINOR"    , "verminor"     , "minor version explanation"       , 'P' , '°' , (long) &(s_place.j_verminor   [0]) - (long) &s_place,   4,  15,  70, 100, LEN_HUND          },
   { 'v' , "P_VERNUM"      , "vernum"       , "specific vertion number"         , 'P' , '°' , (long) &(s_place.j_vernum     [0]) - (long) &s_place,   4,   4,   4,  20, LEN_LABEL         },
   { 't' , "P_VERTXT"      , "vertxt"       , "specific version description"    , 'P' , '°' , (long) &(s_place.j_vertxt     [0]) - (long) &s_place,  10,  20,  70, 100, LEN_HUND          },
   {  1  , ""              , ""             , ""                                , '·' , '·' , -1                                                  ,   0,   0,   0,   0, 0                 },
   /*-------warranty--------label------------description-------------------------where--type--offset------------------------------------------------min--low--hig--max-store--------------*/
   { 'c' , "···"           , "copyright"    , "identifying the owner"           , 'P' , 'g' , (long) &(s_place.j_copyright  [0]) - (long) &s_place,   1,   1,  70, 100, LEN_LABEL         },
   { 'l' , "···"           , "license"      , "code is gpl licensed"            , 'P' , 'g' , (long) &(s_place.j_license    [0]) - (long) &s_place,   1,   1, 200, 250, LEN_LABEL         },
   { 'c' , "···"           , "copyleft"     , "derivatives free and open"       , 'P' , 'g' , (long) &(s_place.j_copyleft   [0]) - (long) &s_place,   1,   1, 200, 250, LEN_LABEL         },
   { 'i' , "···"           , "include"      , "derivatives must include text"   , 'P' , 'g' , (long) &(s_place.j_include    [0]) - (long) &s_place,   1,   1, 200, 250, LEN_LABEL         },
   { 'a' , "···"           , "as_is"        , "no one liable for any damages"   , 'P' , 'g' , (long) &(s_place.j_as_is      [0]) - (long) &s_place,   1,   1, 200, 250, LEN_LABEL         },
   { 't' , "···"           , "theft"        , "thoughts on cheating"            , 'P' , 'g' , (long) &(s_place.j_theft      [0]) - (long) &s_place,   1,   1, 200, 250, LEN_LABEL         },
   {  1  , "···"           , ""             , ""                                , '·' , '·' , -1                                                  ,   0,   0,   0,   0, 0                 },
   /*-------files-----------label------------description-------------------------where--type--offset------------------------------------------------min--low--hig--max-store--------------*/
   { 'o' , "···"           , "objective"    , "file-specific objective"         , 'c' , 'f' , (long) &(s_place.j_objective  [0]) - (long) &s_place,   0,   0,  70, 100, LEN_LABEL         },
   { 'c' , "···"           , "importance"   , "how important is this code"      , 'c' , 'f' , (long) &(s_place.j_importance [0]) - (long) &s_place,   0,   0,  70, 100, LEN_LABEL         },
   { 'c' , "···"           , "complexity"   , "how hard is it to maintain"      , 'c' , 'f' , (long) &(s_place.j_complexity [0]) - (long) &s_place,   0,   0,  70, 100, LEN_LABEL         },
   {  1  , "···"           , ""             , ""                                , '·' , '·' , -1                                                  ,   0,   0,   0,   0, 0                 },
   /*-------extra-----------label------------description-------------------------where--type--offset------------------------------------------------min--low--hig--max-store--------------*/
   { 'p' , "P_PRIORITY"    , "priority"     , "programming priorities"          , 'P' , 'p' , (long) &(s_place.j_priority   [0]) - (long) &s_place,   1,   1,  70, 100, LEN_LABEL         },
   { 'p' , "P_PRINCIPLE"   , "principle"    , "call to action"                  , 'P' , 'p' , (long) &(s_place.j_principal  [0]) - (long) &s_place,   1,   1,  70, 100, LEN_LABEL         },
   { 'r' , "P_REMINDER"    , "reminder"     , "just so you know"                , 'P' , 'p' , (long) &(s_place.j_reminder   [0]) - (long) &s_place,   1,   1,  70, 100, LEN_LABEL         },
   { 'd' , "P_DISCLAIM"    , "disclaim"     , "programming disclaimer"          , 'P' , 'p' , (long) &(s_place.j_disclaim   [0]) - (long) &s_place,   1,   1, 200, 250, LEN_LABEL         },
   {  1  , ""              , ""             , ""                                , '·' , '·' , -1                                                  ,   0,   0,   0,   0, 0                 },
   /*-------why-------------label------------description-------------------------where--type--offset------------------------------------------------min--low--hig--max-store--------------*/
   { 'B' , "P_BOTHER"      , "bother"       , "why do anything?"                , 'P' , '-' , (long) &(s_place.j_bother     [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   { 'C' , "P_COVERS"      , "covers"       , "what's the overall niche?"       , 'P' , '-' , (long) &(s_place.j_covers     [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   { 'S' , "P_SUBDISC"     , "sub-disc"     , "what are the niche sub-parts?"   , 'P' , '-' , (long) &(s_place.j_subdisc    [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   { 'C' , "P_CURRENT"     , "current"      , "current state-of-play"           , 'P' , '-' , (long) &(s_place.j_current    [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   { 'V' , "P_VALUE"       , "value"        , "benefit of getting this right"   , 'P' , '-' , (long) &(s_place.j_value      [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   { 'F' , "P_FEAR"        , "fear"         , "are there overriding needs?"     , 'P' , '-' , (long) &(s_place.j_fear       [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   { 'M' , "P_MISSING"     , "missing"      , "current state gets what wrong"   , 'P' , '-' , (long) &(s_place.j_missing    [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   { 'K' , "P_KEEPING"     , "keeping"      , "current state gets what right"   , 'P' , '-' , (long) &(s_place.j_keeping    [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   { 'P' , "P_PERK"        , "perk"         , "benefit of building custom"      , 'P' , '-' , (long) &(s_place.j_perk       [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   {  1  , ""              , ""             , ""                                , '·' , '·' , -1                                                  ,   0,   0,   0,   0, 0                 },
   /*-------what------------label------------description-------------------------where--type--offset------------------------------------------------min--low--hig--max-store--------------*/
   { 'S' , "P_SCOPE"       , "scope"        , "scope of this solution"          , 'P' , '-' , (long) &(s_place.j_scope      [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   { 'A' , "P_ACCEPT"      , "accepted"     , "accepted objectives"             , 'P' , '-' , (long) &(s_place.j_accept     [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   { 'R' , "P_REJECT"      , "rejected"     , "rejected objectives"             , 'P' , '-' , (long) &(s_place.j_reject     [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   { 'A' , "P_ASSUME"      , "assume"       , "environmental assumptions"       , 'P' , '-' , (long) &(s_place.j_assume     [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   { 'A' , "P_ALWAYS"      , "always"       , "universal objectives"            , 'P' , '-' , (long) &(s_place.j_always     [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   { '*' , "P_SUMMARY"     , "summary"      , "project summary"                 , 'P' , '-' , (long) &(s_place.j_summary    [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   { 'D' , "P_DANGERS"     , "dangers"      , "potential trouble with project"  , 'P' , '-' , (long) &(s_place.j_dangers    [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   { 'G' , "P_GREEK"       , "greek"        , "longer greek heritage"           , 'P' , '-' , (long) &(s_place.j_greek      [0]) - (long) &s_place,   1,   1, 300, 500, LEN_LABEL         },
   {  1  , ""              , ""             , ""                                , '·' , '·' , -1                                                  ,   0,   0,   0,   0, 0                 },
   /*-------grade-----------label------------description-------------------------where--type--offset------------------------------------------------min--low--hig--max-store--------------*/
   { ' ' , "···"           , "GRADE"        , "final rating on headers"         , '·' , '-' , (long) &(s_place.j_grade      [0]) - (long) &s_place,   0,   0,   0,   0, LEN_HUND          },
   /*-------end-------------label------------description-------------------------where--type--offset------------------------------------------------min--low--hig--max-store--------------*/
   {  0  , "end-of-list"   , ""             , ""                                , '·' , '·' , -1                                                  ,   0,   0,   0,   0, 0                 },
};

/*>  GYGES                                                                             <* 
 *
 *> .B definition (D).                                                                 <* 
 *> spreadsheets are a modern adaptation of ancient columnar ledgers used              <* 
 *> by accountants, bookkeepers, engineers, quartermasters, warehousemen, and          <* 
 *> statisticians.  they allow control, order, and analysis in situations beyond       <* 
 *> simple counting.                                                                   <* 
 *>                                                                                    <* 
 *> .B what the hell (?).                                                              <* 
 *> i am tackling this problem set because it is fantasically hard, fully              <* 
 *> interactive, well understood, and has been mastered by commercial companies.       <* 
 *> it will cause me to learn a ton and be weighed and measured clearly ];>            <* 
 *> no hiding, no bitching out.                                                        <* 
 *>                                                                                    <* 
 *> .B situation (S).                                                                  <* 
 *> spreadsheets are a modern wonder of interactive calculation, iterative design,     <* 
 *> and complex analysis which can be quite reasonably and economically placed in      <* 
 *> the hands of non-technical users.  they are fantastic and realistic empowerment.   <* 
 *>                                                                                    <* 
 *> .B complication (C).                                                               <* 
 *> raging acceptance led to uncontrolled creeping featurism and kitchen-sink          <* 
 *> capabilities -- replacing everything from todo lists, graphing, database           <* 
 *> management and some production systems.  these systems are now fat, expensive,     <* 
 *> and hard to use efficiently.                                                       <* 
 *>                                                                                    <* 
 *> .B problem (P).                                                                    <* 
 *> spreadsheets are now simply magic -- too many capabilities and flexility           <* 
 *> combined intersecting complex problems and spaghetti solutions.  none of the       <* 
 *> safety, debugging, and testing seem to apply.  i need more -- a fast, light,       <* 
 *> adaptable, portable solution.                                                      <* 
 *>                                                                                    <* 
 *> .B my solution (M).                                                                <* 
 *> tight, keyboard-centric, power-user focused custom solution.  do one thing         <* 
 *> and do it well.  pare back funtionality to a core feature set which can be         <* 
 *> fully understood and tested, hand off non-core to other tools, and make the        <* 
 *> interface more productive.                                                         <* 
 *>                                                                                    <* 
 *> .B target user (T).                                                                <* 
 *> very technical, well-versed, power user.                                           <* 
 *>                                                                                    <* 
 *> .B accepted functionality (a).                                                     <* 
 *>    -- conceptual framework of cells within sheets, within tabs                     <* 
 *>    -- full vi-keys support and a majority of vi/vim features                       <* 
 *>    -- console/terminal formatting to enforce value and focus                       <* 
 *>    -- full set of mathmatical operators for functions                              <* 
 *>    -- full set of core functions, as in lotus, visicalc, and excel                 <* 
 *>    -- dependency-graph calculation method to avoid issues                          <* 
 *>    -- cell coloring for interpretation and dependency-awareness                    <* 
 *>    -- compile calculations to byte-code for speed                                  <* 
 *>    -- fully scriptable using the same commands                                     <* 
 *>                                                                                    <* 
 *> .B rejected functionality (r).                                                     <* 
 *>    -- mouse and touchscreen (fuck off)                                             <* 
 *>    -- any formatting other than alignment and numerical                            <* 
 *>    -- graphing or visual analyses (integrate with other tools)                     <* 
 *>    -- importing or exporting of special formats (like xls, etc)                    <* 
 *>    -- large data tables (which should be in a controlled database)                 <* 
 *>    -- data sorting and filtering (again, database)                                 <* 
 *>    -- reporting and printing (just not a spreadsheet thing)                        <* 
 *>    -- cell notes to provide details                                                <* 
 *>    -- text wrapping (learn word processors or databases)                           <* 
 *>    -- variable number of arguments for functions (rare, ambiguous)                 <* 
 *>    -- any functions that spit out multiple cells                                   <* 
 *>                                                                                    <* 
 *> .B as always, all my applications must (#).                                        <* 
 *>    -- run on any linux box from raspberry to cray                                  <* 
 *>    -- stay focused, small, tight, reliable, and secure                             <* 
 *>    -- forgo sloppy, kitchen-sink languages, like python, java, or perl             <* 
 *>    -- stay away from dependency on external code libraries, like boost             <* 
 *>    -- only human-readable, 7-bit safe, ascii streams (not database)                <* 
 *>    -- have dedicated, maintained, automated unit testing                           <* 
*>    -- provide either detailed reporting or logging for debugging                   <* 
*>    -- use secure communications between systems where required                     <* 
*>    -- clean, clean code so i can maintain after long absences                      <* 
*>    -- no international, multi-lang, multi-byte support (freaking ever)             <* 
*>    -- one-hundred percent keyboard driven and centric                              <* 
*>    -- operate using modes and windows/panels like vi/vim                           <* 
*>    -- follow the yVIKEYS standard to the letter                                    <* 
*>    -- all tables must be self describing with labels and queries                   <* 
*>    -- all data structures must include dumps, reports, and audits                  <* 
*>                                                                                    <*/

/*>                                                                                   <* 
 *> yENV
 *> a) situation       .                                                              <* 
 *> b) legacy answer   .                                                              <* 
 *> c) complication    .                                                              <* 
 *> d) reaction        .                                                              <* 
 *> e) answer          .                                                              <* 
 *> f) focus           .                                                              <* 
 *> g) value           .                                                              <* 
 *> h) requirements    .                                                              <* 
 *> i) warnings        .                                                              <* 
 *> j) alternatives    .                                                              <* 
 *> k) decision        .                                                              <* 
 *>                                                                                   <*/


/*> spreadsheets are a modern adaptation of ancient columnar ledgers used by accountants, bookkeepers, engineers, quartermasters, warehousemen, and statisticians.  they allow control, order, and analysis in situations beyond simple counting.   <*/

/*> .SH SERIOUS DISCLAIMER                                                            <* 
 *> i am a crazy, naive, dog-fooding c programmer.  i am not trying to be best.       <* 
 *> i optimize for learning, transparency, and ease of maintenance.  if i wanted      <* 
 *> awesome, fast, and cutting-edge, i'd use yours ;)                                 <*/

/*>                                                                                    <* 
 *
 *> .SH SUMMARY                                                                        <* 
 *> gyges (j-eye-j-ees) is a light, clean, powerful, technical, aesthetic, and         <* 
 *> keyboard-centric console spreadsheet focused on functionality, analytics,          <* 
 *> interfacing, scripting, and tailored usage.                                        <* 
 *>                                                                                    <* 
 *> .SH SCOPE, REASONING and DECISION                                                  <* 
 *>                                                                                    <* 
 *> .B definition (D).                                                                 <* 
 *> spreadsheets are a modern adaptation of ancient columnar ledgers used              <* 
 *> by accountants, bookkeepers, engineers, quartermasters, warehousemen, and          <* 
 *> statisticians.  they allow control, order, and analysis in situations beyond       <* 
 *> simple counting.                                                                   <* 
 *>                                                                                    <* 
 *> .B what the hell (?).                                                              <* 
 *> i am tackling this problem set because it is fantasically hard, fully              <* 
 *> interactive, well understood, and has been mastered by commercial companies.       <* 
 *> it will cause me to learn a ton and be weighed and measured clearly ];>            <* 
 *> no hiding, no bitching out.                                                        <* 
 *>                                                                                    <* 
 *> .B situation (S).                                                                  <* 
 *> spreadsheets are a modern wonder of interactive calculation, iterative design,     <* 
 *> and complex analysis which can be quite reasonably and economically placed in      <* 
 *> the hands of non-technical users.  they are fantastic and realistic empowerment.   <* 
 *>                                                                                    <* 
 *> .B complication (C).                                                               <* 
 *> raging acceptance led to uncontrolled creeping featurism and kitchen-sink          <* 
 *> capabilities -- replacing everything from todo lists, graphing, database           <* 
 *> management and some production systems.  these systems are now fat, expensive,     <* 
 *> and hard to use efficiently.                                                       <* 
 *>                                                                                    <* 
 *> .B problem (P).                                                                    <* 
 *> spreadsheets are now simply magic -- too many capabilities and flexility           <* 
 *> combined intersecting complex problems and spaghetti solutions.  none of the       <* 
 *> safety, debugging, and testing seem to apply.  i need more -- a fast, light,       <* 
 *> adaptable, portable solution.                                                      <* 
 *>                                                                                    <* 
 *> .B my solution (M).                                                                <* 
 *> tight, keyboard-centric, power-user focused custom solution.  do one thing         <* 
 *> and do it well.  pare back funtionality to a core feature set which can be         <* 
 *> fully understood and tested, hand off non-core to other tools, and make the        <* 
 *> interface more productive.                                                         <* 
 *>                                                                                    <*/

/*>                                                                                                                <* 
 *> ##/usr/local/bin/polymnia --htags                                                                              <* 
 *> ##                                                                                                             <* 
 *> ##   polymnia-hymnos (many praises) greek muse and protector of divine hymns, dancing, geometry, and grammar   <* 
 *> ##   version 1.1i, prefixed elements of structures proj (j_), file (i_), and func (c_) for easier finding      <* 
 *> ##   htags reporting file for use with vim-ide                                                                 <* 
 *> ##                                                                                                             <* 
 *> ##   33 headers ·  [-.-.----.------.-.-----.----.-------.--.----]                                              <* 
 *> ##                                                                                                             <* 
 *> ##   [···´····] ·  [····´····1····´····2····´····3····´····4····´····5····´····6····´····7····´·····]          <* 
 *> ##                                                                                                             <* 
 *> ##   name       N  [polymnia]                                                                                  <* 
 *> ##                                                                                                             <* 
 *> ##   [···´····] ·  [····´····1····´····2····´····3····´····4····´····5····´····6····´····7····´·····]          <* 
 *> ##                                                                                                             <* 
 *> ##   focus      f  []                                                                                          <* 
 *> ##   niche      n  []                                                                                          <* 
 *> ##   subject    s  []                                                                                          <* 
 *> ##   purpose    p  []                                                                                          <* 
 *> ##                                                                                                             <* 
 *> ##   [···´····] ·  [····´····1····´····2····´····3····´····4····´····5····´····6····´····7····´·····]          <* 
 *> ##                                                                                                             <* 
 *> ##   namesake   ê  []                                                                                          <* 
 *> ##   pronounce  ÷  []                                                                                          <* 
 *> ##   heritage   î  []                                                                                          <* 
 *> ##   briefly    é  []                                                                                          <* 
 *> ##   imagery    ð  []                                                                                          <* 
 *> ##   reason     ø  []                                                                                          <* 
 *> ##                                                                                                             <* 
 *> ##   [···´····] ·  [····´····1····´····2····´····3····´····4····´····5····´····6····´····7····´·····]          <* 
 *> ##                                                                                                             <* 
 *> ##   one-line   ö  []                                                                                          <* 
 *> ##                                                                                                             <* 
 *> ##   [···´····] ·  [····´····1····´····2····´····3····´····4····´····5····´····6····´····7····´·····]          <* 
 *> ##                                                                                                             <* 
 *> ##   homedir    d  [/home/system/polymnia.muse_of_coding_structure]                                            <* 
 *> ##   basename   b  []                                                                                          <* 
 *> ##   fullpath   f  []                                                                                          <* 
 *> ##   suffix     s  []                                                                                          <* 
 *> ##   content    c  []                                                                                          <* 
 *> ##                                                                                                             <* 
 *> ##   [···´····] ·  [····´····1····´····2····´····3····´····4····´····5····´····6····´····7····´·····]          <* 
 *> ##                                                                                                             <* 
 *> ##   system     s  []                                                                                          <* 
 *> ##   language   l  []                                                                                          <* 
 *> ##   compiler   c  []                                                                                          <* 
 *> ##   code-size  z  []                                                                                          <* 
 *> ##                                                                                                             <* 
 *> ##   [···´····] ·  [····´····1····´····2····´····3····´····4····´····5····´····6····´····7····´·····]          <* 
 *> ##                                                                                                             <* 
 *> ##   dep_cstd   D  []                                                                                          <* 
 *> ##   dep_posix  P  []                                                                                          <* 
 *> ##   dep_core   C  []                                                                                          <* 
 *> ##   dep_vikey  V  []                                                                                          <* 
 *> ##   dep_other  O  []                                                                                          <* 
 *> ##   dep_graph  G  []                                                                                          <* 
 *> ##   dep_solo   S  []                                                                                          <* 
 *> ##                                                                                                             <* 
 *> ##   [···´····] ·  [····´····1····´····2····´····3····´····4····´····5····´····6····´····7····´·····]          <* 
 *> ##                                                                                                             <* 
 *> ##   author     a  []                                                                                          <* 
 *> ##   created    c  []                                                                                          <* 
 *> ##                                                                                                             <* 
 *> ##   [···´····] ·  [····´····1····´····2····´····3····´····4····´····5····´····6····´····7····´·····]          <* 
 *> ##                                                                                                             <* 
 *> ##   vermajor   x  []                                                                                          <* 
 *> ##   verminor   n  []                                                                                          <* 
 *> ##   vernum     v  []                                                                                          <* 
 *> ##   vertxt     t  []                                                                                          <* 
 *> ##                                                                                                             <* 
 *> ##   [···´····] ·  [····´····1····´····2····´····3····´····4····´····5····´····6····´····7····´·····]          <* 
*> ##                                                                                                             <* 
*>                                                                                                                <*/



/*====================------------------------------------====================*/
/*===----                        support functions                     ----===*/
/*====================------------------------------------====================*/
static void  o___SUPPORT_________o () { return; }

short
HEADER_count            (void)
{
   char        rce         =  -10;
   int         i           =    0;
   int         c           =    0;
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   for (i = 0; i < LEN_HUND; ++i) {
      if (s_header [i].h_abbr == 0)               break;
      DEBUG_INPT   yLOG_complex ("line"      , "%2d (%4d) %s", i, s_header [i].h_abbr, s_header [i].h_label);
      if (s_header [i].h_abbr == 1)               continue;
      if (strcmp (s_header [i].h_label, "GRADE") == 0)  continue;
      ++c;
   }
   DEBUG_INPT   yLOG_value   ("c"         , c);
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return c;
}

char
HEADER_wipe             (tPROJ *a_proj)
{
   char        rce         =  -10;
   int         i           =    0;
   --rce;  if (a_proj == NULL)  return rce;
   for (i = 0; i < LEN_HUND; ++i) {
      if (s_header [i].h_abbr == 0)               break;
      if (s_header [i].h_abbr == 1) {
         a_proj->j_header [i] = 'á';
         continue;
      }
      a_proj->j_header [i] = '·';
      if (strcmp (s_header [i].h_name, "···") == 0) {
         if (strcmp (s_header [i].h_label, "GRADE") == 0)  a_proj->j_header [i] = ' ';
      }
      if (s_header [i].h_offset < 0)              continue;
      if      (strcmp (s_header [i].h_label, "proj_name")    == 0) ;
      else if (strcmp (s_header [i].h_label, "proj_dir")     == 0) ;
      else     strcpy ((long) a_proj + s_header [i].h_offset, "");
   }
   a_proj->j_header [i] = '\0';
   return 0;
}

char
HEADER_rando            (tPROJ *a_proj)
{
   char        rce         =  -10;
   int         i           =    0;
   --rce;  if (a_proj == NULL)  return rce;
   for (i = 0; i < LEN_HUND; ++i) {
      if (s_header [i].h_abbr == 0)               break;
      if (s_header [i].h_abbr == 1) {
         a_proj->j_header [i] = 'á';
         continue;
      }
      a_proj->j_header [i] = '·';
      if (strcmp (s_header [i].h_name, "") == 0) {
         if (strcmp (s_header [i].h_label, "GRADE") == 0)  a_proj->j_header [i] = '°';
         continue;
      }
      a_proj->j_header [i] = s_header [i].h_abbr;
      if (s_header [i].h_offset < 0)              continue;
      ystrlcpy ((long) a_proj + s_header [i].h_offset, s_header [i].h_label, s_header [i].h_store);
   }
   return 0;
}

char
HEADER__memory          (tPROJ *a_proj)
{
   int         i           =    0;
   if (a_proj == NULL)  return -10;
   for (i = 0; i < LEN_HUND; ++i) {
      if (s_header [i].h_abbr == 0)               break;
      if (s_header [i].h_abbr == 1) {
         yENV_check_spacer ();
         continue;
      }
      yENV_check_str  ((long) a_proj + s_header [i].h_offset);
   }
   /*---(complete)-----------------------*/
   return 1;
}




/*====================------------------------------------====================*/
/*===----                       searching options                      ----===*/
/*====================------------------------------------====================*/
static void  o___SEARCH__________o () { return; }

short
HEADER_find             (char a_label [LEN_LABEL], uchar *r_abbr, char *r_where, char *r_type, long *r_offset, short *r_min, short *r_low, short *r_high, short *r_max, short *r_store)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   int         i           =    0;
   /*---(default)------------------------*/
   if (r_abbr   != NULL)  *r_abbr   = '-';
   if (r_where  != NULL)  *r_where  = '-';
   if (r_type   != NULL)  *r_type   = '-';
   if (r_offset != NULL)  *r_offset = 0;
   if (r_min    != NULL)  *r_min    = 0;
   if (r_low    != NULL)  *r_low    = 0;
   if (r_high   != NULL)  *r_high   = 0;
   if (r_max    != NULL)  *r_max    = 0;
   if (r_store  != NULL)  *r_store  = 0;
   /*---(defense)------------------------*/
   --rce;  if (a_label     == NULL)   return rce;
   --rce;  if (a_label [0] == '\0')   return rce;
   --rce;  if (a_label [0] == ' ' )   return rce;
   /*---(find)---------------------------*/
   for (i = 0; i < LEN_HUND; ++i) {
      /*---(skip and end)----------------*/
      if (s_header [i].h_abbr == 0)                    break;
      if (s_header [i].h_abbr == 1)                    continue;
      /*---(filter)----------------------*/
      if (strcmp (s_header [i].h_name, "") == 0)       continue;
      if (s_header [i].h_offset < 0)                   continue;
      if      (strcmp (a_label, s_header [i].h_name)  == 0) ;
      else if (strcmp (a_label, s_header [i].h_label) == 0) ;
      else                                             continue;
      /*---(matched)---------------------*/
      if (r_abbr   != NULL)  *r_abbr   = s_header [i].h_abbr;
      if (r_where  != NULL)  *r_where  = s_header [i].h_where;
      if (r_type   != NULL)  *r_type   = s_header [i].h_type;
      if (r_offset != NULL)  *r_offset = s_header [i].h_offset;
      if (r_min    != NULL)  *r_min    = s_header [i].h_min;
      if (r_low    != NULL)  *r_low    = s_header [i].h_low;
      if (r_high   != NULL)  *r_high   = s_header [i].h_high;
      if (r_max    != NULL)  *r_max    = s_header [i].h_max;
      if (r_store  != NULL)  *r_store  = s_header [i].h_store;
      /*---(complete)--------------------*/
      return i;
      /*---(done)------------------------*/
   }
   /*---(trouble)------------------------*/
   return --rce;
}

short HEADER_find_simple      (char a_label [LEN_LABEL])  { return HEADER_find (a_label, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL); }



/*====================------------------------------------====================*/
/*===----                       reading data                           ----===*/
/*====================------------------------------------====================*/
static void  o___SHARED__________o () { return; }

char
HEADER__standards       (char a_label [LEN_LABEL], char a_data [LEN_RECD])
{
   char        rc          =  '?';
   int         i           =    0;
   char        x_actual    [LEN_RECD]  = "";
   char        x_expect    [LEN_RECD]  = "";
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(save off actual)----------------*/
   ystrlcpy (x_actual, a_data, LEN_RECD);
   ystrldchg (x_actual, '¦', ' ', LEN_RECD);
   ystrltrim (x_actual, ySTR_SINGLE, LEN_RECD);
   if (strlen (x_actual) < 30)  return '?';
   /*---(principles)---------------------*/
   if      (strcmp (a_label, "P_PRIORITY" ) == 0) {
      DEBUG_INPT   yLOG_note    ("matched priority");
      ystrlcpy (x_expect, P_PRIORITY , LEN_RECD);
   }
   else if (strcmp (a_label, "P_PRINCIPLE") == 0) {
      DEBUG_INPT   yLOG_note    ("matched principle");
      ystrlcpy (x_expect, P_PRINCIPLE, LEN_RECD);
   }
   else if (strcmp (a_label, "P_REMINDER" ) == 0) {
      DEBUG_INPT   yLOG_note    ("matched reminder");
      ystrlcpy (x_expect, P_REMINDER , LEN_RECD);
   }
   else if (strcmp (a_label, "P_DISCLAIM" ) == 0) {
      DEBUG_INPT   yLOG_note    ("matched disclaim");
      ystrlcpy (x_expect, P_DISCLAIM , LEN_RECD);
   }
   /*---(licensing)----------------------*/
   else if (strcmp (a_label, "P_COPYRIGHT") == 0) {
      DEBUG_INPT   yLOG_note    ("matched copyright");
      ystrlcpy (x_expect, P_COPYRIGHT, LEN_RECD);
      for (i = 14; i < 18; ++i) x_expect [i] = x_actual [i];
   }
   else if (strcmp (a_label, "P_LICENSE"  ) == 0) {
      DEBUG_INPT   yLOG_note    ("matched license");
      ystrlcpy (x_expect, P_LICENSE  , LEN_RECD);
   }
   else if (strcmp (a_label, "P_COPYLEFT" ) == 0) {
      DEBUG_INPT   yLOG_note    ("matched copyleft");
      ystrlcpy (x_expect, P_COPYLEFT , LEN_RECD);
   }
   else if (strcmp (a_label, "P_INCLUDE"  ) == 0) {
      DEBUG_INPT   yLOG_note    ("matched include");
      ystrlcpy (x_expect, P_INCLUDE  , LEN_RECD);
   }
   else if (strcmp (a_label, "P_AS_IS"    ) == 0) {
      DEBUG_INPT   yLOG_note    ("matched as_is");
      ystrlcpy (x_expect, P_AS_IS    , LEN_RECD);
   }
   else if (strcmp (a_label, "P_THEFT"    ) == 0) {
      DEBUG_INPT   yLOG_note    ("matched theft");
      ystrlcpy (x_expect, P_THEFT    , LEN_RECD);
   }
   /*---(compare)------------------------*/
   /*> DEBUG_INPT   yLOG_complex ("x_actual"  , "%3då%sæ", strlen (x_actual), x_actual);   <*/
   DEBUG_INPT   yLOG_note    ("before expect");
   if (strcmp (x_expect, "") != 0) {
      DEBUG_INPT   yLOG_note    ("inside expect");
      ystrldchg (x_expect, '¦', ' ', LEN_RECD);
      DEBUG_INPT   yLOG_note    ("after ystrldchg");
      ystrltrim (x_expect, ySTR_SINGLE, LEN_RECD);
      DEBUG_INPT   yLOG_note    ("after ystrltrim");
      /*> DEBUG_INPT   yLOG_complex (a_label, "%3då%sæ", strlen (x_expect), x_expect);   <*/
      if (strcmp (x_actual, x_expect) == 0)  rc = 'y';
      else                                   rc = '-';
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return rc;
}

char*
HEADER__macro_fix       (char a_recd [LEN_RECD])
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   int         c           =    0;
   int         l           =    0;
   int         i           =    0;
   char        x_label     [LEN_LABEL] = "";
   char       *p           =    0;
   char        x_work      [LEN_RECD]  = "";
   static char x_print     [LEN_RECD]  = "";
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   c = ystrldcnt (a_recd, '"', LEN_RECD);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_recd"    , a_recd);
   --rce;  if (a_recd == NULL || a_recd [0] == '\0') {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return "((null/empty))";
   }
   DEBUG_INPT   yLOG_info    ("a_recd"    , a_recd);
   --rce;  if (strncmp (a_recd, "#define ", 8) != 0)  {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return "((not #define))";
   }
   DEBUG_INPT   yLOG_value   ("c"         , c);
   --rce;  if (c < 2) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return "((too few quotes))";
   }
   l = strlen (a_recd);
   DEBUG_INPT   yLOG_value   ("l"         , l);
   --rce;  if (l < 12) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return "((way too short))";
   }
   /*---(prepare)------------------------*/
   ystrlcpy  (x_work, a_recd, LEN_RECD);
   ystrltrim (x_work, ySTR_SINGLE, LEN_RECD);
   DEBUG_INPT   yLOG_info    ("x_work"    , x_work);
   /*---(verify label)-------------------*/
   for (c = 0, i = 8; i < l; ++i) {
      if (x_work [i] == ' ')  break;
      ++c;
   }
   DEBUG_INPT   yLOG_value   ("c"         , c);
   --rce;  if (c <= 4) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return "((name too short))";
   }
   --rce;  if (c >= 12) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return "((name too long))";
   }
   ystrlcpy (x_label, x_work + 8, c + 1);
   DEBUG_INPT   yLOG_info    ("x_label"   , x_label);
   --rce;  if (strncmp (x_label, "P_", 2) != 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return "((not P_ prefix))";
   }
   /*---(remove continuations)-----------*/
   ystrlddel (x_work, '\\', LEN_RECD);
   /*---(remove quotes)------------------*/
   p = x_work + 8 + c + 1;
   DEBUG_INPT   yLOG_char    ("p [0]"     , p [0]);
   --rce;  if (p [0] != '"') {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return "((lead \" wrong))";
   }
   ystrlddel (p + 1, '"', LEN_RECD);
   ystrldchg (p    , '¦', ' ', LEN_RECD);
   ystrltrim (p + 1, ySTR_SINGLE, LEN_RECD);
   ystrlcat  (x_work, "\"", LEN_RECD);
   DEBUG_INPT   yLOG_info    ("x_work"    , x_work);
   /*---(combine)------------------------*/
   snprintf (x_print, LEN_RECD, "#define %-12.12s %s", x_label, p);
   DEBUG_INPT   yLOG_info    ("x_print"   , x_print);
   /*---(complete)----------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return x_print;
}

uchar
HEADER__encode          (char *a_header, char n, char a_abbr, char *a_text, short a_min, short a_low, short a_high, short a_max, short a_store)
{
   char        rce         =  -10;
   int         x_len       =    0;
   uchar       x_mark      =  '·';
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_header"  , a_header);
   --rce;  if (a_header == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_point   ("a_text"    , a_text);
   --rce;  if (a_text   == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("a_text"    , a_text);
   /*---(prepare)------------------------*/
   x_len = strlen (a_text);
   DEBUG_INPT   yLOG_value   ("x_len"     , x_len);
   /*---(decide)-------------------------*/
   DEBUG_INPT   yLOG_complex ("stats"     , "%3dn %3dl %3dh %3dx, %3ds", a_min, a_low, a_high, a_max, a_store);
   if      (x_len == 3 && strcmp (a_text, "n/a" ) == 0)  x_mark = '-';
   else if (x_len == 1 && strcmp (a_text, "-"   ) == 0)  x_mark = '-';
   else if (x_len == 1 && strcmp (a_text, "´"   ) == 0)  x_mark = '-';
   else if (x_len == 3 && strcmp (a_text, "..." ) == 0)  x_mark = '-';
   else if (x_len == 3 && strcmp (a_text, "´´´" ) == 0)  x_mark = '-';
   else if (x_len == 3 && strcmp (a_text, "···" ) == 0)  x_mark = '-';
   else if (x_len == 4 && strcmp (a_text, "none") == 0)  x_mark = '-';
   else if (x_len == 0)          x_mark = '·';
   else if (x_len <  a_min)      x_mark = '?';
   else if (x_len <  a_low)      x_mark = '<';
   else if (x_len >= a_max)      x_mark = '#';
   else if (x_len >  a_high)     x_mark = '>';
   else                          x_mark = a_abbr;
   DEBUG_INPT   yLOG_char    ("x_mark"    , x_mark);
   /*---(update)-------------------------*/
   DEBUG_INPT   yLOG_value   ("n"         , n);
   a_header [n] = x_mark;
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return x_mark;
}

char
HEADER__single          (tPROJ *a_proj, tFILE *a_file, char a_ftype, char a_recd [LEN_RECD], char r_data [LEN_HALF])
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   char       *q           = NULL;
   char       *r           = NULL;
   char        x_label     [LEN_LABEL] = "";
   char        x_data      [LEN_RECD]  = "";
   char        n           =    0;
   char        x_route     =  'h';
   uchar       x_abbr      =  '-';
   char        x_type, x_where;
   long        x_offset, x_off1, x_off2;
   short       x_min, x_low, x_high, x_max, x_store;
   char       *p           = NULL;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(default)------------------------*/
   if (r_data != NULL)  strcpy (r_data, "");
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_proj"    , a_proj);
   --rce;  if (a_proj == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   DEBUG_INPT   yLOG_point   ("a_recd"    , a_recd);
   --rce;  if (a_recd == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   DEBUG_INPT   yLOG_info    ("a_recd"    , a_recd);
   /*---(filter for macros)--------------*/
   if (strncmp (a_recd, "#define ",  8) != 0) {
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(filter for headers)-------------*/
   q = strstr (a_recd, " P_");
   DEBUG_INPT   yLOG_point   ("q"         , q);
   if (q == NULL) {
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(parse label)--------------------*/
   ystrlcpy (x_label, q + 1, 13);
   ystrltrim (x_label, ySTR_BOTH, LEN_LABEL);
   DEBUG_INPT   yLOG_info    ("x_label"   , x_label);
   /*---(find label)---------------------*/
   x_route = 'h';
   n = HEADER_find (x_label, &x_abbr, &x_where, &x_type, &x_offset, &x_min, &x_low, &x_high, &x_max, &x_store);
   p = (long) a_proj + x_offset;
   DEBUG_INPT   yLOG_value   ("header"    , n);
   if (n < 0) {
      x_route = 'g';
      n = GPL_find (x_label, &x_abbr, &x_where, &x_type, &x_offset, &x_min, &x_low, &x_high, &x_max, &x_store);
      p = (long) a_file + x_offset;
      DEBUG_INPT   yLOG_value   ("gpl"       , n);
   }
   if (n < 0) {
      yURG_err ('w', "found å%sæ which seems like a oneliner, but does not match either table", x_label);
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   DEBUG_INPT   yLOG_point   ("p"         , p);
   /*---(prepare data)-------------------*/
   if (strcmp (x_label, "P_ONELINE") != 0) {
      /*---(clip data payload)--------------*/
      ++q;
      DEBUG_INPT   yLOG_info    ("q"         , q);
      r = strchr (a_recd, '"');
      DEBUG_INPT   yLOG_point   ("r"         , r);
      if (r == NULL) {
         DEBUG_INPT   yLOG_exit    (__FUNCTION__);
         return 0;
      }
      DEBUG_INPT   yLOG_info    ("r"         , r);
      /*---(dequote)------------------------*/
      ystrlcpy (x_data, r, LEN_RECD);
      rc = ystrldequote (x_data, LEN_RECD);
      DEBUG_INPT   yLOG_value   ("unquote"   , rc);
      DEBUG_INPT   yLOG_info    ("x_data"    , x_data);
   }
   /*---(handle oneline exception)-------*/
   else {
      HEADER_find ("P_NAMESAKE", NULL, NULL, NULL, &x_off1, NULL, NULL, NULL, NULL, NULL);
      HEADER_find ("P_SUBJECT" , NULL, NULL, NULL, &x_off2, NULL, NULL, NULL, NULL, NULL);
      sprintf (x_data, "%s %s", (long) a_proj + x_off1, (long) a_proj + x_off2);
   }
   /*---(copy to project)----------------*/
   if (strcmp (x_data, "") == 0)  strcpy (x_data, "-");
   ystrlcpy (p, x_data, x_store);
   DEBUG_INPT   yLOG_info    ("p"         , x_data);
   /*---(check standards)----------------*/
   DEBUG_INPT   yLOG_char    ("x_type"    , x_type);
   if (strchr ("gp", x_type) != NULL) {
      DEBUG_INPT   yLOG_note    ("processing a standard type");
      rc = HEADER__standards (x_label, x_data);
      DEBUG_INPT   yLOG_char    ("standard"  , rc);
      switch (x_route) {
      case 'h' :
         if (rc == 'y')  a_proj->j_header [n] = x_abbr;
         else            a_proj->j_header [n] = '°';
         DEBUG_INPT   yLOG_info    ("header"    , a_proj->j_header);
         break;
      case 'g' :
         if (rc == 'y')  a_file->i_header [n] = x_abbr;
         else            a_file->i_header [n] = '°';
         DEBUG_INPT   yLOG_info    ("header"    , a_file->i_header);
         break;
      }
   } else {
      DEBUG_INPT   yLOG_note    ("processing a non-standard type");
      switch (x_route) {
      case 'h' :
         rc = HEADER__encode  (a_proj->j_header, n, x_abbr, x_data, x_min, x_low, x_high, x_max, x_store);
         DEBUG_INPT   yLOG_info    ("header"    , a_proj->j_header);
         break;
      case 'g' :
         rc = HEADER__encode  (a_file->i_header, n, x_abbr, x_data, x_min, x_low, x_high, x_max, x_store);
         DEBUG_INPT   yLOG_info    ("header"    , a_file->i_header);
         break;
      }
   }
   /*---(save-back)----------------------*/
   if (r_data != NULL)  ystrlcpy (r_data, x_data, LEN_HALF);
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}



/*====================------------------------------------====================*/
/*===----                       reading data                           ----===*/
/*====================------------------------------------====================*/
static void  o___READING_________o () { return; }

char
HEADER_grading          (tPROJ *a_proj)
{
   /*---(locals)-----------+-----------+-*/
   int         i           =    0;
   char        x_mark      =    0;
   char        x_abbr      =    0;
   int         c           =    0;
   int         x_pass      =    0;
   int         x_na        =    0;
   int         x_miss      =    0;
   int         x_warn      =    0;
   int         x_fail      =    0;
   char        t           [LEN_HUND]  = "";
   int         x_summ      =    0;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(walk header)--------------------*/
   for (i = 0; i < LEN_HUND; ++i) {
      /*---(base filter)-----------------*/
      if (s_header [i].h_abbr == 0)                break;
      DEBUG_INPT   yLOG_complex ("line"      , "%2d (%4d) %s", i, s_header [i].h_abbr, s_header [i].h_label);
      if (s_header [i].h_abbr == 1)                continue;
      if (s_header [i].h_abbr == (uchar) ' ')    { x_summ = i;  continue; }
      if (s_header [i].h_offset < 0)               continue;
      /*---(exceptions)------------------*/
      if (strcmp (s_header [i].h_name, "´") == 0)  {
         HEADER__encode  (a_proj->j_header, i, s_header [i].h_abbr, (long) a_proj + s_header [i].h_offset,
               s_header [i].h_min, s_header [i].h_low, s_header [i].h_high, s_header [i].h_max, s_header [i].h_store);
      }
      /*---(prepare)---------------------*/
      x_abbr = s_header [i].h_abbr;
      x_mark = a_proj->j_header [i];
      if  (x_abbr == x_mark)   x_mark = '!';
      /*---(summarize)-------------------*/
      ++c;
      switch (x_mark) {
      case '!' :
         ++x_pass;
         break;
      case '-' :
         ++x_na;
         break;
      case '·' :
         if (s_header [i].h_type == '°')  { ++x_fail;  a_proj->j_header [i] = '°'; }
         else                               ++x_miss;
         break;
      case '?' : case '<' : case '>' : case '#' :
         if (s_header [i].h_type == '°')  { ++x_fail;  a_proj->j_header [i] = '°'; }
         else                               ++x_warn;
         break;
      case '°' :
         ++x_fail;
         break;
      }
      /*---(done)------------------------*/
   }
   /*---(final grade)--------------------*/
   DEBUG_INPT   yLOG_complex ("stats"     , "%2dP, %2dF, %2dw, %2dm, %2d·", x_pass, x_fail, x_warn, x_miss, x_na);
   DEBUG_INPT   yLOG_value   ("x_summ"    , x_summ);
   if      (x_fail > 0)  { strcpy (t, "FAIL");  a_proj->j_header [x_summ] = '°'; }
   else if (x_warn > 0)  { strcpy (t, "WARN");  a_proj->j_header [x_summ] = '¡'; }
   else if (x_miss > 0)  { strcpy (t, "MISS");  a_proj->j_header [x_summ] = '¢'; }
   else                  { strcpy (t, "PASS");  a_proj->j_header [x_summ] = ' '; }
   snprintf  (a_proj->j_grade, LEN_HUND, "%s (overall header audit) %3dp, %3df, %3dw, %3d-, %3d·", t, x_pass, x_fail, x_warn, x_miss, x_na);
   DEBUG_INPT   yLOG_char    ("final"     , a_proj->j_header [x_summ]);
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

static char s_count  = 0;
static char s_pass   = 0;
static char s_miss   = 0;
static char s_na     = 0;
static char s_fail   = 0;

char
HEADER__from_file       (tPROJ *a_proj, tFILE *a_file, char a_ftype)
{
   /*---(locals)-----------+-----------+-*/
   char        rce         =  -10;
   int         rc          =    0;
   int         x_len       =    0;
   char        x_type      =  '·';
   char        x_curr      [LEN_RECD]  = "";
   char        x_prev      [LEN_RECD]  = "";
   int         l           =    0;
   int         x_bef       =  '·';
   int         x_suf       =  '·';
   int         x_line      =    0;
   int         x_append    =  '-';
   char       *p           = NULL;
   char        x_full      [LEN_RECD]  = "";
   char        x_data      [LEN_RECD]  = "";
   FILE       *f           = NULL;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   DEBUG_INPT   yLOG_point   ("a_proj"    , a_proj);
   --rce;  if (a_proj == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   DEBUG_INPT   yLOG_point   ("a_file"    , a_file);
   --rce;  if (a_file == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(prepare file header)------------*/
   rc = GPL_wipe (a_file);
   DEBUG_INPT   yLOG_value   ("wipe"      , rc);
   --rce;  if (a_file == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(quick-out)----------------------*/
   DEBUG_INPT   yLOG_info    ("j_name"    , a_proj->j_name);
   x_len = strlen (a_proj->j_name);
   DEBUG_INPT   yLOG_value   ("x_len"     , x_len);
   if (strncmp (a_proj->j_name, a_file->i_name, x_len) != 0) {
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(quick-out)----------------------*/
   x_type = a_file->i_type;
   DEBUG_INPT   yLOG_char    ("x_type"    , x_type);
   if (x_type == 0 || strchr ("ch", x_type) == NULL) {
      DEBUG_INPT   yLOG_exit    (__FUNCTION__);
      return 0;
   }
   /*---(open file)----------------------*/
   DEBUG_INPT   yLOG_info    ("i_name"    , a_file->i_name);
   rc = yENV_open ("", a_file->i_name, 'r', &f);
   DEBUG_INPT   yLOG_value   ("open"       , rc);
   DEBUG_INPT   yLOG_point   ("f"          , f);
   --rce;  if (rc < 0 || f == NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*> rc = poly_shared_open ('c', a_file->i_name);                                   <* 
    *> DEBUG_INPT   yLOG_value   ("open"      , rc);                                  <* 
    *> --rce;  if (rc < 0) {                                                          <* 
    *>    DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);                              <* 
    *>    return  rce;                                                                <* 
    *> }                                                                              <*/
   /*---(walk)---------------------------*/
   --rce;  while (rc >= 0) {
      /*---(read)------------------------*/
      rc = yENV_read (f, '-', 'y', '-', '-', &x_line, NULL, x_curr, x_prev, NULL);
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
      /*> rc = poly_shared_read ('c', &x_line, x_curr, x_prev);                       <* 
       *> DEBUG_INPT   yLOG_value   ("read"      , rc);                               <* 
       *> if (rc < 0)  {                                                              <* 
       *>    DEBUG_INPT   yLOG_note    ("reading of line failed or eof");             <* 
       *>    break;                                                                   <* 
       *> }                                                                           <*/
      DEBUG_INPT   yLOG_value   ("x_line"    , x_line);
      /*---(check multi-line)------------*/
      x_bef = x_suf = ' ';
      ystrltrim (x_curr, ySTR_BOTH, LEN_RECD);
      l = strlen (x_curr);
      if (l >  5)  { x_suf = x_curr [l - 1]; x_bef = x_curr [l - 2]; }
      DEBUG_INPT   yLOG_complex ("chars"     , "%3d, suf=%c, bef=%c", l, x_suf, x_bef);
      if (strncmp (x_curr, "#define ", 8) == 0 && x_suf == '\\' && x_bef != '*') {
         DEBUG_INPT   yLOG_note    ("handle first line of multi-line #define");
         x_append = 'y';
         x_curr [l - 1] = '\0';
         ystrlcpy (x_full, x_curr, LEN_RECD);
         ystrlcat (x_full, "   ", LEN_RECD);
         DEBUG_INPT   yLOG_info    ("x_full"    , x_full);
         continue;
      }
      if (x_append == 'y') {
         DEBUG_INPT   yLOG_note    ("handle continuing line of multi-line #define");
         if (x_suf == '\\')  x_curr [l - 1] = '\0';
         ystrlcat (x_full, x_curr, LEN_RECD);
         ystrlcat (x_full, "   ", LEN_RECD);
         DEBUG_INPT   yLOG_info    ("x_full"    , x_full);
         if (x_suf == '\\' && x_bef != '*') continue;
         x_append = '-';
         ystrlcpy (x_curr, HEADER__macro_fix (x_full), LEN_RECD);
      }
      /*---(check headers)---------------*/
      DEBUG_INPT   yLOG_info    ("x_curr"    , x_curr);
      rc = HEADER__single  (a_proj, a_file, x_type, x_curr, x_data);
      DEBUG_INPT   yLOG_value   ("single"    , rc);
      /*---(done)------------------------*/
   }
   /*---(close)--------------------------*/
   rc = yENV_close (&f);
   DEBUG_INPT   yLOG_value   ("close"      , rc);
   DEBUG_INPT   yLOG_point   ("f"          , f);
   --rce;  if (rc < 0 || f != NULL) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(grading)------------------------*/
   rc = GPL_grading (a_file);
   DEBUG_INPT   yLOG_value   ("grading"   , rc);
   --rce;  if (rc < 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      return  rce;
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
HEADER_gather           (tPROJ *a_proj)
{
   /*---(locals)-----------+-----+-----+-*/
   int         rc          =    0;
   GPL_summarize (NULL, NULL, 'è');
   rc = FILES_run_for_project (a_proj, HEADER__from_file, '-');
   rc = FILES_run_for_project (a_proj, GPL_summarize    , '-');
   if (rc > 0)  HEADER_grading (a_proj);
   return rc;
}



/*====================------------------------------------====================*/
/*===----                      writing reports                         ----===*/
/*====================------------------------------------====================*/
static void  o___REPORTING_______o () { return; }

char*
HEADER_line             (tPROJ *a_proj, char a_type, char a_label [LEN_LABEL])
{
   /*---(locals)-----------+-----+-----+-*/
   short       n           =    0;
   short       x_max       =    0;
   short       x_len       =    0;
   short       x_pre       =    0;
   short       x_suf       =    0;
   static char x_print     [LEN_HUND]  = "";
   char        t           [LEN_HUND]  = "";
   /*---(default)------------------------*/
   strcpy (x_print, "");
   /*---(find)---------------------------*/
   n = HEADER_find_simple (a_label);
   if (n < 0)  return "((boom))";
   /*---(prepare label)------------------*/
   x_max = s_header [n].h_high;
   x_len = strlen (s_header [n].h_label);
   switch (a_type) {
   case POLY_RPTG_HEAD  :
      if      (x_len + 3 < x_max)  { x_pre = 3;  x_suf = x_max - x_len - x_pre; }
      else if (x_len     < x_max)  { x_pre = x_max - x_len; }
      ystrlcat (x_print, "---", x_pre + 1);
      ystrlcat (x_print, s_header [n].h_label, x_max + 1);
      ystrlcat (x_print, YSTR_DASH           , x_max + 1);
      ystrlcat (x_print, " "                 , x_max + 2);
      break;
   case POLY_RPTG_SIZER :
      ystrlcat (x_print, "Ï", x_max);
      ystrlcat (x_print, YSTR_DASH           , x_max + 1);
      ystrlcat (x_print, "·"                 , x_max + 2);
      break;
   case POLY_RPTG_TITLE :
      if      (x_len     < x_max)  { x_suf = x_max - x_len; }
      ystrlcat (x_print, s_header [n].h_label, x_max + 1);
      ystrlcat (x_print, YSTR_EDOTS          , x_max + 2);
      break;
   case POLY_RPTG_DATA  :
      if (a_proj != NULL)  snprintf (x_print, x_max + 1, "%-*.*s", x_max + 1, x_max + 1, (long) a_proj + s_header [n].h_offset);
      else                 snprintf (x_print, x_max + 1, "((boom))");
      ystrlcat (x_print, " "                 , x_max + 2);
      break;
   }
   return x_print;
}

char
HEADER_report           (tPROJ *a_proj)
{
   char        rc          =    0;
   int         i           =    0;
   char        s           [LEN_HUND]  = "";
   char        t           [LEN_HUND]  = "";
   char       *x_sep       = "##   ··········  -  -  -  --  ··········´·········´·········´·········´·········´·········´·········´···········  --  ···name·····  - ··ptr ··min ··low ··hig ··max ··sto  ···description················";
   char       *p           = NULL;
   uchar       x_pass      =  '·';
   uchar       x_mark      =  '·';
   uchar       x_grade     =  '·';
   char        x_miss      =    0;
   char        x_warn      =    0;
   char        x_fail      =    0;
   int         l           =    0;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(summary)------------------------*/
   DEBUG_INPT   yLOG_note    ("summary");
   yURG_msg (' ', "##   %2d headers ·  å%sæ", HEADER_count (), a_proj->j_header);
   yURG_msg (' ', "##          legend å-- focu·greek··o·loca··tech·depends····au·ver··gpl····fil·extr·why·······what·····!æ");
   DEBUG_INPT   yLOG_note    ("header");
   yURG_msg (' ', "##");
   yURG_msg (' ', x_sep);
   yURG_msg (' ', "##");
   for (i = 0; i < LEN_HUND; ++i) {
      /*---(next)------------------------*/
      if (s_header [i].h_abbr == 0)  break;
      DEBUG_INPT   yLOG_complex ("line"      , "%2d (%4d) %s", i, s_header [i].h_abbr, s_header [i].h_label);
      /*---(spacers)---------------------*/
      if (s_header [i].h_abbr == 1) {
         yURG_msg (' ', "##");
         yURG_msg (' ', x_sep);
         yURG_msg (' ', "##");
         continue;
      }
      /*---(touch up)--------------------*/
      strcpy  (t, "··  åæ");
      if (s_header [i].h_offset >= 0) {
         p = (long) a_proj + s_header [i].h_offset;
         sprintf (t, "%2d  å%sæ", strlen (p), p);
      } else if (strcmp (s_header [i].h_label, "GRADE") == 0)  {
         strcpy  (t, "··  ");
         l = strlen (t);
         DEBUG_INPT   yLOG_complex ("stats"     , "%2dF, %2dw, %2dm", x_fail, x_warn, x_miss);
         DEBUG_INPT   yLOG_char    ("final"     , a_proj->j_header [i]);
         if (x_fail > 0) {
            sprintf (s, "FAILURES = %2d", x_fail);
            strcat  (t, s);
            if (a_proj->j_header [i] != ' ')  a_proj->j_header [i] = '°';
         }
         if (x_warn > 0) {
            if (strlen (t) > l)  strcat (t, "   ");
            sprintf (s, "warnings = %2d", x_warn);
            strcat  (t, s);
            if (a_proj->j_header [i] != ' ')  a_proj->j_header [i] = '¡';
         }
         if (x_miss > 0) {
            if (strlen (t) > l)  strcat (t, "   ");
            sprintf (s, "missing  = %2d", x_miss);
            strcat  (t, s);
            if (a_proj->j_header [i] != ' ')  a_proj->j_header [i] = '¢';
         }
         DEBUG_INPT   yLOG_char    ("final"     , a_proj->j_header [i]);
         if (x_miss + x_warn + x_fail == 0) {
            strcat  (t, "header audit pass");
         }
      }
      /*---(evaluate)--------------------*/
      x_pass = s_header [i].h_abbr;
      x_mark = a_proj->j_header [i];
      if      (x_pass == x_mark) { x_grade = '´';            }
      else if (x_mark == '·')    { x_grade = '·';  if (s_header [i].h_type == '°')  ++x_miss; }
      else if (x_mark == '-')    { x_grade = '-';            }
      else if (x_mark == '<')    { x_grade = '<';  if (s_header [i].h_type == '°')  ++x_warn; }
      else if (x_mark == '>')    { x_grade = '>';  if (s_header [i].h_type == '°')  ++x_warn; }
      else                       { x_grade = '°';  if (s_header [i].h_type == '°')  ++x_fail; }
      /*---(display)---------------------*/
      yURG_msg (' ', "##   %-10.10s  %c  %c  %c  %-86.86s  %2d  %-12.12s  %c %5d %4dn %4dl %4dh %4dx %4ds  %s", s_header [i].h_label, s_header [i].h_abbr, x_mark, x_grade, t, i, s_header [i].h_name, s_header [i].h_type, s_header [i].h_offset, s_header [i].h_min, s_header [i].h_low, s_header [i].h_high, s_header [i].h_max, s_header [i].h_store, s_header [i].h_desc);
      /*---(done)------------------------*/
   }
   yURG_msg (' ', "##");
   yURG_msg (' ', x_sep);
   yURG_msg (' ', "##");
   rc = FILES_run_for_project (a_proj, GPL_report, '-');
   yURG_msg (' ', "##");
   yURG_msg (' ', "## end-of-report.  fatto, completare, finito, morto, sepolta, y la signora grassa sta cantando ;)");
   /*> yURG_msg (' ', "## end-of-report.  fatto (done), completare (complete), finito (finished), morto (dead), sepolta (burried), y la signora grassa sta cantando (and the fat lady has sung) ;)");   <*/
   DEBUG_INPT   yLOG_value   ("run_proj"  , rc);
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   return 1;
}

char
HEADER_only             (void)
{
   /*---(locals)-----------+-----+-----+-*/
   char        rce         =  -10;
   char        rc          =    0;
   int         l           =    0;
   char        x_suffix    [LEN_TERSE] = "";
   tPROJ      *x_proj      = NULL;
   tFILE      *x_file      = NULL;
   /*---(header)-------------------------*/
   DEBUG_INPT   yLOG_enter   (__FUNCTION__);
   /*---(defense)------------------------*/
   rc = PROJS_here (&x_proj);
   DEBUG_INPT   yLOG_value   ("here"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      exit (rce);
   }
   DEBUG_INPT   yLOG_point   ("x_proj"    , x_proj);
   /*---(analyze project)----------------*/
   rc  = FILES_gather        (x_proj, '-');
   DEBUG_PROG   yLOG_value   ("review"     , rc);
   --rce;  if (rc < 0) {
      DEBUG_PROG   yLOG_exitr   (__FUNCTION__, rce);
      return rce;
   }
   /*---(read file)----------------------*/
   rc = HEADER_gather (x_proj);
   DEBUG_INPT   yLOG_value   ("read"      , rc);
   --rce;  if (rc < 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      exit (rce);
   }
   /*---(write report)-------------------*/
   rc = HEADER_report  (x_proj);
   DEBUG_INPT   yLOG_value   ("report"    , rc);
   --rce;  if (rc < 0) {
      DEBUG_INPT   yLOG_exitr   (__FUNCTION__, rce);
      exit (rce);
   }
   /*---(complete)-----------------------*/
   DEBUG_INPT   yLOG_exit    (__FUNCTION__);
   exit(1);
}

char* HEADER__show  (tPROJ *a_proj) { if (a_proj == NULL)  return "(null)"; return a_proj->j_header; }

