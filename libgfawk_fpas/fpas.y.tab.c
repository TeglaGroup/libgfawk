
#ifdef YY_QUERY_API_VER
#define YY_BYACCIC
#define YY_API_MAJOR 1
#define YY_API_MINOR 0
#endif /*YY_QUERY_API_VER*/

#define fpas_EMPTY        (-1)
#define fpas_clearin      (fpas_chr = fpas_EMPTY)
#define fpas_errok        (fpas_errflag = 0)
#define fpas_RECOVERING() (fpas_errflag != 0)
#define fpas_ENOMEM       (-2)
#define fpas_EOF          0
#line 16 "fpas.y.tab.c"
#include "fpas.y.tab.h"
static const fpas_int_t fpas_lhs[] = {-1,3,0,2,2,5,5,5,5,5,5,5,13,13,12,12,15,15,6,18,8,9,19,9,11,11,22,21,23,24,25,20,1,1,10,10,28,29,26,30,27,14,32,14,31,33,35,4,34,34,34,34,34,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,17,39,16,38,38,38,38,38,40,41,40,42,36,43,37,45,7,44,44,44,};
static const fpas_int_t fpas_len[] = {2,0,2,2,0,1,1,1,1,1,1,3,1,1,0,2,2,1,4,0,5,1,0,5,1,1,0,7,0,0,0,11,2,3,1,1,0,0,6,0,5,3,0,5,3,0,0,12,0,1,3,3,5,1,1,1,1,2,1,3,3,3,3,3,3,3,3,1,1,3,3,3,3,3,2,2,2,3,0,3,0,3,4,3,3,1,0,4,0,4,0,4,0,5,0,1,3,};
static const fpas_int_t fpas_defred[] = {1,0,0,0,2,0,45,3,0,0,49,0,0,0,0,0,50,46,51,0,0,0,14,52,0,55,0,36,39,0,14,0,0,0,78,54,53,0,0,0,0,0,0,5,0,7,8,9,10,17,15,0,0,24,25,34,35,0,67,68,58,56,0,0,14,0,0,0,47,0,22,80,0,0,0,0,57,16,0,0,0,0,88,90,0,0,0,0,0,0,0,0,0,0,92,12,0,13,44,0,0,0,0,11,19,0,0,59,0,0,0,0,0,0,66,0,0,0,0,0,0,0,0,0,0,42,41,37,0,28,0,0,0,0,0,0,0,0,0,0,0,0,0,0,26,0,23,83,84,81,0,0,0,93,43,38,0,0,82,86,96,0,27,0,0,0,30,0,0,0,0,0,0,31,};
static const fpas_int_t fpas_dgoto[] = {1,166,4,2,5,42,43,60,45,46,47,48,24,96,49,50,61,52,131,105,53,54,157,143,161,170,55,56,63,141,64,57,140,8,12,20,58,59,106,71,151,163,112,113,139,124,};
static const fpas_int_t fpas_sindex[] = {0,0,-255,-247,0,-255,0,0,2,-35,0,6,16,26,-15,-31,0,0,0,28,-189,49,0,0,105,0,250,0,0,-176,0,40,48,69,0,0,0,250,250,250,250,-165,60,0,0,0,0,0,0,0,0,66,469,0,0,0,0,276,0,0,0,0,131,250,0,68,-153,141,0,73,0,0,54,54,89,384,0,0,77,250,250,250,0,0,-165,250,250,250,250,250,250,250,250,250,0,0,-57,0,0,393,217,85,-165,0,0,250,-18,0,250,589,589,589,250,250,0,589,589,589,-2,54,54,89,89,89,250,0,0,0,250,0,-117,250,426,-208,174,469,528,554,460,110,276,276,469,250,
0,469,0,0,0,0,469,-30,250,0,0,0,469,276,0,0,0,-177,0,250,-116,250,0,469,250,469,-111,469,276,0,};
static const fpas_int_t fpas_rindex[] = {0,0,155,0,0,155,0,0,0,30,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-50,0,0,0,0,0,0,0,0,0,0,80,0,0,0,0,0,0,519,0,0,0,0,0,0,0,0,0,0,0,0,0,-45,0,0,0,0,0,0,561,617,-11,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,-37,0,0,810,858,883,0,0,0,922,952,966,785,652,710,17,43,71,115,0,0,0,0,0,0,0,0,0,0,-47,992,814,116,0,0,0,-40,0,0,-39,0,0,0,0,-27,0,115,0,0,0,-172,0,0,0,0,0,0,0,0,0,0,-26,0,-106,0,-105,0,0,};
static const fpas_int_t fpas_gindex[] = {0,0,157,0,0,-20,0,137,0,0,0,0,-17,-102,8,20,1210,1244,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,11,0,};
#define fpas_TABLESIZE 1412
static const fpas_int_t fpas_table[] = {79,78,126,79,79,79,79,79,79,21,79,11,18,67,159,19,3,85,87,40,20,79,79,79,79,79,76,79,133,6,76,76,76,76,76,93,76,95,94,155,91,89,9,90,17,92,78,100,76,76,76,76,13,76,71,162,79,14,71,71,71,71,71,158,71,97,85,87,147,148,173,48,16,134,21,15,71,71,71,71,72,71,76,22,72,72,72,72,72,48,72,93,164,165,94,23,91,29,29,68,65,92,72,72,72,72,69,72,73,70,71,34,73,73,73,73,73,58,73,77,58,95,58,58,78,58,101,58,102,94,73,73,73,73,104,73,72,95,108,6,58,58,58,41,58,40,129,
144,37,97,38,153,95,172,168,4,94,95,32,33,154,44,7,160,73,97,0,0,93,0,0,94,0,91,89,0,90,0,92,41,97,40,0,0,37,0,38,0,0,0,0,86,85,87,44,88,0,0,0,0,0,0,0,0,44,0,125,0,0,0,0,0,41,21,40,0,18,37,0,38,79,79,79,40,20,79,79,79,0,0,0,0,79,79,0,0,78,44,0,0,0,10,79,79,79,18,76,76,76,0,0,76,76,76,0,41,0,40,76,76,37,0,38,0,0,0,0,149,76,76,76,0,0,0,71,71,71,44,44,71,71,71,0,0,0,0,71,71,41,0,40,0,0,37,44,38,71,71,71,0,72,72,72,0,0,72,72,72,0,44,0,0,72,72,41,0,40,0,0,37,0,38,72,72,72,0,0,0,73,73,73,0,0,73,
73,73,0,58,58,58,73,73,0,6,0,0,0,0,0,0,73,73,73,0,0,0,0,0,0,58,58,58,0,0,0,25,26,0,0,0,27,28,0,29,0,0,0,30,31,32,33,34,35,36,0,0,0,39,79,80,81,0,0,98,0,0,0,0,0,0,0,25,26,0,0,0,27,28,0,29,82,83,84,30,103,32,33,34,35,36,0,93,0,39,94,107,91,89,0,90,93,92,0,94,25,91,89,0,90,0,92,0,0,0,86,85,87,0,88,0,34,35,36,86,85,87,39,88,0,0,0,0,0,93,0,0,94,146,91,89,0,90,0,92,0,0,0,25,26,0,0,0,27,28,128,29,86,85,87,30,88,32,33,34,35,36,0,93,0,39,94,0,91,89,152,90,93,92,0,94,25,91,89,0,90,0,92,0,0,0,86,85,87,
0,88,0,34,35,36,86,85,87,39,88,0,0,25,26,0,0,0,27,28,0,29,0,0,0,30,0,32,33,34,35,36,0,56,0,39,56,0,56,56,0,56,93,56,0,94,0,91,89,0,90,0,92,0,0,0,56,56,56,0,56,0,0,0,0,86,85,87,93,88,0,94,0,91,89,0,90,0,92,75,0,75,75,75,0,0,0,0,0,0,0,86,85,87,0,88,0,75,75,75,75,0,75,93,0,0,94,0,91,89,0,90,0,92,0,0,0,0,79,80,81,0,0,0,0,0,0,79,80,81,88,75,0,0,127,74,0,74,74,74,82,83,84,0,0,0,0,0,0,82,83,84,0,74,74,74,74,0,74,0,79,80,81,0,0,0,0,0,0,0,69,0,69,69,69,0,0,0,0,0,0,0,82,83,84,0,0,74,69,69,69,69,0,69,
79,80,81,0,0,0,0,0,0,79,80,81,0,0,0,0,0,0,0,0,0,0,82,83,84,0,0,0,69,0,0,82,83,84,70,0,70,70,70,0,0,0,0,0,0,0,0,0,0,0,0,0,70,70,70,70,0,70,0,56,56,56,0,0,0,0,0,0,79,80,81,0,0,0,0,0,0,0,0,0,0,56,56,56,0,0,70,0,0,0,0,83,84,0,79,80,81,0,0,0,0,75,75,75,0,0,75,75,75,77,0,0,77,75,75,0,0,0,84,0,0,0,0,75,75,75,0,77,77,77,77,0,77,0,61,0,0,61,91,0,0,91,0,0,0,0,0,0,0,0,0,0,61,61,61,61,91,74,74,74,0,77,74,74,74,0,0,0,0,74,74,0,0,0,0,0,0,0,0,74,74,74,62,0,0,62,61,0,0,0,91,0,69,69,69,0,0,69,69,69,62,62,62,
62,69,69,0,63,0,0,63,0,0,0,69,69,69,0,0,0,0,0,0,0,0,63,63,63,63,0,0,0,0,0,62,0,0,0,0,0,0,0,0,0,0,0,60,0,0,60,70,70,70,0,0,70,70,70,0,63,0,0,70,70,60,60,60,60,0,0,0,0,70,70,70,0,65,0,0,65,0,0,0,0,0,0,0,0,0,0,64,0,0,64,65,65,65,65,60,0,0,0,0,0,0,0,0,0,64,64,64,64,0,0,0,0,89,0,0,89,0,0,0,0,0,77,77,77,65,0,77,77,77,0,89,0,0,77,77,0,0,0,64,0,0,0,0,77,77,77,61,61,61,0,0,61,61,61,0,91,91,91,61,61,0,0,91,91,89,0,0,0,61,61,61,0,91,91,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,62,62,62,0,0,62,62,62,0,0,
0,0,62,62,0,0,0,0,0,0,0,0,62,62,62,63,63,63,0,0,63,63,63,0,0,0,0,63,63,0,0,0,0,0,0,0,0,63,63,63,0,0,0,0,0,0,0,0,0,0,0,0,0,0,60,60,60,0,0,60,60,60,0,0,0,0,60,60,0,0,0,0,0,0,0,0,60,60,60,0,0,0,0,0,65,65,65,0,0,65,65,65,0,0,0,0,65,65,64,64,64,0,0,64,64,64,65,65,65,51,64,64,0,0,66,0,0,0,0,0,64,64,64,0,0,0,76,0,0,89,89,89,0,0,0,0,89,89,0,0,0,0,51,0,0,62,89,0,0,0,0,0,51,0,0,0,72,73,74,75,0,0,0,0,0,0,0,0,0,114,0,0,0,0,0,0,0,0,0,0,0,0,99,0,0,51,0,130,0,0,0,0,0,0,0,0,0,0,109,110,111,0,0,0,115,116,117,
118,119,120,121,122,123,0,0,0,0,0,0,0,0,0,0,0,132,51,51,135,0,0,0,136,137,0,0,0,0,0,0,0,0,0,51,138,0,0,0,142,0,0,145,0,0,150,0,0,0,51,0,0,0,0,156,0,0,0,0,0,0,0,0,138,0,0,0,0,0,0,0,0,0,0,167,0,169,0,0,171,};
static const fpas_int_t fpas_check[] = {37,46,59,40,41,42,43,44,45,59,47,46,59,30,44,46,271,44,44,59,59,58,59,60,61,62,37,64,46,276,41,42,43,44,45,37,47,57,40,141,42,43,40,45,59,47,91,64,59,60,61,62,46,64,37,157,93,41,41,42,43,44,45,93,47,57,93,93,276,277,172,41,46,91,46,59,59,60,61,62,37,64,93,272,41,42,43,44,45,59,47,37,269,270,40,
46,42,269,270,59,276,47,59,60,61,62,58,64,37,40,93,276,41,42,43,44,45,37,47,59,40,141,42,43,58,45,58,47,281,40,59,60,61,62,61,64,93,157,61,59,60,61,62,38,64,40,61,264,43,141,45,41,172,264,270,0,41,41,264,264,140,24,5,152,93,157,-1,-1,37,-1,-1,40,-1,42,43,-1,45,-1,47,38,172,40,-1,-1,43,-1,45,-1,-1,-1,-1,60,61,62,57,64,-1,-1,-1,-1,-1,-1,-1,-1,67,-1,263,-1,-1,-1,-1,-1,38,263,40,-1,263,43,-1,45,257,258,259,263,263,262,263,264,-1,-1,-1,-1,269,270,-1,-1,281,100,-1,-1,-1,276,279,280,281,276,257,258,
259,-1,-1,262,263,264,-1,38,-1,40,269,270,43,-1,45,-1,-1,-1,-1,93,279,280,281,-1,-1,-1,257,258,259,140,141,262,263,264,-1,-1,-1,-1,269,270,38,-1,40,-1,-1,43,157,45,279,280,281,-1,257,258,259,-1,-1,262,263,264,-1,172,-1,-1,269,270,38,-1,40,-1,-1,43,-1,45,279,280,281,-1,-1,-1,257,258,259,-1,-1,262,263,264,-1,257,258,259,269,270,-1,263,-1,-1,-1,-1,-1,-1,279,280,281,-1,-1,-1,-1,-1,-1,279,280,281,-1,-1,-1,260,261,-1,-1,-1,265,266,-1,268,-1,-1,-1,272,273,274,275,276,277,278,-1,-1,-1,282,257,258,
259,-1,-1,262,-1,-1,-1,-1,-1,-1,-1,260,261,-1,-1,-1,265,266,-1,268,279,280,281,272,273,274,275,276,277,278,-1,37,-1,282,40,41,42,43,-1,45,37,47,-1,40,260,42,43,-1,45,-1,47,-1,-1,-1,60,61,62,-1,64,-1,276,277,278,60,61,62,282,64,-1,-1,-1,-1,-1,37,-1,-1,40,41,42,43,-1,45,-1,47,-1,-1,-1,260,261,-1,-1,-1,265,266,267,268,60,61,62,272,64,274,275,276,277,278,-1,37,-1,282,40,-1,42,43,44,45,37,47,-1,40,260,42,43,-1,45,-1,47,-1,-1,-1,60,61,62,-1,64,-1,276,277,278,60,61,62,282,64,-1,-1,260,261,-1,-1,-1,
265,266,-1,268,-1,-1,-1,272,-1,274,275,276,277,278,-1,37,-1,282,40,-1,42,43,-1,45,37,47,-1,40,-1,42,43,-1,45,-1,47,-1,-1,-1,60,61,62,-1,64,-1,-1,-1,-1,60,61,62,37,64,-1,40,-1,42,43,-1,45,-1,47,41,-1,43,44,45,-1,-1,-1,-1,-1,-1,-1,60,61,62,-1,64,-1,59,60,61,62,-1,64,37,-1,-1,40,-1,42,43,-1,45,-1,47,-1,-1,-1,-1,257,258,259,-1,-1,-1,-1,-1,-1,257,258,259,64,93,-1,-1,264,41,-1,43,44,45,279,280,281,-1,-1,-1,-1,-1,-1,279,280,281,-1,59,60,61,62,-1,64,-1,257,258,259,-1,-1,-1,-1,-1,-1,-1,41,-1,43,44,
45,-1,-1,-1,-1,-1,-1,-1,279,280,281,-1,-1,93,59,60,61,62,-1,64,257,258,259,-1,-1,-1,-1,-1,-1,257,258,259,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,279,280,281,-1,-1,-1,93,-1,-1,279,280,281,41,-1,43,44,45,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,59,60,61,62,-1,64,-1,257,258,259,-1,-1,-1,-1,-1,-1,257,258,259,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,279,280,281,-1,-1,93,-1,-1,-1,-1,280,281,-1,257,258,259,-1,-1,-1,-1,257,258,259,-1,-1,262,263,264,41,-1,-1,44,269,270,-1,-1,-1,281,-1,-1,-1,-1,279,280,281,-1,59,60,61,62,
-1,64,-1,41,-1,-1,44,41,-1,-1,44,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,59,60,61,62,59,257,258,259,-1,93,262,263,264,-1,-1,-1,-1,269,270,-1,-1,-1,-1,-1,-1,-1,-1,279,280,281,41,-1,-1,44,93,-1,-1,-1,93,-1,257,258,259,-1,-1,262,263,264,59,60,61,62,269,270,-1,41,-1,-1,44,-1,-1,-1,279,280,281,-1,-1,-1,-1,-1,-1,-1,-1,59,60,61,62,-1,-1,-1,-1,-1,93,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,41,-1,-1,44,257,258,259,-1,-1,262,263,264,-1,93,-1,-1,269,270,59,60,61,62,-1,-1,-1,-1,279,280,281,-1,41,-1,-1,44,-1,-1,-1,-1,-1,
-1,-1,-1,-1,-1,41,-1,-1,44,59,60,61,62,93,-1,-1,-1,-1,-1,-1,-1,-1,-1,59,60,61,62,-1,-1,-1,-1,41,-1,-1,44,-1,-1,-1,-1,-1,257,258,259,93,-1,262,263,264,-1,59,-1,-1,269,270,-1,-1,-1,93,-1,-1,-1,-1,279,280,281,257,258,259,-1,-1,262,263,264,-1,262,263,264,269,270,-1,-1,269,270,93,-1,-1,-1,279,280,281,-1,279,280,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,257,258,259,-1,-1,262,263,264,-1,-1,-1,-1,269,270,-1,-1,-1,-1,-1,-1,-1,-1,279,280,281,257,258,259,-1,-1,262,263,264,-1,-1,-1,-1,
269,270,-1,-1,-1,-1,-1,-1,-1,-1,279,280,281,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,257,258,259,-1,-1,262,263,264,-1,-1,-1,-1,269,270,-1,-1,-1,-1,-1,-1,-1,-1,279,280,281,-1,-1,-1,-1,-1,257,258,259,-1,-1,262,263,264,-1,-1,-1,-1,269,270,257,258,259,-1,-1,262,263,264,279,280,281,24,269,270,-1,-1,29,-1,-1,-1,-1,-1,279,280,281,-1,-1,-1,41,-1,-1,262,263,264,-1,-1,-1,-1,269,270,-1,-1,-1,-1,57,-1,-1,26,279,-1,-1,-1,-1,-1,67,-1,-1,-1,37,38,39,40,-1,-1,-1,-1,-1,-1,-1,-1,-1,84,-1,-1,-1,-1,-1,-1,-1,
-1,-1,-1,-1,-1,63,-1,-1,100,-1,102,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,79,80,81,-1,-1,-1,85,86,87,88,89,90,91,92,93,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,105,140,141,108,-1,-1,-1,112,113,-1,-1,-1,-1,-1,-1,-1,-1,-1,157,124,-1,-1,-1,128,-1,-1,131,-1,-1,134,-1,-1,-1,172,-1,-1,-1,-1,143,-1,-1,-1,-1,-1,-1,-1,-1,152,-1,-1,-1,-1,-1,-1,-1,-1,-1,-1,163,-1,165,-1,-1,168,};
#define fpas_FINAL 1
#define fpas_MAXTOKEN 282
#define fpas_UNDFTOKEN 330
#define fpas_TRANSLATE(a) ((a) > fpas_MAXTOKEN ? fpas_UNDFTOKEN : (a))
#if fpas_DEBUG
static const char *const fpas_name[] = {
"end-of-file",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"'%'","'&'",0,"'('","')'","'*'","'+'","','","'-'","'.'","'/'",0,0,0,0,0,0,0,0,0,0,"':'","';'","'<'","'='","'>'",0,"'@'",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"'['",0,"']'",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,
0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"PT_NEQ","PT_GTEQ","PT_LTEQ","PT_NIL","PT_IF","PT_THEN","PT_ELSE","PT_DO","PT_WHILE","PT_REPEAT","PT_UNTIL","PT_FOR","PT_DOWN","PT_TO","PT_FUNCTION","PT_BEGIN","PT_END","PT_CURRFUNC","PT_EXIT","PT_ID","PT_STRING","PT_NUM","PT_OR","PT_AND","PT_IN","PT_NOT",0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,"illegal-symbol",};
static const char *const fpas_rule[] = {"$accept : script",
"$$1 :",
"script : $$1 program",
"program : func_def program",
"program :",
"statement_noif : s_assign",
"statement_noif : e_call",
"statement_noif : s_ret_assign",
"statement_noif : s_exit",
"statement_noif : s_loops",
"statement_noif : s_for",
"statement_noif : PT_BEGIN statements PT_END",
"statement_in_if : statement_noif",
"statement_in_if : s_if",
"statements :",
"statements : statements statement",
"statement : statement_noif ';'",
"statement : s_if",
"s_assign : var ':' '=' expr",
"$$2 :",
"s_ret_assign : PT_CURRFUNC ':' '=' $$2 expr",
"s_exit : PT_EXIT",
"$$3 :",
"s_exit : PT_EXIT '(' $$3 expr ')'",
"s_for : s_for_plain",
"s_for : s_for_in",
"$$4 :",
"s_for_in : PT_FOR var PT_IN var PT_DO $$4 statement_in_if",
"$$5 :",
"$$6 :",
"$$7 :",
"s_for_plain : PT_FOR PT_ID ':' '=' $$5 expr $$6 for_to $$7 PT_DO statement_in_if",
"for_to : PT_TO expr",
"for_to : PT_DOWN PT_TO expr",
"s_loops : s_while_do",
"s_loops : s_repeat_until",
"$$8 :",
"$$9 :",
"s_while_do : PT_WHILE $$8 expr PT_DO $$9 statement_in_if",
"$$10 :",
"s_repeat_until : PT_REPEAT $$10 statements PT_UNTIL expr",
"s_if : if_then statement_in_if ';'",
"$$11 :",
"s_if : if_then statement_in_if PT_ELSE $$11 statement",
"if_then : PT_IF expr PT_THEN",
"$$12 :",
"$$13 :",
"func_def : PT_FUNCTION PT_ID $$12 '(' arg_def ')' ';' $$13 PT_BEGIN statements PT_END ';'",
"arg_def :",
"arg_def : PT_ID",
"arg_def : '.' '.' '.'",
"arg_def : arg_def ';' PT_ID",
"arg_def : arg_def ';' '.' '.' '.'",
"expr : PT_NUM",
"expr : PT_STRING",
"expr : PT_NIL",
"expr : var",
"expr : '&' var",
"expr : e_call",
"expr : '(' expr ')'",
"expr : expr '=' expr",
"expr : expr PT_NEQ expr",
"expr : expr PT_GTEQ expr",
"expr : expr PT_LTEQ expr",
"expr : expr '>' expr",
"expr : expr '<' expr",
"expr : expr PT_IN var",
"expr : e_or",
"expr : e_and",
"expr : expr '+' expr",
"expr : expr '-' expr",
"expr : expr '*' expr",
"expr : expr '/' expr",
"expr : expr '%' expr",
"expr : '-' expr",
"expr : '+' expr",
"expr : PT_NOT expr",
"expr : expr '@' expr",
"$$14 :",
"var : PT_ID $$14 arridx",
"arridx :",
"arridx : arridx '[' ']'",
"arridx : arridx '[' aix_expr ']'",
"arridx : arridx '.' PT_ID",
"arridx : arridx '.' PT_STRING",
"aix_expr : expr",
"$$15 :",
"aix_expr : aix_expr ',' $$15 expr",
"$$16 :",
"e_or : expr PT_OR $$16 expr",
"$$17 :",
"e_and : expr PT_AND $$17 expr",
"$$18 :",
"e_call : expr '(' $$18 call_arg ')'",
"call_arg :",
"call_arg : expr",
"call_arg : expr ',' call_arg",
};
#endif

