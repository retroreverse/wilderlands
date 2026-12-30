#include "gcomm.h"
#include "majorbbs.h"
#include <dos.h>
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
extern int far margc;
extern int far pfnlvl;
extern char * far margv[];
extern int far usrnum;
#pragma option -k-
/* Address-based partial record views, supported by the instruction offsets. */
#pragma option -a-
typedef struct { char a[0x32]; char name[0x34]; int value66; char b[4]; int value6c; int value6e; char c[0x4a]; unsigned long flags; char d[0x43]; int value101; } P09_RECORD;
void far wld_02_d09e(void);
void far wld_02_d492(P09_RECORD far *,char far *);
void far wld_02_d52a(P09_RECORD far *,char far *,char far *);
extern P09_RECORD far * near abs_03_1add;
int far _loadds wld_02_98c3(void) {
 if((*(P09_RECORD far * near *)&abs_03_1add)->value6c>0) { prfmsg(0x600); outprf(usrnum); prfmsg(0x601,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else { prfmsg(0x3d8); outprf(usrnum); prfmsg(0x3d9,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); (*(P09_RECORD far * near *)&abs_03_1add)->value6c=60; (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x80L; } return 0;
}
int far _loadds wld_02_995d(void) {
 if((*(P09_RECORD far * near *)&abs_03_1add)->value101==3) { prfmsg(0x3e9); outprf(usrnum); prfmsg(0x3ea,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else { prfmsg(0x3a6); outprf(usrnum); } return 0;
}
int far _loadds wld_02_99c2(void) {
 prfmsg(0x3e7); outprf(usrnum); prfmsg(0x3e8,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); return 0;
}
int far _loadds wld_02_9a5f(void) {
 if((*(P09_RECORD far * near *)&abs_03_1add)->value6c>0) { prfmsg(0x602); outprf(usrnum); prfmsg(0x603,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else { prfmsg(0x3d8); outprf(usrnum); prfmsg(0x3d9,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); (*(P09_RECORD far * near *)&abs_03_1add)->value6c=60; (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x40L; } return 0;
}
void far _loadds wld_02_a9b6(int value) { (*(P09_RECORD far * near *)&abs_03_1add)->value66=value; }
void far _loadds wld_02_a9cd(void) { prfmsg(0x3a5,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); prfmsg(0x3a4); outprf(usrnum); }
int far _loadds wld_02_9e15(void) {
 if((*(P09_RECORD far * near *)&abs_03_1add)->value6c>0) { prfmsg(1545); outprf(usrnum); prfmsg(1546,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else { prfmsg(1017); outprf(usrnum); prfmsg(1018,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e();
 (*(P09_RECORD far * near *)&abs_03_1add)->value6c=90;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x80L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x20L;
 } return 0;
}
int far _loadds wld_02_9ebf(void) {
 if((*(P09_RECORD far * near *)&abs_03_1add)->value6c>0) { prfmsg(1547); outprf(usrnum); prfmsg(1548,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else { prfmsg(1019); outprf(usrnum); prfmsg(1021,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e();
 (*(P09_RECORD far * near *)&abs_03_1add)->value6c=200;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x80L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x20L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x40L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x100L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x200L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x80000L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x40000L;
 } return 0;
}
int far _loadds wld_02_9fbc(void) {
 if((*(P09_RECORD far * near *)&abs_03_1add)->value6c>0) { prfmsg(1549); outprf(usrnum); prfmsg(1550,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else { prfmsg(1022); outprf(usrnum); prfmsg(1023,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e();
 (*(P09_RECORD far * near *)&abs_03_1add)->value6e=120;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x2L;
 } return 0;
}
int far _loadds wld_02_a055(void) {
 if((*(P09_RECORD far * near *)&abs_03_1add)->value6c>0) { prfmsg(1551); outprf(usrnum); prfmsg(1552,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else { prfmsg(1024); outprf(usrnum); prfmsg(1025,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e();
 (*(P09_RECORD far * near *)&abs_03_1add)->value6c=95;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x40000L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x80000L;
 } return 0;
}
int far _loadds wld_02_a15d(void) {
 if((*(P09_RECORD far * near *)&abs_03_1add)->value6c>0) { prfmsg(1553); outprf(usrnum); prfmsg(1554,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else { prfmsg(1063); outprf(usrnum); prfmsg(1064,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e();
 (*(P09_RECORD far * near *)&abs_03_1add)->value6c=110;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x40000L;
 (*(P09_RECORD far * near *)&abs_03_1add)->flags|=0x100L;
 } return 0;
}
extern char far p09_segment4;
int far _loadds wld_02_9a00(void) {
 prfmsg(1004); outprf(usrnum);
 wld_02_d492((*(P09_RECORD far * near *)&abs_03_1add),getmsg(1560));
 wld_02_d52a((*(P09_RECORD far * near *)&abs_03_1add),((char far *)((void _seg *)&p09_segment4 + (void near *)(0x516))),getmsg(1555));
 return 0;
}
int far _loadds wld_02_9af8(void) {
 prfmsg(1005); outprf(usrnum);
 wld_02_d492((*(P09_RECORD far * near *)&abs_03_1add),getmsg(1561));
 wld_02_d52a((*(P09_RECORD far * near *)&abs_03_1add),((char far *)((void _seg *)&p09_segment4 + (void near *)(0x2e8))),getmsg(1556));
 return 0;
}
int far _loadds wld_02_9d57(void) {
 prfmsg(1020); outprf(usrnum);
 wld_02_d492((*(P09_RECORD far * near *)&abs_03_1add),getmsg(1562));
 wld_02_d52a((*(P09_RECORD far * near *)&abs_03_1add),((char far *)((void _seg *)&p09_segment4 + (void near *)(0x2d4a))),getmsg(1557));
 return 0;
}
int far _loadds wld_02_9db6(void) {
 prfmsg(1029); outprf(usrnum);
 wld_02_d492((*(P09_RECORD far * near *)&abs_03_1add),getmsg(1563));
 wld_02_d52a((*(P09_RECORD far * near *)&abs_03_1add),((char far *)((void _seg *)&p09_segment4 + (void near *)(0x21e8))),getmsg(1558));
 return 0;
}
int far _loadds wld_02_a0fe(void) {
 prfmsg(1062); outprf(usrnum);
 wld_02_d492((*(P09_RECORD far * near *)&abs_03_1add),getmsg(1564));
 wld_02_d52a((*(P09_RECORD far * near *)&abs_03_1add),((char far *)((void _seg *)&p09_segment4 + (void near *)(0x2fb6))),getmsg(1559));
 return 0;
}
void far wld_02_dfc1(void);
void far wld_02_d26a(void);
void far wld_02_e807(int);
int far _loadds wld_02_aa09(void) {
 if(margc==1) { prfmsg(0x450,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); wld_02_e807(0x497); }
 else if(pfnlvl>=2) { prfmsg(0x451,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); wld_02_e807(0x498); }
 else { wld_02_dfc1(); prfmsg(0x543,(*(P09_RECORD far * near *)&abs_03_1add)->name,margv[0],margv[1]); wld_02_d09e(); prfmsg(0x452); wld_02_d26a(); wld_02_e807(0x499); }
 return 0;
}
P09_RECORD far * far wld_02_e398(char far *);
void far wld_02_dff0(void);
void far wld_02_d16a(P09_RECORD far *);
char far * far wld_02_e7ae(char far *);
extern P09_RECORD far * near abs_03_1ad9;
int far _loadds wld_02_aac2(void) {
 if(margc<3) { prfmsg(0x453,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); prfmsg(0x544); outprf(usrnum); }
 else if(pfnlvl>=2) { prfmsg(0x454,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); wld_02_e807(0x49a); }
 else if(((*(P09_RECORD far * near *)&abs_03_1ad9)=wld_02_e398(margv[2]))!=0) {
  wld_02_dff0(); prfmsg(0x455,(*(P09_RECORD far * near *)&abs_03_1add)->name,margv[3]); outprf((*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x54))));
  prfmsg(0x44a,((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x1e))); outprf(usrnum); prfmsg(0x456,(*(P09_RECORD far * near *)&abs_03_1add)->name,(*(P09_RECORD far * near *)&abs_03_1ad9)->name); wld_02_d16a((*(P09_RECORD far * near *)&abs_03_1ad9));
 } else { prfmsg(0x457,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); prfmsg(0x448,wld_02_e7ae(margv[2])); outprf(usrnum); }
 return 0;
}
int far _loadds wld_02_ac38(void) {
 unsigned char far *p;
 if(margc==1) { prfmsg(0x458,(*(P09_RECORD far * near *)&abs_03_1add)->name,margv[0]); wld_02_d09e(); prfmsg(0x459,margv[0]); wld_02_d26a(); wld_02_e807(0x49b); }
 else if(pfnlvl>=2) { prfmsg(0x45b,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); wld_02_e807(0x545); }
 else { wld_02_dfc1(); for(p=(unsigned char far *)margv[1];*p;p++) *p=toupper(*p);
  prfmsg(0x546,(*(P09_RECORD far * near *)&abs_03_1add)->name,margv[0],margv[1]); wld_02_d09e(); prfmsg(0x547,margv[0],margv[1]); wld_02_d26a(); wld_02_e807(0x49c);
 } return 0;
}
void far wld_02_bea9(void);
void far wld_02_bf89(void);
void far wld_02_c069(void);
void far wld_02_c149(void);
void far wld_02_c229(void);
void far wld_02_c309(void);
extern char near abs_03_1b5d[];
extern char near abs_03_1fea[];
extern char near abs_03_1b0f[];
extern char near abs_03_1ff0[];
extern char near abs_03_1b41[];
extern char near abs_03_1ff6[];
extern char near abs_03_1b47[];
extern char near abs_03_1ffb[];
extern char near abs_03_1c31[];
extern char near abs_03_2000[];
extern char near abs_03_1bb9[];
extern char near abs_03_2003[];
int far _loadds wld_02_ad7d(void) {
 if(margc<2) { wld_02_e807(0x49d); prfmsg(0x45c,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1b5d))) || sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1fea)))) wld_02_bea9();
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1b0f))) || sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1ff0)))) wld_02_bf89();
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1b41))) || sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1ff6)))) wld_02_c069();
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1b47))) || sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1ffb)))) wld_02_c149();
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1c31))) || sameas(margv[1],((char far *)MK_FP(_DS,abs_03_2000)))) wld_02_c229();
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1bb9))) || sameas(margv[1],((char far *)MK_FP(_DS,abs_03_2003)))) wld_02_c309();
 else { wld_02_e807(0x49e); prfmsg(0x45d,(*(P09_RECORD far * near *)&abs_03_1add)->name); wld_02_d09e(); }
 return 0;
}
/* Caller-local pure C helper copies retain BCC same-unit far calls.
 * Their mapped targets are outside this shard and are not counted below. */
