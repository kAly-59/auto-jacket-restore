/* Exercise the production wardrobe comparison directly, on plain synthetic
   clothing lists. No game, loader, or external memory is accessed. */
#include <assert.h>
#include <stdio.h>
#include "../src/ajr.c"

BOOL MS WriteFile(H f,const void*p,U32 n,U32*w,H unused){
 (void)f;(void)p;(void)unused;*w=n;return 1;
}
static struct Outfit outfit;
static struct WardrobeMemory memory;
static unsigned checks;
static void init(void){
 zero(&outfit,sizeof outfit);zero(&memory,sizeof memory);
 memory.core_n=3;
 memory.core[0]=(struct WardrobeCore){20,200};
 memory.core[1]=(struct WardrobeCore){40,400};
 memory.core[2]=(struct WardrobeCore){60,600};
}
static void add(U32 cat,U32 item){
 assert(outfit.n<MAX_PARTS);
 U32 i=outfit.n++;
 while(i&&(outfit.part[i-1].cat>cat||(outfit.part[i-1].cat==cat&&outfit.part[i-1].item>item))){
  outfit.part[i]=outfit.part[i-1];i--;
 }
 zero(&outfit.part[i],sizeof outfit.part[i]);
 outfit.part[i].cat=cat;outfit.part[i].item=item;
}
static void expect_match(int expected){
 assert(wardrobe_match_core(0,&memory,&outfit)==expected);
 checks++;
}
int main(void){
 /* All subsets of additions before, between and after base pieces. */
 const U32 added[]={10,30,50,70,80};
 for(unsigned mask=0;mask<32;mask++){
  init();for(U32 i=0;i<3;i++)add(memory.core[i].cat,memory.core[i].item);
  unsigned count=0;for(U32 i=0;i<5;i++)if(mask&(1u<<i)){add(added[i],1000+i);count++;}
  expect_match(count<=4);
  if(count<=4)assert(memory.extra_count==count);
 }
 /* Every original element can be missing, replaced, or ambiguous. */
 for(unsigned bad=0;bad<3;bad++){
  for(unsigned kind=0;kind<3;kind++){
   init();
   for(U32 i=0;i<3;i++){
    if(i!=bad||kind!=0)add(memory.core[i].cat,memory.core[i].item+(i==bad&&kind==1));
    if(i==bad&&kind==2)add(memory.core[i].cat,memory.core[i].item+1);
   }
   add(10,1000);expect_match(0);
  }
 }
 init();for(U32 i=0;i<3;i++)add(memory.core[i].cat,memory.core[i].item);
 add(10,0);expect_match(0);
 init();for(U32 i=0;i<3;i++)add(memory.core[i].cat,memory.core[i].item);
 add(10,101);add(10,102);expect_match(0);
 init();for(U32 i=0;i<3;i++)add(memory.core[i].cat,memory.core[i].item);
 add(0xD49A5421u,123);add(0xB82D0DBAu,123);add(0xF8BB65BEu,123);expect_match(1);assert(!memory.extra_count);
 init();for(U32 i=0;i<3;i++)add(memory.core[i].cat,memory.core[i].item);
 add(10,101);expect_match(1);assert(memory.extra_count==1);
 outfit.n=0;for(U32 i=0;i<3;i++)add(memory.core[i].cat,memory.core[i].item);
 expect_match(1);assert(!memory.extra_count);
 init();memory.core_n=0;add(10,1);expect_match(0);
 /* Every documented equipment category is independent of item variant.
    Also exercise the companion retry core comparison on variant changes. */
 const U32 gear[]={0xBCC9A791u,0x36F78B53u,0xA0D27180u,0x8D150D40u,
  0xB57E3AA1u,0xBC87A0F7u,0x9BD332FBu,0xE193801Eu,0xECA1A362u,
  0x1ED4D745u,0x119F1244u,0x7505EF42u,0x7A4CDFC3u,0xB8F8D0AEu};
 static struct Outfit before;
 for(U32 g=0;g<sizeof gear/sizeof gear[0];g++){
  init();for(U32 i=0;i<3;i++)add(memory.core[i].cat,memory.core[i].item);
  outfit.body_valid=1;add(gear[g],12345);expect_match(1);assert(!memory.extra_count);
  before=outfit;
  outfit.n=0;for(U32 i=0;i<3;i++)add(memory.core[i].cat,memory.core[i].item);
  add(gear[g],98765);expect_match(1);assert(!memory.extra_count);
  assert(retry_same_core(0,&before,&outfit));checks++;
  outfit.n=0;for(U32 i=0;i<3;i++)add(memory.core[i].cat,memory.core[i].item);
  expect_match(1);assert(retry_same_core(0,&before,&outfit));checks++;
  outfit.n=0;for(U32 i=0;i<3;i++)add(memory.core[i].cat,memory.core[i].item+(i==1));
  add(gear[g],45678);expect_match(0);assert(!retry_same_core(0,&before,&outfit));checks++;
 }
 init();for(U32 i=0;i<3;i++)add(memory.core[i].cat,memory.core[i].item);
 for(U32 g=0;g<sizeof gear/sizeof gear[0];g++)add(gear[g],1000+g);
 expect_match(1);assert(!memory.extra_count);
 add(10,123);add(30,124);add(50,125);add(70,126);expect_match(1);assert(memory.extra_count==4);
 add(80,127);expect_match(0);
 printf("PASS: %u direct wardrobe comparison cases\n",checks);
 return 0;
}
