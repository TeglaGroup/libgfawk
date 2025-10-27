
#ifdef YY_QUERY_API_VER
#define YY_BYACCIC
#define YY_API_MAJOR 1
#define YY_API_MINOR 0
#endif /*YY_QUERY_API_VER*/

#define fbas_EMPTY        (-1)
#define fbas_clearin      (fbas_chr = fbas_EMPTY)
#define fbas_errok        (fbas_errflag = 0)
#define fbas_RECOVERING() (fbas_errflag != 0)
#define fbas_ENOMEM       (-2)
#define fbas_EOF          0
#line 16 "fbas.y.tab.c"
#include "fbas.y.tab.h"
static const fbas_int_t fbas_lhs[] = {-1,2,0,3,3,7,3,3,6,6,10,10,5,5,1,1,8,8,9,9,9,9,9,9,9,11,11,13,13,18,21,17,22,17,14,25,14,26,27,14,23,15,15,30,32,28,33,34,36,37,29,35,35,31,31,39,16,38,38,38,38,44,40,45,41,42,43,20,20,20,20,20,20,20,20,20,20,20,20,20,20,20,20,20,20,20,20,20,20,20,20,20,49,19,48,48,48,48,48,50,51,50,52,46,53,47,55,12,54,54,54,56,57,59,4,58,58,58,58,58,24,24,};
static const fbas_int_t fbas_len[] = {2,0,3,3,2,0,4,0,3,2,1,1,1,2,1,0,1,2,1,1,1,1,1,1,1,2,2,2,1,3,0,5,0,4,2,0,6,0,0,10,3,1,1,0,0,9,0,0,0,0,14,0,2,1,2,0,3,1,1,1,1,0,6,0,6,5,5,1,1,1,1,2,1,3,3,3,3,3,3,3,3,1,1,3,3,3,3,3,2,2,2,3,0,3,0,3,4,3,3,1,0,4,0,4,0,4,0,5,0,1,3,0,0,0,12,0,1,3,3,5,2,0,};
static const fbas_int_t fbas_defred[] = {1,0,0,12,0,0,0,0,55,0,0,0,0,0,16,2,0,0,0,0,18,19,20,21,22,23,24,28,0,0,41,42,0,13,69,92,68,67,0,0,0,0,0,72,0,0,81,82,0,0,0,25,26,0,0,27,0,32,17,94,0,4,0,10,0,9,0,106,0,34,0,0,0,90,0,71,0,0,0,40,102,104,0,0,0,0,0,0,0,0,0,0,46,0,0,0,0,56,57,58,59,60,0,30,0,0,3,8,0,0,0,0,112,73,0,0,0,0,0,80,0,0,0,0,0,0,85,86,87,0,0,0,0,0,6,0,0,0,0,0,0,120,37,0,0,0,0,0,0,0,0,0,0,95,0,0,97,98,0,107,0,0,0,0,0,0,0,0,0,96,100,110,0,36,116,0,0,0,44,0,0,0,0,0,38,0,113,0,0,0,62,
64,0,0,117,0,118,0,0,0,45,0,0,0,0,49,54,39,0,119,0,0,0,0,114,0,50,};
static const fbas_int_t fbas_dgoto[] = {1,4,2,15,16,64,110,102,18,19,65,20,43,22,23,24,25,26,27,44,139,135,104,29,111,143,160,193,30,31,164,200,189,129,163,205,198,211,97,50,98,99,100,101,165,166,46,47,105,59,155,183,117,118,140,109,32,144,176,195,};
static const fbas_int_t fbas_sindex[] = {0,0,30,0,603,60,188,-249,0,-193,30,-231,26,4,0,0,30,603,626,2,0,0,0,0,0,0,0,0,19,380,0,0,-190,0,0,0,0,0,188,188,188,188,-186,0,58,627,0,0,38,-182,-10,0,0,60,41,0,42,0,0,0,339,0,2,0,60,0,188,0,363,0,-170,-20,-20,0,503,0,188,188,188,0,0,0,-186,188,188,188,188,188,188,188,188,188,0,-186,188,188,363,0,0,0,0,0,603,0,188,10,0,0,768,188,854,-154,0,0,-26,-26,-26,188,188,0,-13,-26,-26,-32,-20,-20,0,0,0,188,30,113,113,-161,0,188,768,-36,-184,703,70,0,0,-160,73,
795,801,768,60,60,60,-173,768,0,768,-38,0,0,188,0,30,-140,-43,-131,854,854,854,188,188,0,0,0,363,0,0,79,20,188,0,-133,-130,768,768,188,0,94,0,7,768,-123,0,0,768,-126,0,30,0,104,-115,-186,0,-109,363,108,188,0,0,0,-113,0,768,30,-114,363,0,-123,0,};
static const fbas_int_t fbas_rindex[] = {0,0,18,0,8,35,0,0,0,0,0,0,0,-3,0,0,0,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,85,0,0,0,-15,0,0,0,0,52,0,0,0,0,0,0,8,0,0,0,1,0,0,0,-209,0,0,121,147,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-108,0,0,0,0,0,8,0,0,75,0,0,14,128,-196,-104,0,0,261,447,473,0,0,0,543,511,537,420,157,194,0,0,0,0,0,0,0,0,0,0,15,0,0,130,0,0,0,0,0,445,400,-93,666,702,744,0,23,0,-30,0,0,0,128,0,0,0,33,0,-91,-108,-108,0,0,0,0,0,-94,0,0,0,0,0,0,0,0,31,32,0,0,0,0,0,
-5,0,0,0,-24,0,0,0,0,0,174,34,0,0,-94,0,0,0,0,0,0,0,176,0,0,-91,0,0,0,};
static const fbas_int_t fbas_gindex[] = {0,0,0,6,0,903,22,0,0,50,125,0,922,0,0,0,0,0,178,907,1061,0,0,0,-60,0,0,0,0,0,0,-22,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,36,0,0,0,0,0,};
#define fbas_TABLESIZE 1265
static const fbas_int_t fbas_table[] = {3,11,42,175,41,48,170,38,7,39,89,87,3,88,99,90,89,87,15,88,101,90,89,61,29,33,17,90,48,89,87,92,88,31,90,14,133,92,86,17,3,65,66,92,53,54,35,84,83,85,141,86,5,197,121,169,138,153,92,67,63,186,58,99,187,121,106,121,62,101,33,121,29,33,115,121,92,115,121,69,66,31,17,70,51,93,52,57,92,65,66,35,53,156,157,70,167,168,67,92,93,137,103,66,178,179,180,112,134,142,151,159,184,162,161,93,93,93,93,93,93,173,93,3,17,185,70,70,70,70,70,89,70,93,177,93,93,93,190,93,
194,191,208,70,199,70,70,70,201,70,203,204,207,215,209,89,87,88,88,214,90,212,89,121,89,89,89,83,93,108,35,109,47,84,83,85,121,86,70,89,121,89,89,89,51,89,52,107,88,55,88,88,88,216,171,0,0,0,83,0,83,83,83,0,84,88,0,88,88,88,0,88,0,0,89,83,0,83,83,83,0,83,0,0,34,0,42,0,41,0,0,38,0,39,174,84,0,84,84,84,88,35,36,37,76,77,78,0,40,0,83,91,84,0,84,84,84,91,84,94,95,48,11,91,11,11,0,92,11,11,91,75,11,11,11,11,11,11,11,15,11,111,15,0,196,0,15,84,0,0,15,15,15,15,15,15,14,15,0,14,0,0,75,14,0,75,0,14,
14,14,14,14,14,5,14,0,5,0,0,75,5,75,75,75,5,5,5,5,5,5,0,5,93,93,93,0,0,93,0,0,93,93,70,70,70,0,0,70,0,33,70,70,0,0,75,93,93,93,93,0,0,0,0,0,0,70,70,70,70,0,76,77,78,33,0,0,0,0,89,89,89,0,0,89,0,0,89,89,0,0,3,0,0,80,81,82,91,0,0,0,0,89,89,89,88,88,88,0,0,88,105,0,88,88,83,83,83,0,0,83,0,0,83,83,0,0,0,88,88,88,91,0,0,0,0,0,0,83,83,83,0,105,0,0,105,0,0,0,34,0,0,84,84,84,0,103,84,76,105,84,84,91,0,0,91,35,36,37,0,0,0,0,40,0,84,84,84,0,91,0,91,91,91,77,91,0,103,0,76,103,0,76,0,105,0,0,0,0,0,0,0,
0,0,103,0,76,0,76,76,76,0,0,0,91,77,0,0,77,75,75,75,79,0,75,0,0,75,75,0,0,0,77,0,77,77,77,0,0,103,0,76,75,75,75,113,89,87,78,88,0,90,0,79,74,0,79,0,0,0,0,0,0,0,84,83,85,77,86,0,79,0,79,79,79,0,0,0,0,78,0,0,78,0,0,74,0,0,74,0,0,0,0,0,0,0,78,0,78,78,78,6,74,0,7,79,0,0,8,0,0,0,9,0,10,11,12,13,0,14,0,0,0,0,0,6,0,0,7,0,0,78,8,0,0,0,9,74,0,11,12,13,6,14,0,7,0,0,0,8,0,0,0,9,0,0,11,12,35,0,0,0,0,105,0,0,105,105,0,0,89,87,0,88,0,90,0,0,91,91,91,105,105,91,0,0,91,91,84,83,85,0,86,0,0,0,0,0,0,0,0,91,
91,91,0,76,76,76,103,0,76,103,103,76,76,0,0,0,0,0,0,0,0,0,0,0,103,0,76,76,76,77,77,77,0,0,77,0,0,77,77,0,0,0,0,0,89,87,158,88,0,90,0,0,77,77,77,0,0,0,0,76,77,78,84,83,85,0,86,79,79,79,0,0,79,0,0,79,79,0,0,0,0,0,80,81,82,91,0,0,0,0,79,79,79,78,78,78,0,0,78,0,0,78,78,0,74,0,0,74,74,89,87,0,88,0,90,0,78,78,78,0,0,0,74,74,74,0,0,84,83,85,0,86,0,0,0,0,89,87,0,88,0,90,89,87,0,88,0,90,0,0,0,0,0,0,84,83,85,0,86,0,84,83,85,6,86,0,7,0,0,0,8,0,0,0,9,0,10,11,12,13,0,14,0,76,77,78,6,0,79,7,0,0,0,8,0,0,
0,9,0,0,11,12,35,0,5,0,80,81,82,91,28,0,53,49,0,0,0,56,60,0,0,0,0,28,28,21,43,0,0,43,0,68,43,43,0,28,0,43,21,21,43,43,43,0,43,0,0,0,75,0,21,0,96,0,0,0,0,0,0,76,77,78,61,0,0,61,28,0,0,61,0,0,61,61,28,0,61,61,61,0,61,21,80,81,82,91,0,0,119,21,0,0,0,0,0,0,0,0,0,130,0,0,28,0,63,0,0,63,28,0,0,63,0,0,63,63,28,21,63,63,63,0,63,21,76,77,78,0,0,0,0,21,148,149,150,0,0,0,0,0,0,0,0,0,0,0,0,80,81,82,91,76,77,78,0,0,0,76,77,78,0,0,172,0,0,0,45,0,0,0,28,28,28,0,0,81,82,91,28,0,0,0,82,91,0,21,21,21,0,0,0,
0,0,21,0,0,0,202,71,72,73,74,0,0,0,206,0,0,28,0,0,0,0,213,6,0,0,7,0,28,0,8,0,21,0,9,108,0,11,12,13,0,14,0,21,0,114,115,116,0,0,0,0,120,121,122,123,124,125,126,127,128,0,0,131,132,0,0,0,0,0,0,0,0,136,0,0,0,0,0,0,0,0,0,0,0,0,145,146,0,0,0,0,0,0,0,0,0,0,147,0,0,0,0,0,152,0,154,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,181,182,0,0,0,0,0,0,0,0,188,0,0,0,0,0,192,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,210,};
static const fbas_int_t fbas_check[] = {10,0,38,46,40,10,44,43,0,45,42,43,10,45,44,47,42,43,0,45,44,47,42,17,10,10,4,47,
277,42,43,46,45,10,47,0,96,40,64,17,10,10,10,46,10,276,277,60,61,62,110,64,0,46,263,93,46,93,61,40,58,41,58,93,44,274,60,263,18,93,10,267,58,58,41,271,91,44,274,29,61,58,60,273,277,10,279,61,91,58,58,277,58,277,278,10,269,270,40,61,282,91,61,61,164,165,166,277,102,263,271,41,172,40,274,40,41,42,43,44,45,261,47,10,102,46,41,42,43,44,45,10,47,58,265,60,61,62,271,64,46,271,202,58,267,60,61,62,274,64,46,266,261,213,46,42,43,10,45,273,47,274,41,271,43,44,45,10,93,41,274,41,265,60,61,62,267,64,93,
58,274,60,61,62,10,64,10,62,41,11,43,44,45,215,158,-1,-1,-1,41,-1,43,44,45,-1,10,58,-1,60,61,62,-1,64,-1,-1,93,58,-1,60,61,62,-1,64,-1,-1,260,-1,38,-1,40,-1,-1,43,-1,45,277,41,-1,43,44,45,93,277,278,279,257,258,259,-1,284,-1,93,283,58,-1,60,61,62,283,64,269,270,266,261,283,263,264,-1,282,267,268,283,10,271,272,273,274,275,276,277,261,279,273,264,-1,277,-1,268,93,-1,-1,272,273,274,275,276,277,261,279,-1,264,-1,-1,41,268,-1,44,-1,272,273,274,275,276,277,261,279,-1,264,-1,-1,58,268,60,61,62,272,
273,274,275,276,277,-1,279,257,258,259,-1,-1,262,-1,-1,265,266,257,258,259,-1,-1,262,-1,10,265,266,-1,-1,93,280,281,282,283,-1,-1,-1,-1,-1,-1,280,281,282,283,-1,257,258,259,10,-1,-1,-1,-1,257,258,259,-1,-1,262,-1,-1,265,266,-1,-1,10,-1,-1,280,281,282,283,-1,-1,-1,-1,280,281,282,257,258,259,-1,-1,262,10,-1,265,266,257,258,259,-1,-1,262,-1,-1,265,266,-1,-1,-1,280,281,282,10,-1,-1,-1,-1,-1,-1,280,281,282,-1,41,-1,-1,44,-1,-1,-1,260,-1,-1,257,258,259,-1,10,262,10,58,265,266,41,-1,-1,44,277,278,
279,-1,-1,-1,-1,284,-1,280,281,282,-1,58,-1,60,61,62,10,64,-1,41,-1,41,44,-1,44,-1,93,-1,-1,-1,-1,-1,-1,-1,-1,-1,58,-1,58,-1,60,61,62,-1,-1,-1,93,41,-1,-1,44,257,258,259,10,-1,262,-1,-1,265,266,-1,-1,-1,58,-1,60,61,62,-1,-1,93,-1,93,280,281,282,41,42,43,10,45,-1,47,-1,41,10,-1,44,-1,-1,-1,-1,-1,-1,-1,60,61,62,93,64,-1,58,-1,60,61,62,-1,-1,-1,-1,41,-1,-1,44,-1,-1,41,-1,-1,44,-1,-1,-1,-1,-1,-1,-1,58,-1,60,61,62,261,58,-1,264,93,-1,-1,268,-1,-1,-1,272,-1,274,275,276,277,-1,279,-1,-1,-1,-1,-1,
261,-1,-1,264,-1,-1,93,268,-1,-1,-1,272,93,-1,275,276,277,261,279,-1,264,-1,-1,-1,268,-1,-1,-1,272,-1,-1,275,276,277,-1,-1,-1,-1,262,-1,-1,265,266,-1,-1,42,43,-1,45,-1,47,-1,-1,257,258,259,280,281,262,-1,-1,265,266,60,61,62,-1,64,-1,-1,-1,-1,-1,-1,-1,-1,280,281,282,-1,257,258,259,262,-1,262,265,266,265,266,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,280,-1,280,281,282,257,258,259,-1,-1,262,-1,-1,265,266,-1,-1,-1,-1,-1,42,43,44,45,-1,47,-1,-1,280,281,282,-1,-1,-1,-1,257,258,259,60,61,62,-1,64,257,258,
259,-1,-1,262,-1,-1,265,266,-1,-1,-1,-1,-1,280,281,282,283,-1,-1,-1,-1,280,281,282,257,258,259,-1,-1,262,-1,-1,265,266,-1,262,-1,-1,265,266,42,43,-1,45,-1,47,-1,280,281,282,-1,-1,-1,280,281,282,-1,-1,60,61,62,-1,64,-1,-1,-1,-1,42,43,-1,45,-1,47,42,43,-1,45,-1,47,-1,-1,-1,-1,-1,-1,60,61,62,-1,64,-1,60,61,62,261,64,-1,264,-1,-1,-1,268,-1,-1,-1,272,-1,274,275,276,277,-1,279,-1,257,258,259,261,-1,262,264,-1,-1,-1,268,-1,-1,-1,272,-1,-1,275,276,277,-1,2,-1,280,281,282,283,4,-1,10,7,-1,-1,-1,11,
16,-1,-1,-1,-1,17,18,4,261,-1,-1,264,-1,29,267,268,-1,29,-1,272,17,18,275,276,277,-1,279,-1,-1,-1,42,-1,29,-1,50,-1,-1,-1,-1,-1,-1,257,258,259,261,-1,-1,264,60,-1,-1,268,-1,-1,271,272,68,-1,275,276,277,-1,279,60,280,281,282,283,-1,-1,82,68,-1,-1,-1,-1,-1,-1,-1,-1,-1,93,-1,-1,96,-1,261,-1,-1,264,102,-1,-1,268,-1,-1,271,272,110,96,275,276,277,-1,279,102,257,258,259,-1,-1,-1,-1,110,130,131,132,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,280,281,282,283,257,258,259,-1,-1,-1,257,258,259,-1,-1,160,-1,-1,
-1,6,-1,-1,-1,164,165,166,-1,-1,281,282,283,172,-1,-1,-1,282,283,-1,164,165,166,-1,-1,-1,-1,-1,172,-1,-1,-1,195,38,39,40,41,-1,-1,-1,199,-1,-1,202,-1,-1,-1,-1,211,261,-1,-1,264,-1,213,-1,268,-1,202,-1,272,66,-1,275,276,277,-1,279,-1,213,-1,76,77,78,-1,-1,-1,-1,83,84,85,86,87,88,89,90,91,-1,-1,94,95,-1,-1,-1,-1,-1,-1,-1,-1,104,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,117,118,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,129,-1,-1,-1,-1,-1,135,-1,137,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
-1,-1,-1,-1,-1,-1,-1,-1,167,168,-1,-1,-1,-1,-1,-1,-1,-1,177,-1,-1,-1,-1,-1,183,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,204,};
#define fbas_FINAL 1
#define fbas_MAXTOKEN 284
#define fbas_UNDFTOKEN 346
#define fbas_TRANSLATE(a) ((a) > fbas_MAXTOKEN ? fbas_UNDFTOKEN : (a))
#if fbas_DEBUG
static const char *const fbas_name[] = {
"end-of-file",0,0,0,0,0,0,0,0,0,"'\\n'",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"'&'",0,"'('","')'","'*'","'+'","','","'-'","'.'","'/'",0,0,0,0,0,0,0,0,0,0,"':'",0,"'<'","'='","'>'",0,"'@'",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"'['",0,"']'",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"BT_NEQ","BT_GTEQ","BT_LTEQ","BT_NIL","BT_IF","BT_THEN","BT_ELSE","BT_FOR","BT_TO","BT_STEP","BT_NEXT","BT_DO","BT_WHILE","BT_UNTIL","BT_LOOP","BT_GOTO","BT_DEF","BT_END","BT_LET","BT_CURRFUNC","BT_ID","BT_STRING","BT_NUM","BT_OR","BT_AND","BT_IN","BT_MOD","BT_NOT",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
"illegal-symbol",};
static const char *const fbas_rule[] = {"$accept : script",
"$$1 :",
"script : $$1 maybe_newlines program",
"program : func_def newlines program",
"program : line program",
"$$2 :",
"program : BT_END newlines $$2 program",
"program :",
"line : lineno_label statement sep",
"line : statement sep",
"sep : ':'",
"sep : newlines",
"newlines : '\\n'",
"newlines : newlines '\\n'",
"maybe_newlines : newlines",
"maybe_newlines :",
"lineno_label : BT_NUM",
"lineno_label : BT_ID ':'",
"statement : s_goto",
"statement : e_call",
"statement : s_assign",
"statement : s_if",
"statement : s_for",
"statement : s_loops",
"statement : s_return",
"s_goto : BT_GOTO BT_ID",
"s_goto : BT_GOTO BT_NUM",
"s_assign : BT_LET assign",
"s_assign : assign",
"assign : var '=' expr",
"$$3 :",
"s_return : BT_LET BT_CURRFUNC '=' $$3 expr",
"$$4 :",
"s_return : BT_CURRFUNC '=' $$4 expr",
"s_if : if_then statement",
"$$5 :",
"s_if : if_then newlines func_body $$5 BT_END BT_IF",
"$$6 :",
"$$7 :",
"s_if : if_then newlines func_body BT_ELSE $$6 newlines func_body $$7 BT_END BT_IF",
"if_then : BT_IF expr BT_THEN",
"s_for : s_for_in",
"s_for : s_for_plain",
"$$8 :",
"$$9 :",
"s_for_in : BT_FOR var BT_IN var newlines $$8 func_body $$9 for_next",
"$$10 :",
"$$11 :",
"$$12 :",
"$$13 :",
"s_for_plain : BT_FOR BT_ID '=' $$10 expr $$11 BT_TO expr $$12 for_step $$13 newlines func_body for_next",
"for_step :",
"for_step : BT_STEP expr",
"for_next : BT_NEXT",
"for_next : BT_NEXT var",
"$$14 :",
"s_loops : BT_DO $$14 s_loop_body",
"s_loop_body : s_while_loop",
"s_loop_body : s_until_loop",
"s_loop_body : s_loop_while",
"s_loop_body : s_loop_until",
"$$15 :",
"s_while_loop : BT_WHILE expr newlines $$15 func_body BT_LOOP",
"$$16 :",
"s_until_loop : BT_UNTIL expr newlines $$16 func_body BT_LOOP",
"s_loop_while : newlines func_body BT_LOOP BT_WHILE expr",
"s_loop_until : newlines func_body BT_LOOP BT_UNTIL expr",
"expr : BT_NUM",
"expr : BT_STRING",
"expr : BT_NIL",
"expr : var",
"expr : '&' var",
"expr : e_call",
"expr : '(' expr ')'",
"expr : expr '=' expr",
"expr : expr BT_NEQ expr",
"expr : expr BT_GTEQ expr",
"expr : expr BT_LTEQ expr",
"expr : expr '>' expr",
"expr : expr '<' expr",
"expr : expr BT_IN var",
"expr : e_or",
"expr : e_and",
"expr : expr '+' expr",
"expr : expr '-' expr",
"expr : expr '*' expr",
"expr : expr '/' expr",
"expr : expr BT_MOD expr",
"expr : '-' expr",
"expr : '+' expr",
"expr : BT_NOT expr",
"expr : expr '@' expr",
"$$17 :",
"var : BT_ID $$17 arridx",
"arridx :",
"arridx : arridx '[' ']'",
"arridx : arridx '[' aix_expr ']'",
"arridx : arridx '.' BT_ID",
"arridx : arridx '.' BT_STRING",
"aix_expr : expr",
"$$18 :",
"aix_expr : aix_expr ',' $$18 expr",
"$$19 :",
"e_or : expr BT_OR $$19 expr",
"$$20 :",
"e_and : expr BT_AND $$20 expr",
"$$21 :",
"e_call : var '(' $$21 call_arg ')'",
"call_arg :",
"call_arg : expr",
"call_arg : expr ',' call_arg",
"$$22 :",
"$$23 :",
"$$24 :",
"func_def : $$22 BT_DEF BT_ID $$23 '(' arg_def ')' $$24 newlines func_body BT_END BT_DEF",
"arg_def :",
"arg_def : BT_ID",
"arg_def : '.' '.' '.'",
"arg_def : arg_def ',' BT_ID",
"arg_def : arg_def ',' '.' '.' '.'",
"func_body : line func_body",
"func_body :",
};
#endif

