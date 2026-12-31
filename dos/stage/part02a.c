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
#pragma option -Od -O1 -Z- -Oc -Og
extern char near abs_03_1c33[];  /* Data segment 3 at +0x1C33 */
extern RECORD02 far * near abs_03_1add;
extern char near abs_03_1c8f[];  /* Data segment 3 at +0x1C8F */
extern char near abs_03_1c94[];  /* Data segment 3 at +0x1C94 */
/* Process a purchase or sale using the selected shop's inventory. */
int far _loadds wld_02_32d0(int choice)
{
 void far *object;
 int i;
 if(sameas(margv[0],((char far *)MK_FP(_DS,abs_03_1c33)))) {
  if((*(RECORD02 far * near *)&abs_03_1add)->capacity<12) {
   i=0;
   do {
    if(sameas(margv[1],wld_03_14dd[i].name)) {
     int result;
     result=wld_02_445e(wld_03_14dd[i].gold,wld_03_14dd[i].silver);
     if(result==0) {prfmsg(NOGOLD);outprf(usrnum);return 0;}
     if(result==1) {
      if(wld_03_14dd[i].quantity>0) {
       prfmsg(SOLD);outprf(usrnum);
       wld_02_44dc(wld_03_14dd[i].gold,wld_03_14dd[i].silver);
       wld_03_14dd[i].quantity=wld_03_14dd[i].quantity-1;
       wld_02_e231((*(RECORD02 far * near *)&abs_03_1add),&wld_03_14dd[i]);
       return 0;
      }
      prfmsg(NOSTOCK);outprf(usrnum);return 0;
     }
    }
    i++;
   } while(i<48);
   prfmsg(COJ1);outprf(usrnum);return 0;
  }
  prfmsg(COJ2);outprf(usrnum);return 0;
 }
 if(sameas(margv[0],((char far *)MK_FP(_DS,abs_03_1c8f)))) {
  if((object=wld_02_e01f((*(RECORD02 far * near *)&abs_03_1add),margv[1]))!=0) {
   wld_02_e231((*(RECORD02 far * near *)&abs_03_1add),object);
   for(i=0;i<48;i++) {
    if(sameas(*(char far * far *)object,wld_03_14dd[i].name) && wld_03_14dd[i].type==choice) {
     if(wld_03_14dd[i].type==1) {
      if(sameas(*(char far * far *)object,(*(RECORD02 far * near *)&abs_03_1add)->weapon)) {
       prfmsg(BDISA);outprf(usrnum);return 0;
      }
     } else if(wld_03_14dd[i].type==2) {
      if(sameas(*(char far * far *)object,(*(RECORD02 far * near *)&abs_03_1add)->armor)) {
       prfmsg(BREMOV);outprf(usrnum);return 0;
      }
     }
    }
   }
  }
  i=0;
  do {
   if(sameas(margv[1],wld_03_14dd[i].name) && wld_03_14dd[i].type==choice) {
    wld_02_e505();wld_02_e60d();
    if(!wld_02_e01f((*(RECORD02 far * near *)&abs_03_1add),margv[1])) {prfmsg(YOUDONT);outprf(usrnum);return 0;}
    wld_03_14dd[i].quantity=wld_03_14dd[i].quantity+1;
    wld_02_4581(wld_03_14dd[i].gold/2,wld_03_14dd[i].silver/2);
    prfmsg(SELL);outprf(usrnum);return 0;
   }
   i++;
  }while(i<48);
  prfmsg(NOPRICE);outprf(usrnum);return 0;
 }
 if(sameas(margv[0],((char far *)MK_FP(_DS,abs_03_1c94)))) {
  btupmt(usrnum,0);
  prfmsg(STOCKHDR);outprf(usrnum);
  i=0;
  do {
   if(wld_03_14dd[i].type==choice && wld_03_14dd[i].quantity>0) {
    prfmsg(STOCKMSG,wld_02_e7ae(wld_03_14dd[i].name),wld_03_14dd[i].quantity,wld_03_14dd[i].gold,wld_03_14dd[i].silver);
    outprf(usrnum);
   }
   i++;
  }while(i<48);
  btupmt(usrnum,62);return 0;
 }
 return 1;
}
