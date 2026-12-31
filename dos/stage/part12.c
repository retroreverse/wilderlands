#include "gcomm.h"
#include "majorbbs.h"
#include <ctype.h>
#include <dos.h>
#include "../WLDMSG.H"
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
extern int far margc;  /* Number of parsed command words */
extern int far usrnum;  /* Current host channel */
extern int far nterms;  /* Number of host channels */
extern char far * far margv[], * far margn[];
extern struct user far * far usrptr;  /* Host state for the current user */
typedef struct R R;
typedef struct L L;
struct L { char far *name; char pad04[2]; int (far *check)(void); char pad0a[2]; R far *head; int count; unsigned char items[12]; char pad1e[8]; unsigned char skills[6]; int exits[6]; int skill_count; };
struct R { char pad00[0x1e]; char name[0x32]; R far *next; int terminal; unsigned flags; char pad58[6]; L far *location; char pad62[14]; int count; char pad72[0x18]; L far *inventory[12]; unsigned long mask; char padbe[0x7d]; };
typedef struct Item { char far *name; char pad04[26]; } Item;
typedef struct Skill { char far *name; char pad04[30]; } Skill;
typedef struct Command { char far *name; void (far *run)(void); int permission; } Command;
extern Item far item_names[];
extern Skill far skill_names[];
extern char near str_0x1b01[];
extern char near str_0x1b24[];
extern char near str_0x1b5c[];
extern char near str_0x1ca5[];
extern char near str_0x1d10[];
extern char near str_0x1e94[];
extern char near str_0x2022[];
extern char near str_0x2174[];
extern char near str_0x2263[];
extern char near str_0x2267[];
extern char near str_0x226d[];
extern char near str_0xa1[];
extern char near str_0xa2[];
/* Translation-unit context for same-segment calls. These two existing
 * routines are outside part12 and are excluded from its function count. */