#line 499 "fbas.y"

GFAWK_API void fbas_error(gfawk_ctx_t *ctx, fbas_STYPE tok, const char *msg) { libgfawk_error(ctx, msg, ctx->parser.isp->fn, ctx->parser.isp->line+1, ctx->parser.isp->col+1); }

GFAWK_API int gfawk_lex_fbas(fbas_STYPE *lval, gfawk_ctx_t *ctx);
GFAWK_API int gfawk_parse_fbas(gfawk_ctx_t *ctx) { gfawk_parser_loop(fbas_yyctx_t, fbas_STYPE, gfawk_lex_fbas, fbas_parse, ctx, fbas_RES_NEXT, fbas_RES_DONE); }
#line 197 "fbas.y.tab.c"

#if fbas_DEBUG
#include <stdio.h> /* needed for printf */
#endif

#include <stdlib.h> /* needed for malloc, etc */
#include <string.h> /* needed for memset */

/* allocate initial stack or double stack size, up to yyctx->stack_max_depth */
static int fbas_growstack(fbas_yyctx_t *yyctx, fbas_STACKDATA *data)
{
	int i;
	unsigned newsize;
	fbas_int_t *newss;
	fbas_STYPE *newvs;

	if ((newsize = data->stacksize) == 0)
		newsize = fbas_INITSTACKSIZE;
	else if (newsize >= yyctx->stack_max_depth)
		return fbas_ENOMEM;
	else if ((newsize *= 2) > yyctx->stack_max_depth)
		newsize = yyctx->stack_max_depth;

	i = (int)(data->s_mark - data->s_base);
	newss = (fbas_int_t *) realloc(data->s_base, newsize * sizeof(*newss));
	if (newss == 0)
		return fbas_ENOMEM;

	data->s_base = newss;
	data->s_mark = newss + i;

	newvs = (fbas_STYPE *) realloc(data->l_base, newsize * sizeof(*newvs));
	if (newvs == 0)
		return fbas_ENOMEM;

	data->l_base = newvs;
	data->l_mark = newvs + i;

	data->stacksize = newsize;
	data->s_last = data->s_base + newsize - 1;
	return 0;
}