#line 421 "fpas.y"

GFAWK_API void fpas_error(fpas_ctx_t *ctx, fpas_STYPE tok, const char *msg) { libgfawk_error(ctx, msg, ctx->parser.isp->fn, ctx->parser.isp->line+1, ctx->parser.isp->col+1); }

GFAWK_API int gfawk_lex_fpas(fpas_STYPE *lval, gfawk_ctx_t *ctx);
GFAWK_API int gfawk_parse_fpas(gfawk_ctx_t *ctx) { gfawk_parser_loop(fpas_yyctx_t, fpas_STYPE, gfawk_lex_fpas, fpas_parse, ctx, fpas_RES_NEXT, fpas_RES_DONE); }
#line 170 "fpas.y.tab.c"

#if fpas_DEBUG
#include <stdio.h> /* needed for printf */
#endif

#include <stdlib.h> /* needed for malloc, etc */
#include <string.h> /* needed for memset */

/* allocate initial stack or double stack size, up to yyctx->stack_max_depth */
static int fpas_growstack(fpas_yyctx_t *yyctx, fpas_STACKDATA *data)
{
	int i;
	unsigned newsize;
	fpas_int_t *newss;
	fpas_STYPE *newvs;

	if ((newsize = data->stacksize) == 0)
		newsize = fpas_INITSTACKSIZE;
	else if (newsize >= yyctx->stack_max_depth)
		return fpas_ENOMEM;
	else if ((newsize *= 2) > yyctx->stack_max_depth)
		newsize = yyctx->stack_max_depth;

	i = (int)(data->s_mark - data->s_base);
	newss = (fpas_int_t *) realloc(data->s_base, newsize * sizeof(*newss));
	if (newss == 0)
		return fpas_ENOMEM;

	data->s_base = newss;
	data->s_mark = newss + i;

	newvs = (fpas_STYPE *) realloc(data->l_base, newsize * sizeof(*newvs));
	if (newvs == 0)
		return fpas_ENOMEM;

	data->l_base = newvs;
	data->l_mark = newvs + i;

	data->stacksize = newsize;
	data->s_last = data->s_base + newsize - 1;
	return 0;
}