/* Translate character flags into the mask observers must match. */
long far _loadds wld_02_d430(long flags) {
 long mask;
 if(flags&0x800L) mask=0L;
 else if(flags&0x400L) mask=0x1000L;
 else if(flags&4L) mask=0x1002L;
 else mask=16L;
 return mask;
}
extern R far * near current_record;
extern R far * near abs_03_1add;
/* Flush the message to everyone in the room except the actor. */
void far _loadds wld_02_d09e(void) {
 R far *p;
 for(p=(*(R far * near *)&abs_03_1add)->location->head;p;p=p->next) if(p!=current_record) outprf(p->terminal);
 clrprf();
}
extern R far * near abs_03_1a7d;
/* Start scanning at the head of the room's occupant list. */
void far _loadds wld_02_deed(R far *r) { (*(R far * near *)&abs_03_1a7d)=r->location->head; }
/* Advance to the next visible player. */
R far * far _loadds wld_02_df0f(R far *r) {
 R far *p;
 while((*(R far * near *)&abs_03_1a7d)) {
  p=(*(R far * near *)&abs_03_1a7d); (*(R far * near *)&abs_03_1a7d)=(*(R far * near *)&abs_03_1a7d)->next;
  if(p!=r) { if(!(p->mask&4L) || (r->mask&2L)) return p; }
 }
 return 0;
}
/* Count characters linked to the room. */
int far _loadds wld_02_df83(L far *l) {
 R far *p; int n;
 p=l->head; for(n=0;p;n++) p=p->next;
 return n;
}
#pragma option -k-
/* Restore spaces between words after the command verb. */
void far _loadds wld_02_dfc1(void) { int i; for(i=1;i<margc-1;i++) *margn[i]=' '; }
#pragma option -k-
/* Restore spaces in the trailing phrase starting at argument three. */
void far _loadds wld_02_dff0(void) { int i; for(i=3;i<margc-1;i++) *margn[i]=' '; }
#pragma option -k
/* Take the matching item out of the pack and fill its slot from the end. */
L far * far _loadds wld_02_e01f(R far *r,char far *s) {
 register int i,n; L far * far *p; L far *found; int last;
 i=0; p=r->inventory;
 n=r->count;
 if(i<n) do { if(sameto(s,(*p)->name)) {
  found=*p; if((last=n-1)!=i) *p=r->inventory[last]; r->count--; return found;
 } p++; i++; } while(i<n);
 return 0;
}
/* Take a matching room item and close the gap with the last entry. */
Item far * far _loadds wld_02_e0c1(L far *l,char far *s) {
 register int i,n; unsigned char far *p; Item far *found;
 i=0; p=l->items;
 n=l->count;
 if(i<n) do { if(sameto(s,item_names[p[i]].name)) {
  found=&item_names[p[i]]; if(n-1!=i) l->items[i]=l->items[n-1]; l->count--; return found;
 } i++; } while(i<n);
 return 0;
}
/* Remove a named monster and compact the two parallel slot arrays. */
Skill far * far _loadds wld_02_e167(L far *l,char far *s) {
 register int i,n; unsigned char far *p; Skill far *found; int last;
 i=0; p=l->skills;
 n=l->skill_count;
 if(i<n) do { if(sameto(s,skill_names[p[i]].name)) {
  found=&skill_names[p[i]]; if((last=n-1)!=i) { l->skills[i]=l->skills[n-1]; l->exits[i]=l->exits[last]; }
  l->skill_count--; return found;
 } i++; } while(i<n);
 return 0;
}
/* Append an item to the pack unless all twelve slots are occupied. */
int far _loadds wld_02_e231(R far *r,L far *l) {
 if(r->count>=12) return 0;
 r->inventory[r->count++]=l; return 1;
}
/* Append the catalog index to the room's twelve item slots. */
int far _loadds wld_02_e271(L far *l,Item far *p) {
 if(l->count>=12) return 0;
 l->items[l->count++]=p-item_names; return 1;
}
/* Append a monster ID and its associated value if a slot is free. */
int far _loadds wld_02_e2b8(L far *l,int id,int value) {
 if(l->skill_count>=6) return 0;
 l->skills[l->skill_count++]=id;
 (*(R far * near *)&abs_03_1add)->location->exits[(*(R far * near *)&abs_03_1add)->location->skill_count-1]=value; return 1;
}
/* Look in the pack and then the room, putting the matched item back. */
void far * far _loadds wld_02_e310(char far *s) {
 void far *p;
 if((p=wld_02_e01f((*(R far * near *)&abs_03_1add),s))==0) {
  if((p=wld_02_e0c1((*(R far * near *)&abs_03_1add)->location,s))==0) return 0;
  wld_02_e271((*(R far * near *)&abs_03_1add)->location,p);
 } else wld_02_e231((*(R far * near *)&abs_03_1add),p);
 return p;
}
/* Match a name against visible occupants of the current room. */
R far * far _loadds wld_02_e398(char far *s) {
 R far *p;
 for(p=(*(R far * near *)&abs_03_1add)->location->head;p;p=p->next)
  if((wld_02_d430(p->mask)&(*(R far * near *)&abs_03_1add)->mask) && sameto(s,p->name)) return p;
 return 0;
}
/* Look up a named monster without removing it from the room. */
Skill far * far _loadds wld_02_e41e(L far *l,char far *s) {
 register int i,n; unsigned char far *p; Skill far *found;
 i=0; p=l->skills;
 n=l->skill_count;
 if(i<n) do { if(sameto(s,skill_names[p[i]].name)) { found=&skill_names[p[i]]; return (Skill far *)MK_FP(FP_SEG(skill_names),FP_OFF(found)); } i++; } while(i<n);
 return 0;
}
extern R far * near abs_03_1ae1;
/* Find an active player by exact name across all terminals. */
R far * far _loadds wld_02_e4a4(char far *s) {
 int i=0; R far *p=(*(R far * near *)&abs_03_1ae1);
 for(;i<nterms;i++,p++) if((p->flags&2) && sameas(s,(char far *)p)) return p;
 return 0;
}
#pragma option -k-
/* Remove articles and compact the parsed argument list. */
void far _loadds wld_02_e505(void) {
 int i;
 for(i=0;i<margc-1;i++) if(sameas(margv[i],str_0x2263) || sameas(margv[i],str_0x1b24) || sameas(margv[i],str_0x1b5c)) {
  *margn[i]=' '; --margc;
  movmem(&margv[i+1],&margv[i],(margc-i)*sizeof(char far *));
  movmem(&margn[i+1],&margn[i],(margc-i)*sizeof(char far *));
 }
}
#pragma option -k-
/* Remove prepositions and compact the parsed argument list. */
void far _loadds wld_02_e60d(void) {
 int i;
 for(i=0;i<margc-1;i++) if(sameas(margv[i],str_0x1b01) || sameas(margv[i],str_0x1d10) || sameas(margv[i],str_0x2174) || sameas(margv[i],str_0x1e94) || sameas(margv[i],str_0x1ca5) || sameas(margv[i],str_0x2267) || sameas(margv[i],str_0x226d)) {
  *margn[i]=' '; --margc;
  movmem(&margv[i+1],&margv[i],(margc-i)*sizeof(char far *));
  movmem(&margn[i+1],&margn[i],(margc-i)*sizeof(char far *));
 }
}
#pragma option -k
/* Prepare the command text for display with an initial capital. */
char far * far _loadds wld_02_e7ae(char far *s) {
 char far *p;
 *str_0xa1=toupper((unsigned char)*s); p=str_0xa2;
 while(*++s) *p++=tolower((unsigned char)*s);
 *p=0; return str_0xa1;
}
/* Send the selected catalog entry to the current caller. */
void far _loadds wld_02_e807(int n) { btuxmt(usrnum,getmsg(n)); }
/* Find the command table entry for the player's verb. */
Command far * far _loadds wld_02_e830(char far *s,Command far *table,int n) {
 volatile int c; Command far *lo=table,*mid,*hi=table+(n-1);
 while((unsigned)lo<=(unsigned)hi) {
  mid=lo+(hi-lo)/2;
  if((c=strcmp(s,mid->name))<0) { if(mid==lo) break; hi=mid-1; }
  else if(c>0) { if(mid==hi) break; lo=mid+1; }
  else return mid;
 }
 return 0;
}
extern Command near command_table[];
/* Call the handler selected by the command table. */
void far _loadds wld_02_e911(void) {
 Command far *cmd; char far *p;
 if(margc==0) {
  if(usrptr->flags&0x8000L) prf(str_0x2022); else prfmsg(TYHELP);
  outprf(usrnum); return;
 }
 for(p=margv[0];*p;p++) *p=tolower((unsigned char)*p);
 if(!(*(R far * near *)&abs_03_1add)->location->check()) return;
 do {
 if((cmd=wld_02_e830(margv[0],command_table,337))!=0) {
  if(cmd->permission && !hasmkey(5)) { prfmsg(MUSTBL); howbuy(); outprf(usrnum); return; }
  if(cmd->permission==3 && !(usrptr->flags&0x40L)) {
   prfmsg(HEYGIV); break;
  }
  cmd->run(); return;
 }
 switch(margc) {
  case 1: prfmsg(HEYGIV); break;
  case 2: prfmsg(WHYTHT,margv[0],margv[1]); break;
  case 3: prfmsg(WHAGAB); break;
  case 4: prfmsg(SEREXP,margv[0],margv[1],margv[2],margv[3]); break;
  default: prfmsg(UHHUH); break;
 }
 } while(0);
 outprf(usrnum); prfmsg(LOOKCN,(*(R far * near *)&abs_03_1add)->name+0x14); wld_02_d09e();
}
#pragma option -k-
extern unsigned near abs_03_0df3;
/* Advance the 16-bit state using the linear congruential recurrence. */
void far _loadds wld_02_eb03(void) {
 (*(unsigned near *)&abs_03_0df3)=(unsigned)((*(unsigned near *)&abs_03_0df3)*0xf5abL+0x367);
}