static void fbas_freestack(fbas_STACKDATA *data)
{
	free(data->s_base);
	free(data->l_base);
	memset(data, 0, sizeof(*data));
}

#define fbas_ABORT  goto yyabort
#define fbas_REJECT goto yyabort
#define fbas_ACCEPT goto yyaccept
#define fbas_ERROR  goto yyerrlab

int fbas_parse_init(fbas_yyctx_t *yyctx)
{
#if fbas_DEBUG
	const char *yys;

	if ((yys = getenv("fbas_DEBUG")) != 0) {
		yyctx->yyn = *yys;
		if (yyctx->yyn >= '0' && yyctx->yyn <= '9')
			yyctx->debug = yyctx->yyn - '0';
	}
#endif

	memset(&yyctx->val, 0, sizeof(yyctx->val));
	memset(&yyctx->lval, 0, sizeof(yyctx->lval));

	yyctx->yym = 0;
	yyctx->yyn = 0;
	yyctx->nerrs = 0;
	yyctx->errflag = 0;
	yyctx->chr = fbas_EMPTY;
	yyctx->state = 0;

	memset(&yyctx->stack, 0, sizeof(yyctx->stack));

	yyctx->stack_max_depth = fbas_INITSTACKSIZE > 10000 ? fbas_INITSTACKSIZE : 10000;
	if (yyctx->stack.s_base == NULL && fbas_growstack(yyctx, &yyctx->stack) == fbas_ENOMEM)
		return -1;
	yyctx->stack.s_mark = yyctx->stack.s_base;
	yyctx->stack.l_mark = yyctx->stack.l_base;
	yyctx->state = 0;
	*yyctx->stack.s_mark = 0;
	yyctx->jump = 0;
	return 0;
}