int far wld_02_eb03(void);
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
void far wld_02_4581(int,int);
void far _loadds wld_02_25f1(int damage) {
 if(((*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x62)))-=damage)<=0) {
  prfmsg(0x59b);outprf((*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x54))));clrprf();
  prfmsg(0x59f,(*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x7e))),(*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x80))),((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x1e)));outprf(usrnum);
  if((*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1add))+(0x86)))<80) (*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1add))+(0x86)))++;
  wld_02_4581((*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x7e))),(*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x80))));
  (*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x64)))=(*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x64)))-wld_02_4411(5,1);
  (*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x62)))=(*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x64)))/2;
  (*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x7e)))=(*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x80)))=0;
  wld_02_d492((*(P09_RECORD far * near *)&abs_03_1ad9),getmsg(0x648));wld_02_d52a((*(P09_RECORD far * near *)&abs_03_1ad9),((char far *)((void _seg *)&p09_segment4 + (void near *)(0x592))),getmsg(0x647));
 }
}
/* Form the far base before adding the field offset so BCC can reuse
 * the near offset in repeated variadic arguments. */
#pragma option -Od -O1 -Z- -Oc -Og -Ob -2
int far _loadds wld_02_9b57(void) {
 if(margc<3) { prfmsg(0x604); outprf(usrnum); prfmsg(0x605,((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32),((char far *)((*(P09_RECORD far * near *)&abs_03_1add))+(0x5a))); wld_02_d09e(); }
 else if(((*(P09_RECORD far * near *)&abs_03_1ad9)=wld_02_e398(margv[2]))!=0) {
  prfmsg(0x606,((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32),((char far *)((*(P09_RECORD far * near *)&abs_03_1add))+(0x5a))); wld_02_d09e();
  if((*(P09_RECORD far * near *)&abs_03_1ad9)->flags&0x20L) {
   prfmsg(0x3dd,((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x1e))); outprf(usrnum); prfmsg(0x3df,((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32),(*(P09_RECORD far * near *)&abs_03_1ad9)->name); wld_02_d16a((*(P09_RECORD far * near *)&abs_03_1ad9));
   prfmsg(0x3de,((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32)); outprf((*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x54))));
  } else {
   prfmsg(0x3da); outprf(usrnum); prfmsg(0x3db,((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32),(char far *)&(*(P09_RECORD far * near *)&abs_03_1add)->a[0x5a],((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32)); outprf((*(int far *)((char far *)((*(P09_RECORD far * near *)&abs_03_1ad9))+(0x54))));
   prfmsg(0x3dc,((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32),(char far *)&(*(P09_RECORD far * near *)&abs_03_1add)->a[0x5a],((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32),(*(P09_RECORD far * near *)&abs_03_1ad9)->name); wld_02_d16a((*(P09_RECORD far * near *)&abs_03_1ad9));
   wld_02_25f1(10);
  }
 } else { prfmsg(0x607); outprf(usrnum); prfmsg(0x608,((char far *)MK_FP(FP_SEG((*(P09_RECORD far * near *)&abs_03_1add)),FP_OFF((*(P09_RECORD far * near *)&abs_03_1add)))+0x32),((char far *)((*(P09_RECORD far * near *)&abs_03_1add))+(0x5a))); wld_02_d09e(); }
 return 0;
}
#pragma option -Od -O1 -Z- -Oc -Og -Ob -2
typedef struct {
 char pad[0x24]; int kind; unsigned char monsters[6]; int health[6]; int count; char tail[4];
} P09_ROOM;
typedef struct {
 char far *name; int pad4; int kind; int level; char pad10[6];
 char far *attack; int damage; char pad22[8]; int health; char tail[2];
} P09_MONSTER;
extern P09_ROOM far p09_rooms[];
extern char far p09_segment3;
extern P09_MONSTER far p09_monsters[];
int far wld_02_4411(int,int);
void far wld_02_d1d6(P09_ROOM far *);
void far wld_02_d21b(void);
extern int far p09_nterms;
extern P09_RECORD far * volatile near p09_current;
extern void far * near abs_03_1ac7;
extern int near abs_03_1acf;
extern int near abs_03_1ad1;
extern int near abs_03_1ad3;
extern int near abs_03_1ad5;
extern P09_RECORD far * near abs_03_1ae1;
extern WLD_RECORD_OPAQUE far * near abs_03_1add_b;
extern char near abs_03_1ba6[];
void far _loadds wld_02_a207(void) {
 int i, room, damage;
 setmbk(*(void far * near *)&abs_03_1ac7);
 if((*(int near *)&abs_03_1acf)<1) (*(int near *)&abs_03_1acf)++;
 else {
  (*(int near *)&abs_03_1acf)=0;
  room=wld_02_4411(75,1)+140;
  damage=wld_02_4411(41,1)+565;
  if((p09_rooms[room]).kind==8 || (p09_rooms[room]).kind==9 || (p09_rooms[room]).kind==10 || (p09_rooms[room]).kind==11) {
   if((((p09_rooms[room])).count)<3) {
    prfmsg(0x3d3); wld_02_d1d6(&(p09_rooms[room])); i=wld_02_4411(9,1);
    (p09_rooms[room]).monsters[(((p09_rooms[room])).count)++]=i;
    (p09_rooms[room]).health[(((p09_rooms[room])).count)-1]=(p09_monsters[i]).health;
   }
   if((((p09_rooms[damage])).count)<3) {
    prfmsg(0x3d3); wld_02_d1d6(&(p09_rooms[damage])); i=wld_02_4411(9,1);
    (p09_rooms[damage]).monsters[(((p09_rooms[damage])).count)++]=i;
    (p09_rooms[damage]).health[(((p09_rooms[damage])).count)-1]=(p09_monsters[i]).health;
   }
  }
 }
 if((*(int near *)&abs_03_1ad1)<67) (*(int near *)&abs_03_1ad1)++;
 else { (*(int near *)&abs_03_1ad1)=0; prfmsg(0x62f); wld_02_d21b(); }
 if((*(int near *)&abs_03_1ad3)<15) (*(int near *)&abs_03_1ad3)++;
 else {
  (*(int near *)&abs_03_1ad3)=0;
  if((((p09_rooms[564])).count)<1) {
   (p09_rooms[564]).monsters[(((p09_rooms[564])).count)++]=34;
   (p09_rooms[564]).health[(((p09_rooms[564])).count)-1]=240;
   prfmsg(0x630); wld_02_d1d6(&(p09_rooms[564]));
  }
  if((((p09_rooms[743])).count)<2) {
   i=wld_02_4411(14,1)+34;
   (p09_rooms[743]).monsters[(((p09_rooms[743])).count)++]=i;
   (p09_rooms[743]).health[(((p09_rooms[743])).count)-1]=(p09_monsters[i]).health;
   prfmsg(0x67b); wld_02_d1d6(&(p09_rooms[743]));
  }
  if((((p09_rooms[773])).count)<1) {
   (p09_rooms[773]).monsters[(((p09_rooms[773])).count)++]=50;
   (p09_rooms[773]).health[(((p09_rooms[773])).count)-1]=(p09_monsters[50]).health;
   prfmsg(0x3d3); wld_02_d1d6(&(p09_rooms[773]));
  }
 }
 if((*(int near *)&abs_03_1ad5)<100) (*(int near *)&abs_03_1ad5)++;
 else { (*(int near *)&abs_03_1ad5)=0; prfmsg(0x631); wld_02_d1d6((P09_ROOM far *)((char far *)((void _seg *)&p09_segment4 + (void near *)(0x516)))); }
 for(room=0,p09_current=*(P09_RECORD far * near *)&abs_03_1ae1;room<p09_nterms;room++,(*(WLD_RECORD_OPAQUE far * near *)&abs_03_1add_b)++) {
  if((*(int far *)((char far *)(p09_current)+(0x56)))&2) {
   if(p09_current->value66>0) p09_current->value66-=10;
   if(((**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e))).kind!=1 || (**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e))).kind!=2 || (**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e))).kind!=21) && (((**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e)))).count)>0 && wld_02_4411(2,1)==1) {
    i=wld_02_4411((((**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e)))).count),1)-1;
    if((p09_monsters[(**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e))).monsters[i]]).kind>2) {
     damage=wld_02_4411(5,1)+(p09_monsters[(**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e))).monsters[i]]).damage+(p09_monsters[(**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e))).monsters[i]]).level/2-(*(int far *)((char far *)(p09_current)+(0xf9)));
     if(damage>0) {
      prfmsg(0x5e2,(p09_monsters[(**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e))).monsters[i]]).name,(p09_monsters[(**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e))).monsters[i]]).attack,damage); outprf((*(int far *)((char far *)(p09_current)+(0x54))));
      if(((*(int far *)((char far *)(p09_current)+(0x62)))-=damage)<=0) {
       prfmsg(0x59b); outprf(usrnum); (*(int far *)((char far *)(p09_current)+(0x7e)))=(*(int far *)((char far *)(p09_current)+(0x80)))=0;
       (*(int far *)((char far *)(p09_current)+(0x64)))=(*(int far *)((char far *)(p09_current)+(0x64)))-wld_02_4411(5,1);
       (*(int far *)((char far *)(p09_current)+(0x62)))=(*(int far *)((char far *)(p09_current)+(0x64)))/2;
       wld_02_d492(p09_current,getmsg(0x648)); wld_02_d52a(p09_current,((char far *)((void _seg *)&p09_segment4 + (void near *)(0x592))),getmsg(0x647));
      }
     } else { prfmsg(0x594,(p09_monsters[(**(P09_ROOM far * far *)((char far *)(p09_current)+(0x5e))).monsters[i]]).name); outprf(usrnum); }
    }
   }
   if((*(int far *)((char far *)(p09_current)+(0x68)))>0 && ((*(int far *)((char far *)(p09_current)+(0x68)))-=10)<=0) {
    if(p09_current->flags&0xc04L) { p09_current->flags&=~0xc04L; prfmsg(0x3a8); } else prfmsg(0x3a9);
    outprf((*(int far *)((char far *)(p09_current)+(0x54)))); strcpy(p09_current->name,((char far *)(p09_current)+(0x1e)));
    if((*(int far *)((char far *)(p09_current)+(0x58)))==0x3d7) (*(int far *)((char far *)(p09_current)+(0x58)))=sameas(((char far *)(p09_current)+(0x5a)),(char far *)MK_FP(_DS,abs_03_1ba6))?7:8;
    prfmsg(0x3aa,p09_current->name); wld_02_d09e();
   }
   if((*(int far *)((char far *)(p09_current)+(0x6a)))>0 && ((*(int far *)((char far *)(p09_current)+(0x6a)))-=10)<=0) {
    p09_current->flags&=0x2018L; prfmsg(0x3ae); outprf((*(int far *)((char far *)(p09_current)+(0x54)))); prfmsg(0x3af,p09_current->name); wld_02_d09e();
   }
   if(p09_current->value6c>0 && (p09_current->value6c-=10)<=0) {
    p09_current->flags&=0xfff3fc1fL; prfmsg(0x3b0); outprf((*(int far *)((char far *)(p09_current)+(0x54)))); prfmsg(0x3b1,p09_current->name); wld_02_d09e();
   }
   if(p09_current->value6e>0 && (p09_current->value6e-=10)<=0) {
    p09_current->flags&=0xffffeffdL; prfmsg(0x3b2); outprf((*(int far *)((char far *)(p09_current)+(0x54)))); prfmsg(0x3b3,p09_current->name); wld_02_d09e();
   }
  }
 }
 rtkick(10,wld_02_a207);
}
