#include "../WLDMSG.H"

/* WilderLands I, part01: NE segment 2, 0000..32cf.
 * Address labels are analyst symbols. Explicit near/far declarations preserve
 * the original import and DGROUP addressing; unknown payloads stay opaque.
 * Build: BCC 3.1 -c -ml -2 -O -W- -DTSC_C, with far _loadds entry points.
 * Local option pragmas preserve historical register, frame and branch choices.
 * The constant-false loop at 19ea preserves the compiler's cleanup boundary.
 * Verification and refined code/table boundaries: src/part01_map.json and
 * build/part01/verify.py. This translation unit requires mapped external data
 * and other shards when linking a complete module.
 */
extern void far *wld_03_1ac7;  /* Data segment 3 at +0x1AC7 */
extern void far *wld_03_1acb;  /* Data segment 3 at +0x1ACB */
extern int far usrnum;  /* Current host channel */
void far setbtv(void far *);
void far clsmsg(void far *);
void far clsbtv(void far *);
void far setmbk(void far *);
void far prfmsg(int, ...);
void far outprf(int);
int far obtbtv(void far *, void far *, int, int);
void far delbtv(void);
int far wld_02_32d0(int);
typedef struct {
    char far *name;
    int message;
    char bytes0006[30];  /* Record bytes at +0x0006 */
    int type;
    unsigned char slots[6];  /* Occupied slot numbers */
    int hp[6];  /* Hit points */
    char bytes0038[2];  /* Record bytes at +0x0038 */
    char password[4];  /* Password field */
} WLD_LOCATION;
typedef struct { char bytes[30]; } WLD_ITEM;
typedef struct {
    char s0000[30];  /* Record bytes at +0x0000 */
    char s001e[20];  /* Record bytes at +0x001E */
    char s0032[34];  /* Record bytes at +0x0032 */
    int channel, flags, sex;
    char s005a[4];  /* Record bytes at +0x005A */
    WLD_LOCATION far *location;  /* Room being processed */
    char bytes0062[14];  /* Record bytes at +0x0062 */
    int count;
    char bytes0072[24];  /* Record bytes at +0x0072 */
    WLD_ITEM far *items[12];  /* Items held in these slots */
    long flags00ba, experience;
    char bytes00c2[9];  /* Record bytes at +0x00C2 */
    char s00cb[15], s00da[15];
    char bytes00e9[14];  /* Record bytes at +0x00E9 */
    int attack, defense, v00fb, v00fd, v00ff;
    char bytes0101[18];  /* Record bytes at +0x0101 */
    char s0113[20], s0127[20];
} WLD_RECORD;
typedef char wld_record_size_check[sizeof(WLD_RECORD)==0x13b ? 1 : -1];
extern WLD_RECORD far *wld_03_1ae1;  /* Data segment 3 at +0x1AE1 */
extern int far nterms;  /* Number of host channels */
extern int wld_03_1ad7, wld_03_1ad5, wld_03_1ad3;
extern int wld_03_1ad1, wld_03_1acf;
extern char near wld_03_0000[], wld_03_1ae5[], wld_03_1aed[], wld_03_1af8[];
char far * far gmdnam(char far *);
void far stzcpy(char far *, char far *, int);
int far register_module(void far *);
void far * far opnmsg(char far *);
void far * far opnbtv(char far *, int);
void far * far alcmem(unsigned);
void far setmem(void far *, unsigned, int);
void far rtkick(int, void (far *)());
void far wld_02_a207();
extern char near wld_03_1ba6[], wld_03_1baa[], wld_03_1bae[];
extern char near wld_03_1b19[], wld_03_1bb4[], wld_03_1b0b[], wld_03_1b11[];
char far * far uacoff(int);
char far * far strcpy(char far *, const char far *);
int far sameas(const char far *, const char far *);
extern WLD_RECORD far *wld_03_1add, far *wld_03_1ad9;
extern void far * far usaptr;
char far * far getmsg(int);
void far getbtv(void far *, void far *, int, int);
void far updbtv(void far *);
void far wld_02_d492(WLD_RECORD far *, char far *);
void far wld_02_d52a(WLD_RECORD far *, void far *, char far *);
int far wld_02_1876();
extern WLD_LOCATION far wld_04_0000[];
extern WLD_ITEM far wld_03_14dd[];  /* Data segment 3 at +0x14DD */
extern char near wld_03_1bc5[], wld_03_1bce[], wld_03_1bd7[], wld_03_1bde[];
extern char near wld_03_1be5[], wld_03_1bed[], wld_03_1bf5[], wld_03_1c01[];
extern char far * far margv[];  /* Parsed command words */
void far clrprf();
void far wld_02_4581(int,int);
int far wld_02_4411(int,int);
extern char far wld_04_0592[];
extern char near wld_03_1c0d[], wld_03_1c15[], wld_03_1c1a[];
extern char near wld_03_1c1f[], wld_03_1c24[], wld_03_1c29[];
void far wld_02_d09e();
extern char near wld_03_1c2e[];  /* Data segment 3 at +0x1C2E */
extern char near wld_03_1c33[];  /* Data segment 3 at +0x1C33 */
extern char near wld_03_1c37[];  /* Data segment 3 at +0x1C37 */
extern char near wld_03_1c3c[];  /* Data segment 3 at +0x1C3C */
extern char near wld_03_1c40[];  /* Data segment 3 at +0x1C40 */
extern char near wld_03_1c46[];  /* Data segment 3 at +0x1C46 */
extern char near wld_03_1c4c[];  /* Data segment 3 at +0x1C4C */
extern char near wld_03_1c52[];  /* Data segment 3 at +0x1C52 */
extern char near wld_03_1c57[];  /* Data segment 3 at +0x1C57 */
extern char near wld_03_1c67[];  /* Data segment 3 at +0x1C67 */
extern char near wld_03_1c6f[];  /* Data segment 3 at +0x1C6F */
extern char near wld_03_1c74[];  /* Data segment 3 at +0x1C74 */
extern char near wld_03_1c7e[];  /* Data segment 3 at +0x1C7E */
extern char near wld_03_1c86[];  /* Data segment 3 at +0x1C86 */
int far wld_02_445e(int,int);
void far wld_02_44dc(int,int);
void far wld_02_45f1(int);
extern char far wld_04_10b6[];
extern char far wld_04_0ae6[];
long far atol(char far *);
typedef struct {
    char far *name;
    char bytes0004[4];  /* Record bytes at +0x0004 */
    int level;  /* Character level */
    char bytes000a[6];  /* Record bytes at +0x000A */
    char far *weapon;  /* Weapon used in combat */
    int attack, armor;
    char bytes0018[2];  /* Record bytes at +0x0018 */
    int gold, silver;
    char bytes001e[2];  /* Record bytes at +0x001E */
    int id;
} WLD_MONSTER;
extern char near wld_03_1bbb[];  /* Data segment 3 at +0x1BBB */
void far * far wld_02_e01f(WLD_RECORD far *,char far *);
void far wld_02_e231(WLD_RECORD far *,void far *);
WLD_MONSTER far * far wld_02_e41e(WLD_LOCATION far *,char far *);
void far wld_02_e167(WLD_LOCATION far *,char far *);
WLD_RECORD far * far wld_02_e398(char far *);
char far * far wld_02_e7ae(char far *);
void far wld_02_d16a(WLD_RECORD far *);
void far wld_02_4630(int,int);
void far wld_02_25f1(int);
void far wld_02_2710(int);
void far wld_02_0000();
int far wld_02_1483(int user);
int far wld_02_1648(register int user);
void far wld_02_17b0();
int far wld_02_1876();
int far wld_02_18f2();
int far wld_02_1fb7();
void far wld_02_25f1(int damage);
void far wld_02_2710(int damage);
int far wld_02_27c7();
int far wld_02_28d9();
int far wld_02_2bd0();
int far wld_02_2e33();
int far wld_02_19ea();
void far wld_02_20bd(int input, char far *weapon);
void far wld_02_1954(void far *key);
void far wld_02_198f();
int far wld_02_19b7();
int far wld_02_3264(void);
int far wld_02_327f(void);
int far wld_02_329a(void);
int far wld_02_32b5(void);
extern char near wld_03_1b04[];  /* Data segment 3 at +0x1B04 */
extern char near wld_03_1b09[];  /* Data segment 3 at +0x1B09 */
extern char near wld_03_1b21[];  /* Data segment 3 at +0x1B21 */
extern char near wld_03_1b26[];  /* Data segment 3 at +0x1B26 */
extern char near wld_03_1b2d[];  /* Data segment 3 at +0x1B2D */
extern char near wld_03_1b35[];  /* Data segment 3 at +0x1B35 */
extern char near wld_03_1b3b[];  /* Data segment 3 at +0x1B3B */
extern char near wld_03_1b43[];  /* Data segment 3 at +0x1B43 */
extern char near wld_03_1b49[];  /* Data segment 3 at +0x1B49 */
extern char near wld_03_1b4b[];  /* Data segment 3 at +0x1B4B */
extern char near wld_03_1b4f[];  /* Data segment 3 at +0x1B4F */
extern char near wld_03_1b51[];  /* Data segment 3 at +0x1B51 */
extern char near wld_03_1b57[];  /* Data segment 3 at +0x1B57 */
extern char near wld_03_1b59[];  /* Data segment 3 at +0x1B59 */
extern char near wld_03_1b5f[];  /* Data segment 3 at +0x1B5F */
extern char near wld_03_1b61[];  /* Data segment 3 at +0x1B61 */
extern char near wld_03_1b6a[];  /* Data segment 3 at +0x1B6A */
extern char near wld_03_1b73[];  /* Data segment 3 at +0x1B73 */
extern char near wld_03_1b82[];  /* Data segment 3 at +0x1B82 */
extern char near wld_03_1b8c[];  /* Data segment 3 at +0x1B8C */
extern char near wld_03_1b96[];  /* Data segment 3 at +0x1B96 */
extern char near wld_03_1b98[];  /* Data segment 3 at +0x1B98 */
extern char near wld_03_1ba1[];  /* Data segment 3 at +0x1BA1 */
extern char near wld_03_1b2b[];  /* Data segment 3 at +0x1B2B */
extern char near wld_03_1b5d[];  /* Data segment 3 at +0x1B5D */
typedef struct { char bytes0000[8]; int state; } WLD_USER;
extern WLD_USER far * far usrptr;  /* Host state for the current user */
extern int far margc;  /* Number of parsed command words */
void far btupmt(int,int);
void far insbtv(void far *);
unsigned far strlen(const char far *);
void far zonkhl(char far *);
int far sameto(const char far *,const char far *);
void far wld_02_da68();
void far wld_02_d21b();
void far wld_02_e911();
void far wld_02_d81c();
void far wld_02_d8e1(WLD_RECORD far *);
void far wld_02_dd82(WLD_RECORD far *);
void far wld_02_dc91(WLD_RECORD far *);
extern char far wld_04_5866[];
extern char far wld_04_3776[];
extern char far wld_04_aa04[];
int far wld_02_00bf();
#pragma option -k-
#pragma option -O
/* Register the game and open its message catalog and player file. */
void far _loadds wld_02_0000()
{
    stzcpy(wld_03_0000, gmdnam(wld_03_1ae5), 25);
    wld_03_1ad7 = register_module(wld_03_0000);
    wld_03_1ac7 = opnmsg(wld_03_1aed);
    wld_03_1acb = opnbtv(wld_03_1af8, sizeof(WLD_RECORD));
    wld_03_1ae1 = alcmem(nterms * sizeof(WLD_RECORD));
    setmem(wld_03_1ae1, nterms * sizeof(WLD_RECORD), 0);
    wld_03_1ad5 = 0;
    wld_03_1ad3 = 0;
    wld_03_1ad1 = 0;
    wld_03_1acf = 0;
    rtkick(5, wld_02_a207);
}
#pragma option -Oe -Ob
/* Route the player's input according to the current game state. */
int far _loadds wld_02_00bf()
{
    register int state;
    int roll;  /* Random roll for this check */
    setmbk(wld_03_1ac7);
    setbtv(wld_03_1acb);
    wld_03_1add = wld_03_1ae1 + usrnum;
    if (sameas(margv[0],wld_03_1b04) || sameas(margv[0],wld_03_1b09)) {
        if (usrptr->state == 6 || usrptr->state == 7 || usrptr->state == 7 || usrptr->state == 8) {
            prfmsg(NOEXG);
            outprf(usrnum);
        } else if ((*(int far *)((char far *)(wld_03_1add)+(0x56)))&2) {
            wld_02_d492(wld_03_1add,getmsg(EXIT1));
            prfmsg(EXIT2);
            prfmsg(COLOR2);
            prfmsg(WILDERLD);
            prfmsg(COLOROFF);
            (*(int far *)((char far *)(wld_03_1add)+(0x56))) &= ~2;
            btupmt(usrnum,0);
            return 0;
        }
    }
    switch (usrptr->state) {
    case 0:
        if ((*(int far *)((char far *)(wld_03_1add)+(0x56)))&4) {
            prfmsg(WELCOME);
            prfmsg(COLOR2);
            prfmsg(WILDERLD);
            prfmsg(COLOROFF);
            prfmsg(AWAKE,wld_03_1add->s001e);
            outprf(usrnum);
            strcpy(wld_03_1add->s0113,wld_03_1b0b);
            (*(int far *)((char far *)(wld_03_1add)+(249))) = 0;
            (*(int far *)((char far *)(wld_03_1add)+(247))) = 0;
            strcpy(wld_03_1add->s0127,wld_03_1b11);
            if (sameas(wld_03_1add->s00cb,wld_03_1b19))
                (*(int far *)((char far *)(wld_03_1add)+(136))) = 0;
            wld_02_da68();
            (*(int far *)((char far *)(wld_03_1add)+(0x56))) |= 2;
            (*(int far *)((char far *)(wld_03_1add)+(84))) = usrnum;
            if ((*(int far *)((char far *)(wld_03_1add)+(0x56)))&8)
                wld_02_d52a(wld_03_1add,wld_03_1add->location,getmsg(ENTR1));
            else
                wld_02_d52a(wld_03_1add,wld_03_1add->location,getmsg(ENTR2));
            usrptr->state = 5;
        } else if (obtbtv(wld_03_1add,usaptr,0,5)) {
            wld_02_18f2();
            (*(int far *)((char far *)(wld_03_1add)+(0x56))) &= ~2;
            prfmsg(ENTR3);
            wld_02_d21b();
            prfmsg(WELCOME);
            prfmsg(COLOR2);
            prfmsg(WILDERLD);
            prfmsg(COLOROFF);
            prfmsg(AWAKE,wld_03_1add->s001e);
            (*(int far *)((char far *)(wld_03_1add)+(247))) = 0;
            strcpy(wld_03_1add->s0113,wld_03_1b0b);
            (*(int far *)((char far *)(wld_03_1add)+(249))) = 0;
            strcpy(wld_03_1add->s0127,wld_03_1b11);
            if (sameas(wld_03_1add->s00cb,wld_03_1b19))
                (*(int far *)((char far *)(wld_03_1add)+(136))) = 0;
            wld_02_da68();
            (*(int far *)((char far *)(wld_03_1add)+(84))) = usrnum;
            (*(int far *)((char far *)(wld_03_1add)+(0x56))) |= 2;
            if ((*(int far *)((char far *)(wld_03_1add)+(0x56)))&8)
                wld_02_d52a(wld_03_1add,wld_03_1add->location,getmsg(ENTR4));
            else
                wld_02_d52a(wld_03_1add,wld_03_1add->location,getmsg(ENTR5));
            usrptr->state = 5;
        } else {
            prfmsg(INTRO1);
            outprf(usrnum);
            wld_03_1add->location = wld_04_0000;
            wld_02_1483(usrnum);
            wld_02_1876();
            insbtv(wld_03_1add);
            wld_02_18f2();
            usrptr->state = 1;
        }
        btupmt(usrnum,62);
        break;
    case 1:
        prfmsg(INTRO2);
        outprf(usrnum);
        usrptr->state = 2;
        break;
    case 2:
        prfmsg(INTRO3);
        outprf(usrnum);
        usrptr->state = 6;
        break;
    case 3:
        prfmsg(ENTR6);
        wld_02_d21b();
        (*(int far *)((char far *)(wld_03_1add)+(0x56))) |= 2;
        wld_02_d52a(wld_03_1add,wld_04_0592,getmsg(ENTR7));
        usrptr->state = 5;
        break;
    case 4:
        prfmsg(INTRO3);
        outprf(usrnum);
        usrptr->state = 5;
        break;
    case 5:
        if (wld_02_4411(100,1) == 40) {
            (*(long far *)((char far *)(wld_03_1add)+(190))) = (*(long far *)((char far *)(wld_03_1add)+(190))) + 20;
            if (wld_03_1add->location->type == 3) {
                roll = wld_02_4411(5,1);
                switch (roll) {
                case 1:
                    prfmsg(EN1);
                    outprf(usrnum);
                    usrptr->state = 12;
                    break;
                case 2:
                    prfmsg(EN2);
                    outprf(usrnum);
                    usrptr->state = 11;
                    break;
                case 3:
                    prfmsg(EN4);
                    outprf(usrnum);
                    (*(int far *)((char far *)(wld_03_1add)+(126))) = 0;
                    (*(int far *)((char far *)(wld_03_1add)+(128))) = 0;
                    usrptr->state = 11;
                    break;
                case 4:
                    prfmsg(EN6);
                    outprf(usrnum);
                    usrptr->state = 11;
                    break;
                case 5:
                    prfmsg(EN7);
                    outprf(usrnum);
                    usrptr->state = 11;
                    break;
                }
            } else if (wld_03_1add->location->type == 2 || wld_03_1add->location->type == 21) {
                roll = wld_02_4411(2,1);
                switch (roll) {
                case 1:
                    prfmsg(EN3);
                    usrptr->state = 11;
                    break;
                case 2:
                    prfmsg(EN8);
                    prfmsg(YNPROM);
                    usrptr->state = 13;
                    break;
                }
                outprf(usrnum);
            } else {
                prfmsg(EN5);
                usrptr->state = 11;
                outprf(usrnum);
            }
        } else {
            switch (margc) {
            case 0: margv[0] = wld_03_1b21;
            case 1: margv[1] = wld_03_1b26;
            case 2: margv[2] = wld_03_1b2d;
            case 3: margv[3] = wld_03_1b35;
            case 4: margv[4] = wld_03_1b3b;
            case 5: margv[5] = wld_03_1b43;
            }
            wld_02_e911();
        }
        break;
    case 6:
        wld_02_1648(usrnum);
        prfmsg(CHARNAME);
        outprf(usrnum);
        usrptr->state = 7;
        break;
    case 7:
        if (strlen(margv[0]) < 3 || strlen(margv[0]) > 19 || margc > 1) {
            usrptr->state = 7;
            prfmsg(NAMEPROB);
            prfmsg(CHARNAME);
            outprf(usrnum);
        } else {
            zonkhl(margv[0]);
            strcpy(wld_03_1add->s001e,margv[0]);
            strcpy(wld_03_1add->s0032,wld_03_1add->s001e);
            prfmsg(GETRA);
            outprf(usrnum);
            usrptr->state = 8;
        }
        break;
    case 8:
        state = 8;
        if (sameas(margv[0],wld_03_1b49)) {
            strcpy((char far *)wld_03_1add+194,wld_03_1b4b);
            (*(int far *)((char far *)(wld_03_1add)+(114))) = 9;
            (*(int far *)((char far *)(wld_03_1add)+(120))) = 9;
            (*(int far *)((char far *)(wld_03_1add)+(116))) = 10;
            (*(int far *)((char far *)(wld_03_1add)+(118))) = 9;
            (*(int far *)((char far *)(wld_03_1add)+(122))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(124))) = 7;
            state = 9;
        }
        if (sameas(margv[0],wld_03_1b4f)) {
            strcpy((char far *)wld_03_1add+194,wld_03_1b51);
            (*(int far *)((char far *)(wld_03_1add)+(114))) = 11;
            (*(int far *)((char far *)(wld_03_1add)+(120))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(116))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(118))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(122))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(124))) = 10;
            state = 9;
        }
        if (sameas(margv[0],wld_03_1b57)) {
            strcpy((char far *)wld_03_1add+194,wld_03_1b59);
            (*(int far *)((char far *)(wld_03_1add)+(114))) = 9;
            (*(int far *)((char far *)(wld_03_1add)+(120))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(116))) = 10;
            (*(int far *)((char far *)(wld_03_1add)+(118))) = 10;
            (*(int far *)((char far *)(wld_03_1add)+(122))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(124))) = 7;
            state = 9;
        }
        if (sameas(margv[0],wld_03_1b5f)) {
            strcpy((char far *)wld_03_1add+194,wld_03_1b61);
            (*(int far *)((char far *)(wld_03_1add)+(114))) = 10;
            (*(int far *)((char far *)(wld_03_1add)+(120))) = 11;
            (*(int far *)((char far *)(wld_03_1add)+(116))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(118))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(122))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(124))) = 7;
            state = 9;
        }
        if (state == 8) {
            prfmsg(BADIN);
            prfmsg(GETRA);
            outprf(usrnum);
        }
        if (state != 8) {
            prfmsg(ORIGIN);
            outprf(usrnum);
        }
        usrptr->state = state;
        break;
    case 9:
        state = 9;
        if (sameas(margv[0],wld_03_1b49)) {
            strcpy((char far *)wld_03_1add+232,wld_03_1b6a);
            state = 3;
        }
        if (sameas(margv[0],wld_03_1b4f)) {
            strcpy((char far *)wld_03_1add+232,wld_03_1b73);
            state = 3;
        }
        if (sameas(margv[0],wld_03_1b57)) {
            strcpy((char far *)wld_03_1add+232,wld_03_1b82);
            state = 3;
        }
        if (sameas(margv[0],wld_03_1b5f)) {
            strcpy((char far *)wld_03_1add+232,wld_03_1b8c);
            state = 3;
        }
        if (sameas(margv[0],wld_03_1b96)) {
            strcpy((char far *)wld_03_1add+232,wld_03_1b98);
            state = 3;
        }
        if (state == 9) {
            prfmsg(BADIN);
            prfmsg(ORIGIN);
            outprf(usrnum);
        }
        if (state == 3) {
            prfmsg(CONTINUE);
            outprf(usrnum);
        }
        usrptr->state = state;
        break;
    case 10:
        if (sameto(margv[0],wld_03_1add->location->password) && strlen(margv[0]) == 4 &&
            !sameto(wld_03_1ba1,wld_03_1add->location->password)) {
            prfmsg(DOOROPN);
            outprf(usrnum);
            wld_02_d492(wld_03_1add,getmsg(EXDOOR));
            wld_02_d52a(wld_03_1add,wld_04_0000+(*(int far *)((char far *)(wld_03_1add)+(271))),getmsg(ENDOOR));
            usrptr->state = 5;
        } else {
            prfmsg(NOOPEN);
            outprf(usrnum);
            usrptr->state = 5;
        }
        break;
    case 11:
        prfmsg(COLOR1);
        if ((*(int far *)((char far *)(wld_03_1add)+(0x56)))&1)
            prfmsg(BRFDES1,wld_03_1add->location->name);
        else
            prfmsg(wld_03_1add->location->message);
        prfmsg(COLOROFF);
        wld_02_d81c();
        wld_02_d8e1(wld_03_1add);
        wld_02_dd82(wld_03_1add);
        wld_02_dc91(wld_03_1add);
        outprf(usrnum);
        usrptr->state = 5;
        break;
    case 12:
        usrptr->state = 5;
        wld_02_d492(wld_03_1add,getmsg(WANDER));
        roll = wld_02_4411(2,1);
        if (roll == 1)
            wld_02_d52a(wld_03_1add,wld_04_5866,getmsg(WANDER2));
        else
            wld_02_d52a(wld_03_1add,wld_04_3776,getmsg(WANDER2));
        break;
    case 13:
        state = 13;
        if (sameas(margv[0],wld_03_1b2b) && wld_02_445e(1,0)) {
            prfmsg(EN8PT3);
            outprf(usrnum);
            (*(int far *)((char far *)(wld_03_1add)+(126)))--;
            if ((*(int far *)((char far *)(wld_03_1add)+(134)))<0)
                (*(int far *)((char far *)(wld_03_1add)+(134)))--;
            state = 11;
        } else if (sameas(margv[0],wld_03_1b2b) && !wld_02_445e(1,0)) {
            prfmsg(EN8PT4);
            prfmsg(EN8PT1);
            outprf(usrnum);
            (*(int far *)((char far *)(wld_03_1add)+(126)))++;
            state = 11;
        } else if (sameas(margv[0],wld_03_1b5d) && (*(int far *)((char far *)(wld_03_1add)+(0x7e)))>20) {
            prfmsg(EN8PT2);
            outprf(usrnum);
            state = 11;
        } else if (sameas(margv[0],wld_03_1b5d) && (*(int far *)((char far *)(wld_03_1add)+(0x7e)))<20) {
            prfmsg(EN8PT1);
            outprf(usrnum);
            (*(int far *)((char far *)(wld_03_1add)+(126)))++;
            state = 11;
        } else {
            prfmsg(YNPROM);
            outprf(usrnum);
        }
        usrptr->state = state;
        break;
    case 14:
        wld_02_d492(wld_03_1add,getmsg(SETSAIL));
        wld_02_d52a(wld_03_1add,wld_04_aa04,getmsg(WASHUP));
        usrptr->state = 5;
        break;
    case 15:
        wld_02_1648(usrnum);
        prfmsg(CHARNAME);
        outprf(usrnum);
        usrptr->state = 16;
        break;
    case 16:
        if (strlen(margv[0]) < 3 || strlen(margv[0]) > 19 || margc > 1) {
            usrptr->state = 16;
            prfmsg(NAMEPROB);
            prfmsg(CHARNAME);
            outprf(usrnum);
        } else {
            zonkhl(margv[0]);
            strcpy(wld_03_1add->s001e,margv[0]);
            strcpy(wld_03_1add->s0032,wld_03_1add->s001e);
            prfmsg(GETRA);
            outprf(usrnum);
            usrptr->state = 17;
        }
        break;
    case 17:
        state = 17;
        if (sameas(margv[0],wld_03_1b49)) {
            strcpy((char far *)wld_03_1add+194,wld_03_1b4b);
            (*(int far *)((char far *)(wld_03_1add)+(114))) = 9;
            (*(int far *)((char far *)(wld_03_1add)+(120))) = 9;
            (*(int far *)((char far *)(wld_03_1add)+(116))) = 10;
            (*(int far *)((char far *)(wld_03_1add)+(118))) = 9;
            (*(int far *)((char far *)(wld_03_1add)+(122))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(124))) = 7;
            state = 18;
        }
        if (sameas(margv[0],wld_03_1b4f)) {
            strcpy((char far *)wld_03_1add+194,wld_03_1b51);
            (*(int far *)((char far *)(wld_03_1add)+(114))) = 11;
            (*(int far *)((char far *)(wld_03_1add)+(120))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(116))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(118))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(122))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(124))) = 10;
            state = 18;
        }
        if (sameas(margv[0],wld_03_1b57)) {
            strcpy((char far *)wld_03_1add+194,wld_03_1b59);
            (*(int far *)((char far *)(wld_03_1add)+(114))) = 9;
            (*(int far *)((char far *)(wld_03_1add)+(120))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(116))) = 10;
            (*(int far *)((char far *)(wld_03_1add)+(118))) = 10;
            (*(int far *)((char far *)(wld_03_1add)+(122))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(124))) = 7;
            state = 18;
        }
        if (sameas(margv[0],wld_03_1b5f)) {
            strcpy((char far *)wld_03_1add+194,wld_03_1b61);
            (*(int far *)((char far *)(wld_03_1add)+(114))) = 10;
            (*(int far *)((char far *)(wld_03_1add)+(120))) = 11;
            (*(int far *)((char far *)(wld_03_1add)+(116))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(118))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(122))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(124))) = 7;
            state = 18;
        }
        if (state == 17) {
            prfmsg(BADIN);
            prfmsg(GETRA);
            outprf(usrnum);
        }
        if (state != 17) {
            prfmsg(ORIGIN);
            outprf(usrnum);
        }
        usrptr->state = state;
        break;
    case 18:
        state = 18;
        if (sameas(margv[0],wld_03_1b49)) {
            strcpy((char far *)wld_03_1add+232,wld_03_1b6a);
            state = 3;
        }
        if (sameas(margv[0],wld_03_1b4f)) {
            strcpy((char far *)wld_03_1add+232,wld_03_1b73);
            state = 3;
        }
        if (sameas(margv[0],wld_03_1b57)) {
            strcpy((char far *)wld_03_1add+232,wld_03_1b82);
            state = 3;
        }
        if (sameas(margv[0],wld_03_1b5f)) {
            strcpy((char far *)wld_03_1add+232,wld_03_1b8c);
            state = 3;
        }
        if (sameas(margv[0],wld_03_1b96)) {
            strcpy((char far *)wld_03_1add+232,wld_03_1b98);
            state = 3;
        }
        if (state == 18) {
            prfmsg(BADIN);
            prfmsg(ORIGIN);
            outprf(usrnum);
        }
        if (state == 3) {
            prfmsg(CONTINUE);
            outprf(usrnum);
            wld_02_d492(wld_03_1add,getmsg(WANDER));
        }
        usrptr->state = state;
        break;
    }
    return 1;
}
#pragma option -O
/* Initialize a new character for the selected user. */
int far _loadds wld_02_1483(int user)
{
    WLD_RECORD far *record;  /* Player data for the current operation */
    char far *account;  /* Host account record */
    register int number = user;
    record = wld_03_1ae1 + number;
    account = uacoff(number);
    setmem(record, sizeof(WLD_RECORD), 0);
    strcpy((char far *)record, account);
    (*(int far *)((char far *)(record)+(88))) = account[213] == 'M' ? 7 : 8;
    strcpy((char far *)record+90, account[213] == 'M' ? wld_03_1ba6 : wld_03_1baa);
    (*(int far *)((char far *)(record)+(98))) = (*(int far *)((char far *)(record)+(100))) = 125;
    (*(long far *)((char far *)(record)+(186))) = 8216L;
    (*(int far *)((char far *)(record)+(86))) = 4 + (sameas(account,wld_03_1bae) ? 8 : 0);
    (*(int far *)((char far *)(record)+(84))) = number;
    strcpy((char far *)record+203, wld_03_1b19);
    (*(long far *)((char far *)(record)+(190))) = 0L;
    (*(int far *)((char far *)(record)+(126))) = 25;
    (*(int far *)((char far *)(record)+(128))) = 15;
    (*(int far *)((char far *)(record)+(130))) = 0;
    (*(int far *)((char far *)(record)+(132))) = 0;
    (*(int far *)((char far *)(record)+(136))) = 0;
    strcpy((char far *)record+218, wld_03_1bb4);
    (*(int far *)((char far *)(record)+(134))) = 50;
    (*(int far *)((char far *)(record)+(247))) = 0;
    (*(int far *)((char far *)(record)+(249))) = 0;
    (*(int far *)((char far *)(record)+(251))) = 20;
    (*(int far *)((char far *)(record)+(253))) = 0;
    (*(int far *)((char far *)(record)+(0xff))) = 0;
    strcpy((char far *)record+275,wld_03_1b0b);
    strcpy((char far *)record+295,wld_03_1b11);
    return 0;
}
#pragma option -Oe
/* Read the user's character from the player database. */
int far _loadds wld_02_1648(register int user)
{
    WLD_RECORD far *record;  /* Player data for the current operation */
    char far *account;  /* Host account record */
    record = wld_03_1ae1 + user;
    account = uacoff(user);
    strcpy((char far *)record, account);
    (*(int far *)((char far *)(record)+(98))) = (*(int far *)((char far *)(record)+(100))) = 125;
    (*(long far *)((char far *)(record)+(186))) = 8216L;
    (*(int far *)((char far *)(record)+(86))) = 4 + (sameas(account,wld_03_1bae) ? 8 : 0);
    strcpy((char far *)record+203, wld_03_1b19);
    (*(long far *)((char far *)(record)+(190))) = 0L;
    (*(int far *)((char far *)(record)+(126))) = 25;
    (*(int far *)((char far *)(record)+(128))) = 15;
    (*(int far *)((char far *)(record)+(130))) = 0;
    (*(int far *)((char far *)(record)+(132))) = 0;
    (*(int far *)((char far *)(record)+(136))) = 0;
    strcpy((char far *)record+218, wld_03_1bb4);
    (*(int far *)((char far *)(record)+(134))) = 50;
    (*(int far *)((char far *)(record)+(247))) = 0;
    (*(int far *)((char far *)(record)+(249))) = 0;
    (*(int far *)((char far *)(record)+(251))) = 20;
    (*(int far *)((char far *)(record)+(253))) = 0;
    (*(int far *)((char far *)(record)+(0xff))) = 0;
    strcpy((char far *)record+275,wld_03_1b0b);
    strcpy((char far *)record+295,wld_03_1b11);
    return 0;
}
#pragma option -O
/* Write back the character when the player leaves. */
void far _loadds wld_02_17b0()
{
    wld_03_1add = wld_03_1ae1 + usrnum;
    if ((*(int far *)((char far *)(wld_03_1add)+(0x56))) & 4) {
        setmbk(wld_03_1ac7);
        setbtv(wld_03_1acb);
        if ((*(int far *)((char far *)(wld_03_1add)+(0x56))) & 2)
            wld_02_d492(wld_03_1add,getmsg(EXIT3));
        wld_02_1876();
        getbtv((void far *)0,usaptr,0,5);
        updbtv(wld_03_1add);
        setmem(wld_03_1add,sizeof(WLD_RECORD),0);
    }
}
#pragma option -O
/* Convert room and item pointers to catalog indices before saving. */
int far _loadds wld_02_1876()
{
    int i;
    ((wld_03_1add)->location) = (WLD_LOCATION far *)(((long)(unsigned)((wld_03_1add)->location) - (unsigned)wld_04_0000) / 62);
    for (i=0; i<(*(int far *)((char far *)(wld_03_1add)+(112))); i++)
        ((wld_03_1add)->items[i]) = (WLD_ITEM far *)(((long)(unsigned)((wld_03_1add)->items[i]) - (unsigned)wld_03_14dd) / 30);
    return 0;
}
#pragma option -O
/* Rebuild room and item pointers from the saved catalog indices. */
int far _loadds wld_02_18f2()
{
    int i;
    ((wld_03_1add)->location) = wld_04_0000 + (int)((wld_03_1add)->location);
    for (i=0; i<(*(int far *)((char far *)(wld_03_1add)+(112))); i++)
        ((wld_03_1add)->items[i]) = wld_03_14dd + (int)((wld_03_1add)->items[i]);
    return 0;
}
#pragma option -O
/* Delete the departing account's character from the player file. */
void far _loadds wld_02_1954(void far *key)
{
    setbtv(wld_03_1acb);
    if (obtbtv((void far *)0, key, 0, 5))
        delbtv();
}
#pragma option -O
/* Close the player file and message catalog at shutdown. */
void far _loadds wld_02_198f()
{
    clsmsg(wld_03_1ac7);
    clsbtv(wld_03_1acb);
}
#pragma option -O
/* Send the game's login announcement to the caller. */
int far _loadds wld_02_19b7()
{
    setmbk(wld_03_1ac7);
    prfmsg(PLAYIT);
    outprf(usrnum);
    return 0;
}
#pragma option -Og -Ob
/* Resolve an attack against the selected opponent. */
int far _loadds wld_02_19ea()
{
    int slot;  /* Index into the slot table */
    WLD_MONSTER far *monster;  /* Monster being processed */
    void far *item;  /* Item being processed */
    int i;
    register int enabled;  /* Whether this option is active */
    register int damage;  /* Damage applied by the attack */
    enabled = 1;
    if ((*(int far *)((char far *)(wld_03_1add)+(104)))>0) {
        if ((item = wld_02_e01f(wld_03_1add,wld_03_1bbb)) != (void far *)0)
            wld_02_e231(wld_03_1add,item);
        else {
            prfmsg(MSTUNHID);
            outprf(usrnum);
            enabled = 0;
        }
    } else if (wld_03_1add->location->type == 1 ||
               wld_03_1add->location->type == 2 ||
               wld_03_1add->location->type == 21) {
        prfmsg(NOFIGHT);
        outprf(usrnum);
        enabled = 0;
    }
    if (enabled == 1) {
        if ((monster = wld_02_e41e(wld_03_1add->location,margv[1])) != (void far *)0) {
            i=0;
            do {
                if (wld_03_1add->location->slots[i] == monster->id) {
                    slot = i;
                    break;
                }
                i++;
            } while (i<6);
            damage = wld_02_4411(5,1) + (*(int far *)((char far *)(wld_03_1add)+(247))) + (*(int far *)((char far *)(wld_03_1add)+(114)))/2 - monster->armor + wld_02_4411((*(int far *)((char far *)(wld_03_1add)+(136))),1);
            if (damage > 0) {
                (*(long far *)((char far *)(wld_03_1add)+(190))) = (*(long far *)((char far *)(wld_03_1add)+(190))) + damage/2;
                prfmsg(HITMNST,monster->name,damage);
            } else
                prfmsg(YAMISS1,monster->name);
            outprf(usrnum);
            prfmsg(WJATM,wld_03_1add->s0032,monster->name);
            wld_02_d09e();
            if (wld_03_1add->location->hp[slot] - damage <= 0) {
                prfmsg(KILLMNST,monster->name);
                wld_02_4630(monster->gold,monster->silver);
                prfmsg(DEADMNST,wld_03_1add->s001e,monster->name);
                wld_02_d09e();
                wld_02_e167(wld_03_1add->location,monster->name);
            } else {
                wld_03_1add->location->hp[slot] = wld_03_1add->location->hp[slot] - damage;
                damage = wld_02_4411(5,1) + monster->attack + monster->level/2 - (*(int far *)((char far *)(wld_03_1add)+(249)));
                if (damage > 0) {
                    prfmsg(MSTRATTK,monster->name,monster->weapon,damage);
                    outprf(usrnum);
                    do { wld_02_2710(damage); } while (0);
                    return 0;
                }
                prfmsg(MSTMISS,monster->name);
                outprf(usrnum);
                return 0;
            }
        } else {
            if ((wld_03_1ad9 = wld_02_e398(margv[1])) != (void far *)0) {
                if (!((*(long far *)((char far *)(wld_03_1ad9)+(0xba))) & 0x80L)) {
                    damage = wld_02_4411(5,2) + (*(int far *)((char far *)(wld_03_1add)+(247))) + (*(int far *)((char far *)(wld_03_1add)+(114)))/2 - (*(int far *)((char far *)(wld_03_1add)+(249)));
                    if (damage > 0) {
                        (*(long far *)((char far *)(wld_03_1add)+(190))) = (*(long far *)((char far *)(wld_03_1add)+(190))) + damage/2;
                        wld_02_25f1(damage);
                        prfmsg(ATTACK,wld_03_1ad9->s0032,wld_03_1add->s0113,damage);
                        outprf(usrnum);
                        prfmsg(ATTACKU,wld_03_1add->s0032,wld_03_1add->s005a,wld_03_1add->s0113,damage);
                    } else {
                        prfmsg(YAMISS2,wld_03_1ad9->s0032);
                        outprf(usrnum);
                        prfmsg(HJATATK,wld_03_1add->s0032);
                    }
                    outprf((*(int far *)((char far *)(wld_03_1ad9)+(84))));
                    prfmsg(ATTACKED,wld_03_1add->s0032,wld_03_1ad9->s0032,wld_03_1add->s005a,wld_03_1add->s0113);
                } else {
                    prfmsg(SHIELD,wld_03_1ad9->s001e,wld_03_1add->s0113,wld_03_1ad9->s001e);
                    outprf(usrnum);
                    prfmsg(USHIELD,wld_03_1add->s0032,wld_03_1add->s005a,wld_03_1add->s0113);
                    outprf((*(int far *)((char far *)(wld_03_1ad9)+(84))));
                    prfmsg(SHIELDED,wld_03_1add->s0032,wld_03_1ad9->s0032,wld_03_1add->s005a,wld_03_1add->s0113,wld_03_1ad9->s0032);
                }
                wld_02_d16a(wld_03_1ad9);
            } else {
                prfmsg(NOTHERE,wld_02_e7ae(margv[1]));
                outprf(usrnum);
                prfmsg(LOSTIT,wld_03_1add->s0032,wld_03_1add->s005a,wld_03_1add->s0113);
                wld_02_d09e();
            }
        }
    }
    return 0;
}
#pragma option -O
/* Set the character the player will follow. */
int far _loadds wld_02_1fb7()
{
    if (sameas((char far *)wld_03_1add+218,wld_03_1bb4)) {
        if (sameas(margv[1],wld_03_1bc5))
            strcpy((char far *)wld_03_1add+218,wld_03_1bce);
        else if (sameas(margv[1],wld_03_1bd7))
            strcpy((char far *)wld_03_1add+218,wld_03_1bde);
        else if (sameas(margv[1],wld_03_1be5))
            strcpy((char far *)wld_03_1add+218,wld_03_1bed);
        else if (sameas(margv[1],wld_03_1bf5))
            strcpy((char far *)wld_03_1add+218,wld_03_1c01);
        else {
            prfmsg(GODNOEX);
            outprf(usrnum);
            return 0;
        }
        prfmsg(OKFOLLOW,(char far *)wld_03_1add+218);
    }
    else
        prfmsg(ALRDYFL);
    outprf(usrnum);
    return 0;
}
#pragma option -Og -Ob
/* Resolve the attack and report its effect on the target. */
void far _loadds wld_02_20bd(int input, char far *weapon)
{
    int slot;  /* Index into the slot table */
    WLD_MONSTER far *monster;  /* Monster being processed */
    void far *item;  /* Item being processed */
    int i;
    register int enabled;  /* Whether this option is active */
    register int damage;  /* Damage applied by the attack */
    damage = input;
    enabled = 1;
    if ((*(int far *)((char far *)(wld_03_1add)+(104)))>0) {
        if ((item = wld_02_e01f(wld_03_1add,wld_03_1bbb)) != (void far *)0)
            wld_02_e231(wld_03_1add,item);
        else {
            prfmsg(MSTUNHID);
            outprf(usrnum);
            enabled = 0;
        }
    } else if (wld_03_1add->location->type == 1 ||
               wld_03_1add->location->type == 2 ||
               wld_03_1add->location->type == 21) {
        prfmsg(NOFIGHT);
        outprf(usrnum);
        enabled = 0;
    }
    if (enabled == 1) {
        if ((monster = wld_02_e41e(wld_03_1add->location,margv[1])) != (void far *)0) {
            i=0;
            do {
                if (wld_03_1add->location->slots[i] == monster->id) {
                    slot = i;
                    break;
                }
                i++;
            } while (i<6);
            damage = damage + wld_02_4411((*(int far *)((char far *)(wld_03_1add)+(136))),1) - monster->armor;
            if (damage > 0) {
                (*(long far *)((char far *)(wld_03_1add)+(190))) = (*(long far *)((char far *)(wld_03_1add)+(190))) + damage/2;
                prfmsg(HITMNST,monster->name,damage);
            } else
                prfmsg(YAMISS1,monster->name);
            outprf(usrnum);
            prfmsg(WJATM,wld_03_1add->s0032,monster->name);
            wld_02_d09e();
            if (wld_03_1add->location->hp[slot] - damage <= 0) {
                prfmsg(KILLMNST,monster->name);
                wld_02_4630(monster->gold,monster->silver);
                prfmsg(DEADMNST,wld_03_1add->s001e,monster->name);
                wld_02_d09e();
                wld_02_e167(wld_03_1add->location,monster->name);
            } else {
                wld_03_1add->location->hp[slot] = wld_03_1add->location->hp[slot] - damage;
                damage = wld_02_4411(5,1) + monster->attack + monster->level/2 - (*(int far *)((char far *)(wld_03_1add)+(249)));
                if (damage > 0) {
                    prfmsg(MSTRATTK,monster->name,monster->weapon,damage);
                    outprf(usrnum);
                    wld_02_2710(damage);
                } else {
                    prfmsg(MSTMISS,monster->name);
                    outprf(usrnum);
                }
            }
        } else {
            if ((wld_03_1ad9 = wld_02_e398(margv[1])) != (void far *)0) {
                if (!((*(long far *)((char far *)(wld_03_1ad9)+(0xba))) & 0x80L)) {
                    damage = damage - (*(int far *)((char far *)(wld_03_1add)+(249)));
                    if (damage > 0) {
                        (*(long far *)((char far *)(wld_03_1add)+(190))) = (*(long far *)((char far *)(wld_03_1add)+(190))) + damage/2;
                        wld_02_25f1(damage);
                        prfmsg(ATTACK,wld_03_1ad9->s0032,weapon,damage);
                        outprf(usrnum);
                        prfmsg(ATTACKU,wld_03_1add->s0032,wld_03_1add->s005a,weapon,damage);
                        outprf((*(int far *)((char far *)(wld_03_1ad9)+(84))));
                    } else {
                        prfmsg(YAMISS2,wld_03_1ad9->s0032);
                        outprf(usrnum);
                        prfmsg(HJATATK,wld_03_1add->s0032);
                        outprf((*(int far *)((char far *)(wld_03_1ad9)+(84))));
                        clrprf();
                    }
                    prfmsg(ATTACKED,wld_03_1add->s0032,wld_03_1ad9->s0032,wld_03_1add->s005a,weapon);
                } else {
                    prfmsg(SHIELD,wld_03_1ad9->s001e,weapon,wld_03_1ad9->s001e);
                    outprf(usrnum);
                    prfmsg(USHIELD,wld_03_1add->s0032,wld_03_1add->s005a,weapon);
                    outprf((*(int far *)((char far *)(wld_03_1ad9)+(84))));
                    clrprf();
                    prfmsg(SHIELDED,wld_03_1add->s0032,wld_03_1ad9->s0032,wld_03_1add->s005a,weapon,wld_03_1ad9->s0032);
                }
                wld_02_d16a(wld_03_1ad9);
            } else {
                prfmsg(NOTHERE,wld_02_e7ae(margv[1]));
                outprf(usrnum);
            }
        }
    }
}
#pragma option -O
/* Apply combat damage to the selected opponent. */
void far _loadds wld_02_25f1(int damage)
{
    if (((*(int far *)((char far *)(wld_03_1ad9)+(98))) -= damage) <= 0) {
        prfmsg(DIED);
        outprf((*(int far *)((char far *)(wld_03_1ad9)+(84))));
        clrprf();
        prfmsg(YOUFND,(*(int far *)((char far *)(wld_03_1ad9)+(0x7e))),(*(int far *)((char far *)(wld_03_1ad9)+(0x80))),(char far *)wld_03_1ad9+0x1e);
        outprf(usrnum);
        if ((*(int far *)((char far *)(wld_03_1add)+(134))) < 80)
            (*(int far *)((char far *)(wld_03_1add)+(134)))++;
        wld_02_4581((*(int far *)((char far *)(wld_03_1ad9)+(126))),(*(int far *)((char far *)(wld_03_1ad9)+(128))));
        (*(int far *)((char far *)(wld_03_1ad9)+(100))) = (*(int far *)((char far *)(wld_03_1ad9)+(100))) - wld_02_4411(5,1);
        (*(int far *)((char far *)(wld_03_1ad9)+(98))) = (*(int far *)((char far *)(wld_03_1ad9)+(100)))/2;
        (*(int far *)((char far *)(wld_03_1ad9)+(126))) = (*(int far *)((char far *)(wld_03_1ad9)+(128))) = 0;
        wld_02_d492(wld_03_1ad9,getmsg(PDIED));
        wld_02_d52a(wld_03_1ad9,wld_04_0592,getmsg(BORNAG));
    }
}
#pragma option -O
/* Apply incoming damage to the acting character. */
void far _loadds wld_02_2710(int damage)
{
    if (((*(int far *)((char far *)(wld_03_1add)+(98))) -= damage) <= 0) {
        prfmsg(DIED);
        outprf(usrnum);
        (*(int far *)((char far *)(wld_03_1add)+(126))) = (*(int far *)((char far *)(wld_03_1add)+(128))) = 0;
        (*(int far *)((char far *)(wld_03_1add)+(100))) = (*(int far *)((char far *)(wld_03_1add)+(100))) - wld_02_4411(5,1);
        (*(int far *)((char far *)(wld_03_1add)+(98))) = (*(int far *)((char far *)(wld_03_1add)+(100)))/2;
        wld_02_d492(wld_03_1add,getmsg(PDIED));
        wld_02_d52a(wld_03_1add,wld_04_0592,getmsg(BORNAG));
    }
}
#pragma option -O
/* Respond to library commands such as a catalog request. */
int far _loadds wld_02_27c7()
{
    if (sameas(margv[0],wld_03_1c0d)) {
        prfmsg(CATALOG);
        outprf(usrnum);
        return 0;
    }
    if (sameas(margv[0],wld_03_1c15)) {
        prfmsg(JSTREAD,(char far *)wld_03_1add+50);
        wld_02_d09e();
        if (sameas(margv[1],wld_03_1c1a)) {
            prfmsg(REF1);
            outprf(usrnum);
            return 0;
        }
        if (sameas(margv[1],wld_03_1c1f)) {
            prfmsg(REF2);
            outprf(usrnum);
            return 0;
        }
        if (sameas(margv[1],wld_03_1c24)) {
            prfmsg(REF3);
            outprf(usrnum);
            return 0;
        }
        if (sameas(margv[1],wld_03_1c29)) {
            prfmsg(REF4);
            outprf(usrnum);
            return 0;
        }
    }
    return 1;
}
#pragma option -O
/* Show the tavern menu and handle food and drink orders. */
int far _loadds wld_02_28d9()
{
    if (sameas(margv[0],wld_03_1c2e)) {
        prfmsg(INNMENU);
        outprf(usrnum);
        return 0;
    }
    if (sameas(margv[0],wld_03_1c33) &&
        (sameas(margv[1],wld_03_1c37) ||
         sameas(margv[1],wld_03_1c3c) ||
         sameas(margv[1],wld_03_1c40))) {
        if (wld_02_445e(0,3) && sameas(margv[1],wld_03_1c37)) {
            prfmsg(INN);
            outprf(usrnum);
            prfmsg(EAT,(char far *)wld_03_1add+50);
            wld_02_d09e();
            wld_02_44dc(0,3);
            wld_02_45f1(5);
            return 0;
        }
        else if (wld_02_445e(0,6) && sameas(margv[1],wld_03_1c40)) {
            prfmsg(STEAK);
            outprf(usrnum);
            prfmsg(EAT,(char far *)wld_03_1add+50);
            wld_02_d09e();
            wld_02_44dc(0,6);
            wld_02_45f1(10);
            return 0;
        }
        else if (wld_02_445e(0,3) && sameas(margv[1],wld_03_1c3c)) {
            prfmsg(DRINK1);
            outprf(usrnum);
            prfmsg(DRINK2,(char far *)wld_03_1add+50);
            wld_02_d09e();
            wld_02_44dc(0,3);
            wld_02_45f1(2);
            return 0;
        }
        else {
            prfmsg(NOSCUM);
            outprf(usrnum);
            wld_02_d492(wld_03_1add,getmsg(SCUM));
            wld_02_d52a(wld_03_1add,wld_04_10b6,getmsg(SCUM));
            return 0;
        }
    }
    if (sameas(margv[0],wld_03_1c46) && sameas(margv[1],wld_03_1c4c)) {
        prfmsg(PINCH);
        outprf(usrnum);
        prfmsg(PINCH2,(char far *)wld_03_1add+30);
        wld_02_d09e();
        return 0;
    }
    return 1;
}
#pragma option -O
/* List the available drinks and process the player's purchase. */
int far _loadds wld_02_2bd0()
{
    if (sameas(margv[0],wld_03_1c2e)) {
        prfmsg(PUBMENU);
        outprf(usrnum);
        return 0;
    }
    if (sameas(margv[0],wld_03_1c33) &&
        (sameas(margv[1],wld_03_1c3c) ||
         sameas(margv[1],wld_03_1c52) ||
         sameas(margv[1],wld_03_1c57))) {
        if (wld_02_445e(0,3) && sameas(margv[1],wld_03_1c3c)) {
            prfmsg(PUB1);
            outprf(usrnum);
            prfmsg(PUB2,(char far *)wld_03_1add+50);
            wld_02_d09e();
            wld_02_44dc(0,3);
            return 0;
        }
        else if (wld_02_445e(0,5) && sameas(margv[1],wld_03_1c52)) {
            prfmsg(PUB3);
            outprf(usrnum);
            prfmsg(PUB4,(char far *)wld_03_1add+50);
            wld_02_d09e();
            wld_02_44dc(0,5);
            return 0;
        }
        else if (wld_02_445e(0,6) && sameas(margv[1],wld_03_1c57)) {
            prfmsg(PUB5);
            outprf(usrnum);
            prfmsg(PUB6,(char far *)wld_03_1add+50);
            wld_02_d09e();
            wld_02_44dc(0,6);
            return 0;
        }
        else {
            prfmsg(PUBSCUM);
            outprf(usrnum);
            wld_02_d492(wld_03_1add,getmsg(PUBKICK));
            wld_02_d52a(wld_03_1add,wld_04_0ae6,getmsg(PUBKICK));
            return 0;
        }
    }
    return 1;
}
#pragma option -O
/* Process deposits and withdrawals against the player's gold balance. */
int far _loadds wld_02_2e33()
{
    if (sameas(margv[0],wld_03_1c67) && sameas(margv[2],wld_03_1c6f)) {
        if ((int)atol(margv[1]) > (*(int far *)((char far *)(wld_03_1add)+(0x7e))) || (int)atol(margv[1]) < 1) {
            prfmsg(BANK1);
            outprf(usrnum);
            return 0;
        }
        prfmsg(BANK2);
        outprf(usrnum);
        (*(int far *)((char far *)(wld_03_1add)+(126))) = (*(int far *)((char far *)(wld_03_1add)+(126))) - (int)atol(margv[1]);
        (*(int far *)((char far *)(wld_03_1add)+(130))) = (*(int far *)((char far *)(wld_03_1add)+(130))) + (int)atol(margv[1]);
        return 0;
    }
    else if (sameas(margv[0],wld_03_1c67) && sameas(margv[2],wld_03_1c74)) {
        if ((int)atol(margv[1]) > (*(int far *)((char far *)(wld_03_1add)+(0x80))) || (int)atol(margv[1]) < 1) {
            prfmsg(BANK3);
            outprf(usrnum);
            return 0;
        }
        prfmsg(BANK2);
        outprf(usrnum);
        (*(int far *)((char far *)(wld_03_1add)+(128))) = (*(int far *)((char far *)(wld_03_1add)+(128))) - (int)atol(margv[1]);
        (*(int far *)((char far *)(wld_03_1add)+(132))) = (*(int far *)((char far *)(wld_03_1add)+(132))) + (int)atol(margv[1]);
        return 0;
    }
    else if (sameas(margv[0],wld_03_1c7e)) {
        prfmsg(BANK4,(*(int far *)((char far *)(wld_03_1add)+(130))),(*(int far *)((char far *)(wld_03_1add)+(132))));
        outprf(usrnum);
        return 0;
    }
    else if (sameas(margv[0],wld_03_1c86) && sameas(margv[2],wld_03_1c6f)) {
        if ((int)atol(margv[1]) > (unsigned)(*(int far *)((char far *)(wld_03_1add)+(0x82))) || (int)atol(margv[1]) < 0) {
            prfmsg(BANK5);
            outprf(usrnum);
            return 0;
        }
        prfmsg(BANK6);
        outprf(usrnum);
        (*(int far *)((char far *)(wld_03_1add)+(126))) = (*(int far *)((char far *)(wld_03_1add)+(126))) + (int)atol(margv[1]);
        (*(int far *)((char far *)(wld_03_1add)+(130))) = (*(int far *)((char far *)(wld_03_1add)+(130))) - (int)atol(margv[1]);
        return 0;
    }
    else if (sameas(margv[0],wld_03_1c86) && sameas(margv[2],wld_03_1c74)) {
        if ((int)atol(margv[1]) > (unsigned)(*(int far *)((char far *)(wld_03_1add)+(0x84))) || (int)atol(margv[1]) < 0) {
            prfmsg(BANK5);
            outprf(usrnum);
            return 0;
        }
        prfmsg(BANK6);
        outprf(usrnum);
        (*(int far *)((char far *)(wld_03_1add)+(128))) = (*(int far *)((char far *)(wld_03_1add)+(128))) + (int)atol(margv[1]);
        (*(int far *)((char far *)(wld_03_1add)+(132))) = (*(int far *)((char far *)(wld_03_1add)+(132))) - (int)atol(margv[1]);
        return 0;
    }
    return 1;
}
#pragma option -O
/* Route purchases in the spell shoppe through the shared shop handler. */
int far _loadds wld_02_3264(void)
{
    int result;
    result = wld_02_32d0(4);
    return result;
}
#pragma option -O
/* Route purchases in the general store through the shared shop handler. */
int far _loadds wld_02_327f(void)
{
    int result;
    result = wld_02_32d0(3);
    return result;
}
#pragma option -O
/* Route purchases in the armory through the shared shop handler. */
int far _loadds wld_02_329a(void)
{
    int result;
    result = wld_02_32d0(2);
    return result;
}
#pragma option -O
/* Route purchases in the weaponry through the shared shop handler. */
int far _loadds wld_02_32b5(void)
{
    int result;
    result = wld_02_32d0(1);
    return result;
}