#define fbas_GETCHAR(labidx) \
do { \
	if (used)               { yyctx->jump = labidx; return fbas_RES_NEXT; } \
	getchar_ ## labidx:;    yyctx->chr = tok; yyctx->lval = *lval; used = 1; \
} while(0)

fbas_res_t fbas_parse(fbas_yyctx_t *yyctx, fbas_ctx_t *ctx, int tok, fbas_STYPE *lval)
{
	int used = 0;
#if fbas_DEBUG
	const char *yys;
#endif

yyloop:;
	if (yyctx->jump == 1) { yyctx->jump = 0; goto getchar_1; }
	if (yyctx->jump == 2) { yyctx->jump = 0; goto getchar_2; }

	if ((yyctx->yyn = fbas_defred[yyctx->state]) != 0)
		goto yyreduce;
	if (yyctx->chr < 0) {
		fbas_GETCHAR(1);
		if (yyctx->chr < 0)
			yyctx->chr = fbas_EOF;
#if fbas_DEBUG
		if (yyctx->debug) {
			if ((yys = fbas_name[fbas_TRANSLATE(yyctx->chr)]) == NULL)
				yys = fbas_name[fbas_UNDFTOKEN];
			printf("yyctx->debug: state %d, reading %d (%s)\n", yyctx->state, yyctx->chr, yys);
		}
#endif
	}
	if (((yyctx->yyn = fbas_sindex[yyctx->state]) != 0) && (yyctx->yyn += yyctx->chr) >= 0 && yyctx->yyn <= fbas_TABLESIZE && fbas_check[yyctx->yyn] == (fbas_int_t) yyctx->chr) {
#if fbas_DEBUG
		if (yyctx->debug)
			printf("yyctx->debug: state %d, shifting to state %d\n", yyctx->state, fbas_table[yyctx->yyn]);
#endif
		if (yyctx->stack.s_mark >= yyctx->stack.s_last && fbas_growstack(yyctx, &yyctx->stack) == fbas_ENOMEM)
			goto yyoverflow;
		yyctx->state = fbas_table[yyctx->yyn];
		*++yyctx->stack.s_mark = fbas_table[yyctx->yyn];
		*++yyctx->stack.l_mark = yyctx->lval;
		yyctx->chr = fbas_EMPTY;
		if (yyctx->errflag > 0)
			--yyctx->errflag;
		goto yyloop;
	}
	if (((yyctx->yyn = fbas_rindex[yyctx->state]) != 0) && (yyctx->yyn += yyctx->chr) >= 0 && yyctx->yyn <= fbas_TABLESIZE && fbas_check[yyctx->yyn] == (fbas_int_t) yyctx->chr) {
		yyctx->yyn = fbas_table[yyctx->yyn];
		goto yyreduce;
	}
	if (yyctx->errflag != 0)
		goto yyinrecovery;

	fbas_error(ctx, yyctx->lval, "syntax error");

	goto yyerrlab;	/* redundant goto avoids 'unused label' warning */
yyerrlab:
	++yyctx->nerrs;

yyinrecovery:
	if (yyctx->errflag < 3) {
		yyctx->errflag = 3;
		for(;;) {
			if (((yyctx->yyn = fbas_sindex[*yyctx->stack.s_mark]) != 0) && (yyctx->yyn += fbas_ERRCODE) >= 0 && yyctx->yyn <= fbas_TABLESIZE && fbas_check[yyctx->yyn] == (fbas_int_t) fbas_ERRCODE) {
#if fbas_DEBUG
				if (yyctx->debug)
					printf("yyctx->debug: state %d, error recovery shifting to state %d\n", *yyctx->stack.s_mark, fbas_table[yyctx->yyn]);
#endif
				if (yyctx->stack.s_mark >= yyctx->stack.s_last && fbas_growstack(yyctx, &yyctx->stack) == fbas_ENOMEM)
					goto yyoverflow;
				yyctx->state = fbas_table[yyctx->yyn];
				*++yyctx->stack.s_mark = fbas_table[yyctx->yyn];
				*++yyctx->stack.l_mark = yyctx->lval;
				goto yyloop;
			}
			else {
#if fbas_DEBUG
				if (yyctx->debug)
					printf("yyctx->debug: error recovery discarding state %d\n", *yyctx->stack.s_mark);
#endif
				if (yyctx->stack.s_mark <= yyctx->stack.s_base)
					goto yyabort;
				--yyctx->stack.s_mark;
				--yyctx->stack.l_mark;
			}
		}
	}
	else {
		if (yyctx->chr == fbas_EOF)
			goto yyabort;
#if fbas_DEBUG
		if (yyctx->debug) {
			if ((yys = fbas_name[fbas_TRANSLATE(yyctx->chr)]) == NULL)
				yys = fbas_name[fbas_UNDFTOKEN];
			printf("yyctx->debug: state %d, error recovery discards token %d (%s)\n", yyctx->state, yyctx->chr, yys);
		}
#endif
		yyctx->chr = fbas_EMPTY;
		goto yyloop;
	}

yyreduce:
#if fbas_DEBUG
	if (yyctx->debug)
		printf("yyctx->debug: state %d, reducing by rule %d (%s)\n", yyctx->state, yyctx->yyn, fbas_rule[yyctx->yyn]);
#endif
	yyctx->yym = fbas_len[yyctx->yyn];
	if (yyctx->yym > 0)
		yyctx->val = yyctx->stack.l_mark[1 - yyctx->yym];
	else
		memset(&yyctx->val, 0, sizeof yyctx->val);

	switch (yyctx->yyn) {
case 1:
#line 84 "fbas.y"
	{
		if (bas_init_labels(ctx) != 0) return -1;

		/* the first thing in a BASIC program is main() - emulate it */
		gfawk_symtab_regfunc(ctx, "main", GFAWK_CURR_IP(), 1, -1);
		
		ctx->fp = ctx->sp;
	}
break;
case 2:
#line 94 "fbas.y"
	{
		bas_end_main(ctx);
		if (bas_uninit_labels(ctx) != 0) return -1;
	}
break;
case 5:
#line 103 "fbas.y"
	{ bas_end_main(ctx); }
break;
case 16:
#line 125 "fbas.y"
	{ bas_add_label(ctx, NULL, yyctx->stack.l_mark[0].num); }
break;
case 17:
#line 126 "fbas.y"
	{ bas_add_label(ctx, yyctx->stack.l_mark[-1].str, 0); }
break;
case 19:
#line 131 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_POP); /* void experssion's result value shall be removed from the stack */ }
break;
case 25:
#line 140 "fbas.y"
	{ bas_add_jump(ctx, yyctx->stack.l_mark[0].str, 0); }
break;
case 26:
#line 141 "fbas.y"
	{ bas_add_jump(ctx, NULL, yyctx->stack.l_mark[0].num); }
break;
case 29:
#line 150 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_SET); gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL); gfawkc_addi(ctx, GFAWKI_POP); /* void expr*/ }
break;
case 30:
#line 155 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_POP); }
break;
case 32:
#line 156 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_POP); }
break;
case 34:
#line 161 "fbas.y"
	{
				size_t jmp1 = gfawk_pop_num(ctx, 1);
				ctx->code.code[jmp1].data.num = GFAWK_CURR_IP();
			}
break;
case 35:
#line 168 "fbas.y"
	{
				size_t jmp1 = gfawk_pop_num(ctx, 1);
				ctx->code.code[jmp1].data.num = GFAWK_CURR_IP();
			}
break;
case 37:
#line 176 "fbas.y"
	{
			gfawkc_addi(ctx, GFAWKI_JMP);
			GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 777);
		}
break;
case 38:
#line 181 "fbas.y"
	{
			size_t jmp_then_post = gfawk_pop_num(ctx, 1), jmp_if = gfawk_pop_num(ctx, 1);
			ctx->code.code[jmp_then_post].data.num = GFAWK_CURR_IP();
			ctx->code.code[jmp_if].data.num = jmp_then_post+1;
		}
break;
case 40:
#line 190 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_POPJZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 777); }
break;
case 43:
#line 200 "fbas.y"
	{
				gfawkc_addi(ctx, GFAWKI_FORIN_FIRST);
				gfawkc_addi(ctx, GFAWKI_JMP); /* skip statements first, so next can load the variable first */
				gfawkc_addnum(ctx, 0);
				GFAWK_PUSH_IP();
			}
break;
case 44:
#line 207 "fbas.y"
	{
				size_t begin = gfawk_pop_num(ctx, 1);
				gfawkc_addi(ctx, GFAWKI_FORIN_NEXT);
				gfawkc_addnum(ctx, begin);
				ctx->code.code[begin-1].data.num = GFAWK_CURR_IP()-2;
			}
break;
case 46:
#line 218 "fbas.y"
	{
				gfawkc_addi(ctx, GFAWKI_MAKE_SYMREF);
				gfawkc_addsymref(ctx, yyctx->stack.l_mark[-1].str, 0, ctx->compiler.funcdef_offs);
				gfawkc_addnum(ctx, 0);
			}
break;
case 47:
#line 224 "fbas.y"
	{
				gfawkc_addi(ctx, GFAWKI_SET);
				gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL);
				gfawkc_addi(ctx, GFAWKI_POP); /* void expr */

				gfawkc_addi(ctx, GFAWKI_JMP); /* jump-in: in the first iteration, skip condition and step and start at the body  */
				GFAWK_PUSH_IP(); /* slot A */
				gfawkc_addnum(ctx, 0);

				GFAWK_PUSH_IP(); /* slot B */
			}
