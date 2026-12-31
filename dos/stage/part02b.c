#include <dos.h>
#include <stddef.h>
#include "../WLDMSG.H"
/* Address-based reconstruction of NE segment 2:32d0..4be9.
 * Compile twice: PART02_SHOP selects the shop translation unit; the default
 * selects all remaining functions. See build/part02/verify02.py.
 * Local optimizer settings reproduce the shop's expression reuse.
 */
int far wld_02_32d0(int choice);
int far wld_02_3b27(int choice);
int far wld_02_4791(int first, int second, int third);
typedef struct class02 {char pad[16];int level;} CLASS02;
typedef struct record02 {
 char pad0[88]; int avatar; char pad58[4]; CLASS02 far *classptr;
 int hp,maxhp; char pad66[10]; int capacity; char pad72[12]; int gold,silver;
 char pad82[6]; int state; char pad8a[52]; unsigned long xp;
 char padc2[9]; char title[54]; int kind; char pad103[16]; char weapon[20], armor[20];
} RECORD02;
extern int far wld_02_eb03(void);
extern void far srand(unsigned seed);
extern int far rand(void);
int far wld_02_4411(int,int);
extern char far * far margv[];  /* Parsed command words */
extern int far margc;  /* Number of parsed command words */
extern int far usrnum;  /* Current host channel */
extern int far sameas(char far *,char far *);
extern void far prfmsg(int,...);
extern void far outprf(int);
extern char far * far getmsg(int);
extern int far wld_02_904b(void);
extern void far wld_02_e505(void), wld_02_e60d(void);
extern void far * far wld_02_e01f(void far *,char far *);
typedef struct shop02 {
 char far *name; char pad[18]; int type,quantity,gold,silver;
} SHOP02;
extern SHOP02 far wld_03_14dd[];
extern int far wld_02_445e(int,int);
extern void far wld_02_44dc(int,int),wld_02_4581(int,int);
extern void far btupmt(int,int);
extern char far * far wld_02_e7ae(char far *);
extern void far wld_02_e231(void far *,void far *);
typedef struct item02 {char bytes[62];} ITEM02;
extern ITEM02 far wld_04_0000[];
extern void far wld_02_d492(void far *,char far *);
extern void far wld_02_d52a(void far *,ITEM02 far *,char far *);
extern void far wld_02_e231(void far *,void far *);
typedef struct user02 {char pad[213];char sex;} USER02;
extern USER02 far * far usaptr;
extern char far * far strcpy(char far *,char far *);
extern void far wld_02_e271(void far *,void far *);
/* Layout facts used by this shard, derived from instruction displacements. */
typedef char p02_record_extent[(sizeof(RECORD02)==0x13b)?1:-1];
typedef char p02_shop_stride[(sizeof(SHOP02)==30)?1:-1];
typedef char p02_item_stride[(sizeof(ITEM02)==62)?1:-1];
typedef char p02_kind_offset[(offsetof(RECORD02,kind)==0x101)?1:-1];
typedef char p02_xp_offset[(offsetof(RECORD02,xp)==0xbe)?1:-1];
int far wld_02_3a85(void);
int far wld_02_3aa0(void);
int far wld_02_3abb(void);
int far wld_02_3ad6(void);
int far wld_02_3af1(void);
int far wld_02_3b0c(void);
int far wld_02_4749(void);
int far wld_02_476d(void);
int far wld_02_32d0(int choice);
int far wld_02_46ef(void);
int far wld_02_489f(void);
int far wld_02_49ba(void);
int far wld_02_4ad2(void);
int far wld_02_3a1b(void);
int far wld_02_3709(void);
int far wld_02_4791(int first,int second,int third);
int far wld_02_3b27(int choice);
int far wld_02_4411(int sides, int count);
int far wld_02_445e(int gold, int silver);
void far wld_02_44dc(int gold, int silver);
void far wld_02_4581(int gold, int silver);
void far wld_02_45f1(int amount);
int far wld_02_4630(int gold,int item);
#pragma option -k-
extern char near abs_03_1c9a[];  /* Data segment 3 at +0x1C9A */
extern char near abs_03_1c9f[];  /* Data segment 3 at +0x1C9F */
extern char near abs_03_1ca5[];  /* Data segment 3 at +0x1CA5 */
extern char near abs_03_1ca8[];  /* Data segment 3 at +0x1CA8 */
extern char near abs_03_1cae[];  /* Data segment 3 at +0x1CAE */
extern char near abs_03_1cb6[];  /* Data segment 3 at +0x1CB6 */
extern char near abs_03_1cbb[];  /* Data segment 3 at +0x1CBB */
extern char near abs_03_1cc4[];  /* Data segment 3 at +0x1CC4 */
extern char near abs_03_1ccb[];  /* Data segment 3 at +0x1CCB */
extern char near abs_03_1cd3[];  /* Data segment 3 at +0x1CD3 */
extern char near abs_03_1cdc[];  /* Data segment 3 at +0x1CDC */
extern char near abs_03_1ce6[];  /* Data segment 3 at +0x1CE6 */
extern char near abs_03_1cee[];  /* Data segment 3 at +0x1CEE */
extern char near abs_03_1cf7[];  /* Data segment 3 at +0x1CF7 */
extern char near abs_03_1cfd[];  /* Data segment 3 at +0x1CFD */
extern RECORD02 far * near abs_03_1add;
/* Show the sign or route the player to the named destination. */
int far _loadds wld_02_3709(void)
{
 register int item, found;
 found=1;
 if(wld_02_904b()) {
  wld_02_e505(); wld_02_e60d();
  if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1c9a)))) {
   prfmsg(TELELOC); outprf(usrnum); return 0;
  }
 }
 if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1c9f))) && sameas(margv[2],((char far *)MK_FP(_DS,abs_03_1ca5))) && sameas(margv[3],((char far *)MK_FP(_DS,abs_03_1ca8)))) item=0xe8;
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1cae))) && sameas(margv[2],((char far *)MK_FP(_DS,abs_03_1cb6)))) item=0xf6;
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1cbb))) && sameas(margv[2],((char far *)MK_FP(_DS,abs_03_1cc4)))) item=0x100;
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1ccb))) && sameas(margv[2],((char far *)MK_FP(_DS,abs_03_1cb6)))) item=0x102;
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1cd3))) && sameas(margv[2],((char far *)MK_FP(_DS,abs_03_1cb6)))) item=0x104;
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1cdc))) && sameas(margv[2],((char far *)MK_FP(_DS,abs_03_1cb6)))) item=0xf8;
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1ce6))) && sameas(margv[2],((char far *)MK_FP(_DS,abs_03_1cb6)))) item=0x106;
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1cee)))) item=0x3;
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1cf7)))) item=0x1ed;
 else if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1cfd)))) item=0x13e;
 else found=0;
 if(found) {
  wld_02_d492((*(RECORD02 far * near *)&abs_03_1add),getmsg(TELEP));
  wld_02_d52a((*(RECORD02 far * near *)&abs_03_1add),&wld_04_0000[item],getmsg(TELPRT));
  return 0;
 }
 return 1;
}
#pragma option -k-
extern char near abs_03_1d07[];  /* Data segment 3 at +0x1D07 */
/* Handle a recall request at the ruins. */
int far _loadds wld_02_3a1b(void)
{
 if(sameas(margv[0],((char far *)MK_FP(_DS,abs_03_1d07)))) {
  wld_02_d492((*(RECORD02 far * near *)&abs_03_1add),getmsg(TELPRT1));
  wld_02_d52a((*(RECORD02 far * near *)&abs_03_1add),&wld_04_0000[3],getmsg(TELPRT));
  return 0;
 }
 return 1;
}
#pragma option -k
/* Apply character creation choice 1 for this location. */
int far _loadds wld_02_3a85(void)
{
    int result;
    result = wld_02_3b27(1);
    return result;
}
#pragma option -k
/* Apply character creation choice 2 for this location. */
int far _loadds wld_02_3aa0(void)
{
    int result;
    result = wld_02_3b27(2);
    return result;
}
#pragma option -k
/* Apply character creation choice 3 for this location. */
int far _loadds wld_02_3abb(void)
{
    int result;
    result = wld_02_3b27(3);
    return result;
}
#pragma option -k
/* Apply character creation choice 4 for this location. */
int far _loadds wld_02_3ad6(void)
{
    int result;
    result = wld_02_3b27(4);
    return result;
}
#pragma option -k
/* Apply character creation choice 5 for this location. */
int far _loadds wld_02_3af1(void)
{
    int result;
    result = wld_02_3b27(5);
    return result;
}
#pragma option -k
/* Apply character creation choice 6 for this location. */
int far _loadds wld_02_3b0c(void)
{
    int result;
    result = wld_02_3b27(6);
    return result;
}
#pragma option -k
extern char near abs_03_1d0e[];  /* Data segment 3 at +0x1D0E */
extern char near abs_03_1d13[];  /* Data segment 3 at +0x1D13 */
extern char near abs_03_1d19[];  /* Data segment 3 at +0x1D19 */
extern char near abs_03_1d20[];  /* Data segment 3 at +0x1D20 */
extern char near abs_03_1d26[];  /* Data segment 3 at +0x1D26 */
extern char near abs_03_1d2f[];  /* Data segment 3 at +0x1D2F */
extern char near abs_03_1d37[];  /* Data segment 3 at +0x1D37 */
extern char near abs_03_1d3e[];  /* Data segment 3 at +0x1D3E */
extern char near abs_03_1d44[];  /* Data segment 3 at +0x1D44 */
extern char near abs_03_1d4a[];  /* Data segment 3 at +0x1D4A */
/* Apply the character creation choice for this location. */
int far _loadds wld_02_3b27(int choice)
{
 /* The original leaves this local unset unless a threshold passes. */
 register int eligible;
 if(sameas(margv[0],((char far *)MK_FP(_DS,abs_03_1d0e))) && sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1d13)))) {
  if((*(RECORD02 far * near *)&abs_03_1add)->state>1) {prfmsg(ALRDYCH);outprf(usrnum);return 0;}
  if(choice==1) {
   (*(RECORD02 far * near *)&abs_03_1add)->avatar=usaptr->sex=='M'?19:20;
   strcpy((*(RECORD02 far * near *)&abs_03_1add)->title,((char far *)MK_FP(_DS,abs_03_1d19)));
   (*(RECORD02 far * near *)&abs_03_1add)->state=1; (*(RECORD02 far * near *)&abs_03_1add)->kind=1;
  }
  if(choice==2) {
   (*(RECORD02 far * near *)&abs_03_1add)->avatar=usaptr->sex=='M'?9:10;
   strcpy((*(RECORD02 far * near *)&abs_03_1add)->title,((char far *)MK_FP(_DS,abs_03_1d20)));
   (*(RECORD02 far * near *)&abs_03_1add)->state=1; (*(RECORD02 far * near *)&abs_03_1add)->kind=2;
  }
  if(choice==3) {
   (*(RECORD02 far * near *)&abs_03_1add)->avatar=usaptr->sex=='M'?17:18;
   strcpy((*(RECORD02 far * near *)&abs_03_1add)->title,((char far *)MK_FP(_DS,abs_03_1d26)));
   (*(RECORD02 far * near *)&abs_03_1add)->state=1; (*(RECORD02 far * near *)&abs_03_1add)->kind=3;
   prfmsg(INCANT);outprf(usrnum);
  }
  if(choice==4) {
   (*(RECORD02 far * near *)&abs_03_1add)->avatar=usaptr->sex=='M'?15:16;
   strcpy((*(RECORD02 far * near *)&abs_03_1add)->title,((char far *)MK_FP(_DS,abs_03_1d2f)));
   (*(RECORD02 far * near *)&abs_03_1add)->state=1; (*(RECORD02 far * near *)&abs_03_1add)->kind=4;
  }
  if(choice==5) {
   (*(RECORD02 far * near *)&abs_03_1add)->avatar=usaptr->sex=='M'?11:12;
   strcpy((*(RECORD02 far * near *)&abs_03_1add)->title,((char far *)MK_FP(_DS,abs_03_1d37)));
   (*(RECORD02 far * near *)&abs_03_1add)->state=1; (*(RECORD02 far * near *)&abs_03_1add)->kind=5;
  }
  if(choice==6) {
   (*(RECORD02 far * near *)&abs_03_1add)->avatar=usaptr->sex=='M'?13:14;
   strcpy((*(RECORD02 far * near *)&abs_03_1add)->title,((char far *)MK_FP(_DS,abs_03_1d3e)));
   (*(RECORD02 far * near *)&abs_03_1add)->state=1; (*(RECORD02 far * near *)&abs_03_1add)->kind=6;
  }
  prfmsg(ACCEPT,(*(RECORD02 far * near *)&abs_03_1add)->title);outprf(usrnum);return 0;
 }
 if(sameas(margv[0],((char far *)MK_FP(_DS,abs_03_1d44))) && sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1d4a)))) {
  if((*(RECORD02 far * near *)&abs_03_1add)->state==2 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=500UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==3 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=1000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==4 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=2000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==5 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=3000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==6 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=4000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==7 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=5000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==8 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=7500UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==9 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=10000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==10 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=15000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==11 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=20000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==12 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=30000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==13 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=50000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==14 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=75000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==15 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=125000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==16 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=200000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==17 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=300000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==18 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=400000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==19 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=500000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==20 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=600000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==21 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=700000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==22 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=800000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==23 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=900000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==24 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=1000000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==25 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=1100000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==26 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=1200000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==27 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=1300000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==28 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=1400000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==29 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=1500000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==30 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=1600000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==31 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=1700000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==32 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=1800000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==33 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=1900000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==34 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=2000000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==35 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=2100000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==36 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=2200000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==37 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=2300000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==38 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=2400000UL) eligible=1;
  if((*(RECORD02 far * near *)&abs_03_1add)->state==39 && (*(RECORD02 far * near *)&abs_03_1add)->xp>=2500000UL) eligible=1;
  if(eligible==1 && (*(RECORD02 far * near *)&abs_03_1add)->kind==choice) {
   (*(RECORD02 far * near *)&abs_03_1add)->state++;
   (*(RECORD02 far * near *)&abs_03_1add)->maxhp= (*(RECORD02 far * near *)&abs_03_1add)->maxhp+wld_02_4411(3,5);
   prfmsg(UPLEVEL,(*(RECORD02 far * near *)&abs_03_1add)->state);outprf(usrnum);return 0;
  }
  prfmsg(NOUPLVL);outprf(usrnum);return 0;
 }
 return 1;
}
#pragma option -k
/* Roll the requested dice and return their sum. */
int far _loadds wld_02_4411(int sides, int count)
{
 int roll, seed;
 register int i, total;
 total=0;
 if(sides<1) return 0;
 seed=wld_02_eb03();
 srand(seed);
 i=0;
 if(i<count) do {
  roll=rand()%sides+1;
  total+=roll;
  i++;
 } while(i<count);
 return total;
}
#pragma option -k
/* Make change between gold and silver when checking a price. */
int far _loadds wld_02_445e(int gold, int silver)
{
 int changed=0;
 if((*(RECORD02 far * near *)&abs_03_1add)->silver<silver && (*(RECORD02 far * near *)&abs_03_1add)->gold>0) {
  (*(RECORD02 far * near *)&abs_03_1add)->gold--; (*(RECORD02 far * near *)&abs_03_1add)->silver+=100; changed=1;
 }
 if((*(RECORD02 far * near *)&abs_03_1add)->gold>=gold) {
  if(changed==1) {(*(RECORD02 far * near *)&abs_03_1add)->gold++; (*(RECORD02 far * near *)&abs_03_1add)->silver-=100;}
  return 1;
 }
 if(changed==1) {(*(RECORD02 far * near *)&abs_03_1add)->gold++; (*(RECORD02 far * near *)&abs_03_1add)->silver-=100;}
 return 0;
}
#pragma option -k
/* Deduct the payment from the character's coin balances. */
void far _loadds wld_02_44dc(int gold, int silver)
{
 int shortage;
 if((*(RECORD02 far * near *)&abs_03_1add)->silver<silver) {
  (*(RECORD02 far * near *)&abs_03_1add)->gold=(*(RECORD02 far * near *)&abs_03_1add)->gold-1; (*(RECORD02 far * near *)&abs_03_1add)->silver=(*(RECORD02 far * near *)&abs_03_1add)->silver+100;
 }
 (*(RECORD02 far * near *)&abs_03_1add)->gold=(*(RECORD02 far * near *)&abs_03_1add)->gold-gold;
 shortage=(*(RECORD02 far * near *)&abs_03_1add)->gold * -1;
 if((*(RECORD02 far * near *)&abs_03_1add)->gold<0) {
  (*(RECORD02 far * near *)&abs_03_1add)->silver=(*(RECORD02 far * near *)&abs_03_1add)->silver-shortage*100;
  (*(RECORD02 far * near *)&abs_03_1add)->gold=0;
 }
 (*(RECORD02 far * near *)&abs_03_1add)->silver=(*(RECORD02 far * near *)&abs_03_1add)->silver-silver;
}
#pragma option -k
/* Credit the character's gold and silver balances. */
void far _loadds wld_02_4581(int gold, int silver)
{
 if(gold+(*(RECORD02 far * near *)&abs_03_1add)->gold>9999) (*(RECORD02 far * near *)&abs_03_1add)->gold=9999;
 else (*(RECORD02 far * near *)&abs_03_1add)->gold=(*(RECORD02 far * near *)&abs_03_1add)->gold+gold;
 if(silver+(*(RECORD02 far * near *)&abs_03_1add)->silver>9999) (*(RECORD02 far * near *)&abs_03_1add)->silver=9999;
 else (*(RECORD02 far * near *)&abs_03_1add)->silver=(*(RECORD02 far * near *)&abs_03_1add)->silver+silver;
}
#pragma option -k
/* Add healing to the character's current hit points. */
void far _loadds wld_02_45f1(int amount)
{
 (*(RECORD02 far * near *)&abs_03_1add)->hp=(amount+(*(RECORD02 far * near *)&abs_03_1add)->hp>(*(RECORD02 far * near *)&abs_03_1add)->maxhp)?(*(RECORD02 far * near *)&abs_03_1add)->maxhp:(*(RECORD02 far * near *)&abs_03_1add)->hp+amount;
}
#pragma option -k
/* Resolve item and gold rewards and report what the player found. */
int far _loadds wld_02_4630(int gold,int item)
{
 if(gold==0 && item==0) {prfmsg(NOTHING);}
 else {
  if(item>0) {
   if((*(RECORD02 far * near *)&abs_03_1add)->classptr->level>=6) prfmsg(MNOHOLD);
   else {
    wld_02_e271((*(RECORD02 far * near *)&abs_03_1add)->classptr,&wld_03_14dd[item]);
    prfmsg(MNDRP,wld_03_14dd[item].name);
   }
  }
  if(gold>0) {
   item=wld_02_4411(gold,1);
   prfmsg(FOUNDGLD,item);
   wld_02_4581(item,0);
  }
 }
 outprf(usrnum); return 0;
}
#pragma option -k-
/* Show the island sign when the player examines it. */
int far _loadds wld_02_46ef(void)
{
 if(wld_02_904b()) {
  wld_02_e505(); wld_02_e60d();
  if(sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1c9a)))) {
   prfmsg(ISLSGN); outprf(usrnum); return 0;
  }
 }
 return 1;
}
#pragma option -k
/* Pass the upper cliff's messages and destination to the shared handler. */
int far _loadds wld_02_4749(void)
{
    int result;
    result = wld_02_4791(1363, 1372, 645);
    return result;
}
#pragma option -k
/* Use the lower cliff's messages and destination for the return trip. */
int far _loadds wld_02_476d(void)
{
    int result;
    result = wld_02_4791(1362, 1371, 606);
    return result;
}
#pragma option -k
extern char near abs_03_1d4d[];  /* Data segment 3 at +0x1D4D */
extern char near abs_03_1d51[];  /* Data segment 3 at +0x1D51 */
/* Match shop request. */
int far _loadds wld_02_4791(int first,int second,int third)
{
 void far *item;  /* Item being processed */
 if(sameas(margv[0],((char far *)MK_FP(_DS,abs_03_1d4d))) && sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1d51)))) {
  if((item=wld_02_e01f((*(RECORD02 far * near *)&abs_03_1add),margv[1]))!=0) {
   wld_02_e231((*(RECORD02 far * near *)&abs_03_1add),item);
   prfmsg(USEROPE); outprf(usrnum);
   wld_02_d492((*(RECORD02 far * near *)&abs_03_1add),getmsg(first));
   wld_02_d52a((*(RECORD02 far * near *)&abs_03_1add),&wld_04_0000[third],getmsg(second));
   return 0;
  }
  prfmsg(NOHAVE); outprf(usrnum); return 0;
 }
 return 1;
}
#pragma option -k-
extern char near abs_03_1d5b[];  /* Data segment 3 at +0x1D5B */
extern char near abs_03_1d61[];  /* Data segment 3 at +0x1D61 */
extern char near abs_03_1d67[];  /* Data segment 3 at +0x1D67 */
/* Describe altar 1 and check the stone offered by the player. */
int far _loadds wld_02_489f(void)
{
 if(margc>1) {
  wld_02_e505(); wld_02_e60d();
  if(wld_02_904b() ) {
   if(!sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1d5b)))) return 1;
   prfmsg(ALTAR1); outprf(usrnum); return 0;
  } else if(sameas(margv[0],((char far *)MK_FP(_DS,abs_03_1d61))) &&
      sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1d67))) && (*(RECORD02 far * near *)&abs_03_1add)->state==1) {
    if(wld_02_e01f((*(RECORD02 far * near *)&abs_03_1add),margv[1])) {
     if((*(RECORD02 far * near *)&abs_03_1add)->kind==2) {
      prfmsg(SOLVED); outprf(usrnum); (*(RECORD02 far * near *)&abs_03_1add)->state++; return 0;
     }
     prfmsg(WRNGALT); outprf(usrnum); return 0;
    } else {prfmsg(NOSTONE); outprf(usrnum); return 0;}
   }
 }
 return 1;
}
#pragma option -k-
/* Describe altar 2 and check the stone offered by the player. */
int far _loadds wld_02_49ba(void)
{
 if(margc>1) {
  wld_02_e505(); wld_02_e60d();
  if(wld_02_904b() && sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1d5b)))) {
    prfmsg(ALTAR2); outprf(usrnum); return 0;
  }
   if(sameas(margv[0],((char far *)MK_FP(_DS,abs_03_1d61))) &&
      sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1d67))) && (*(RECORD02 far * near *)&abs_03_1add)->state==1) {
    if(wld_02_e01f((*(RECORD02 far * near *)&abs_03_1add),margv[1])) {
     if((*(RECORD02 far * near *)&abs_03_1add)->kind==5) {
      prfmsg(SOLVED); outprf(usrnum); (*(RECORD02 far * near *)&abs_03_1add)->state++; return 0;
     }
     prfmsg(WRNGALT); outprf(usrnum); return 0;
    } else {prfmsg(NOSTONE); outprf(usrnum); return 0;}
   }
 }
 return 1;
}
#pragma option -k-
/* Describe altar 3 and check the stone offered by the player. */
int far _loadds wld_02_4ad2(void)
{
 if(margc>1) {
  wld_02_e505(); wld_02_e60d();
  if(wld_02_904b() && sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1d5b)))) {
    prfmsg(ALTAR3); outprf(usrnum); return 0;
  }
   if(sameas(margv[0],((char far *)MK_FP(_DS,abs_03_1d61))) &&
      sameas(margv[1],((char far *)MK_FP(_DS,abs_03_1d67))) && (*(RECORD02 far * near *)&abs_03_1add)->state==1) {
    if(wld_02_e01f((*(RECORD02 far * near *)&abs_03_1add),margv[1])) {
     if((*(RECORD02 far * near *)&abs_03_1add)->kind==3) {
      prfmsg(SOLVED); outprf(usrnum); (*(RECORD02 far * near *)&abs_03_1add)->state++; return 0;
     }
     prfmsg(WRNGALT); outprf(usrnum); return 0;
    } else {prfmsg(NOSTONE); outprf(usrnum); return 0;}
   }
 }
 return 1;
}