static void fpas_freestack(fpas_STACKDATA *data)
{
	free(data->s_base);
	free(data->l_base);
	memset(data, 0, sizeof(*data));
}

#define fpas_ABORT  goto yyabort
#define fpas_REJECT goto yyabort
#define fpas_ACCEPT goto yyaccept
#define fpas_ERROR  goto yyerrlab

int fpas_parse_init(fpas_yyctx_t *yyctx)
{
#if fpas_DEBUG
	const char *yys;

	if ((yys = getenv("fpas_DEBUG")) != 0) {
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
	yyctx->chr = fpas_EMPTY;
	yyctx->state = 0;

	memset(&yyctx->stack, 0, sizeof(yyctx->stack));

	yyctx->stack_max_depth = fpas_INITSTACKSIZE > 10000 ? fpas_INITSTACKSIZE : 10000;
	if (yyctx->stack.s_base == NULL && fpas_growstack(yyctx, &yyctx->stack) == fpas_ENOMEM)
		return -1;
	yyctx->stack.s_mark = yyctx->stack.s_base;
	yyctx->stack.l_mark = yyctx->stack.l_base;
	yyctx->state = 0;
	*yyctx->stack.s_mark = 0;
	yyctx->jump = 0;
	return 0;
}


#define fpas_GETCHAR(labidx) \
do { \
	if (used)               { yyctx->jump = labidx; return fpas_RES_NEXT; } \
	getchar_ ## labidx:;    yyctx->chr = tok; yyctx->lval = *lval; used = 1; \
} while(0)

fpas_res_t fpas_parse(fpas_yyctx_t *yyctx, fpas_ctx_t *ctx, int tok, fpas_STYPE *lval)
{
	int used = 0;
#if fpas_DEBUG
	const char *yys;
#endif

yyloop:;
	if (yyctx->jump == 1) { yyctx->jump = 0; goto getchar_1; }
	if (yyctx->jump == 2) { yyctx->jump = 0; goto getchar_2; }

	if ((yyctx->yyn = fpas_defred[yyctx->state]) != 0)
		goto yyreduce;
	if (yyctx->chr < 0) {
		fpas_GETCHAR(1);
		if (yyctx->chr < 0)
			yyctx->chr = fpas_EOF;
#if fpas_DEBUG
		if (yyctx->debug) {
			if ((yys = fpas_name[fpas_TRANSLATE(yyctx->chr)]) == NULL)
				yys = fpas_name[fpas_UNDFTOKEN];
			printf("yyctx->debug: state %d, reading %d (%s)\n", yyctx->state, yyctx->chr, yys);
		}
#endif
	}
	if (((yyctx->yyn = fpas_sindex[yyctx->state]) != 0) && (yyctx->yyn += yyctx->chr) >= 0 && yyctx->yyn <= fpas_TABLESIZE && fpas_check[yyctx->yyn] == (fpas_int_t) yyctx->chr) {
#if fpas_DEBUG
		if (yyctx->debug)
			printf("yyctx->debug: state %d, shifting to state %d\n", yyctx->state, fpas_table[yyctx->yyn]);
#endif
		if (yyctx->stack.s_mark >= yyctx->stack.s_last && fpas_growstack(yyctx, &yyctx->stack) == fpas_ENOMEM)
			goto yyoverflow;
		yyctx->state = fpas_table[yyctx->yyn];
		*++yyctx->stack.s_mark = fpas_table[yyctx->yyn];
		*++yyctx->stack.l_mark = yyctx->lval;
		yyctx->chr = fpas_EMPTY;
		if (yyctx->errflag > 0)
			--yyctx->errflag;
		goto yyloop;
	}
	if (((yyctx->yyn = fpas_rindex[yyctx->state]) != 0) && (yyctx->yyn += yyctx->chr) >= 0 && yyctx->yyn <= fpas_TABLESIZE && fpas_check[yyctx->yyn] == (fpas_int_t) yyctx->chr) {
		yyctx->yyn = fpas_table[yyctx->yyn];
		goto yyreduce;
	}
	if (yyctx->errflag != 0)
		goto yyinrecovery;

	fpas_error(ctx, yyctx->lval, "syntax error");

	goto yyerrlab;	/* redundant goto avoids 'unused label' warning */
yyerrlab:
	++yyctx->nerrs;

yyinrecovery:
	if (yyctx->errflag < 3) {
		yyctx->errflag = 3;
		for(;;) {
			if (((yyctx->yyn = fpas_sindex[*yyctx->stack.s_mark]) != 0) && (yyctx->yyn += fpas_ERRCODE) >= 0 && yyctx->yyn <= fpas_TABLESIZE && fpas_check[yyctx->yyn] == (fpas_int_t) fpas_ERRCODE) {
#if fpas_DEBUG
				if (yyctx->debug)
					printf("yyctx->debug: state %d, error recovery shifting to state %d\n", *yyctx->stack.s_mark, fpas_table[yyctx->yyn]);
#endif
				if (yyctx->stack.s_mark >= yyctx->stack.s_last && fpas_growstack(yyctx, &yyctx->stack) == fpas_ENOMEM)
					goto yyoverflow;
				yyctx->state = fpas_table[yyctx->yyn];
				*++yyctx->stack.s_mark = fpas_table[yyctx->yyn];
				*++yyctx->stack.l_mark = yyctx->lval;
				goto yyloop;
			}
			else {
#if fpas_DEBUG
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
		if (yyctx->chr == fpas_EOF)
			goto yyabort;
#if fpas_DEBUG
		if (yyctx->debug) {
			if ((yys = fpas_name[fpas_TRANSLATE(yyctx->chr)]) == NULL)
				yys = fpas_name[fpas_UNDFTOKEN];
			printf("yyctx->debug: state %d, error recovery discards token %d (%s)\n", yyctx->state, yyctx->chr, yys);
		}
#endif
		yyctx->chr = fpas_EMPTY;
		goto yyloop;
	}

yyreduce:
#if fpas_DEBUG
	if (yyctx->debug)
		printf("yyctx->debug: state %d, reducing by rule %d (%s)\n", yyctx->state, yyctx->yyn, fpas_rule[yyctx->yyn]);
#endif
	yyctx->yym = fpas_len[yyctx->yyn];
	if (yyctx->yym > 0)
		yyctx->val = yyctx->stack.l_mark[1 - yyctx->yym];
	else
		memset(&yyctx->val, 0, sizeof yyctx->val);

	switch (yyctx->yyn) {
case 1:
#line 90 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_ABORT); gfawkc_addcs(ctx, "uninitialized execute"); }
break;
case 2:
#line 92 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_ABORT); gfawkc_addcs(ctx, "ran beyond the script"); }
break;
case 6:
#line 103 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_POP); /* void experssion's result value shall be removed from the stack */ }
break;
case 18:
#line 128 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_SET); gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL); gfawkc_addi(ctx, GFAWKI_POP); }
break;
case 19:
#line 133 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_POP); }
break;
case 21:
#line 137 "fpas.y"
	{ pas_func_ret(); }
break;
case 22:
#line 138 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_POP); }
break;
case 23:
#line 138 "fpas.y"
	{ pas_func_ret(); }
break;
case 26:
#line 149 "fpas.y"
	{
				gfawkc_addi(ctx, GFAWKI_FORIN_FIRST);
				gfawkc_addi(ctx, GFAWKI_JMP); /* skip statements first, so next can load the variable first */
				gfawkc_addnum(ctx, 0);
				GFAWK_PUSH_IP();
			}
break;
case 27:
#line 156 "fpas.y"
	{
				size_t begin = gfawk_pop_num(ctx, 1);
				gfawkc_addi(ctx, GFAWKI_FORIN_NEXT);
				gfawkc_addnum(ctx, begin);
				ctx->code.code[begin-1].data.num = GFAWK_CURR_IP()-2;
			}
break;
case 28:
#line 166 "fpas.y"
	{
				gfawkc_addi(ctx, GFAWKI_MAKE_SYMREF);
				gfawkc_addsymref(ctx, yyctx->stack.l_mark[-2].str, 0, ctx->compiler.funcdef_offs);
				gfawkc_addnum(ctx, 0);
			}
break;
case 29:
#line 172 "fpas.y"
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
case 30:
#line 184 "fpas.y"
	{
		/* check range : if ((to-VAR)*step) >= 0, we can continue  - it's really  ((to-(VAR-step))*step) >= 0 because we step only after deciding */

				/* 'to' expr is already on the stack get the VAR and sub from 'to' */
				gfawkc_addi(ctx, GFAWKI_MAKE_SYMREF);
				gfawkc_addsymref(ctx, yyctx->stack.l_mark[-6].str, 0, ctx->compiler.funcdef_offs);
				gfawkc_addnum(ctx, 0);
				gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL);
				gfawkc_addi(ctx, GFAWKI_SUB);


				/* stepping is returned by 'for_to' */
				gfawkc_addi(ctx, GFAWKI_PUSH_NUM); gfawkc_addnum(ctx, yyctx->stack.l_mark[0].num);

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
				gfawkc_addsymref(ctx, yyctx->stack.l_mark[-6].str, 0, ctx->compiler.funcdef_offs);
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
case 31:
#line 241 "fpas.y"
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
case 32:
#line 264 "fpas.y"
	{ yyctx->val.num = +1; }
break;
case 33:
#line 265 "fpas.y"
	{ yyctx->val.num = -1; }
break;
case 36:
#line 274 "fpas.y"
	{ GFAWK_PUSH_IP(); }
break;
case 37:
#line 275 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_POPJZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 0); }
break;
case 38:
#line 276 "fpas.y"
	{ loop_pretest_jumpback(); }
break;
case 39:
#line 280 "fpas.y"
	{ GFAWK_PUSH_IP(); /*jump back here to repeat */ }
break;
case 40:
#line 282 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_POPJZ); gfawkc_addnum(ctx, gfawk_pop_num(ctx, 1));}
break;
case 41:
#line 287 "fpas.y"
	{
				size_t jmp1 = gfawk_pop_num(ctx, 1);
				ctx->code.code[jmp1].data.num = GFAWK_CURR_IP();
			}
break;
case 42:
#line 292 "fpas.y"
	{
			gfawkc_addi(ctx, GFAWKI_JMP);
			GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 777);
		}
break;
case 43:
#line 297 "fpas.y"
	{
			size_t jmp_then_post = gfawk_pop_num(ctx, 1), jmp_if = gfawk_pop_num(ctx, 1);
			ctx->code.code[jmp_then_post].data.num = GFAWK_CURR_IP();
			ctx->code.code[jmp_if].data.num = jmp_then_post+1;
		}
break;
case 44:
#line 305 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_POPJZ); GFAWK_PUSH_IP(); gfawkc_addnum(ctx, 777); }
break;
case 45:
#line 309 "fpas.y"
	{ ctx->compiler.numfixedargs = -1; ctx->compiler.numargs = 0; }
break;
case 46:
#line 310 "fpas.y"
	{ gfawk_symtab_regfunc(ctx, yyctx->stack.l_mark[-5].str, GFAWK_CURR_IP(), ctx->compiler.numargs, ctx->compiler.numfixedargs); ctx->fp = ctx->sp; ctx->parser.curr_func = yyctx->stack.l_mark[-5].str; gfawkc_addi(ctx, GFAWKI_PUSH_NIL); /* this is going to be the return value */ }
break;
case 47:
#line 312 "fpas.y"
	{
			int n;
			pas_func_ret();
			for(n = 0; n < ctx->compiler.numargs + (ctx->compiler.numfixedargs >= 0); n++) {
				gfawk_cell_t cell;
				gfawk_pop(ctx, &cell);
				gfawk_cell_free(ctx, &cell);
			}
			ctx->fp = 0;
			free(ctx->parser.curr_func); ctx->parser.curr_func = NULL;
		}
break;
case 49:
#line 327 "fpas.y"
	{ gfawk_push_str(ctx, yyctx->stack.l_mark[0].str); gfawk_free(ctx, yyctx->stack.l_mark[0].str); ctx->compiler.numargs++; }
break;
case 50:
#line 328 "fpas.y"
	{ ctx->compiler.numfixedargs = ctx->compiler.numargs; gfawk_push_str(ctx, "VARARG"); }
break;
case 51:
#line 329 "fpas.y"
	{ gfawk_push_str(ctx, yyctx->stack.l_mark[0].str); gfawk_free(ctx, yyctx->stack.l_mark[0].str); ctx->compiler.numargs++; }
break;
case 52:
#line 330 "fpas.y"
	{ ctx->compiler.numfixedargs = ctx->compiler.numargs; gfawk_push_str(ctx, "VARARG"); }
break;
case 53:
#line 335 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_NUM); gfawkc_addnum(ctx, yyctx->stack.l_mark[0].num); }
break;
case 54:
#line 336 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, yyctx->stack.l_mark[0].str); gfawk_free(ctx, yyctx->stack.l_mark[0].str); }
break;
case 55:
#line 337 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_NIL); }
break;
case 56:
#line 338 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_PUSH_SYMVAL); }
break;
case 60:
#line 342 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_EQ); }
break;
case 61:
#line 343 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_NEQ); }
break;
case 62:
#line 344 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_GTEQ); }
break;
case 63:
#line 345 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_LTEQ); }
break;
case 64:
#line 346 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_GT); }
break;
case 65:
#line 347 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_LT); }
break;
case 66:
#line 348 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_IN); }
break;
case 69:
#line 351 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_ADD); }
break;
case 70:
#line 352 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_SUB); }
break;
case 71:
#line 353 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_MUL); }
break;
case 72:
#line 354 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_DIV); }
break;
case 73:
#line 355 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_MOD); }
break;
case 74:
#line 356 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_NEG); }
break;
case 76:
#line 358 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_NOT); }
break;
case 77:
#line 359 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_CONCAT); }
break;
case 78:
#line 363 "fpas.y"
	{ gfawk_push_num(ctx, ctx->compiler.numidx); ctx->compiler.numidx = 0; }
break;
case 79:
#line 365 "fpas.y"
	{
			gfawkc_addi(ctx, GFAWKI_MAKE_SYMREF);
			gfawkc_addsymref(ctx, yyctx->stack.l_mark[-2].str, ctx->compiler.numidx, 0);
			gfawkc_addnum(ctx, ctx->compiler.numidx);
			gfawk_free(ctx, yyctx->stack.l_mark[-2].str);
			ctx->compiler.numidx = gfawk_pop_num(ctx, 1);
		}
break;
case 81:
#line 376 "fpas.y"
	{ ctx->compiler.numidx = -1; }
break;
case 82:
#line 377 "fpas.y"
	{ ctx->compiler.numidx++; }
break;
case 83:
#line 378 "fpas.y"
	{ ctx->compiler.numidx++; gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, yyctx->stack.l_mark[0].str); gfawk_free(ctx, yyctx->stack.l_mark[0].str); }
break;
case 84:
#line 379 "fpas.y"
	{ ctx->compiler.numidx++; gfawkc_addi(ctx, GFAWKI_PUSH_STR); gfawkc_adds(ctx, yyctx->stack.l_mark[0].str); gfawk_free(ctx, yyctx->stack.l_mark[0].str); }
break;
case 86:
#line 384 "fpas.y"
	{ parse_aix_expr(); }
break;
case 87:
#line 385 "fpas.y"
	{ gfawkc_addi(ctx, GFAWKI_CONCAT); }
break;
case 88:
#line 390 "fpas.y"
	{ lazy_binop1(ctx, 1); }
break;
case 89:
#line 391 "fpas.y"
	{ lazy_binop2(ctx, 1); }
break;
case 90:
#line 396 "fpas.y"
	{ lazy_binop1(ctx, 0); }
break;
case 91:
#line 397 "fpas.y"
	{ lazy_binop2(ctx, 0); }
break;
case 92:
#line 401 "fpas.y"
	{ gfawk_push_num(ctx, ctx->compiler.numargs); ctx->compiler.numargs = 0; ctx->code.used--; /* remove push_symval on the func symref */ }
break;
case 93:
#line 403 "fpas.y"
	{
			size_t old_numargs;

			old_numargs = gfawk_pop_num(ctx, 1);

			gfawkc_addi(ctx, GFAWKI_CALL);
			gfawkc_addnum(ctx, ctx->compiler.numargs);
			ctx->compiler.numargs = old_numargs;
		}
break;
case 95:
#line 416 "fpas.y"
	{ ctx->compiler.numargs++; }
break;
case 96:
#line 417 "fpas.y"
	{ ctx->compiler.numargs++; }
break;
#line 774 "fpas.y.tab.c"
	}
	yyctx->stack.s_mark -= yyctx->yym;
	yyctx->state = *yyctx->stack.s_mark;
	yyctx->stack.l_mark -= yyctx->yym;
	yyctx->yym = fpas_lhs[yyctx->yyn];
	if (yyctx->state == 0 && yyctx->yym == 0) {
#if fpas_DEBUG
		if (yyctx->debug)
			printf("yyctx->debug: after reduction, shifting from state 0 to state %d\n", fpas_FINAL);
#endif
		yyctx->state = fpas_FINAL;
		*++yyctx->stack.s_mark = fpas_FINAL;
		*++yyctx->stack.l_mark = yyctx->val;
		if (yyctx->chr < 0) {
			fpas_GETCHAR(2);
			if (yyctx->chr < 0)
				yyctx->chr = fpas_EOF;
#if fpas_DEBUG
			if (yyctx->debug) {
				if ((yys = fpas_name[fpas_TRANSLATE(yyctx->chr)]) == NULL)
					yys = fpas_name[fpas_UNDFTOKEN];
				printf("yyctx->debug: state %d, reading %d (%s)\n", fpas_FINAL, yyctx->chr, yys);
			}
#endif
		}
		if (yyctx->chr == fpas_EOF)
			goto yyaccept;
		goto yyloop;
	}
	if (((yyctx->yyn = fpas_gindex[yyctx->yym]) != 0) && (yyctx->yyn += yyctx->state) >= 0 && yyctx->yyn <= fpas_TABLESIZE && fpas_check[yyctx->yyn] == (fpas_int_t) yyctx->state)
		yyctx->state = fpas_table[yyctx->yyn];
	else
		yyctx->state = fpas_dgoto[yyctx->yym];
#if fpas_DEBUG
	if (yyctx->debug)
		printf("yyctx->debug: after reduction, shifting from state %d to state %d\n", *yyctx->stack.s_mark, yyctx->state);
#endif
	if (yyctx->stack.s_mark >= yyctx->stack.s_last && fpas_growstack(yyctx, &yyctx->stack) == fpas_ENOMEM)
		goto yyoverflow;
	*++yyctx->stack.s_mark = (fpas_int_t) yyctx->state;
	*++yyctx->stack.l_mark = yyctx->val;
	goto yyloop;

yyoverflow:
	fpas_error(ctx, yyctx->lval, "yacc stack overflow");

yyabort:
	fpas_freestack(&yyctx->stack);
	return fpas_RES_ABORT;

yyaccept:
	fpas_freestack(&yyctx->stack);
	return fpas_RES_DONE;
}