break;
case 48:
#line 236 "fbas.y"
	{
				/* check range : if ((to-VAR)*step) >= 0, we can continue  - it's really  ((to-(VAR-step))*step) >= 0 because we step only after deciding */

				/* 'to' expr is already on the stack get the VAR and sub from 'to' */
				gfawkc_addi(ctx, GFAWKI_MAKE_SYMREF);
				gfawkc_addsymref(ctx, yyctx->stack.l_mark[-6].str, 0, ctx->compiler.funcdef_offs);
				gfawkc_addnum(ctx, 0);
				gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL);
				gfawkc_addi(ctx, GFAWKI_SUB);
			}
break;
case 49:
#line 247 "fbas.y"
	{
				/* need to dup the top 2 cells for the mul so step can be preserved for the actual stepping, plus swap them for adjusting VAR with step */
				gfawkc_addi(ctx, GFAWKI_PUSH_REL); gfawkc_addnum(ctx, -1);
				gfawkc_addi(ctx, GFAWKI_PUSH_REL); gfawkc_addnum(ctx, -3);

				/* step and (to-VAR) are on the stack */
				gfawkc_addi(ctx, GFAWKI_PUSH_REL); gfawkc_addnum(ctx, -2);
				gfawkc_addi(ctx, GFAWKI_SUB);

				/* step and (to-(VAR-step)) are on the stack */
				gfawkc_addi(ctx, GFAWKI_MUL);

				/* push 0; stack is ((to-(VAR-step))*step),0 now */
				gfawkc_addi(ctx, GFAWKI_PUSH_NUM); gfawkc_addnum(ctx, 0);

				gfawkc_addi(ctx, GFAWKI_GTEQ);
				gfawkc_addi(ctx, GFAWKI_POPJZ); /* jump out on false */
				GFAWK_PUSH_IP(); /* slot C */

				gfawkc_addnum(ctx, 0);

				/* step; stack is [1-] = step, [-2] = ((to-(VAR-step))*step) */

				gfawkc_addi(ctx, GFAWKI_MAKE_SYMREF);
				gfawkc_addsymref(ctx, yyctx->stack.l_mark[-8].str, 0, ctx->compiler.funcdef_offs);
				gfawkc_addnum(ctx, 0);
				gfawkc_addi(ctx, GFAWKI_PUSH_TOPVAR);
				gfawkc_addi(ctx, GFAWKI_PUSH_REL); gfawkc_addnum(ctx, -3);  /* [-1]=VAR, [-2]=step, [-3]=... */
				gfawkc_addi(ctx, GFAWKI_ADD); gfawkc_addi(ctx, GFAWKI_SET);

				gfawkc_addi(ctx, GFAWKI_POP); /* void expr (stepping) */
				gfawkc_addi(ctx, GFAWKI_POP); /* remove step */
				gfawkc_addi(ctx, GFAWKI_POP); /* remove the original ((to-VAR)*step)*/

				gfawkc_addi(ctx, GFAWKI_JMP); /* skip 3rd expr */
				GFAWK_PUSH_IP(); /* slot D */
				gfawkc_addnum(ctx, 0);


				gfawkc_addi(ctx, GFAWKI_JMP); /* jump back to the check */
				GFAWK_PUSH_IP(); /* slot E */
				gfawkc_addnum(ctx, 0);
			}
