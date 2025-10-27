
#ifdef YY_QUERY_API_VER
#define YY_BYACCIC
#define YY_API_MAJOR 1
#define YY_API_MINOR 0
#endif /*YY_QUERY_API_VER*/

#define gfawk_EMPTY        (-1)
#define gfawk_clearin      (gfawk_chr = gfawk_EMPTY)
#define gfawk_errok        (gfawk_errflag = 0)
#define gfawk_RECOVERING() (gfawk_errflag != 0)
#define gfawk_ENOMEM       (-2)
#define gfawk_EOF          0
#line 16 "gfawk.y.tab.c"
#include "gfawk.y.tab.h"
static const gfawk_int_t gfawk_lhs[] = {-1,2,0,1,1,4,6,3,5,5,5,5,5,8,8,8,8,8,8,8,8,8,7,7,10,15,10,16,14,11,11,20,18,22,23,24,17,25,13,26,27,12,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,9,21,21,35,19,33,33,33,33,34,34,34,34,34,36,37,36,39,28,38,38,38,40,41,30,42,31,43,32,29,44,29,45,29,46,29,47,29,48,29,};
static const gfawk_int_t gfawk_len[] = {2,0,2,2,0,0,0,10,0,1,3,3,5,2,1,1,1,1,3,2,3,1,0,2,1,0,4,0,6,1,1,0,8,0,0,0,12,0,7,0,0,7,1,1,1,1,2,1,1,3,3,3,3,3,3,3,3,1,1,1,3,3,3,3,3,2,2,2,3,1,1,0,0,3,2,2,2,2,0,3,4,3,3,1,0,4,0,5,0,1,3,0,0,7,0,4,0,4,3,0,4,0,4,0,4,0,4,0,4,};
static const gfawk_int_t gfawk_defred[] = {1,0,0,0,2,0,5,3,0,0,9,0,0,0,6,0,10,0,11,0,22,0,0,12,44,0,0,37,39,0,72,43,42,0,0,0,0,0,0,22,7,21,0,23,0,14,15,16,17,0,29,30,0,47,48,57,58,59,69,0,0,0,0,19,0,78,0,0,0,77,76,0,0,46,0,0,0,0,0,91,94,96,0,0,0,0,0,0,0,0,86,13,25,99,101,103,105,107,0,75,74,0,0,0,0,0,0,18,0,49,20,0,0,0,0,56,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,27,0,33,0,0,0,0,0,0,0,0,0,26,0,0,0,0,0,0,0,0,0,40,81,82,79,0,0,92,0,87,28,31,0,0,0,84,80,0,90,0,34,38,41,0,0,32,0,0,0,35,0,36,};
static const gfawk_int_t gfawk_dgoto[] = {1,4,2,5,8,12,17,22,43,44,45,46,47,48,49,128,153,50,51,52,175,104,155,182,186,61,62,170,53,54,55,56,57,58,108,65,162,179,146,127,116,173,117,118,129,130,131,132,133,};
static const gfawk_int_t gfawk_sindex[] = {0,0,-249,-259,0,-249,0,0,-19,-44,0,13,2,18,0,-43,0,-38,0,45,0,62,-33,0,0,69,72,0,0,27,0,0,0,55,55,55,-162,-162,55,0,0,0,-162,0,430,0,0,0,0,-155,0,0,366,0,0,0,0,0,0,55,55,12,78,0,439,0,64,64,79,0,0,467,-18,0,55,55,55,55,-162,0,0,0,55,55,55,55,55,55,55,55,0,0,0,0,0,0,0,0,55,0,0,476,580,35,71,-150,55,0,-13,0,0,181,181,181,181,0,55,55,55,181,181,361,64,64,79,79,79,55,12,55,55,55,55,55,580,0,-162,0,92,504,-237,44,513,790,1039,541,93,0,580,580,580,580,580,
12,95,55,55,0,0,0,0,580,-31,0,55,0,0,0,74,550,12,0,0,55,0,12,0,0,0,55,580,0,55,580,97,0,12,0,};
static const gfawk_int_t gfawk_rindex[] = {0,0,139,0,0,139,0,0,0,3,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-3,0,0,112,0,0,0,0,0,0,0,81,0,0,0,0,0,812,836,121,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-35,608,0,0,0,0,84,0,0,908,931,937,963,0,0,0,0,969,995,899,863,872,153,378,402,100,0,0,0,0,0,0,-30,0,0,0,0,0,0,0,0,-40,17,109,0,0,-10,10,58,268,293,0,0,81,0,0,0,0,0,-27,0,0,100,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,316,0,119,-12,0,0,0,0,};
static const gfawk_int_t gfawk_gindex[] = {0,162,0,0,0,0,0,130,33,1229,0,0,0,0,0,0,0,0,0,37,0,-146,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,14,0,0,0,0,0,0,0,0,0,0,};
#define gfawk_TABLESIZE 1411
static const gfawk_int_t gfawk_table[] = {35,95,11,19,95,42,70,38,3,168,33,98,34,171,98,35,6,83,95,95,42,9,38,95,70,33,41,34,98,98,24,100,85,140,100,24,184,24,158,159,24,41,24,14,8,35,15,8,100,100,42,102,38,95,102,33,24,34,97,13,35,97,172,98,16,42,83,38,102,102,33,41,34,69,70,97,97,35,141,73,97,85,42,100,38,20,63,33,35,34,39,21,40,42,105,38,98,103,33,104,34,89,104,102,90,39,87,110,23,59,97,88,60,30,92,115,104,104,106,90,24,73,24,138,73,73,73,73,73,73,137,73,156,176,165,39,167,160,185,4,71,88,
73,73,73,73,73,73,73,45,89,104,45,45,45,45,45,45,67,45,71,147,67,67,67,67,67,7,67,72,45,45,45,154,45,45,45,73,174,67,67,67,0,67,67,67,166,0,0,0,62,0,0,0,62,62,62,62,62,0,62,0,0,178,0,45,0,0,181,0,0,62,62,62,67,62,62,62,89,187,0,90,0,87,85,0,86,0,88,0,0,10,18,0,24,25,0,26,95,27,28,29,30,31,32,84,62,36,37,24,25,0,26,0,27,28,29,30,31,32,0,0,36,37,24,24,0,24,0,24,24,24,24,24,24,0,0,24,24,24,25,0,26,0,27,28,29,30,31,32,0,0,36,37,24,97,97,93,94,95,96,97,30,31,32,0,136,36,37,106,0,24,106,0,0,99,100,
0,0,30,31,32,24,0,36,37,106,106,0,0,30,31,32,0,108,36,37,108,0,0,0,0,73,73,73,73,73,73,73,73,73,108,108,0,0,73,0,93,0,0,93,106,73,73,73,73,0,0,0,0,45,45,45,45,93,93,0,0,0,67,67,67,67,45,0,0,108,0,0,0,45,45,67,0,0,0,0,0,89,67,67,90,0,87,85,0,86,0,88,93,0,62,62,62,62,63,0,0,0,63,63,63,63,63,62,63,0,98,0,0,0,62,62,0,0,0,63,63,63,64,63,63,63,64,64,64,64,64,0,64,0,0,0,0,0,0,0,0,0,0,64,64,64,0,64,64,64,89,0,0,90,63,87,85,0,86,89,88,0,90,0,87,85,0,86,0,88,0,0,91,82,0,83,79,84,64,0,0,107,82,0,83,79,
84,89,0,0,90,109,87,85,0,86,89,88,0,90,135,87,85,0,86,0,88,0,0,0,82,0,83,79,84,0,0,0,0,82,0,83,79,84,89,0,0,90,157,87,85,0,86,89,88,0,90,0,87,85,0,86,0,88,0,0,0,82,0,83,79,84,0,0,163,0,82,0,83,79,84,89,0,0,90,0,87,85,164,86,89,88,0,90,177,87,85,0,86,0,88,0,0,0,82,0,83,79,84,0,0,0,0,82,0,83,79,84,0,0,89,0,0,90,0,87,85,0,86,0,88,93,94,95,96,97,0,0,0,63,63,63,63,82,0,83,79,84,45,99,100,45,63,45,45,0,45,0,45,63,63,0,0,64,64,64,64,0,0,0,45,45,0,45,45,45,64,0,0,0,0,0,0,64,64,0,0,0,0,0,0,74,75,76,
77,0,0,0,0,0,74,75,76,77,78,0,0,0,0,0,0,80,81,78,0,0,0,0,0,0,80,81,0,0,0,0,0,0,74,75,76,77,0,0,0,0,0,74,75,76,77,78,0,0,0,0,0,0,80,81,78,0,0,0,0,0,0,80,81,0,0,0,0,0,0,74,75,76,77,0,0,0,0,0,74,75,76,77,78,0,0,0,0,0,0,80,81,78,0,0,0,0,0,0,80,81,0,0,0,0,0,0,74,75,76,77,0,0,0,0,0,74,75,76,77,78,0,0,0,0,0,0,80,81,78,0,0,0,0,0,89,80,81,90,0,87,85,0,86,0,88,74,75,76,77,0,0,0,0,0,0,0,0,82,78,83,66,84,66,66,66,80,81,0,0,0,0,0,0,45,45,45,45,66,66,66,0,66,66,66,65,0,65,65,65,0,0,0,0,45,45,0,0,0,0,0,0,
65,65,65,0,65,65,65,0,0,0,60,66,60,60,60,0,0,0,0,61,0,61,61,61,0,0,0,60,60,60,0,60,60,60,0,65,61,61,61,0,61,61,61,0,0,0,68,0,0,68,0,0,0,0,0,50,0,0,50,0,0,0,60,68,68,68,0,68,68,68,0,61,50,50,50,0,50,50,51,0,0,51,0,0,52,0,0,52,0,0,0,0,0,0,0,51,51,51,68,51,51,52,52,52,0,52,52,50,0,0,53,0,0,53,0,0,55,0,0,55,0,0,0,0,0,0,0,53,53,53,51,53,53,55,55,55,52,55,55,0,0,0,54,0,0,54,0,0,0,0,0,0,0,0,74,75,76,77,0,54,54,54,53,54,54,0,0,78,55,0,0,0,0,0,0,81,66,66,66,66,0,0,89,0,0,90,0,87,85,66,86,0,88,0,54,
0,66,66,0,0,65,65,65,65,0,82,0,83,0,84,0,0,0,65,0,0,0,0,0,0,65,65,0,0,0,0,0,60,60,60,60,0,0,0,0,0,61,61,61,61,60,0,0,0,0,0,0,60,60,61,0,0,0,0,0,0,61,61,0,0,0,0,0,68,68,68,68,0,0,0,0,0,50,50,50,50,68,0,0,0,0,0,0,68,68,50,0,0,0,0,0,0,50,50,0,51,51,51,51,0,0,52,52,52,52,0,0,0,51,0,0,0,0,0,52,51,51,0,0,0,0,52,52,0,0,0,0,53,53,53,53,0,0,55,55,55,55,0,0,0,53,0,0,0,0,0,55,53,53,0,0,0,0,55,55,0,0,0,0,54,54,54,54,0,64,0,0,0,66,67,68,0,54,71,0,0,0,0,0,54,54,0,0,0,0,0,0,0,0,0,0,0,0,0,101,102,0,0,0,0,
0,0,0,74,75,76,77,0,0,111,112,113,114,0,0,0,78,119,120,121,122,123,124,125,126,0,0,0,0,0,0,0,0,134,0,0,0,0,0,0,0,139,0,0,0,0,0,0,0,0,0,142,143,144,0,0,0,0,0,0,0,0,145,0,148,149,150,151,152,0,0,0,0,0,0,0,161,0,0,0,0,0,0,0,0,0,0,0,0,0,102,169,0,0,0,0,0,0,0,145,0,0,0,0,0,0,0,0,180,0,0,0,0,0,183,0,0,102,};
static const gfawk_int_t gfawk_check[] = {33,41,46,46,44,38,41,40,257,155,43,41,45,44,44,33,275,44,58,59,38,40,40,63,59,43,59,45,58,59,33,41,44,46,44,38,182,40,275,276,43,59,45,41,41,33,44,44,58,59,38,41,40,93,44,43,59,45,41,46,33,44,93,93,
46,38,93,40,58,59,43,59,45,36,37,58,59,33,91,42,63,93,38,93,40,123,59,43,33,45,123,46,125,38,61,40,61,60,43,41,45,37,44,93,40,123,42,125,46,40,93,47,40,275,269,78,58,59,40,40,123,37,125,273,40,41,42,43,44,45,59,47,40,59,41,123,41,93,41,0,59,41,58,59,60,61,62,63,64,37,41,93,40,41,42,43,44,45,37,47,41,128,41,42,43,44,45,5,47,39,58,59,60,136,62,63,64,93,164,58,59,60,-1,62,63,64,153,-1,-1,-1,37,-1,-1,-1,41,42,43,44,45,-1,47,-1,-1,170,-1,93,-1,-1,175,-1,-1,58,59,60,93,62,63,64,37,186,-1,40,-1,42,
43,-1,45,-1,47,-1,-1,275,275,-1,267,268,-1,270,278,272,273,274,275,276,277,64,93,280,281,267,268,-1,270,-1,272,273,274,275,276,277,-1,-1,280,281,267,268,-1,270,-1,272,273,274,275,276,277,-1,-1,280,281,267,268,-1,270,-1,272,273,274,275,276,277,-1,-1,280,281,267,278,279,262,263,264,265,266,275,276,277,-1,271,280,281,41,-1,267,44,-1,-1,280,281,-1,-1,275,276,277,267,-1,280,281,58,59,-1,-1,275,276,277,-1,41,280,281,44,-1,-1,-1,-1,258,259,260,261,262,263,264,265,266,58,59,-1,-1,271,-1,41,-1,-1,44,
93,278,279,280,281,-1,-1,-1,-1,258,259,260,261,58,59,-1,-1,-1,258,259,260,261,271,-1,-1,93,-1,-1,-1,278,279,271,-1,-1,-1,-1,-1,37,278,279,40,-1,42,43,-1,45,-1,47,93,-1,258,259,260,261,37,-1,-1,-1,41,42,43,44,45,271,47,-1,61,-1,-1,-1,278,279,-1,-1,-1,58,59,60,37,62,63,64,41,42,43,44,45,-1,47,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,58,59,60,-1,62,63,64,37,-1,-1,40,93,42,43,-1,45,37,47,-1,40,-1,42,43,-1,45,-1,47,-1,-1,59,60,-1,62,63,64,93,-1,-1,59,60,-1,62,63,64,37,-1,-1,40,41,42,43,-1,45,37,47,-1,40,41,
42,43,-1,45,-1,47,-1,-1,-1,60,-1,62,63,64,-1,-1,-1,-1,60,-1,62,63,64,37,-1,-1,40,41,42,43,-1,45,37,47,-1,40,-1,42,43,-1,45,-1,47,-1,-1,-1,60,-1,62,63,64,-1,-1,58,-1,60,-1,62,63,64,37,-1,-1,40,-1,42,43,44,45,37,47,-1,40,41,42,43,-1,45,-1,47,-1,-1,-1,60,-1,62,63,64,-1,-1,-1,-1,60,-1,62,63,64,-1,-1,37,-1,-1,40,-1,42,43,-1,45,-1,47,262,263,264,265,266,-1,-1,-1,258,259,260,261,60,-1,62,63,64,37,280,281,40,271,42,43,-1,45,-1,47,278,279,-1,-1,258,259,260,261,-1,-1,-1,59,60,-1,62,63,64,271,-1,-1,-1,
-1,-1,-1,278,279,-1,-1,-1,-1,-1,-1,258,259,260,261,-1,-1,-1,-1,-1,258,259,260,261,271,-1,-1,-1,-1,-1,-1,278,279,271,-1,-1,-1,-1,-1,-1,278,279,-1,-1,-1,-1,-1,-1,258,259,260,261,-1,-1,-1,-1,-1,258,259,260,261,271,-1,-1,-1,-1,-1,-1,278,279,271,-1,-1,-1,-1,-1,-1,278,279,-1,-1,-1,-1,-1,-1,258,259,260,261,-1,-1,-1,-1,-1,258,259,260,261,271,-1,-1,-1,-1,-1,-1,278,279,271,-1,-1,-1,-1,-1,-1,278,279,-1,-1,-1,-1,-1,-1,258,259,260,261,-1,-1,-1,-1,-1,258,259,260,261,271,-1,-1,-1,-1,-1,-1,278,279,271,-1,
-1,-1,-1,-1,37,278,279,40,-1,42,43,-1,45,-1,47,258,259,260,261,-1,-1,-1,-1,-1,-1,-1,-1,60,271,62,41,64,43,44,45,278,279,-1,-1,-1,-1,-1,-1,258,259,260,261,58,59,60,-1,62,63,64,41,-1,43,44,45,-1,-1,-1,-1,278,279,-1,-1,-1,-1,-1,-1,58,59,60,-1,62,63,64,-1,-1,-1,41,93,43,44,45,-1,-1,-1,-1,41,-1,43,44,45,-1,-1,-1,58,59,60,-1,62,63,64,-1,93,58,59,60,-1,62,63,64,-1,-1,-1,41,-1,-1,44,-1,-1,-1,-1,-1,41,-1,-1,44,-1,-1,-1,93,58,59,60,-1,62,63,64,-1,93,58,59,60,-1,62,63,41,-1,-1,44,-1,-1,41,-1,-1,44,-1,
-1,-1,-1,-1,-1,-1,58,59,60,93,62,63,58,59,60,-1,62,63,93,-1,-1,41,-1,-1,44,-1,-1,41,-1,-1,44,-1,-1,-1,-1,-1,-1,-1,58,59,60,93,62,63,58,59,60,93,62,63,-1,-1,-1,41,-1,-1,44,-1,-1,-1,-1,-1,-1,-1,-1,258,259,260,261,-1,58,59,60,93,62,63,-1,-1,271,93,-1,-1,-1,-1,-1,-1,279,258,259,260,261,-1,-1,37,-1,-1,40,-1,42,43,271,45,-1,47,-1,93,-1,278,279,-1,-1,258,259,260,261,-1,60,-1,62,-1,64,-1,-1,-1,271,-1,-1,-1,-1,-1,-1,278,279,-1,-1,-1,-1,-1,258,259,260,261,-1,-1,-1,-1,-1,258,259,260,261,271,-1,-1,-1,
-1,-1,-1,278,279,271,-1,-1,-1,-1,-1,-1,278,279,-1,-1,-1,-1,-1,258,259,260,261,-1,-1,-1,-1,-1,258,259,260,261,271,-1,-1,-1,-1,-1,-1,278,279,271,-1,-1,-1,-1,-1,-1,278,279,-1,258,259,260,261,-1,-1,258,259,260,261,-1,-1,-1,271,-1,-1,-1,-1,-1,271,278,279,-1,-1,-1,-1,278,279,-1,-1,-1,-1,258,259,260,261,-1,-1,258,259,260,261,-1,-1,-1,271,-1,-1,-1,-1,-1,271,278,279,-1,-1,-1,-1,278,279,-1,-1,-1,-1,258,259,260,261,-1,29,-1,-1,-1,33,34,35,-1,271,38,-1,-1,-1,-1,-1,278,279,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,
-1,-1,-1,59,60,-1,-1,-1,-1,-1,-1,-1,258,259,260,261,-1,-1,74,75,76,77,-1,-1,-1,271,82,83,84,85,86,87,88,89,-1,-1,-1,-1,-1,-1,-1,-1,98,-1,-1,-1,-1,-1,-1,-1,106,-1,-1,-1,-1,-1,-1,-1,-1,-1,116,117,118,-1,-1,-1,-1,-1,-1,-1,-1,127,-1,129,130,131,132,133,-1,-1,-1,-1,-1,-1,-1,141,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,155,156,-1,-1,-1,-1,-1,-1,-1,164,-1,-1,-1,-1,-1,-1,-1,-1,173,-1,-1,-1,-1,-1,179,-1,-1,182,};
#define gfawk_FINAL 1
#define gfawk_MAXTOKEN 281
#define gfawk_UNDFTOKEN 332
#define gfawk_TRANSLATE(a) ((a) > gfawk_MAXTOKEN ? gfawk_UNDFTOKEN : (a))
#if gfawk_DEBUG
static const char *const gfawk_name[] = {
"end-of-file",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"'!'",0,0,0,"'%'","'&'",0,"'('","')'","'*'","'+'","','","'-'","'.'","'/'",0,0,0,0,0,0,0,0,0,0,"':'","';'","'<'","'='","'>'","'?'","'@'",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"'['",0,"']'",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"'{'",0,"'}'",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"T_FUNCTION","T_EQ","T_NEQ","T_GTEQ","T_LTEQ","T_PLEQ","T_MIEQ","T_MUEQ","T_DIEQ","T_MOEQ","T_NIL","T_IF","T_ELSE","T_FOR","T_IN","T_DO","T_WHILE","T_RETURN","T_ID","T_STRING","T_NUM","T_OR","T_AND","T_MM","T_PP",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"illegal-symbol",};
static const char *const gfawk_rule[] = {"$accept : script",
"$$1 :",
"script : $$1 program",
"program : func_def program",
"program :",
"$$2 :",
"$$3 :",
"func_def : T_FUNCTION T_ID $$2 '(' arg_def ')' $$3 '{' statements '}'",
"arg_def :",
"arg_def : T_ID",
"arg_def : '.' '.' '.'",
"arg_def : arg_def ',' T_ID",
"arg_def : arg_def ',' '.' '.' '.'",
"statement : expr ';'",
"statement : s_if",
"statement : s_for",
"statement : s_while",
"statement : s_do",
"statement : T_RETURN expr ';'",
"statement : T_RETURN ';'",
"statement : '{' statements '}'",
"statement : ';'",
"statements :",
"statements : statements statement",
"s_if : if_then",
"$$4 :",
"s_if : if_then T_ELSE $$4 statement",
"$$5 :",
"if_then : T_IF '(' expr ')' $$5 statement",
"s_for : s_for_plain",
"s_for : s_for_in",
"$$6 :",
"s_for_in : T_FOR '(' var T_IN var ')' $$6 statement",
"$$7 :",
"$$8 :",
"$$9 :",
"s_for_plain : T_FOR '(' maybe_expr ';' $$7 maybe_expr ';' $$8 maybe_expr ')' $$9 statement",
"$$10 :",
"s_do : T_DO $$10 statement T_WHILE '(' expr ')'",
"$$11 :",
"$$12 :",
"s_while : T_WHILE $$11 '(' expr ')' $$12 statement",
"expr : T_NUM",
"expr : T_STRING",
"expr : T_NIL",
"expr : var",
"expr : '&' var",
"expr : e_call",
"expr : e_assign",
"expr : '(' expr ')'",
"expr : expr T_EQ expr",
"expr : expr T_NEQ expr",
"expr : expr T_GTEQ expr",
"expr : expr T_LTEQ expr",
"expr : expr '>' expr",
"expr : expr '<' expr",
"expr : expr T_IN var",
"expr : e_trenary",
"expr : e_or",
"expr : e_and",
"expr : expr '+' expr",
"expr : expr '-' expr",
"expr : expr '*' expr",
"expr : expr '/' expr",
"expr : expr '%' expr",
"expr : '-' expr",
"expr : '+' expr",
"expr : '!' expr",
"expr : expr '@' expr",
"expr : e_inc_dec",
"maybe_expr : expr",
"maybe_expr :",
"$$13 :",
"var : T_ID $$13 arridx",
"e_inc_dec : var T_PP",
"e_inc_dec : var T_MM",
"e_inc_dec : T_PP var",
"e_inc_dec : T_MM var",
"arridx :",
"arridx : arridx '[' ']'",
"arridx : arridx '[' aix_expr ']'",
"arridx : arridx '.' T_ID",
"arridx : arridx '.' T_STRING",
"aix_expr : expr",
"$$14 :",
"aix_expr : aix_expr ',' $$14 expr",
"$$15 :",
"e_call : expr '(' $$15 call_arg ')'",
"call_arg :",
"call_arg : expr",
"call_arg : expr ',' call_arg",
"$$16 :",
"$$17 :",
"e_trenary : expr '?' $$16 expr ':' $$17 expr",
"$$18 :",
"e_or : expr T_OR $$18 expr",
"$$19 :",
"e_and : expr T_AND $$19 expr",
"e_assign : var '=' expr",
"$$20 :",
"e_assign : var T_PLEQ $$20 expr",
"$$21 :",
"e_assign : var T_MIEQ $$21 expr",
"$$22 :",
"e_assign : var T_MUEQ $$22 expr",
"$$23 :",
"e_assign : var T_DIEQ $$23 expr",
"$$24 :",
"e_assign : var T_MOEQ $$24 expr",
};
#endif

