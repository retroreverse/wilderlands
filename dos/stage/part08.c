#include "gcomm.h"
#include "majorbbs.h"
#include <dos.h>
/* part08: 23 recovered boundaries, 23 byte/relocation matches.
 * Local global-expression/register optimization reproduces table-index caching.
 * Build and verification: python build/part08/verify.py
 * Address names are analyst labels. Borland 3.1 structured C only.
 */
/* Partial shared ABI. Unrecovered fields intentionally remain opaque.
 * Address labels are analyst names, not original symbols. */
typedef char wld_int_must_be_16[(sizeof(int)==2)?1:-1];
typedef char wld_long_must_be_32[(sizeof(long)==4)?1:-1];
typedef char wld_far_pointer_must_be_32[(sizeof(void far *)==4)?1:-1];
/* 2:0044 and 2:0063 use record stride 013Bh; field layout unestablished. */
typedef struct wld_record_opaque { unsigned char bytes[0x13b]; } WLD_RECORD_OPAQUE;
typedef char wld_record_size_check[(sizeof(WLD_RECORD_OPAQUE)==0x13b)?1:-1];
/* DS=NE segment 3. These declarations do not establish linker placement. */
extern int wld_03_1ad7; /* REGISTER_MODULE return, 2:002e */
extern void far *wld_03_1ac7; /* OPNMSG return, 2:003d..0041 */
extern void far *wld_03_1acb; /* OPNBTV return, 2:0053..0057 */
extern WLD_RECORD_OPAQUE far *wld_03_1ae1; /* ALCMEM return, 2:006e..0072 */
int far wld_02_32d0(int choice);
int far wld_02_3b27(int choice);
int far wld_02_4791(int first, int second, int third);
#pragma option -k-
#pragma option -Ob
extern int far p08_usrnum;
extern char far * far p08_margv[];
void far wld_02_dfc1(void);
void far wld_02_d21b(void);
/* Address-derived record prefix; fields name their observed offsets. */
typedef struct { unsigned char pad00[0x24]; int at24; unsigned char pad26[0x12]; int at38; } P08_ROOM;
typedef struct {
    unsigned char pad00[0x1e]; char at1e[20]; char at32[40]; char at5a[4];
    P08_ROOM far *at5e; unsigned char pad62[2]; int at64; unsigned char pad66[2];
    int at68; unsigned char pad6a[6]; int at70; unsigned char pad72[0x48];
    unsigned long atba; unsigned char padbe[0x39]; int atf7; int atf9;
    unsigned char padfb[6]; int at101; unsigned char pad103[16];
    char at113[20]; char at127[20];
} P08_RECORD;
extern P08_RECORD far * near p08_current;
extern P08_RECORD far * near p08_other;
void far wld_02_d09e(void);
void far * far wld_02_e41e(P08_ROOM far *,char far *);
void far wld_02_e167(P08_ROOM far *,char far *);
extern int far p08_margc;
int far _loadds wld_02_8dad(void)
{
    wld_02_dfc1();
    prfmsg(0x621); outprf(p08_usrnum);
    prfmsg(0x3eb); prfmsg(0x622, p08_margv[1]);
    wld_02_d21b(); return 0;
}
int far _loadds wld_02_8dfd(void)
{
    prfmsg(0x623); outprf(p08_usrnum);
    prfmsg(0x404); wld_02_d21b(); return 0;
}
int far _loadds wld_02_8e2e(void)
{
    wld_02_dfc1(); prfmsg(0x624); outprf(p08_usrnum);
    prfmsg(0x625, p08_margv[1]); wld_02_d21b(); return 0;
}
int far _loadds wld_02_9040(void) { return 1; }
int far _loadds wld_02_9886(void)
{
    if (p08_current->at68 > 0) {
        p08_current->at68 = 1;
        prfmsg(0x3d1);
    } else prfmsg(0x3d0);
    outprf(p08_usrnum); return 0;
}
extern char near abs_03_1b0b[];
int far _loadds wld_02_8828(void)
{
    if (sameas(p08_current->at113, ((char far *)MK_FP(_DS,abs_03_1b0b)))) {
        prfmsg(0x5cb); outprf(p08_usrnum);
    } else {
        strcpy(p08_current->at113, ((char far *)MK_FP(_DS,abs_03_1b0b)));
        p08_current->atf7=0;
        prfmsg(0x5cc); outprf(p08_usrnum);
        prfmsg(0x5ce,p08_current->at1e,p08_current->at5a,p08_current->at113);
        wld_02_d09e();
    }
    return 0;
}
extern char near abs_03_1b11[];
int far _loadds wld_02_8aeb(void)
{
    if (sameas(p08_current->at127,((char far *)MK_FP(_DS,abs_03_1b11)))) {
        prfmsg(0x5d3); outprf(p08_usrnum);
    } else {
        strcpy(p08_current->at127,((char far *)MK_FP(_DS,abs_03_1b11)));
        p08_current->atf9=0;
        prfmsg(0x5d4); outprf(p08_usrnum);
        prfmsg(0x5d5,p08_current->at1e,p08_current->at5a);
        wld_02_d09e();
    }
    return 0;
}
void far _loadds wld_02_8c2b(void)
{
    if(wld_02_e41e(p08_current->at5e,p08_margv[1])) {
        wld_02_e167(p08_current->at5e,p08_margv[1]);
        prfmsg(0x5dc);outprf(p08_usrnum);
        prfmsg(0x5de,p08_current->at1e);wld_02_d09e();
    } else {prfmsg(0x5dd);outprf(p08_usrnum);}
}
extern char near abs_03_1fbf[];
extern char near abs_03_1c63[];
int far _loadds wld_02_96f2(void)
{
    if(p08_current->at68>0) {
        prfmsg(0x5fe);outprf(p08_usrnum);
        prfmsg(0x5ff,p08_current->at32);wld_02_d09e();
    } else {
        prfmsg(0x3ca);outprf(p08_usrnum);
        prfmsg(0x3cb,p08_current->at32);wld_02_d09e();
        p08_current->at68=120;p08_current->atba|=4L;
        strcpy(p08_current->at32,((char far *)MK_FP(_DS,abs_03_1fbf)));
        strcpy(p08_current->at5a,((char far *)MK_FP(_DS,abs_03_1c63)));
    }
    return 0;
}
extern char near abs_03_1fd7[];
int far _loadds wld_02_97b9(void)
{
    if(p08_current->at101==2 || p08_current->at101==6) {
        if(p08_current->at68>0) {prfmsg(0x3cc);outprf(p08_usrnum);}
        else {
            prfmsg(0x3cd);outprf(p08_usrnum);
            prfmsg(0x3ce,p08_current->at32);wld_02_d09e();
            p08_current->at68=120;p08_current->atba|=4L;
            strcpy(p08_current->at32,((char far *)MK_FP(_DS,abs_03_1fd7)));
            strcpy(p08_current->at5a,((char far *)MK_FP(_DS,abs_03_1c63)));
        }
    } else {prfmsg(0x3cf);outprf(p08_usrnum);}
    return 0;
}
extern char near abs_03_1db3[];
extern char near abs_03_1f9d[];
extern char near abs_03_1fa5[];
extern char near abs_03_1fa9[];
int far _loadds wld_02_904b(void)
{
    if(sameas(p08_margv[0],((char far *)MK_FP(_DS,abs_03_1db3))) ||
       sameas(p08_margv[0],((char far *)MK_FP(_DS,abs_03_1f9d))) ||
       sameas(p08_margv[0],((char far *)MK_FP(_DS,abs_03_1fa5))) ||
       sameas(p08_margv[0],((char far *)MK_FP(_DS,abs_03_1fa9)))) return 1;
    else return 0;
}
int far _loadds wld_02_8568(void)
{
    struct time t;
    gettime(&t);
    if(p08_current->at5e->at24==8 || p08_current->at5e->at24==9 ||
       p08_current->at5e->at24==10 || p08_current->at5e->at24==11 ||
       p08_current->at5e->at24==1) {
        prfmsg(0x58e);outprf(p08_usrnum);
    } else {
        prfmsg(0x583);
        if(t.ti_hour>=4) {
            if(t.ti_hour<6) prfmsg(0x586);
            else if(t.ti_hour<12) prfmsg(0x588);
            else if(t.ti_hour<16) prfmsg(0x589);
            else if(t.ti_hour<19) prfmsg(0x58a);
            else if(t.ti_hour<22) prfmsg(0x587);
            else prfmsg(0x585);
        } else prfmsg(0x585);
        outprf(p08_usrnum);prfmsg(0x584,p08_current->at32);wld_02_d09e();
    }
    return 0;
}
/* Observed command descriptor fields and callback slots. */
typedef struct {
    char far *at00; unsigned char pad04[2];
    void (far *at06)(void); void (far *at0a)(void); void (far *at0e)(void);
    unsigned at12;
} P08_COMMAND;
P08_RECORD far * far wld_02_e4a4(char far *);
char far * far wld_02_e7ae(char far *);
int far wld_02_eb03(void);
/* Caller-local copy of the dice helper, needed for BCC's four-byte
 * same-translation-unit far call. It maps to 2:4411, outside shard coverage. */