break;
case 50:
#line 291 "fbas.y"
	{
				size_t jumpin, jback3rd, jskip, jout, rerun;

				jback3rd = gfawk_pop_num(ctx, 1); /* slot E */
				jskip = gfawk_pop_num(ctx, 1);    /* slot D */
				jout = gfawk_pop_num(ctx, 1);     /* slot C */
				rerun = gfawk_pop_num(ctx, 1);    /* slot B */
				jumpin = gfawk_pop_num(ctx, 1);   /* slot A */

				gfawkc_addi(ctx, GFAWKI_JMP); /* jump back to execute the 3rd expr */
				gfawkc_addnum(ctx, jskip+1);

				ctx->code.code[jumpin].data.num = jback3rd+1;
				ctx->code.code[jback3rd].data.num = rerun;
				ctx->code.code[jskip].data.num = jback3rd+1;
				ctx->code.code[jout].data.num = GFAWK_CURR_IP();
				gfawkc_addi(ctx, GFAWKI_POP);
				gfawkc_addi(ctx, GFAWKI_POP);
			}
break;
case 51:
#line 313 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_NUM); gfawkc_addnum(ctx, 1); }
break;
case 54:
#line 319 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_POP); /* void experssion */ }
break;
case 55:
#line 323 "fbas.y"
	{ GFAWK_PUSH_IP(); /*jump back here to repeat */ }