#line 345 "gfawk.y"

GFAWK_API void gfawk_error(gfawk_ctx_t *ctx, gfawk_STYPE tok, const char *msg) { libgfawk_error(ctx, msg, ctx->parser.isp->fn, ctx->parser.isp->line+1, ctx->parser.isp->col+1); }

GFAWK_API int gfawk_lex_gfawk(gfawk_STYPE *lval, gfawk_ctx_t *ctx);
GFAWK_API int gfawk_parse_gfawk(gfawk_ctx_t *ctx) { gfawk_parser_loop(gfawk_yyctx_t, gfawk_STYPE, gfawk_lex_gfawk, gfawk_parse, ctx, gfawk_RES_NEXT, gfawk_RES_DONE); }
#line 182 "gfawk.y.tab.c"

#if gfawk_DEBUG
#include <stdio.h> /* needed for printf */
#endif

#include <stdlib.h> /* needed for malloc, etc */
#include <string.h> /* needed for memset */

/* allocate initial stack or double stack size, up to yyctx->stack_max_depth */
static int gfawk_growstack(gfawk_yyctx_t *yyctx, gfawk_STACKDATA *data)
{
	int i;
	unsigned newsize;
	gfawk_int_t *newss;
	gfawk_STYPE *newvs;

	if ((newsize = data->stacksize) == 0)
		newsize = gfawk_INITSTACKSIZE;
	else if (newsize >= yyctx->stack_max_depth)
		return gfawk_ENOMEM;
	else if ((newsize *= 2) > yyctx->stack_max_depth)
		newsize = yyctx->stack_max_depth;

	i = (int)(data->s_mark - data->s_base);
	newss = (gfawk_int_t *) realloc(data->s_base, newsize * sizeof(*newss));
	if (newss == 0)
		return gfawk_ENOMEM;

	data->s_base = newss;
	data->s_mark = newss + i;

	newvs = (gfawk_STYPE *) realloc(data->l_base, newsize * sizeof(*newvs));
	if (newvs == 0)
		return gfawk_ENOMEM;

	data->l_base = newvs;
	data->l_mark = newvs + i;

	data->stacksize = newsize;
	data->s_last = data->s_base + newsize - 1;
	return 0;
}