int far _loadds wld_02_4411(int sides,int count)
{
    int seed,die,i,total;
    total=0;
    if(sides<1) return 0;
    seed=wld_02_eb03();srand(seed);
    i=0;
    while(i<count) {die=rand()%sides+1;total+=die;i++;}
    return total;
}
void far wld_02_e505(void);
void far wld_02_e60d(void);
P08_COMMAND far * far wld_02_e01f(P08_RECORD far *,char far *);
P08_COMMAND far * far wld_02_e310(char far *);
char far * far wld_02_dc18(char far *);
void far wld_02_e231(P08_RECORD far *,P08_COMMAND far *);
void far wld_02_afa2(void);
int far _loadds wld_02_8e75(void)
{
    if((p08_other=wld_02_e4a4(p08_margv[1]))!=0) {
        rstrin();prfmsg(0x42f,p08_margv[2]);outprf(*(int far *)((char far *)p08_other+0x54));
        prfmsg(0x626);
    } else prfmsg(0x627,wld_02_e7ae(p08_margv[1]));
    outprf(p08_usrnum);return 0;
}
int far _loadds wld_02_8fa8(void)
{
    if((p08_other=wld_02_e4a4(p08_margv[1]))!=0) {
        rstrin();prfmsg(0x42e,p08_margv[2]);outprf(*(int far *)((char far *)p08_other+0x54));
        prfmsg(0x628);
    } else prfmsg(0x629,wld_02_e7ae(p08_margv[1]));
    outprf(p08_usrnum);return 0;
}
int far _loadds wld_02_8f0d(void)
{
    if((p08_other=wld_02_e4a4(p08_margv[1]))!=0) {
        p08_other->at64=p08_other->at64+wld_02_4411(3,5);
        prfmsg(0x3ab,p08_other->at32);outprf(p08_usrnum);
        prfmsg(0x3ac);outprf(*(int far *)((char far *)p08_other+0x54));
    } else {prfmsg(0x3ad);outprf(p08_usrnum);}
    return 0;
}
int far _loadds wld_02_93a7(void)
{
    P08_COMMAND far *cmd;
    wld_02_e505();
    if(p08_margc<2) {
        prfmsg(0x5ee);outprf(p08_usrnum);prfmsg(0x5ef,p08_current->at32);wld_02_d09e();
    } else if((cmd=wld_02_e01f(p08_current,p08_margv[1]))==0) {
        prfmsg(0x5f0,wld_02_dc18(p08_margv[1]));outprf(p08_usrnum);
        prfmsg(0x5f1,p08_current->at32);wld_02_d09e();
    } else {
        wld_02_e231(p08_current,cmd);
        if(!(cmd->at12&0x20)) wld_02_afa2();else cmd->at06();
    }
    return 0;
}
int far _loadds wld_02_949b(void)
{
    P08_COMMAND far *cmd;
    wld_02_e505();wld_02_e60d();
    if(p08_margc<2) {
        prfmsg(0x5f2,wld_02_e7ae(p08_margv[0]));outprf(p08_usrnum);
        prfmsg(0x5f3,p08_current->at32,p08_margv[0]);wld_02_d09e();
    } else if((cmd=wld_02_e310(p08_margv[1]))==0) {
        prfmsg(0x5f4);outprf(p08_usrnum);prfmsg(0x5f5,p08_current->at32);wld_02_d09e();
    } else if(!(cmd->at12&0x40)) {
        prfmsg(0x5f6,cmd->at00);outprf(p08_usrnum);prfmsg(0x5f7,p08_current->at32);wld_02_d09e();
    } else cmd->at0e();
    return 0;
}
int far _loadds wld_02_95bc(void)
{
    P08_COMMAND far *cmd;
    wld_02_e505();wld_02_e60d();
    if(p08_margc<2) {
        prfmsg(0x5f8,wld_02_e7ae(p08_margv[0]));outprf(p08_usrnum);prfmsg(0x5f9,p08_current->at32);wld_02_d09e();
    } else if((cmd=wld_02_e310(p08_margv[1]))==0) {
        prfmsg(0x5fa,wld_02_dc18(p08_margv[1]));outprf(p08_usrnum);
        prfmsg(0x5fb,p08_current->at32);wld_02_d09e();
    } else if(!(cmd->at12&0x80)) {
        prfmsg(0x5fc);outprf(p08_usrnum);
        prfmsg(0x5fd,p08_current->at32,p08_current->at5a,cmd->at00);wld_02_d09e();
    } else cmd->at0a();
    return 0;
}
typedef struct { char far *at00; unsigned char pad04[16]; int at14; int at16; unsigned char pad18[6]; } P08_TABLE;
extern P08_TABLE far p08_table[48];
typedef struct { unsigned char pad00[10]; int at0a; unsigned char pad0c[22]; } P08_TABLE34;
extern P08_TABLE34 far p08_table34[52];
void far wld_02_e2b8(P08_ROOM far *,int,int);
int far _loadds wld_02_8ccc(void)
{
    int value,valid;
    valid=1;value=(int)atol(p08_margv[1]);
    if(p08_margc!=2) {prfmsg(0x5e7);outprf(p08_usrnum);valid=0;}
    if(value<0 || value>51) {prfmsg(0x5e8);outprf(p08_usrnum);valid=0;}
    if(p08_current->at5e->at38==6) {prfmsg(0x5e9);outprf(p08_usrnum);valid=0;}
    if(valid) {
        prfmsg(0x5e6);outprf(p08_usrnum);
        wld_02_e2b8(p08_current->at5e,value,p08_table34[value].at0a);
    }
    return 0;
}
#pragma option -O
#pragma option -Ob
#pragma option -Z-
/* Enable expression caching and register allocation for the two table scans. */
#pragma option -Og -Oe
int far _loadds wld_02_8664(void)
{
    P08_COMMAND far *cmd;
    int i,found;
    found=0;
    if((cmd=wld_02_e01f(p08_current,p08_margv[1]))!=0) {
        wld_02_e231(p08_current,cmd);
        i=0;do {
            if(sameas(p08_margv[1],p08_table[i].at00)) {
                found=1;
                if(p08_current->at101==5 && (cmd->at12&4)) {
                    prfmsg(0x573);outprf(p08_usrnum);
                } else if(p08_current->at101==3 && !(cmd->at12&8)) {
                    prfmsg(0x574);outprf(p08_usrnum);
                } else if(p08_table[i].at16==1) {
                    strcpy(p08_current->at113,p08_table[i].at00);
                    p08_current->atf7=p08_table[i].at14;
                    prfmsg(0x5c7);outprf(p08_usrnum);
                    prfmsg(0x5cd,p08_current->at1e,p08_current->at5a,p08_current->at113);wld_02_d09e();
                } else {prfmsg(0x5c8);outprf(p08_usrnum);}
            }
            i++;
        } while(i<48);
        if(!found) {prfmsg(0x5c9,p08_margv[1]);outprf(p08_usrnum);}
    } else {prfmsg(0x5ca);outprf(p08_usrnum);}
    return 0;
}
extern char near abs_03_1f8b[];
extern char near abs_03_1f91[];
int far _loadds wld_02_88d4(void)
{
    P08_COMMAND far *cmd;
    int found,i;
    found=0;
    if((cmd=wld_02_e01f(p08_current,p08_margv[1]))!=0) {
        wld_02_e231(p08_current,cmd);
        i=0;do {
            if(sameas(p08_margv[1],p08_table[i].at00)) {
                found=1;
                if(p08_current->at101==3 && p08_table[i].at16==2 && !sameto(p08_margv[1],((char far *)MK_FP(_DS,abs_03_1f8b)))) {
                    prfmsg(0x575);outprf(p08_usrnum);
                } else if(p08_current->at101==2 && !sameas(p08_table[i].at00,((char far *)MK_FP(_DS,abs_03_1f91))) && p08_table[i].at16==2) {
                    prfmsg(0x576);outprf(p08_usrnum);
                } else if(p08_table[i].at16==2) {
                    strcpy(p08_current->at127,p08_table[i].at00);
                    p08_current->atf9=p08_table[i].at14;
                    prfmsg(0x5cf);outprf(p08_usrnum);
                    prfmsg(0x5d0,p08_current->at1e,p08_current->at5a);wld_02_d09e();
                } else if(p08_table[i].at16==2) {prfmsg(0x5d1);outprf(p08_usrnum);}
            }
            i++;
        } while(i<48);
        if(!found) {prfmsg(0x5c9,p08_margv[1]);outprf(p08_usrnum);}
    } else {prfmsg(0x5d2);outprf(p08_usrnum);}
    return 0;
}
#pragma option -O
#pragma option -Ob
#pragma option -Z-
int far _loadds wld_02_8b8c(void)
{
    int i;
    if(p08_margc==2) {
        if(p08_current->at70<12) {
            i=0;do {
                if(sameto(p08_margv[1],p08_table[i].at00)) {
                    wld_02_e231(p08_current,(P08_COMMAND far *)&p08_table[i]);
                    prfmsg(0x61d);outprf(p08_usrnum);return 0;
                }
                i++;
            }while(i<48);
            prfmsg(0x61e);
        } else prfmsg(0x61f);
    } else prfmsg(0x620);
    outprf(p08_usrnum);return 0;
}
void far wld_02_d492(P08_RECORD far *,char far *);
extern char far p08_seg4_3032;
extern char far p08_seg4_064c;
void far wld_02_d52a(P08_RECORD far *,void far *,char far *);
void far wld_02_d16a(P08_RECORD far *);
void far wld_02_d1d6(void far *);
extern char near abs_03_1fb1[];
extern char near abs_03_1fb7[];
extern char near abs_03_1fbb[];
int far _loadds wld_02_90d6(void)
{
    if(sameas(p08_margv[0],((char far *)MK_FP(_DS,abs_03_1fb1))) &&
       (p08_other=wld_02_e4a4(p08_margv[1]))!=0) {
        if(p08_other->atba&0x40000L) {
            if(wld_02_eb03()&14) {
                prfmsg(0x402);outprf(p08_usrnum);
                prfmsg(0x403,p08_current->at32);wld_02_d09e();return 0;
            }
            prfmsg(0x429);outprf(p08_usrnum);
            wld_02_d492(p08_current,getmsg(0x62a));
            wld_02_d52a(p08_current,&p08_seg4_3032,getmsg(0x62b));return 0;
        }
        prfmsg(0x3e0,p08_other->at1e);
        prfmsg(*(int far *)((char far *)p08_other->at5e+4));
        prfmsg(0x3e1);outprf(p08_usrnum);
        prfmsg(0x3e2);outprf(*(int far *)((char far *)p08_other+0x54));
        prfmsg(0x3e3,p08_current->at32);wld_02_d16a(p08_other);return 0;
    }
    if(sameas(p08_margv[0],((char far *)MK_FP(_DS,abs_03_1fb7))) && sameas(p08_margv[1],((char far *)MK_FP(_DS,abs_03_1fbb)))) {
        prfmsg(0x3e4);wld_02_d1d6(&p08_seg4_064c);prfmsg(0x3e5);outprf(p08_usrnum);
        prfmsg(0x3e6,p08_current->at32);wld_02_d09e();return 0;
    }
    if(wld_02_904b()) {
        wld_02_e505();wld_02_e60d();
        if(sameas(p08_margv[1],((char far *)MK_FP(_DS,abs_03_1fbb)))) {
            prfmsg(0x42b);outprf(p08_usrnum);
            prfmsg(0x62c,p08_current->at32);wld_02_d09e();return 0;
        }
    }
    if(p08_margc>1 && (sameas(p08_margv[1],((char far *)MK_FP(_DS,abs_03_1fbb))) || sameas(p08_margv[2],((char far *)MK_FP(_DS,abs_03_1fbb))))) {
        prfmsg(0x62d);outprf(p08_usrnum);
        prfmsg(0x62e,p08_current->at32);wld_02_d09e();return 0;
    }
    return 1;
}
