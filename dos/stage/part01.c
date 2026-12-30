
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
extern void far *wld_03_1ac7;
extern void far *wld_03_1acb;
extern int far usrnum;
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
    char bytes0006[30];
    int type;
    unsigned char slots[6];
    int hp[6];
    char bytes0038[2];
    char password[4];
} WLD_LOCATION;
typedef struct { char bytes[30]; } WLD_ITEM;
typedef struct {
    char s0000[0x1e];
    char s001e[20];
    char s0032[34];
    int channel, flags, sex;
    char s005a[4];
    WLD_LOCATION far *location;
    char bytes0062[14];
    int count;
    char bytes0072[24];
    WLD_ITEM far *items[12];
    long flags00ba, experience;
    char bytes00c2[9];
    char s00cb[15], s00da[15];
    char bytes00e9[14];
    int attack, defense, v00fb, v00fd, v00ff;
    char bytes0101[18];
    char s0113[20], s0127[20];
} WLD_RECORD;
typedef char wld_record_size_check[sizeof(WLD_RECORD)==0x13b ? 1 : -1];
extern WLD_RECORD far *wld_03_1ae1;
extern int far nterms;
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
extern WLD_ITEM far wld_03_14dd[];
extern char near wld_03_1bc5[], wld_03_1bce[], wld_03_1bd7[], wld_03_1bde[];
extern char near wld_03_1be5[], wld_03_1bed[], wld_03_1bf5[], wld_03_1c01[];
extern char far * far margv[];
void far clrprf();
void far wld_02_4581(int,int);
int far wld_02_4411(int,int);
extern char far wld_04_0592[];
extern char near wld_03_1c0d[], wld_03_1c15[], wld_03_1c1a[];
extern char near wld_03_1c1f[], wld_03_1c24[], wld_03_1c29[];
void far wld_02_d09e();
extern char near wld_03_1c2e[];
extern char near wld_03_1c33[];
extern char near wld_03_1c37[];
extern char near wld_03_1c3c[];
extern char near wld_03_1c40[];
extern char near wld_03_1c46[];
extern char near wld_03_1c4c[];
extern char near wld_03_1c52[];
extern char near wld_03_1c57[];
extern char near wld_03_1c67[];
extern char near wld_03_1c6f[];
extern char near wld_03_1c74[];
extern char near wld_03_1c7e[];
extern char near wld_03_1c86[];
int far wld_02_445e(int,int);
void far wld_02_44dc(int,int);
void far wld_02_45f1(int);
extern char far wld_04_10b6[];
extern char far wld_04_0ae6[];
long far atol(char far *);
typedef struct {
    char far *name;
    char bytes0004[4];
    int level;
    char bytes000a[6];
    char far *weapon;
    int attack, armor;
    char bytes0018[2];
    int gold, silver;
    char bytes001e[2];
    int id;
} WLD_MONSTER;
extern char near wld_03_1bbb[];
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
extern char near wld_03_1b04[];
extern char near wld_03_1b09[];
extern char near wld_03_1b21[];
extern char near wld_03_1b26[];
extern char near wld_03_1b2d[];
extern char near wld_03_1b35[];
extern char near wld_03_1b3b[];
extern char near wld_03_1b43[];
extern char near wld_03_1b49[];
extern char near wld_03_1b4b[];
extern char near wld_03_1b4f[];
extern char near wld_03_1b51[];
extern char near wld_03_1b57[];
extern char near wld_03_1b59[];
extern char near wld_03_1b5f[];
extern char near wld_03_1b61[];
extern char near wld_03_1b6a[];
extern char near wld_03_1b73[];
extern char near wld_03_1b82[];
extern char near wld_03_1b8c[];
extern char near wld_03_1b96[];
extern char near wld_03_1b98[];
extern char near wld_03_1ba1[];
extern char near wld_03_1b2b[];
extern char near wld_03_1b5d[];
typedef struct { char bytes0000[8]; int state; } WLD_USER;
extern WLD_USER far * far usrptr;
extern int far margc;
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
int far _loadds wld_02_00bf()
{
    register int state;
    int roll;
    setmbk(wld_03_1ac7);
    setbtv(wld_03_1acb);
    wld_03_1add = wld_03_1ae1 + usrnum;
    if (sameas(margv[0],wld_03_1b04) || sameas(margv[0],wld_03_1b09)) {
        if (usrptr->state == 6 || usrptr->state == 7 || usrptr->state == 7 || usrptr->state == 8) {
            prfmsg(0x5be);
            outprf(usrnum);
        } else if ((*(int far *)((char far *)(wld_03_1add)+(0x56)))&2) {
            wld_02_d492(wld_03_1add,getmsg(0x4c8));
            prfmsg(0x4c0);
            prfmsg(0x33);
            prfmsg(0x36);
            prfmsg(0x34);
            (*(int far *)((char far *)(wld_03_1add)+(0x56))) &= ~2;
            btupmt(usrnum,0);
            return 0;
        }
    }
    switch (usrptr->state) {
    case 0:
        if ((*(int far *)((char far *)(wld_03_1add)+(0x56)))&4) {
            prfmsg(0x35);
            prfmsg(0x33);
            prfmsg(0x36);
            prfmsg(0x34);
            prfmsg(0x4bf,wld_03_1add->s001e);
            outprf(usrnum);
            strcpy(wld_03_1add->s0113,wld_03_1b0b);
            (*(int far *)((char far *)(wld_03_1add)+(0xf9))) = 0;
            (*(int far *)((char far *)(wld_03_1add)+(0xf7))) = 0;
            strcpy(wld_03_1add->s0127,wld_03_1b11);
            if (sameas(wld_03_1add->s00cb,wld_03_1b19))
                (*(int far *)((char far *)(wld_03_1add)+(0x88))) = 0;
            wld_02_da68();
            (*(int far *)((char far *)(wld_03_1add)+(0x56))) |= 2;
            (*(int far *)((char far *)(wld_03_1add)+(0x54))) = usrnum;
            if ((*(int far *)((char far *)(wld_03_1add)+(0x56)))&8)
                wld_02_d52a(wld_03_1add,wld_03_1add->location,getmsg(0x4c3));
            else
                wld_02_d52a(wld_03_1add,wld_03_1add->location,getmsg(0x4c4));
            usrptr->state = 5;
        } else if (obtbtv(wld_03_1add,usaptr,0,5)) {
            wld_02_18f2();
            (*(int far *)((char far *)(wld_03_1add)+(0x56))) &= ~2;
            prfmsg(0x4c1);
            wld_02_d21b();
            prfmsg(0x35);
            prfmsg(0x33);
            prfmsg(0x36);
            prfmsg(0x34);
            prfmsg(0x4bf,wld_03_1add->s001e);
            (*(int far *)((char far *)(wld_03_1add)+(0xf7))) = 0;
            strcpy(wld_03_1add->s0113,wld_03_1b0b);
            (*(int far *)((char far *)(wld_03_1add)+(0xf9))) = 0;
            strcpy(wld_03_1add->s0127,wld_03_1b11);
            if (sameas(wld_03_1add->s00cb,wld_03_1b19))
                (*(int far *)((char far *)(wld_03_1add)+(0x88))) = 0;
            wld_02_da68();
            (*(int far *)((char far *)(wld_03_1add)+(0x54))) = usrnum;
            (*(int far *)((char far *)(wld_03_1add)+(0x56))) |= 2;
            if ((*(int far *)((char far *)(wld_03_1add)+(0x56)))&8)
                wld_02_d52a(wld_03_1add,wld_03_1add->location,getmsg(0x4c5));
            else
                wld_02_d52a(wld_03_1add,wld_03_1add->location,getmsg(0x4c6));
            usrptr->state = 5;
        } else {
            prfmsg(0x15);
            outprf(usrnum);
            wld_03_1add->location = wld_04_0000;
            wld_02_1483(usrnum);
            wld_02_1876();
            insbtv(wld_03_1add);
            wld_02_18f2();
            usrptr->state = 1;
        }
        btupmt(usrnum,0x3e);
        break;
    case 1:
        prfmsg(0x16);
        outprf(usrnum);
        usrptr->state = 2;
        break;
    case 2:
        prfmsg(0x17);
        outprf(usrnum);
        usrptr->state = 6;
        break;
    case 3:
        prfmsg(0x4c2);
        wld_02_d21b();
        (*(int far *)((char far *)(wld_03_1add)+(0x56))) |= 2;
        wld_02_d52a(wld_03_1add,wld_04_0592,getmsg(0x4c7));
        usrptr->state = 5;
        break;
    case 4:
        prfmsg(0x17);
        outprf(usrnum);
        usrptr->state = 5;
        break;
    case 5:
        if (wld_02_4411(100,1) == 40) {
            (*(long far *)((char far *)(wld_03_1add)+(0xbe))) = (*(long far *)((char far *)(wld_03_1add)+(0xbe))) + 20;
            if (wld_03_1add->location->type == 3) {
                roll = wld_02_4411(5,1);
                switch (roll) {
                case 1:
                    prfmsg(0x649);
                    outprf(usrnum);
                    usrptr->state = 12;
                    break;
                case 2:
                    prfmsg(0x64a);
                    outprf(usrnum);
                    usrptr->state = 11;
                    break;
                case 3:
                    prfmsg(0x64c);
                    outprf(usrnum);
                    (*(int far *)((char far *)(wld_03_1add)+(0x7e))) = 0;
                    (*(int far *)((char far *)(wld_03_1add)+(0x80))) = 0;
                    usrptr->state = 11;
                    break;
                case 4:
                    prfmsg(0x64e);
                    outprf(usrnum);
                    usrptr->state = 11;
                    break;
                case 5:
                    prfmsg(0x64f);
                    outprf(usrnum);
                    usrptr->state = 11;
                    break;
                }
            } else if (wld_03_1add->location->type == 2 || wld_03_1add->location->type == 21) {
                roll = wld_02_4411(2,1);
                switch (roll) {
                case 1:
                    prfmsg(0x64b);
                    usrptr->state = 11;
                    break;
                case 2:
                    prfmsg(0x650);
                    prfmsg(0x651);
                    usrptr->state = 13;
                    break;
                }
                outprf(usrnum);
            } else {
                prfmsg(0x64d);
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
        prfmsg(0x56b);
        outprf(usrnum);
        usrptr->state = 7;
        break;
    case 7:
        if (strlen(margv[0]) < 3 || strlen(margv[0]) > 19 || margc > 1) {
            usrptr->state = 7;
            prfmsg(0x431);
            prfmsg(0x56b);
            outprf(usrnum);
        } else {
            zonkhl(margv[0]);
            strcpy(wld_03_1add->s001e,margv[0]);
            strcpy(wld_03_1add->s0032,wld_03_1add->s001e);
            prfmsg(0x56d);
            outprf(usrnum);
            usrptr->state = 8;
        }
        break;
    case 8:
        state = 8;
        if (sameas(margv[0],wld_03_1b49)) {
            strcpy((char far *)wld_03_1add+0xc2,wld_03_1b4b);
            (*(int far *)((char far *)(wld_03_1add)+(0x72))) = 9;
            (*(int far *)((char far *)(wld_03_1add)+(0x78))) = 9;
            (*(int far *)((char far *)(wld_03_1add)+(0x74))) = 10;
            (*(int far *)((char far *)(wld_03_1add)+(0x76))) = 9;
            (*(int far *)((char far *)(wld_03_1add)+(0x7a))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(0x7c))) = 7;
            state = 9;
        }
        if (sameas(margv[0],wld_03_1b4f)) {
            strcpy((char far *)wld_03_1add+0xc2,wld_03_1b51);
            (*(int far *)((char far *)(wld_03_1add)+(0x72))) = 11;
            (*(int far *)((char far *)(wld_03_1add)+(0x78))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(0x74))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(0x76))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(0x7a))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(0x7c))) = 10;
            state = 9;
        }
        if (sameas(margv[0],wld_03_1b57)) {
            strcpy((char far *)wld_03_1add+0xc2,wld_03_1b59);
            (*(int far *)((char far *)(wld_03_1add)+(0x72))) = 9;
            (*(int far *)((char far *)(wld_03_1add)+(0x78))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(0x74))) = 10;
            (*(int far *)((char far *)(wld_03_1add)+(0x76))) = 10;
            (*(int far *)((char far *)(wld_03_1add)+(0x7a))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(0x7c))) = 7;
            state = 9;
        }
        if (sameas(margv[0],wld_03_1b5f)) {
            strcpy((char far *)wld_03_1add+0xc2,wld_03_1b61);
            (*(int far *)((char far *)(wld_03_1add)+(0x72))) = 10;
            (*(int far *)((char far *)(wld_03_1add)+(0x78))) = 11;
            (*(int far *)((char far *)(wld_03_1add)+(0x74))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(0x76))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(0x7a))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(0x7c))) = 7;
            state = 9;
        }
        if (state == 8) {
            prfmsg(0x56e);
            prfmsg(0x56d);
            outprf(usrnum);
        }
        if (state != 8) {
            prfmsg(0x56c);
            outprf(usrnum);
        }
        usrptr->state = state;
        break;
    case 9:
        state = 9;
        if (sameas(margv[0],wld_03_1b49)) {
            strcpy((char far *)wld_03_1add+0xe8,wld_03_1b6a);
            state = 3;
        }
        if (sameas(margv[0],wld_03_1b4f)) {
            strcpy((char far *)wld_03_1add+0xe8,wld_03_1b73);
            state = 3;
        }
        if (sameas(margv[0],wld_03_1b57)) {
            strcpy((char far *)wld_03_1add+0xe8,wld_03_1b82);
            state = 3;
        }
        if (sameas(margv[0],wld_03_1b5f)) {
            strcpy((char far *)wld_03_1add+0xe8,wld_03_1b8c);
            state = 3;
        }
        if (sameas(margv[0],wld_03_1b96)) {
            strcpy((char far *)wld_03_1add+0xe8,wld_03_1b98);
            state = 3;
        }
        if (state == 9) {
            prfmsg(0x56e);
            prfmsg(0x56c);
            outprf(usrnum);
        }
        if (state == 3) {
            prfmsg(0x56f);
            outprf(usrnum);
        }
        usrptr->state = state;
        break;
    case 10:
        if (sameto(margv[0],wld_03_1add->location->password) && strlen(margv[0]) == 4 &&
            !sameto(wld_03_1ba1,wld_03_1add->location->password)) {
            prfmsg(0x56a);
            outprf(usrnum);
            wld_02_d492(wld_03_1add,getmsg(0x54b));
            wld_02_d52a(wld_03_1add,wld_04_0000+(*(int far *)((char far *)(wld_03_1add)+(0x10f))),getmsg(0x54c));
            usrptr->state = 5;
        } else {
            prfmsg(0x445);
            outprf(usrnum);
            usrptr->state = 5;
        }
        break;
    case 11:
        prfmsg(0x32);
        if ((*(int far *)((char far *)(wld_03_1add)+(0x56)))&1)
            prfmsg(0x549,wld_03_1add->location->name);
        else
            prfmsg(wld_03_1add->location->message);
        prfmsg(0x34);
        wld_02_d81c();
        wld_02_d8e1(wld_03_1add);
        wld_02_dd82(wld_03_1add);
        wld_02_dc91(wld_03_1add);
        outprf(usrnum);
        usrptr->state = 5;
        break;
    case 12:
        usrptr->state = 5;
        wld_02_d492(wld_03_1add,getmsg(0x559));
        roll = wld_02_4411(2,1);
        if (roll == 1)
            wld_02_d52a(wld_03_1add,wld_04_5866,getmsg(0x55a));
        else
            wld_02_d52a(wld_03_1add,wld_04_3776,getmsg(0x55a));
        break;
    case 13:
        state = 13;
        if (sameas(margv[0],wld_03_1b2b) && wld_02_445e(1,0)) {
            prfmsg(0x654);
            outprf(usrnum);
            (*(int far *)((char far *)(wld_03_1add)+(0x7e)))--;
            if ((*(int far *)((char far *)(wld_03_1add)+(0x86)))<0)
                (*(int far *)((char far *)(wld_03_1add)+(0x86)))--;
            state = 11;
        } else if (sameas(margv[0],wld_03_1b2b) && !wld_02_445e(1,0)) {
            prfmsg(0x655);
            prfmsg(0x652);
            outprf(usrnum);
            (*(int far *)((char far *)(wld_03_1add)+(0x7e)))++;
            state = 11;
        } else if (sameas(margv[0],wld_03_1b5d) && (*(int far *)((char far *)(wld_03_1add)+(0x7e)))>20) {
            prfmsg(0x653);
            outprf(usrnum);
            state = 11;
        } else if (sameas(margv[0],wld_03_1b5d) && (*(int far *)((char far *)(wld_03_1add)+(0x7e)))<20) {
            prfmsg(0x652);
            outprf(usrnum);
            (*(int far *)((char far *)(wld_03_1add)+(0x7e)))++;
            state = 11;
        } else {
            prfmsg(0x651);
            outprf(usrnum);
        }
        usrptr->state = state;
        break;
    case 14:
        wld_02_d492(wld_03_1add,getmsg(0x55f));
        wld_02_d52a(wld_03_1add,wld_04_aa04,getmsg(0x560));
        usrptr->state = 5;
        break;
    case 15:
        wld_02_1648(usrnum);
        prfmsg(0x56b);
        outprf(usrnum);
        usrptr->state = 16;
        break;
    case 16:
        if (strlen(margv[0]) < 3 || strlen(margv[0]) > 19 || margc > 1) {
            usrptr->state = 16;
            prfmsg(0x431);
            prfmsg(0x56b);
            outprf(usrnum);
        } else {
            zonkhl(margv[0]);
            strcpy(wld_03_1add->s001e,margv[0]);
            strcpy(wld_03_1add->s0032,wld_03_1add->s001e);
            prfmsg(0x56d);
            outprf(usrnum);
            usrptr->state = 17;
        }
        break;
    case 17:
        state = 17;
        if (sameas(margv[0],wld_03_1b49)) {
            strcpy((char far *)wld_03_1add+0xc2,wld_03_1b4b);
            (*(int far *)((char far *)(wld_03_1add)+(0x72))) = 9;
            (*(int far *)((char far *)(wld_03_1add)+(0x78))) = 9;
            (*(int far *)((char far *)(wld_03_1add)+(0x74))) = 10;
            (*(int far *)((char far *)(wld_03_1add)+(0x76))) = 9;
            (*(int far *)((char far *)(wld_03_1add)+(0x7a))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(0x7c))) = 7;
            state = 18;
        }
        if (sameas(margv[0],wld_03_1b4f)) {
            strcpy((char far *)wld_03_1add+0xc2,wld_03_1b51);
            (*(int far *)((char far *)(wld_03_1add)+(0x72))) = 11;
            (*(int far *)((char far *)(wld_03_1add)+(0x78))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(0x74))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(0x76))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(0x7a))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(0x7c))) = 10;
            state = 18;
        }
        if (sameas(margv[0],wld_03_1b57)) {
            strcpy((char far *)wld_03_1add+0xc2,wld_03_1b59);
            (*(int far *)((char far *)(wld_03_1add)+(0x72))) = 9;
            (*(int far *)((char far *)(wld_03_1add)+(0x78))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(0x74))) = 10;
            (*(int far *)((char far *)(wld_03_1add)+(0x76))) = 10;
            (*(int far *)((char far *)(wld_03_1add)+(0x7a))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(0x7c))) = 7;
            state = 18;
        }
        if (sameas(margv[0],wld_03_1b5f)) {
            strcpy((char far *)wld_03_1add+0xc2,wld_03_1b61);
            (*(int far *)((char far *)(wld_03_1add)+(0x72))) = 10;
            (*(int far *)((char far *)(wld_03_1add)+(0x78))) = 11;
            (*(int far *)((char far *)(wld_03_1add)+(0x74))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(0x76))) = 8;
            (*(int far *)((char far *)(wld_03_1add)+(0x7a))) = 7;
            (*(int far *)((char far *)(wld_03_1add)+(0x7c))) = 7;
            state = 18;
        }
        if (state == 17) {
            prfmsg(0x56e);
            prfmsg(0x56d);
            outprf(usrnum);
        }
        if (state != 17) {
            prfmsg(0x56c);
            outprf(usrnum);
        }
        usrptr->state = state;
        break;
    case 18:
        state = 18;
        if (sameas(margv[0],wld_03_1b49)) {
            strcpy((char far *)wld_03_1add+0xe8,wld_03_1b6a);
            state = 3;
        }
        if (sameas(margv[0],wld_03_1b4f)) {
            strcpy((char far *)wld_03_1add+0xe8,wld_03_1b73);
            state = 3;
        }
        if (sameas(margv[0],wld_03_1b57)) {
            strcpy((char far *)wld_03_1add+0xe8,wld_03_1b82);
            state = 3;
        }
        if (sameas(margv[0],wld_03_1b5f)) {
            strcpy((char far *)wld_03_1add+0xe8,wld_03_1b8c);
            state = 3;
        }
        if (sameas(margv[0],wld_03_1b96)) {
            strcpy((char far *)wld_03_1add+0xe8,wld_03_1b98);
            state = 3;
        }
        if (state == 18) {
            prfmsg(0x56e);
            prfmsg(0x56c);
            outprf(usrnum);
        }
        if (state == 3) {
            prfmsg(0x56f);
            outprf(usrnum);
            wld_02_d492(wld_03_1add,getmsg(0x559));
        }
        usrptr->state = state;
        break;
    }
    return 1;
}
#pragma option -O
int far _loadds wld_02_1483(int user)
{
    WLD_RECORD far *record;
    char far *account;
    register int number = user;
    record = wld_03_1ae1 + number;
    account = uacoff(number);
    setmem(record, sizeof(WLD_RECORD), 0);
    strcpy((char far *)record, account);
    (*(int far *)((char far *)(record)+(0x58))) = account[0xd5] == 'M' ? 7 : 8;
    strcpy((char far *)record+0x5a, account[0xd5] == 'M' ? wld_03_1ba6 : wld_03_1baa);
    (*(int far *)((char far *)(record)+(0x62))) = (*(int far *)((char far *)(record)+(0x64))) = 125;
    (*(long far *)((char far *)(record)+(0xba))) = 0x2018L;
    (*(int far *)((char far *)(record)+(0x56))) = 4 + (sameas(account,wld_03_1bae) ? 8 : 0);
    (*(int far *)((char far *)(record)+(0x54))) = number;
    strcpy((char far *)record+0xcb, wld_03_1b19);
    (*(long far *)((char far *)(record)+(0xbe))) = 0L;
    (*(int far *)((char far *)(record)+(0x7e))) = 25;
    (*(int far *)((char far *)(record)+(0x80))) = 15;
    (*(int far *)((char far *)(record)+(0x82))) = 0;
    (*(int far *)((char far *)(record)+(0x84))) = 0;
    (*(int far *)((char far *)(record)+(0x88))) = 0;
    strcpy((char far *)record+0xda, wld_03_1bb4);
    (*(int far *)((char far *)(record)+(0x86))) = 50;
    (*(int far *)((char far *)(record)+(0xf7))) = 0;
    (*(int far *)((char far *)(record)+(0xf9))) = 0;
    (*(int far *)((char far *)(record)+(0xfb))) = 20;
    (*(int far *)((char far *)(record)+(0xfd))) = 0;
    (*(int far *)((char far *)(record)+(0xff))) = 0;
    strcpy((char far *)record+0x113,wld_03_1b0b);
    strcpy((char far *)record+0x127,wld_03_1b11);
    return 0;
}
#pragma option -Oe
int far _loadds wld_02_1648(register int user)
{
    WLD_RECORD far *record;
    char far *account;
    record = wld_03_1ae1 + user;
    account = uacoff(user);
    strcpy((char far *)record, account);
    (*(int far *)((char far *)(record)+(0x62))) = (*(int far *)((char far *)(record)+(0x64))) = 125;
    (*(long far *)((char far *)(record)+(0xba))) = 0x2018L;
    (*(int far *)((char far *)(record)+(0x56))) = 4 + (sameas(account,wld_03_1bae) ? 8 : 0);
    strcpy((char far *)record+0xcb, wld_03_1b19);
    (*(long far *)((char far *)(record)+(0xbe))) = 0L;
    (*(int far *)((char far *)(record)+(0x7e))) = 25;
    (*(int far *)((char far *)(record)+(0x80))) = 15;
    (*(int far *)((char far *)(record)+(0x82))) = 0;
    (*(int far *)((char far *)(record)+(0x84))) = 0;
    (*(int far *)((char far *)(record)+(0x88))) = 0;
    strcpy((char far *)record+0xda, wld_03_1bb4);
    (*(int far *)((char far *)(record)+(0x86))) = 50;
    (*(int far *)((char far *)(record)+(0xf7))) = 0;
    (*(int far *)((char far *)(record)+(0xf9))) = 0;
    (*(int far *)((char far *)(record)+(0xfb))) = 20;
    (*(int far *)((char far *)(record)+(0xfd))) = 0;
    (*(int far *)((char far *)(record)+(0xff))) = 0;
    strcpy((char far *)record+0x113,wld_03_1b0b);
    strcpy((char far *)record+0x127,wld_03_1b11);
    return 0;
}
#pragma option -O
void far _loadds wld_02_17b0()
{
    wld_03_1add = wld_03_1ae1 + usrnum;
    if ((*(int far *)((char far *)(wld_03_1add)+(0x56))) & 4) {
        setmbk(wld_03_1ac7);
        setbtv(wld_03_1acb);
        if ((*(int far *)((char far *)(wld_03_1add)+(0x56))) & 2)
            wld_02_d492(wld_03_1add,getmsg(0x4c9));
        wld_02_1876();
        getbtv((void far *)0,usaptr,0,5);
        updbtv(wld_03_1add);
        setmem(wld_03_1add,sizeof(WLD_RECORD),0);
    }
}
#pragma option -O
int far _loadds wld_02_1876()
{
    int i;
    ((wld_03_1add)->location) = (WLD_LOCATION far *)(((long)(unsigned)((wld_03_1add)->location) - (unsigned)wld_04_0000) / 62);
    for (i=0; i<(*(int far *)((char far *)(wld_03_1add)+(0x70))); i++)
        ((wld_03_1add)->items[i]) = (WLD_ITEM far *)(((long)(unsigned)((wld_03_1add)->items[i]) - (unsigned)wld_03_14dd) / 30);
    return 0;
}
#pragma option -O
int far _loadds wld_02_18f2()
{
    int i;
    ((wld_03_1add)->location) = wld_04_0000 + (int)((wld_03_1add)->location);
    for (i=0; i<(*(int far *)((char far *)(wld_03_1add)+(0x70))); i++)
        ((wld_03_1add)->items[i]) = wld_03_14dd + (int)((wld_03_1add)->items[i]);
    return 0;
}
#pragma option -O
void far _loadds wld_02_1954(void far *key)
{
    setbtv(wld_03_1acb);
    if (obtbtv((void far *)0, key, 0, 5))
        delbtv();
}
#pragma option -O
void far _loadds wld_02_198f()
{
    clsmsg(wld_03_1ac7);
    clsbtv(wld_03_1acb);
}
#pragma option -O
int far _loadds wld_02_19b7()
{
    setmbk(wld_03_1ac7);
    prfmsg(0x661);
    outprf(usrnum);
    return 0;
}
#pragma option -Og -Ob
int far _loadds wld_02_19ea()
{
    int slot;
    WLD_MONSTER far *monster;
    void far *item;
    int i;
    register int enabled;
    register int damage;
    enabled = 1;
    if ((*(int far *)((char far *)(wld_03_1add)+(0x68)))>0) {
        if ((item = wld_02_e01f(wld_03_1add,wld_03_1bbb)) != (void far *)0)
            wld_02_e231(wld_03_1add,item);
        else {
            prfmsg(0x3d2);
            outprf(usrnum);
            enabled = 0;
        }
    } else if (wld_03_1add->location->type == 1 ||
               wld_03_1add->location->type == 2 ||
               wld_03_1add->location->type == 21) {
        prfmsg(0x59d);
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
            damage = wld_02_4411(5,1) + (*(int far *)((char far *)(wld_03_1add)+(0xf7))) + (*(int far *)((char far *)(wld_03_1add)+(0x72)))/2 - monster->armor + wld_02_4411((*(int far *)((char far *)(wld_03_1add)+(0x88))),1);
            if (damage > 0) {
                (*(long far *)((char far *)(wld_03_1add)+(0xbe))) = (*(long far *)((char far *)(wld_03_1add)+(0xbe))) + damage/2;
                prfmsg(0x5df,monster->name,damage);
            } else
                prfmsg(0x592,monster->name);
            outprf(usrnum);
            prfmsg(0x5e3,wld_03_1add->s0032,monster->name);
            wld_02_d09e();
            if (wld_03_1add->location->hp[slot] - damage <= 0) {
                prfmsg(0x5e0,monster->name);
                wld_02_4630(monster->gold,monster->silver);
                prfmsg(0x5e1,wld_03_1add->s001e,monster->name);
                wld_02_d09e();
                wld_02_e167(wld_03_1add->location,monster->name);
            } else {
                wld_03_1add->location->hp[slot] = wld_03_1add->location->hp[slot] - damage;
                damage = wld_02_4411(5,1) + monster->attack + monster->level/2 - (*(int far *)((char far *)(wld_03_1add)+(0xf9)));
                if (damage > 0) {
                    prfmsg(0x5e2,monster->name,monster->weapon,damage);
                    outprf(usrnum);
                    do { wld_02_2710(damage); } while (0);
                    return 0;
                }
                prfmsg(0x594,monster->name);
                outprf(usrnum);
                return 0;
            }
        } else {
            if ((wld_03_1ad9 = wld_02_e398(margv[1])) != (void far *)0) {
                if (!((*(long far *)((char far *)(wld_03_1ad9)+(0xba))) & 0x80L)) {
                    damage = wld_02_4411(5,2) + (*(int far *)((char far *)(wld_03_1add)+(0xf7))) + (*(int far *)((char far *)(wld_03_1add)+(0x72)))/2 - (*(int far *)((char far *)(wld_03_1add)+(0xf9)));
                    if (damage > 0) {
                        (*(long far *)((char far *)(wld_03_1add)+(0xbe))) = (*(long far *)((char far *)(wld_03_1add)+(0xbe))) + damage/2;
                        wld_02_25f1(damage);
                        prfmsg(0x58f,wld_03_1ad9->s0032,wld_03_1add->s0113,damage);
                        outprf(usrnum);
                        prfmsg(0x590,wld_03_1add->s0032,wld_03_1add->s005a,wld_03_1add->s0113,damage);
                    } else {
                        prfmsg(0x593,wld_03_1ad9->s0032);
                        outprf(usrnum);
                        prfmsg(0x595,wld_03_1add->s0032);
                    }
                    outprf((*(int far *)((char far *)(wld_03_1ad9)+(0x54))));
                    prfmsg(0x591,wld_03_1add->s0032,wld_03_1ad9->s0032,wld_03_1add->s005a,wld_03_1add->s0113);
                } else {
                    prfmsg(0x596,wld_03_1ad9->s001e,wld_03_1add->s0113,wld_03_1ad9->s001e);
                    outprf(usrnum);
                    prfmsg(0x597,wld_03_1add->s0032,wld_03_1add->s005a,wld_03_1add->s0113);
                    outprf((*(int far *)((char far *)(wld_03_1ad9)+(0x54))));
                    prfmsg(0x598,wld_03_1add->s0032,wld_03_1ad9->s0032,wld_03_1add->s005a,wld_03_1add->s0113,wld_03_1ad9->s0032);
                }
                wld_02_d16a(wld_03_1ad9);
            } else {
                prfmsg(0x599,wld_02_e7ae(margv[1]));
                outprf(usrnum);
                prfmsg(0x59a,wld_03_1add->s0032,wld_03_1add->s005a,wld_03_1add->s0113);
                wld_02_d09e();
            }
        }
    }
    return 0;
}
#pragma option -O
int far _loadds wld_02_1fb7()
{
    if (sameas((char far *)wld_03_1add+0xda,wld_03_1bb4)) {
        if (sameas(margv[1],wld_03_1bc5))
            strcpy((char far *)wld_03_1add+0xda,wld_03_1bce);
        else if (sameas(margv[1],wld_03_1bd7))
            strcpy((char far *)wld_03_1add+0xda,wld_03_1bde);
        else if (sameas(margv[1],wld_03_1be5))
            strcpy((char far *)wld_03_1add+0xda,wld_03_1bed);
        else if (sameas(margv[1],wld_03_1bf5))
            strcpy((char far *)wld_03_1add+0xda,wld_03_1c01);
        else {
            prfmsg(0x570);
            outprf(usrnum);
            return 0;
        }
        prfmsg(0x571,(char far *)wld_03_1add+0xda);
    }
    else
        prfmsg(0x572);
    outprf(usrnum);
    return 0;
}
#pragma option -Og -Ob
void far _loadds wld_02_20bd(int input, char far *weapon)
{
    int slot;
    WLD_MONSTER far *monster;
    void far *item;
    int i;
    register int enabled;
    register int damage;
    damage = input;
    enabled = 1;
    if ((*(int far *)((char far *)(wld_03_1add)+(0x68)))>0) {
        if ((item = wld_02_e01f(wld_03_1add,wld_03_1bbb)) != (void far *)0)
            wld_02_e231(wld_03_1add,item);
        else {
            prfmsg(0x3d2);
            outprf(usrnum);
            enabled = 0;
        }
    } else if (wld_03_1add->location->type == 1 ||
               wld_03_1add->location->type == 2 ||
               wld_03_1add->location->type == 21) {
        prfmsg(0x59d);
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
            damage = damage + wld_02_4411((*(int far *)((char far *)(wld_03_1add)+(0x88))),1) - monster->armor;
            if (damage > 0) {
                (*(long far *)((char far *)(wld_03_1add)+(0xbe))) = (*(long far *)((char far *)(wld_03_1add)+(0xbe))) + damage/2;
                prfmsg(0x5df,monster->name,damage);
            } else
                prfmsg(0x592,monster->name);
            outprf(usrnum);
            prfmsg(0x5e3,wld_03_1add->s0032,monster->name);
            wld_02_d09e();
            if (wld_03_1add->location->hp[slot] - damage <= 0) {
                prfmsg(0x5e0,monster->name);
                wld_02_4630(monster->gold,monster->silver);
                prfmsg(0x5e1,wld_03_1add->s001e,monster->name);
                wld_02_d09e();
                wld_02_e167(wld_03_1add->location,monster->name);
            } else {
                wld_03_1add->location->hp[slot] = wld_03_1add->location->hp[slot] - damage;
                damage = wld_02_4411(5,1) + monster->attack + monster->level/2 - (*(int far *)((char far *)(wld_03_1add)+(0xf9)));
                if (damage > 0) {
                    prfmsg(0x5e2,monster->name,monster->weapon,damage);
                    outprf(usrnum);
                    wld_02_2710(damage);
                } else {
                    prfmsg(0x594,monster->name);
                    outprf(usrnum);
                }
            }
        } else {
            if ((wld_03_1ad9 = wld_02_e398(margv[1])) != (void far *)0) {
                if (!((*(long far *)((char far *)(wld_03_1ad9)+(0xba))) & 0x80L)) {
                    damage = damage - (*(int far *)((char far *)(wld_03_1add)+(0xf9)));
                    if (damage > 0) {
                        (*(long far *)((char far *)(wld_03_1add)+(0xbe))) = (*(long far *)((char far *)(wld_03_1add)+(0xbe))) + damage/2;
                        wld_02_25f1(damage);
                        prfmsg(0x58f,wld_03_1ad9->s0032,weapon,damage);
                        outprf(usrnum);
                        prfmsg(0x590,wld_03_1add->s0032,wld_03_1add->s005a,weapon,damage);
                        outprf((*(int far *)((char far *)(wld_03_1ad9)+(0x54))));
                    } else {
                        prfmsg(0x593,wld_03_1ad9->s0032);
                        outprf(usrnum);
                        prfmsg(0x595,wld_03_1add->s0032);
                        outprf((*(int far *)((char far *)(wld_03_1ad9)+(0x54))));
                        clrprf();
                    }
                    prfmsg(0x591,wld_03_1add->s0032,wld_03_1ad9->s0032,wld_03_1add->s005a,weapon);
                } else {
                    prfmsg(0x596,wld_03_1ad9->s001e,weapon,wld_03_1ad9->s001e);
                    outprf(usrnum);
                    prfmsg(0x597,wld_03_1add->s0032,wld_03_1add->s005a,weapon);
                    outprf((*(int far *)((char far *)(wld_03_1ad9)+(0x54))));
                    clrprf();
                    prfmsg(0x598,wld_03_1add->s0032,wld_03_1ad9->s0032,wld_03_1add->s005a,weapon,wld_03_1ad9->s0032);
                }
                wld_02_d16a(wld_03_1ad9);
            } else {
                prfmsg(0x599,wld_02_e7ae(margv[1]));
                outprf(usrnum);
            }
        }
    }
}
#pragma option -O
void far _loadds wld_02_25f1(int damage)
{
    if (((*(int far *)((char far *)(wld_03_1ad9)+(0x62))) -= damage) <= 0) {
        prfmsg(0x59b);
        outprf((*(int far *)((char far *)(wld_03_1ad9)+(0x54))));
        clrprf();
        prfmsg(0x59f,(*(int far *)((char far *)(wld_03_1ad9)+(0x7e))),(*(int far *)((char far *)(wld_03_1ad9)+(0x80))),(char far *)wld_03_1ad9+0x1e);
        outprf(usrnum);
        if ((*(int far *)((char far *)(wld_03_1add)+(0x86))) < 80)
            (*(int far *)((char far *)(wld_03_1add)+(0x86)))++;
        wld_02_4581((*(int far *)((char far *)(wld_03_1ad9)+(0x7e))),(*(int far *)((char far *)(wld_03_1ad9)+(0x80))));
        (*(int far *)((char far *)(wld_03_1ad9)+(0x64))) = (*(int far *)((char far *)(wld_03_1ad9)+(0x64))) - wld_02_4411(5,1);
        (*(int far *)((char far *)(wld_03_1ad9)+(0x62))) = (*(int far *)((char far *)(wld_03_1ad9)+(0x64)))/2;
        (*(int far *)((char far *)(wld_03_1ad9)+(0x7e))) = (*(int far *)((char far *)(wld_03_1ad9)+(0x80))) = 0;
        wld_02_d492(wld_03_1ad9,getmsg(0x648));
        wld_02_d52a(wld_03_1ad9,wld_04_0592,getmsg(0x647));
    }
}
#pragma option -O
void far _loadds wld_02_2710(int damage)
{
    if (((*(int far *)((char far *)(wld_03_1add)+(0x62))) -= damage) <= 0) {
        prfmsg(0x59b);
        outprf(usrnum);
        (*(int far *)((char far *)(wld_03_1add)+(0x7e))) = (*(int far *)((char far *)(wld_03_1add)+(0x80))) = 0;
        (*(int far *)((char far *)(wld_03_1add)+(0x64))) = (*(int far *)((char far *)(wld_03_1add)+(0x64))) - wld_02_4411(5,1);
        (*(int far *)((char far *)(wld_03_1add)+(0x62))) = (*(int far *)((char far *)(wld_03_1add)+(0x64)))/2;
        wld_02_d492(wld_03_1add,getmsg(0x648));
        wld_02_d52a(wld_03_1add,wld_04_0592,getmsg(0x647));
    }
}
#pragma option -O
int far _loadds wld_02_27c7()
{
    if (sameas(margv[0],wld_03_1c0d)) {
        prfmsg(0x38);
        outprf(usrnum);
        return 0;
    }
    if (sameas(margv[0],wld_03_1c15)) {
        prfmsg(0x37,(char far *)wld_03_1add+0x32);
        wld_02_d09e();
        if (sameas(margv[1],wld_03_1c1a)) {
            prfmsg(0x39);
            outprf(usrnum);
            return 0;
        }
        if (sameas(margv[1],wld_03_1c1f)) {
            prfmsg(0x3a);
            outprf(usrnum);
            return 0;
        }
        if (sameas(margv[1],wld_03_1c24)) {
            prfmsg(0x3b);
            outprf(usrnum);
            return 0;
        }
        if (sameas(margv[1],wld_03_1c29)) {
            prfmsg(0x3c);
            outprf(usrnum);
            return 0;
        }
    }
    return 1;
}
#pragma option -O
int far _loadds wld_02_28d9()
{
    if (sameas(margv[0],wld_03_1c2e)) {
        prfmsg(0x433);
        outprf(usrnum);
        return 0;
    }
    if (sameas(margv[0],wld_03_1c33) &&
        (sameas(margv[1],wld_03_1c37) ||
         sameas(margv[1],wld_03_1c3c) ||
         sameas(margv[1],wld_03_1c40))) {
        if (wld_02_445e(0,3) && sameas(margv[1],wld_03_1c37)) {
            prfmsg(0x5a2);
            outprf(usrnum);
            prfmsg(0x5a4,(char far *)wld_03_1add+0x32);
            wld_02_d09e();
            wld_02_44dc(0,3);
            wld_02_45f1(5);
            return 0;
        }
        else if (wld_02_445e(0,6) && sameas(margv[1],wld_03_1c40)) {
            prfmsg(0x5a3);
            outprf(usrnum);
            prfmsg(0x5a4,(char far *)wld_03_1add+0x32);
            wld_02_d09e();
            wld_02_44dc(0,6);
            wld_02_45f1(10);
            return 0;
        }
        else if (wld_02_445e(0,3) && sameas(margv[1],wld_03_1c3c)) {
            prfmsg(0x5a8);
            outprf(usrnum);
            prfmsg(0x5a9,(char far *)wld_03_1add+0x32);
            wld_02_d09e();
            wld_02_44dc(0,3);
            wld_02_45f1(2);
            return 0;
        }
        else {
            prfmsg(0x5aa);
            outprf(usrnum);
            wld_02_d492(wld_03_1add,getmsg(0x5ab));
            wld_02_d52a(wld_03_1add,wld_04_10b6,getmsg(0x5ab));
            return 0;
        }
    }
    if (sameas(margv[0],wld_03_1c46) && sameas(margv[1],wld_03_1c4c)) {
        prfmsg(0x5ac);
        outprf(usrnum);
        prfmsg(0x5ad,(char far *)wld_03_1add+0x1e);
        wld_02_d09e();
        return 0;
    }
    return 1;
}
#pragma option -O
int far _loadds wld_02_2bd0()
{
    if (sameas(margv[0],wld_03_1c2e)) {
        prfmsg(0x434);
        outprf(usrnum);
        return 0;
    }
    if (sameas(margv[0],wld_03_1c33) &&
        (sameas(margv[1],wld_03_1c3c) ||
         sameas(margv[1],wld_03_1c52) ||
         sameas(margv[1],wld_03_1c57))) {
        if (wld_02_445e(0,3) && sameas(margv[1],wld_03_1c3c)) {
            prfmsg(0x5ae);
            outprf(usrnum);
            prfmsg(0x5af,(char far *)wld_03_1add+0x32);
            wld_02_d09e();
            wld_02_44dc(0,3);
            return 0;
        }
        else if (wld_02_445e(0,5) && sameas(margv[1],wld_03_1c52)) {
            prfmsg(0x5b0);
            outprf(usrnum);
            prfmsg(0x5b1,(char far *)wld_03_1add+0x32);
            wld_02_d09e();
            wld_02_44dc(0,5);
            return 0;
        }
        else if (wld_02_445e(0,6) && sameas(margv[1],wld_03_1c57)) {
            prfmsg(0x5b2);
            outprf(usrnum);
            prfmsg(0x5b3,(char far *)wld_03_1add+0x32);
            wld_02_d09e();
            wld_02_44dc(0,6);
            return 0;
        }
        else {
            prfmsg(0x5b4);
            outprf(usrnum);
            wld_02_d492(wld_03_1add,getmsg(0x5b5));
            wld_02_d52a(wld_03_1add,wld_04_0ae6,getmsg(0x5b5));
            return 0;
        }
    }
    return 1;
}
#pragma option -O
int far _loadds wld_02_2e33()
{
    if (sameas(margv[0],wld_03_1c67) && sameas(margv[2],wld_03_1c6f)) {
        if ((int)atol(margv[1]) > (*(int far *)((char far *)(wld_03_1add)+(0x7e))) || (int)atol(margv[1]) < 1) {
            prfmsg(0x5b6);
            outprf(usrnum);
            return 0;
        }
        prfmsg(0x5b7);
        outprf(usrnum);
        (*(int far *)((char far *)(wld_03_1add)+(0x7e))) = (*(int far *)((char far *)(wld_03_1add)+(0x7e))) - (int)atol(margv[1]);
        (*(int far *)((char far *)(wld_03_1add)+(0x82))) = (*(int far *)((char far *)(wld_03_1add)+(0x82))) + (int)atol(margv[1]);
        return 0;
    }
    else if (sameas(margv[0],wld_03_1c67) && sameas(margv[2],wld_03_1c74)) {
        if ((int)atol(margv[1]) > (*(int far *)((char far *)(wld_03_1add)+(0x80))) || (int)atol(margv[1]) < 1) {
            prfmsg(0x5b8);
            outprf(usrnum);
            return 0;
        }
        prfmsg(0x5b7);
        outprf(usrnum);
        (*(int far *)((char far *)(wld_03_1add)+(0x80))) = (*(int far *)((char far *)(wld_03_1add)+(0x80))) - (int)atol(margv[1]);
        (*(int far *)((char far *)(wld_03_1add)+(0x84))) = (*(int far *)((char far *)(wld_03_1add)+(0x84))) + (int)atol(margv[1]);
        return 0;
    }
    else if (sameas(margv[0],wld_03_1c7e)) {
        prfmsg(0x5b9,(*(int far *)((char far *)(wld_03_1add)+(0x82))),(*(int far *)((char far *)(wld_03_1add)+(0x84))));
        outprf(usrnum);
        return 0;
    }
    else if (sameas(margv[0],wld_03_1c86) && sameas(margv[2],wld_03_1c6f)) {
        if ((int)atol(margv[1]) > (unsigned)(*(int far *)((char far *)(wld_03_1add)+(0x82))) || (int)atol(margv[1]) < 0) {
            prfmsg(0x5ba);
            outprf(usrnum);
            return 0;
        }
        prfmsg(0x5bb);
        outprf(usrnum);
        (*(int far *)((char far *)(wld_03_1add)+(0x7e))) = (*(int far *)((char far *)(wld_03_1add)+(0x7e))) + (int)atol(margv[1]);
        (*(int far *)((char far *)(wld_03_1add)+(0x82))) = (*(int far *)((char far *)(wld_03_1add)+(0x82))) - (int)atol(margv[1]);
        return 0;
    }
    else if (sameas(margv[0],wld_03_1c86) && sameas(margv[2],wld_03_1c74)) {
        if ((int)atol(margv[1]) > (unsigned)(*(int far *)((char far *)(wld_03_1add)+(0x84))) || (int)atol(margv[1]) < 0) {
            prfmsg(0x5ba);
            outprf(usrnum);
            return 0;
        }
        prfmsg(0x5bb);
        outprf(usrnum);
        (*(int far *)((char far *)(wld_03_1add)+(0x80))) = (*(int far *)((char far *)(wld_03_1add)+(0x80))) + (int)atol(margv[1]);
        (*(int far *)((char far *)(wld_03_1add)+(0x84))) = (*(int far *)((char far *)(wld_03_1add)+(0x84))) - (int)atol(margv[1]);
        return 0;
    }
    return 1;
}
#pragma option -O
int far _loadds wld_02_3264(void)
{
    int result;
    result = wld_02_32d0(4);
    return result;
}
#pragma option -O
int far _loadds wld_02_327f(void)
{
    int result;
    result = wld_02_32d0(3);
    return result;
}
#pragma option -O
int far _loadds wld_02_329a(void)
{
    int result;
    result = wld_02_32d0(2);
    return result;
}
#pragma option -O
int far _loadds wld_02_32b5(void)
{
    int result;
    result = wld_02_32d0(1);
    return result;
}