static void gfawk_freestack(gfawk_STACKDATA *data)
{
	free(data->s_base);
	free(data->l_base);
	memset(data, 0, sizeof(*data));
}

#define gfawk_ABORT  goto yyabort
#define gfawk_REJECT goto yyabort
#define gfawk_ACCEPT goto yyaccept
#define gfawk_ERROR  goto yyerrlab

int gfawk_parse_init(gfawk_yyctx_t *yyctx)
{
#if gfawk_DEBUG
	const char *yys;

	if ((yys = getenv("gfawk_DEBUG")) != 0) {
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
	yyctx->chr = gfawk_EMPTY;
	yyctx->state = 0;

	memset(&yyctx->stack, 0, sizeof(yyctx->stack));

	yyctx->stack_max_depth = gfawk_INITSTACKSIZE > 10000 ? gfawk_INITSTACKSIZE : 10000;
	if (yyctx->stack.s_base == NULL && gfawk_growstack(yyctx, &yyctx->stack) == gfawk_ENOMEM)
		return -1;
	yyctx->stack.s_mark = yyctx->stack.s_base;
	yyctx->stack.l_mark = yyctx->stack.l_base;
	yyctx->state = 0;
	*yyctx->stack.s_mark = 0;
	yyctx->jump = 0;
	return 0;
}


#define gfawk_GETCHAR(labidx) \
do { \
	if (used)               { yyctx->jump = labidx; return gfawk_RES_NEXT; } \
	getchar_ ## labidx:;    yyctx->chr = tok; yyctx->lval = *lval; used = 1; \
} while(0)

gfawk_res_t gfawk_parse(gfawk_yyctx_t *yyctx, gfawk_ctx_t *ctx, int tok, gfawk_STYPE *lval)
{
	int used = 0;
#if gfawk_DEBUG
	const char *yys;
#endif

yyloop:;
	if (yyctx->jump == 1) { yyctx->jump = 0; goto getchar_1; }
	if (yyctx->jump == 2) { yyctx->jump = 0; goto getchar_2; }

	if ((yyctx->yyn = gfawk_defred[yyctx->state]) != 0)
		goto yyreduce;
	if (yyctx->chr < 0) {
		gfawk_GETCHAR(1);
		if (yyctx->chr < 0)
			yyctx->chr = gfawk_EOF;
#if gfawk_DEBUG
		if (yyctx->debug) {
			if ((yys = gfawk_name[gfawk_TRANSLATE(yyctx->chr)]) == NULL)
				yys = gfawk_name[gfawk_UNDFTOKEN];
			printf("yyctx->debug: state %d, reading %d (%s)\n", yyctx->state, yyctx->chr, yys);
		}
#endif
	}
	if (((yyctx->yyn = gfawk_sindex[yyctx->state]) != 0) && (yyctx->yyn += yyctx->chr) >= 0 && yyctx->yyn <= gfawk_TABLESIZE && gfawk_check[yyctx->yyn] == (gfawk_int_t) yyctx->chr) {
#if gfawk_DEBUG
		if (yyctx->debug)
			printf("yyctx->debug: state %d, shifting to state %d\n", yyctx->state, gfawk_table[yyctx->yyn]);
#endif
		if (yyctx->stack.s_mark >= yyctx->stack.s_last && gfawk_growstack(yyctx, &yyctx->stack) == gfawk_ENOMEM)
			goto yyoverflow;
		yyctx->state = gfawk_table[yyctx->yyn];
		*++yyctx->stack.s_mark = gfawk_table[yyctx->yyn];
		*++yyctx->stack.l_mark = yyctx->lval;
		yyctx->chr = gfawk_EMPTY;
		if (yyctx->errflag > 0)
			--yyctx->errflag;
		goto yyloop;
	}
	if (((yyctx->yyn = gfawk_rindex[yyctx->state]) != 0) && (yyctx->yyn += yyctx->chr) >= 0 && yyctx->yyn <= gfawk_TABLESIZE && gfawk_check[yyctx->yyn] == (gfawk_int_t) yyctx->chr) {
		yyctx->yyn = gfawk_table[yyctx->yyn];
		goto yyreduce;
	}
	if (yyctx->errflag != 0)
		goto yyinrecovery;

	gfawk_error(ctx, yyctx->lval, "syntax error");

	goto yyerrlab;	/* redundant goto avoids 'unused label' warning */
yyerrlab:
	++yyctx->nerrs;

yyinrecovery:
	if (yyctx->errflag < 3) {
		yyctx->errflag = 3;
		for(;;) {
			if (((yyctx->yyn = gfawk_sindex[*yyctx->stack.s_mark]) != 0) && (yyctx->yyn += gfawk_ERRCODE) >= 0 && yyctx->yyn <= gfawk_TABLESIZE && gfawk_check[yyctx->yyn] == (gfawk_int_t) gfawk_ERRCODE) {
#if gfawk_DEBUG
				if (yyctx->debug)
					printf("yyctx->debug: state %d, error recovery shifting to state %d\n", *yyctx->stack.s_mark, gfawk_table[yyctx->yyn]);
#endif
				if (yyctx->stack.s_mark >= yyctx->stack.s_last && gfawk_growstack(yyctx, &yyctx->stack) == gfawk_ENOMEM)
					goto yyoverflow;
				yyctx->state = gfawk_table[yyctx->yyn];
				*++yyctx->stack.s_mark = gfawk_table[yyctx->yyn];
				*++yyctx->stack.l_mark = yyctx->lval;
				goto yyloop;
			}
			else {
#if gfawk_DEBUG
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
		if (yyctx->chr == gfawk_EOF)
			goto yyabort;
#if gfawk_DEBUG
		if (yyctx->debug) {
			if ((yys = gfawk_name[gfawk_TRANSLATE(yyctx->chr)]) == NULL)
				yys = gfawk_name[gfawk_UNDFTOKEN];
			printf("yyctx->debug: state %d, error recovery discards token %d (%s)\n", yyctx->state, yyctx->chr, yys);
		}
#endif
		yyctx->chr = gfawk_EMPTY;
		goto yyloop;
	}

yyreduce:
#if gfawk_DEBUG
	if (yyctx->debug)
		printf("yyctx->debug: state %d, reducing by rule %d (%s)\n", yyctx->state, yyctx->yyn, gfawk_rule[yyctx->yyn]);
#endif
	yyctx->yym = gfawk_len[yyctx->yyn];
	if (yyctx->yym > 0)
		yyctx->val = yyctx->stack.l_mark[1 - yyctx->yym];
	else
		memset(&yyctx->val, 0, sizeof yyctx->val);

	switch (yyctx->yyn) {
case 1:
#line 73 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_ABORT); gfawkc_addcs(ctx, "uninitialized execute"); }
break;
case 2:
#line 75 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_ABORT); gfawkc_addcs(ctx, "ran beyond the script"); }
break;
case 5:
#line 84 "gfawk.y"
	{ ctx->compiler.numfixedargs = -1; ctx->compiler.numargs = 0; }
break;
case 6:
#line 85 "gfawk.y"
	{ gfawk_symtab_regfunc(ctx, yyctx->stack.l_mark[-4].str, GFAWK_CURR_IP(), ctx->compiler.numargs, ctx->compiler.numfixedargs); gfawk_free(ctx, yyctx->stack.l_mark[-4].str); ctx->fp = ctx->sp; }
break;
case 7:
#line 87 "gfawk.y"
	{
			int n;
			gfawkc_addi(ctx, GFAWKI_PUSH_NIL);
			gfawkc_addi(ctx, GFAWKI_RET);
			gfawkc_addnum(ctx, ctx->compiler.numargs + (ctx->compiler.numfixedargs >= 0));
			for(n = 0; n < ctx->compiler.numargs + (ctx->compiler.numfixedargs >= 0); n++) {
				gfawk_cell_t cell;
				gfawk_pop(ctx, &cell);
				gfawk_cell_free(ctx, &cell);
			}
			ctx->fp = 0;
		}
break;
case 9:
#line 103 "gfawk.y"
	{ gfawk_push_str(ctx, yyctx->stack.l_mark[0].str); gfawk_free(ctx, yyctx->stack.l_mark[0].str); ctx->compiler.numargs++; }
break;
case 10:
#line 104 "gfawk.y"
	{ ctx->compiler.numfixedargs = ctx->compiler.numargs; gfawk_push_str(ctx, "VARARG"); }
break;
case 11:
#line 105 "gfawk.y"
	{ gfawk_push_str(ctx, yyctx->stack.l_mark[0].str); gfawk_free(ctx, yyctx->stack.l_mark[0].str); ctx->compiler.numargs++; }
break;
case 12:
#line 106 "gfawk.y"
	{ ctx->compiler.numfixedargs = ctx->compiler.numargs; gfawk_push_str(ctx, "VARARG"); }
break;
case 13:
#line 110 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_POP); /* void experssion's result value shall be removed from the stack */ }
break;
case 18:
#line 115 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_RET); gfawkc_addnum(ctx, ctx->compiler.numargs+ (ctx->compiler.numfixedargs >= 0)); }
break;
case 19:
#line 116 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_NIL); gfawkc_addi(ctx, GFAWKI_RET); gfawkc_addnum(ctx, ctx->compiler.numargs+ (ctx->compiler.numfixedargs >= 0)); }
break;
case 24:
#line 128 "gfawk.y"
	{
				size_t jmp1 = gfawk_pop_num(ctx, 1);
				ctx->code.code[jmp1].data.num = GFAWK_CURR_IP();
			}
break;
case 25:
#line 133 "gfawk.y"
	{
			gfawkc_addi(ctx, GFAWKI_JMP);
			GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 777);
		}
break;
case 26:
#line 138 "gfawk.y"
	{
			size_t jmp_then_post = gfawk_pop_num(ctx, 1), jmp_if = gfawk_pop_num(ctx, 1);
			ctx->code.code[jmp_then_post].data.num = GFAWK_CURR_IP();
			ctx->code.code[jmp_if].data.num = jmp_then_post+1;
		}
break;
case 27:
#line 146 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_POPJZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 777); }
break;
case 31:
#line 157 "gfawk.y"
	{
				gfawkc_addi(ctx, GFAWKI_FORIN_FIRST);
				gfawkc_addi(ctx, GFAWKI_JMP); /* skip statements first, so next can load the variable first */
				gfawkc_addnum(ctx, 0);
				GFAWK_PUSH_IP();
			}
break;
case 32:
#line 164 "gfawk.y"
	{
				size_t begin = gfawk_pop_num(ctx, 1);
				gfawkc_addi(ctx, GFAWKI_FORIN_NEXT);
				gfawkc_addnum(ctx, begin);
				ctx->code.code[begin-1].data.num = GFAWK_CURR_IP()-2;
			}
break;
case 33:
#line 175 "gfawk.y"
	{
				gfawkc_addi(ctx, GFAWKI_POP); /* void expr */
				GFAWK_PUSH_IP(); /* slot A */
			}
break;
case 34:
#line 180 "gfawk.y"
	{
				gfawkc_addi(ctx, GFAWKI_POPJZ); /* jump out on false */
				GFAWK_PUSH_IP(); /* slot B */
				gfawkc_addnum(ctx, 0);
				gfawkc_addi(ctx, GFAWKI_JMP); /* skip 3rd expr */
				GFAWK_PUSH_IP(); /* slot C */
				gfawkc_addnum(ctx, 0);
			}
break;
case 35:
#line 189 "gfawk.y"
	{
				gfawkc_addi(ctx, GFAWKI_POP); /* void expr */
				gfawkc_addi(ctx, GFAWKI_JMP); /* jump back to the check */
				GFAWK_PUSH_IP(); /* slot D */
				gfawkc_addnum(ctx, 0);
			}
break;
case 36:
#line 196 "gfawk.y"
	{
				size_t jback3rd, jskip, jout, rerun;

				jback3rd = gfawk_pop_num(ctx, 1); /* slot D */
				jskip = gfawk_pop_num(ctx, 1);    /* slot C */
				jout = gfawk_pop_num(ctx, 1);     /* slot B */
				rerun = gfawk_pop_num(ctx, 1);    /* slot A */

				gfawkc_addi(ctx, GFAWKI_JMP); /* jump back to execute the 3rd expr */
				gfawkc_addnum(ctx, jskip+1);

				ctx->code.code[jback3rd].data.num = rerun;
				ctx->code.code[jskip].data.num = jback3rd+1;
				ctx->code.code[jout].data.num = GFAWK_CURR_IP();
			}
break;
case 37:
#line 215 "gfawk.y"
	{ GFAWK_PUSH_IP(); }
break;
case 38:
#line 216 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_POPJNZ); gfawkc_addnum(ctx, gfawk_pop_num(ctx, 1)); }
break;
case 39:
#line 220 "gfawk.y"
	{ GFAWK_PUSH_IP(); }
break;
case 40:
#line 221 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_POPJZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 0); }
break;
case 41:
#line 222 "gfawk.y"
	{ loop_pretest_jumpback(); }
break;
case 42:
#line 226 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_NUM); gfawkc_addnum(ctx, yyctx->stack.l_mark[0].num); }
break;
case 43:
#line 227 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, yyctx->stack.l_mark[0].str); gfawk_free(ctx, yyctx->stack.l_mark[0].str); }
break;
case 44:
#line 228 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_NIL); }
break;
case 45:
#line 229 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL); }
break;
case 50:
#line 234 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_EQ); }
break;
case 51:
#line 235 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_NEQ); }
break;
case 52:
#line 236 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_GTEQ); }
break;
case 53:
#line 237 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_LTEQ); }
break;
case 54:
#line 238 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_GT); }
break;
case 55:
#line 239 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_LT); }
break;
case 56:
#line 240 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_IN); }
break;
case 60:
#line 244 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_ADD); }
break;
case 61:
#line 245 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_SUB); }
break;
case 62:
#line 246 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_MUL); }
break;
case 63:
#line 247 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_DIV); }
break;
case 64:
#line 248 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_MOD); }
break;
case 65:
#line 249 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_NEG); }
break;
case 67:
#line 251 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_NOT); }
break;
case 68:
#line 252 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_CONCAT); }
break;
case 71:
#line 258 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_NUM); gfawkc_addnum(ctx, 1); }
break;
case 72:
#line 262 "gfawk.y"
	{ gfawk_push_num(ctx, ctx->compiler.numidx); ctx->compiler.numidx = 0; }
break;
case 73:
#line 264 "gfawk.y"
	{
			gfawkc_addi(ctx, GFAWKI_MAKE_SYMREF);
			gfawkc_addsymref(ctx, yyctx->stack.l_mark[-2].str, ctx->compiler.numidx, 0);
			gfawkc_addnum(ctx, ctx->compiler.numidx);
			gfawk_free(ctx, yyctx->stack.l_mark[-2].str);
			ctx->compiler.numidx = gfawk_pop_num(ctx, 1);
		}
break;
case 74:
#line 274 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_INCDEC); gfawkc_addnum(ctx, GFAWK_INCDEC_INC | GFAWK_INCDEC_POST); }
break;
case 75:
#line 275 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_INCDEC); gfawkc_addnum(ctx, GFAWK_INCDEC_POST); }
break;
case 76:
#line 276 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_INCDEC); gfawkc_addnum(ctx, GFAWK_INCDEC_INC); }
break;
case 77:
#line 277 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_INCDEC); gfawkc_addnum(ctx, 0); }
break;
case 79:
#line 282 "gfawk.y"
	{ ctx->compiler.numidx = -1; }
break;
case 80:
#line 283 "gfawk.y"
	{ ctx->compiler.numidx++; }
break;
case 81:
#line 284 "gfawk.y"
	{ ctx->compiler.numidx++; gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, yyctx->stack.l_mark[0].str); gfawk_free(ctx, yyctx->stack.l_mark[0].str); }
break;
case 82:
#line 285 "gfawk.y"
	{ ctx->compiler.numidx++; gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, yyctx->stack.l_mark[0].str); gfawk_free(ctx, yyctx->stack.l_mark[0].str); }
break;
case 84:
#line 290 "gfawk.y"
	{ parse_aix_expr(); }
break;
case 85:
#line 291 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_CONCAT); }
break;
case 86:
#line 295 "gfawk.y"
	{ gfawk_push_num(ctx, ctx->compiler.numargs); ctx->compiler.numargs = 0; ctx->code.used--; /* remove push_symval on the func symref */ }
break;
case 87:
#line 297 "gfawk.y"
	{
			size_t old_numargs = gfawk_pop_num(ctx, 1);
			gfawkc_addi(ctx, GFAWKI_CALL);
			gfawkc_addnum(ctx, ctx->compiler.numargs);
			ctx->compiler.numargs = old_numargs;
		}
break;
case 89:
#line 307 "gfawk.y"
	{ ctx->compiler.numargs++; }
break;
case 90:
#line 308 "gfawk.y"
	{ ctx->compiler.numargs++; }
break;
case 91:
#line 312 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_POPJZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 777); }
break;
case 92:
#line 313 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_JMP); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 888); }
break;
case 93:
#line 315 "gfawk.y"
	{
			size_t jmp1, jmp2;
			jmp2 = gfawk_pop_num(ctx, 1); jmp1 = gfawk_pop_num(ctx, 1);
			ctx->code.code[jmp1].data.num = jmp2+1;
			ctx->code.code[jmp2].data.num = GFAWK_CURR_IP();
		}
break;
case 94:
#line 325 "gfawk.y"
	{ lazy_binop1(ctx, 1); }
break;
case 95:
#line 326 "gfawk.y"
	{ lazy_binop2(ctx, 1); }
break;
case 96:
#line 331 "gfawk.y"
	{ lazy_binop1(ctx, 0); }
break;
case 97:
#line 332 "gfawk.y"
	{ lazy_binop2(ctx, 0); }
break;
case 98:
#line 336 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_SET); gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL); }
break;
case 99:
#line 337 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_TOPVAR); }
break;
case 100:
#line 337 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_ADD); gfawkc_addi(ctx, GFAWKI_SET); }
break;
case 101:
#line 338 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_TOPVAR); }
break;
case 102:
#line 338 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_SUB); gfawkc_addi(ctx, GFAWKI_SET); }
break;
case 103:
#line 339 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_TOPVAR); }
break;
case 104:
#line 339 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_MUL); gfawkc_addi(ctx, GFAWKI_SET); }
break;
case 105:
#line 340 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_TOPVAR); }
break;
case 106:
#line 340 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_DIV); gfawkc_addi(ctx, GFAWKI_SET); }
break;
case 107:
#line 341 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_TOPVAR); }
break;
case 108:
#line 341 "gfawk.y"
	{ gfawkc_addi(ctx, GFAWKI_MOD); gfawkc_addi(ctx, GFAWKI_SET); }
break;
#line 787 "gfawk.y.tab.c"
	}
	yyctx->stack.s_mark -= yyctx->yym;
	yyctx->state = *yyctx->stack.s_mark;
	yyctx->stack.l_mark -= yyctx->yym;
	yyctx->yym = gfawk_lhs[yyctx->yyn];
	if (yyctx->state == 0 && yyctx->yym == 0) {
#if gfawk_DEBUG
		if (yyctx->debug)
			printf("yyctx->debug: after reduction, shifting from state 0 to state %d\n", gfawk_FINAL);
#endif
		yyctx->state = gfawk_FINAL;
		*++yyctx->stack.s_mark = gfawk_FINAL;
		*++yyctx->stack.l_mark = yyctx->val;
		if (yyctx->chr < 0) {
			gfawk_GETCHAR(2);
			if (yyctx->chr < 0)
				yyctx->chr = gfawk_EOF;
#if gfawk_DEBUG
			if (yyctx->debug) {
				if ((yys = gfawk_name[gfawk_TRANSLATE(yyctx->chr)]) == NULL)
					yys = gfawk_name[gfawk_UNDFTOKEN];
				printf("yyctx->debug: state %d, reading %d (%s)\n", gfawk_FINAL, yyctx->chr, yys);
			}
#endif
		}
		if (yyctx->chr == gfawk_EOF)
			goto yyaccept;
		goto yyloop;
	}
	if (((yyctx->yyn = gfawk_gindex[yyctx->yym]) != 0) && (yyctx->yyn += yyctx->state) >= 0 && yyctx->yyn <= gfawk_TABLESIZE && gfawk_check[yyctx->yyn] == (gfawk_int_t) yyctx->state)
		yyctx->state = gfawk_table[yyctx->yyn];
	else
		yyctx->state = gfawk_dgoto[yyctx->yym];
#if gfawk_DEBUG
	if (yyctx->debug)
		printf("yyctx->debug: after reduction, shifting from state %d to state %d\n", *yyctx->stack.s_mark, yyctx->state);
#endif
	if (yyctx->stack.s_mark >= yyctx->stack.s_last && gfawk_growstack(yyctx, &yyctx->stack) == gfawk_ENOMEM)
		goto yyoverflow;
	*++yyctx->stack.s_mark = (gfawk_int_t) yyctx->state;
	*++yyctx->stack.l_mark = yyctx->val;
	goto yyloop;

yyoverflow:
	gfawk_error(ctx, yyctx->lval, "yacc stack overflow");

yyabort:
	gfawk_freestack(&yyctx->stack);
	return gfawk_RES_ABORT;

yyaccept:
	gfawk_freestack(&yyctx->stack);
	return gfawk_RES_DONE;
}