break;
case 61:
#line 333 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_POPJZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 0); }
break;
case 62:
#line 335 "fbas.y"
	{ loop_pretest_jumpback(); }
break;
case 63:
#line 339 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_POPJNZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 0); }
break;
case 64:
#line 341 "fbas.y"
	{ loop_pretest_jumpback(); }
break;
case 65:
#line 346 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_POPJNZ); gfawkc_addnum(ctx, gfawk_pop_num(ctx, 1));}
break;
case 66:
#line 351 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_POPJZ); gfawkc_addnum(ctx, gfawk_pop_num(ctx, 1));}
break;
case 67:
#line 356 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_NUM); gfawkc_addnum(ctx, yyctx->stack.l_mark[0].num); }
break;
case 68:
#line 357 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, yyctx->stack.l_mark[0].str); gfawk_free(ctx, yyctx->stack.l_mark[0].str); }
break;
case 69:
#line 358 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_NIL); }
break;
case 70:
#line 359 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL); }
break;
case 74:
#line 363 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_EQ); }
break;
case 75:
#line 364 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_NEQ); }
break;
case 76:
#line 365 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_GTEQ); }
break;
case 77:
#line 366 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_LTEQ); }
break;
case 78:
#line 367 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_GT); }
break;
case 79:
#line 368 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_LT); }
break;
case 80:
#line 369 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_IN); }
break;
case 83:
#line 372 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_ADD); }
break;
case 84:
#line 373 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_SUB); }
break;
case 85:
#line 374 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_MUL); }
break;
case 86:
#line 375 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_DIV); }
break;
case 87:
#line 376 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_MOD); }
break;
case 88:
#line 377 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_NEG); }
break;
case 90:
#line 379 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_NOT); }
break;
case 91:
#line 380 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_CONCAT); }
break;
case 92:
#line 384 "fbas.y"
	{ gfawk_push_num(ctx, ctx->compiler.numidx); ctx->compiler.numidx = 0; }
break;
case 93:
#line 386 "fbas.y"
	{
			gfawkc_addi(ctx, GFAWKI_MAKE_SYMREF);
			gfawkc_addsymref(ctx, yyctx->stack.l_mark[-2].str, ctx->compiler.numidx, ctx->compiler.funcdef_offs);
			gfawkc_addnum(ctx, ctx->compiler.numidx);
			gfawk_free(ctx, yyctx->stack.l_mark[-2].str);
			ctx->compiler.numidx = gfawk_pop_num(ctx, 1);
		}
break;
case 95:
#line 397 "fbas.y"
	{ ctx->compiler.numidx = -1; }
break;
case 96:
#line 398 "fbas.y"
	{ ctx->compiler.numidx++; }
break;
case 97:
#line 399 "fbas.y"
	{ ctx->compiler.numidx++; gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, yyctx->stack.l_mark[0].str); gfawk_free(ctx, yyctx->stack.l_mark[0].str); }
break;
case 98:
#line 400 "fbas.y"
	{ ctx->compiler.numidx++; gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, yyctx->stack.l_mark[0].str); gfawk_free(ctx, yyctx->stack.l_mark[0].str); }
break;
case 100:
#line 405 "fbas.y"
	{ parse_aix_expr(); }
break;
case 101:
#line 406 "fbas.y"
	{ gfawkc_addi(ctx, GFAWKI_CONCAT); }
break;
case 102:
#line 411 "fbas.y"
	{ lazy_binop1(ctx, 1); }
break;
case 103:
#line 412 "fbas.y"
	{ lazy_binop2(ctx, 1); }
break;
case 104:
#line 417 "fbas.y"
	{ lazy_binop1(ctx, 0); }
break;
case 105:
#line 418 "fbas.y"
	{ lazy_binop2(ctx, 0); }
break;
case 106:
#line 422 "fbas.y"
	{ gfawk_push_num(ctx, ctx->compiler.numargs); ctx->compiler.numargs = 0; }
