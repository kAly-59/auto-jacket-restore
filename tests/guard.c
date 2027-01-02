/* Exercise the production wardrobe comparison directly, on plain synthetic
   clothing lists. No game, loader, or external memory is accessed. */
#include <assert.h>
#include <stdio.h>
#include "../src/ajr.c"

BOOL MS WriteFile(H f,const void*p,U32 n,U32*w,H unused){
 (void)f;(void)p;(void)unused;*w=n;return 1;
}
static struct Outfit a,b;
int main(void){
 struct Piece p={.item=0xAE054D1C,.cat=0xB82D0DBA,.derived_valid=1};
 a.body_valid=1;a.ped=123;a.ecs=7;a.n=1;a.part[0].cat=10;a.part[0].item=42;
 assert(current_signal()==0);AJR_ClothingSignalV1(2);AJR_ClothingSignalV1(99);assert(current_signal()==2);
 unsigned runs=0;
 for(unsigned role=0;role<2;role++)for(unsigned age=0;age<100;age++)for(int kind=0;kind<12;kind++)for(int busy=0;busy<2;busy++){
  a.model=role+1;p.item=0xAE054D1C+age;tick=1;defer_active(0,&a,&p);assert(hold.valid);
  for(unsigned k=0;k<age;k++){tick++;assert(!hold_step(0,&a,2,0));}
  b=a;
  switch(kind){case 1:b.ped++;break;case 2:b.ecs++;break;case 3:b.model++;break;case 4:b.body_field++;break;case 5:b.body_valid=0;break;case 6:b.part[0].item++;break;
  case 7:b.part[b.n++].cat=0xB82D0DBA;break;case 8:b.part[b.n++].cat=0xF8BB65BE;break;
  case 9:b.part[b.n++].cat=0xBCC9A791;break;case 10:for(int j=0;j<4;j++)assert(!hold_step(0,0,2,0));break;default:break;}
  int ok=kind==0||kind==9;
  assert(hold_step(0,&b,kind==11?3:1,busy)==(ok&&!busy));
  assert(hold_step(0,&b,1,0)==(ok&&busy));assert(!hold.valid);
  assert(!hold_step(0,&b,1,0));runs++;
 }
 defer_active(0,&a,&p);for(int i=0;i<7200;i++){tick++;assert(!hold_step(0,&a,2,0));}assert(hold_step(0,&a,1,0));
 printf("PASS %u combinations + 7200-tick hold\n",runs);
}
BOOL MS ReadProcessMemory(H a,const void*b,void*c,SIZE d,SIZE*e){return 0;}
