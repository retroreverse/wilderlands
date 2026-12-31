#include "gcomm.h"
#include "majorbbs.h"
#pragma option -k-
/* Partial shared ABI. Unrecovered fields intentionally remain opaque.
 * Address labels are analyst names, not original symbols. */
typedef char wld_int_must_be_16[(sizeof(int)==2)?1:-1];
typedef char wld_long_must_be_32[(sizeof(long)==4)?1:-1];
typedef char wld_far_pointer_must_be_32[(sizeof(void far *)==4)?1:-1];
/* 2:0044 and 2:0063 use record stride 013Bh; field layout unestablished. */
typedef struct wld_record_opaque { unsigned char bytes[315]; } WLD_RECORD_OPAQUE;
typedef char wld_record_size_check[(sizeof(WLD_RECORD_OPAQUE)==0x13b)?1:-1];
/* DS=NE segment 3. These declarations do not establish linker placement. */
extern int wld_03_1ad7; /* REGISTER_MODULE return, 2:002e */
extern void far *wld_03_1ac7; /* OPNMSG return, 2:003d..0041 */
extern void far *wld_03_1acb; /* OPNBTV return, 2:0053..0057 */
extern WLD_RECORD_OPAQUE far *wld_03_1ae1; /* ALCMEM return, 2:006e..0072 */
int far wld_02_32d0(int choice);
int far wld_02_3b27(int choice);
int far wld_02_4791(int first, int second, int third);
extern int far imp_usrnum;
extern int far imp_margc;
/* DS:1add is the far record pointer; fields at +32h and +5ah. */
void far wld_02_d09e(void);
void far wld_02_aa09(void);
/* 2:74c8..7505 */
extern char far * near abs_03_1add;
int far _loadds wld_02_74c8(void)
{
    prfmsg(1273, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(1274);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7506..7557 */
int far _loadds wld_02_7506(void)
{
    if (imp_margc == 1) {
        prfmsg(1275, (*(char far * near *)&abs_03_1add) + 0x32);
        wld_02_d09e();
        prfmsg(1276);
        outprf(imp_usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:7558..75a9 */
int far _loadds wld_02_7558(void)
{
    if (imp_margc == 1) {
        prfmsg(1277, (*(char far * near *)&abs_03_1add) + 0x32);
        wld_02_d09e();
        prfmsg(1278);
        outprf(imp_usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:75aa..75e7 */
int far _loadds wld_02_75aa(void)
{
    prfmsg(1279, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(1280);
    outprf(imp_usrnum);
    return 0;
}
/* 2:75e8..7625 */
int far _loadds wld_02_75e8(void)
{
    prfmsg(1281, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(1282);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7626..7663 */
int far _loadds wld_02_7626(void)
{
    prfmsg(1283, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(1284);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7664..76ac */
int far _loadds wld_02_7664(void)
{
    prfmsg(1285, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(1286);
    outprf(imp_usrnum);
    return 0;
}
/* 2:76ad..76ea */
int far _loadds wld_02_76ad(void)
{
    prfmsg(1287, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(1288);
    outprf(imp_usrnum);
    return 0;
}
/* 2:76eb..7728 */
int far _loadds wld_02_76eb(void)
{
    prfmsg(1289, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(1290);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7729..7766 */
int far _loadds wld_02_7729(void)
{
    prfmsg(1291, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(1292);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7767..77a4 */
int far _loadds wld_02_7767(void)
{
    prfmsg(1293, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(1294);
    outprf(imp_usrnum);
    return 0;
}
/* 2:77a5..77e2 */
int far _loadds wld_02_77a5(void)
{
    prfmsg(1295, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(1296);
    outprf(imp_usrnum);
    return 0;
}
/* 2:77e3..782b */
int far _loadds wld_02_77e3(void)
{
    prfmsg(1297, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(1298);
    outprf(imp_usrnum);
    return 0;
}
/* 2:782c..7869 */
int far _loadds wld_02_782c(void)
{
    prfmsg(1299, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(1300);
    outprf(imp_usrnum);
    return 0;
}
/* 2:786a..78b2 */
int far _loadds wld_02_786a(void)
{
    prfmsg(1301, (*(char far * near *)&abs_03_1add) + 0x32, (*(char far * near *)&abs_03_1add) + 0x5a);
    wld_02_d09e();
    prfmsg(1302);
    outprf(imp_usrnum);
    return 0;
}
/* 2:78b3..78f0 */
int far _loadds wld_02_78b3(void)
{
    prfmsg(1303, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(1304);
    outprf(imp_usrnum);
    return 0;
}
/* 2:78f1..7942 */
int far _loadds wld_02_78f1(void)
{
    if (imp_margc == 1) {
        prfmsg(1305, (*(char far * near *)&abs_03_1add) + 0x32);
        wld_02_d09e();
        prfmsg(1306);
        outprf(imp_usrnum);
    } else {
        wld_02_aa09();
    }
    return 0;
}
/* 2:7943..7980 */
int far _loadds wld_02_7943(void)
{
    prfmsg(1307, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(1308);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7981..79be */
int far _loadds wld_02_7981(void)
{
    prfmsg(1309, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(1310);
    outprf(imp_usrnum);
    return 0;
}
/* 2:79bf..79fc */
int far _loadds wld_02_79bf(void)
{
    prfmsg(1311, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(1312);
    outprf(imp_usrnum);
    return 0;
}
/* 2:79fd..7a3a */
int far _loadds wld_02_79fd(void)
{
    prfmsg(1313, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(1314);
    outprf(imp_usrnum);
    return 0;
}
/* 2:7a3b..7a78 */
int far _loadds wld_02_7a3b(void)
{
    prfmsg(1315, (*(char far * near *)&abs_03_1add) + 0x32);
    wld_02_d09e();
    prfmsg(1316);
    outprf(imp_usrnum);
    return 0;
}