break;
case 107:
#line 424 "fbas.y"
	{
			size_t old_numargs;

			old_numargs = gfawk_pop_num(ctx, 1);

			gfawkc_addi(ctx, GFAWKI_CALL);
			gfawkc_addnum(ctx, ctx->compiler.numargs);
			ctx->compiler.numargs = old_numargs;
		}
break;
case 109:
#line 437 "fbas.y"
	{ ctx->compiler.numargs++; }
break;
case 110:
#line 438 "fbas.y"
	{ ctx->compiler.numargs++; }
break;
case 111:
#line 442 "fbas.y"
	{
		gfawk_cell_t *lc = gfawk_push_alloc(ctx), *lc2 = gfawk_push_alloc(ctx);
		lc->data.arr = (gfawk_arr_t *)ctx->compiler.labels;
		lc2->data.arr = (gfawk_arr_t *)ctx->compiler.lablink;
		if (bas_init_labels(ctx) != 0) return -1;
		gfawk_push_num(ctx, ctx->fp);  /* we are really in main, that has an fp and numargs; save and reset it */
		gfawkc_addi(ctx, GFAWKI_JMP); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 777); /* we are really in main() - need to jump over the function */
		ctx->fp = ctx->sp;
		ctx->compiler.funcdef_offs = ctx->sp;
	}
break;
case 112:
#line 452 "fbas.y"
	{ ctx->compiler.numfixedargs = -1; ctx->compiler.numargs = 0; }
break;
case 113:
#line 453 "fbas.y"
	{ gfawk_symtab_regfunc(ctx, yyctx->stack.l_mark[-4].str, GFAWK_CURR_IP(), ctx->compiler.numargs, ctx->compiler.numfixedargs); ctx->fp = ctx->sp; ctx->parser.curr_func = yyctx->stack.l_mark[-4].str; gfawkc_addi(ctx, GFAWKI_PUSH_NIL); /* this is going to be the return value */ }
break;
case 114:
#line 457 "fbas.y"
	{
		int res;
		size_t jmp_over, n;
		gfawk_cell_t cell;

		/* epilogue */
		gfawkc_addi(ctx, GFAWKI_RET);
		gfawkc_addnum(ctx, ctx->compiler.numargs + (ctx->compiler.numfixedargs >= 0));
		for(n = 0; n < ctx->compiler.numargs + (ctx->compiler.numfixedargs >= 0); n++) {
			gfawk_cell_t cell;
			gfawk_pop(ctx, &cell);
			gfawk_cell_free(ctx, &cell);
		}

		ctx->fp = 0;
		jmp_over = gfawk_pop_num(ctx, 1); /* go back to set the jump-over address */
		ctx->code.code[jmp_over].data.num = GFAWK_CURR_IP();
		ctx->fp = gfawk_pop_num(ctx, 1);
		ctx->compiler.funcdef_offs = 0;

		res = bas_uninit_labels(ctx);
		gfawk_pop(ctx, &cell); ctx->compiler.lablink = (htpp_t *)cell.data.arr;
		gfawk_pop(ctx, &cell); ctx->compiler.labels = (htpp_t *)cell.data.arr;
		free(ctx->parser.curr_func); ctx->parser.curr_func = NULL;
		if (res != 0) return -1;
	}
break;
case 116:
#line 487 "fbas.y"
	{ gfawk_push_str(ctx, yyctx->stack.l_mark[0].str); gfawk_free(ctx, yyctx->stack.l_mark[0].str); ctx->compiler.numargs++; }
break;
case 117:
#line 488 "fbas.y"
	{ ctx->compiler.numfixedargs = ctx->compiler.numargs; gfawk_push_str(ctx, "VARARG"); }
break;
case 118:
#line 489 "fbas.y"
	{ gfawk_push_str(ctx, yyctx->stack.l_mark[0].str); gfawk_free(ctx, yyctx->stack.l_mark[0].str); ctx->compiler.numargs++; }
break;
case 119:
#line 490 "fbas.y"
	{ ctx->compiler.numfixedargs = ctx->compiler.numargs; gfawk_push_str(ctx, "VARARG"); }
break;
#line 866 "fbas.y.tab.c"
	}
	yyctx->stack.s_mark -= yyctx->yym;
	yyctx->state = *yyctx->stack.s_mark;
	yyctx->stack.l_mark -= yyctx->yym;
	yyctx->yym = fbas_lhs[yyctx->yyn];
	if (yyctx->state == 0 && yyctx->yym == 0) {
#if fbas_DEBUG
		if (yyctx->debug)
			printf("yyctx->debug: after reduction, shifting from state 0 to state %d\n", fbas_FINAL);
#endif
		yyctx->state = fbas_FINAL;
		*++yyctx->stack.s_mark = fbas_FINAL;
		*++yyctx->stack.l_mark = yyctx->val;
		if (yyctx->chr < 0) {
			fbas_GETCHAR(2);
			if (yyctx->chr < 0)
				yyctx->chr = fbas_EOF;
#if fbas_DEBUG
			if (yyctx->debug) {
				if ((yys = fbas_name[fbas_TRANSLATE(yyctx->chr)]) == NULL)
					yys = fbas_name[fbas_UNDFTOKEN];
				printf("yyctx->debug: state %d, reading %d (%s)\n", fbas_FINAL, yyctx->chr, yys);
			}
#endif
		}
		if (yyctx->chr == fbas_EOF)
			goto yyaccept;
		goto yyloop;
	}
	if (((yyctx->yyn = fbas_gindex[yyctx->yym]) != 0) && (yyctx->yyn += yyctx->state) >= 0 && yyctx->yyn <= fbas_TABLESIZE && fbas_check[yyctx->yyn] == (fbas_int_t) yyctx->state)
		yyctx->state = fbas_table[yyctx->yyn];
	else
		yyctx->state = fbas_dgoto[yyctx->yym];
#if fbas_DEBUG
	if (yyctx->debug)
		printf("yyctx->debug: after reduction, shifting from state %d to state %d\n", *yyctx->stack.s_mark, yyctx->state);
#endif
	if (yyctx->stack.s_mark >= yyctx->stack.s_last && fbas_growstack(yyctx, &yyctx->stack) == fbas_ENOMEM)
		goto yyoverflow;
	*++yyctx->stack.s_mark = (fbas_int_t) yyctx->state;
	*++yyctx->stack.l_mark = yyctx->val;
	goto yyloop;

yyoverflow:
	fbas_error(ctx, yyctx->lval, "yacc stack overflow");

yyabort:
	fbas_freestack(&yyctx->stack);
	return fbas_RES_ABORT;

yyaccept:
	fbas_freestack(&yyctx->stack);
	return fbas_RES_DONE;
}
