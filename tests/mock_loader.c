#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <assert.h>
#include <setjmp.h>
static jmp_buf session_exit;static int session_stopped;
typedef unsigned short W;
#define MS __attribute__((ms_abi))
static char logbuf[32768];
static char logfile[2048];
static unsigned used, opened, closed, mode, slept, late_start, transient_run;
/* Independent exact Darner runtime fixture from the supplied test log. */
static const unsigned char darner_run[3][128]={
 {0x41,0x57,0x41,0x56,0x41,0x54,0x56,0x57,0x55,0x53,0x48,0x83,0xec,0x30,0x48,0x8b,0x41,0x08,0x48,0x89,0xce,0x65,0x48,0x8b,0x0c,0x25,0x58,0x00,0x00,0x00,0x4c,0x89,0xcb,0x44,0x89,0xc5,0x49,0x89,0xd6,0x44,0x8b,0xb8,0x48,0x03,0x00,0x00,0x8b,0x05,0xe8,0x6b,0x02,0x03,0x48,0x8b,0x04,0xc1,0x80,0xb8,0x08,0x00,0x00,0x00,0x00,0x75,0x05,0xe8,0x3e,0x9a,0x7f,0x01,0x65,0x48,0x8b,0x04,0x25,0x58,0x00,0x00,0x00,0x48,0x8b,0x00,0x80,0xb8,0x48,0x0f,0x00,0x00,0x00,0x75,0x51,0x65,0x48,0x8b,0x04,0x25,0x58,0x00,0x00,0x00,0x48,0x8b,0x00,0xc6,0x80,0x48,0x0f,0x00,0x00,0x01,0x65,0x48,0x8b,0x04,0x25,0x58,0x00,0x00,0x00,0x48,0x8b,0x0d,0xf2,0xf9,0xad,0x05,0x48,0x8b},
 {0x00,0x48,0x8d,0x90,0x30,0x0b,0x00,0x00,0x48,0x89,0xc8,0xf0,0x48,0x0f,0xb1,0x15,0xdc,0xf9,0xad,0x05,0x48,0x39,0xc1,0x75,0xd5,0x65,0x48,0x8b,0x04,0x25,0x58,0x00,0x00,0x00,0x48,0x8b,0x00,0x48,0x89,0x88,0x40,0x0f,0x00,0x00,0x65,0x48,0x8b,0x04,0x25,0x58,0x00,0x00,0x00,0x48,0x8b,0xbc,0x24,0x90,0x00,0x00,0x00,0x48,0x8b,0x00,0x44,0x89,0xb8,0x38,0x0f,0x00,0x00,0x41,0x8b,0x16,0x85,0xd2,0x0f,0x88,0xc3,0x00,0x00,0x00,0xff,0x46,0x60,0x48,0x8b,0x46,0x48,0x48,0x83,0xc0,0x38,0x48,0x3b,0x46,0x58,0x72,0x01,0xcc,0x4c,0x8b,0xbe,0x90,0x00,0x00,0x00,0x41,0x89,0xec,0x48,0x89,0xda,0x49,0xc1,0xe4,0x03,0x4d,0x89,0xe0,0x4c,0x89,0xf9,0xe8,0x50,0xe5,0x15,0x02},
 {0x4c,0x01,0xa6,0x90,0x00,0x00,0x00,0x48,0x89,0xf1,0x45,0x8b,0x06,0x49,0x8b,0x56,0x08,0xe8,0x6a,0x03,0x00,0x00,0x48,0x8b,0x46,0x48,0x48,0x8b,0x5e,0x50,0x48,0x89,0xf1,0x48,0x89,0x46,0x50,0x65,0x48,0x8b,0x04,0x25,0x58,0x00,0x00,0x00,0x4c,0x8b,0x30,0x4d,0x8b,0xa6,0x78,0x14,0x00,0x00,0x49,0x89,0xb6,0x78,0x14,0x00,0x00,0xe8,0xec,0x04,0x00,0x00,0x4d,0x89,0xa6,0x78,0x14,0x00,0x00,0x48,0x89,0x5e,0x50,0x48,0x8b,0x86,0x90,0x00,0x00,0x00,0x4c,0x29,0xf8,0x74,0x35,0x80,0x7e,0x10,0x02,0x75,0x2f,0x8b,0x94,0x24,0x98,0x00,0x00,0x00,0x48,0x89,0xc1,0x48,0xc1,0xf9,0x03,0x48,0x39,0xd1,0x4c,0x8d,0x04,0xd5,0x00,0x00,0x00,0x00,0x48,0x89,0xf9,0x4c,0x89,0xfa}
};
static unsigned darner_fixture,lmb_fixture,lmb_entry_reads;
static const unsigned char lmb_run0[128]={0x41,0x57,0x41,0x56,0x41,0x54,0x56,0x57,0x55,0x53,0x48,0x83,0xec,0x30,0x48,0x8b,0x41,0x08,0x48,0x89,0xce,0x65,0x48,0x8b,0x0c,0x25,0x58,0x00,0x00,0x00,0x4c,0x89,0xcb,0x44,0x89,0xc5,0x49,0x89,0xd6,0x44,0x8b,0xb8,0x48,0x03,0x00,0x00,0x8b,0x05,0xe8,0x6b,0x02,0x03,0x48,0x8b,0x04,0xc1,0xeb,0x0c,0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00,0x0f,0x1f,0x00,0xe8,0xa5,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x48,0x8b,0x00,0x80,0xb8,0x48,0x0f,0x00,0x00,0x00,0x75,0x51,0xe8,0x90,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x48,0x8b,0x00,0xc6,0x80,0x48,0x0f,0x00,0x00,0x01,0xe8,0x7d,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x48,0x8b,0x0d,0xf2,0xf9,0xad,0x05,0x48,0x8b};

static unsigned (MS *pending)(void*); static void *pending_arg;
static unsigned MS GetModuleFileNameW(void *h,W *b,unsigned cap) {
 const char *s=h?"C:\\Vodka\\mods\\AutoJacketRestore.dll":"C:\\Vodka\\vodka.exe";
 unsigned n=strlen(s); assert(n<cap); for(unsigned i=0;i<=n;i++)b[i]=(unsigned char)s[i];return n;
}
static void *MS CreateFileW(const W *s,unsigned a,unsigned share,void *sa,unsigned mode,unsigned attr,void *t){
 unsigned i=0; for(;s[i];i++)logfile[i]=(char)s[i];logfile[i]=0;assert(a==0x40000000 && mode==2);opened++;return (void *)0x1234;
}
static int MS WriteFile(void *f,const char *p,unsigned n,unsigned *written,void *o){
 assert(f==(void *)0x1234 && used+n<sizeof(logbuf));memcpy(logbuf+used,p,n);used+=n;logbuf[used]=0;*written=n;return 1;
}
static int MS CloseHandle(void *h){assert(h==(void *)0x1234 || h==(void *)0x44);closed++;return 1;}
static int MS DisableThreadLibraryCalls(void *h){assert(h);return 1;}
static void MS OutputDebugStringA(const char *s){puts(s);}

static unsigned conflict_fixture,variant_fixture,late_profile_fixture,common_fixture,accessory_fixture,accessory_reads,retry_fixture,retry_last_request_build,rapid_fixture,observation_fixture,first_equip_tick,last_request_tick;
static void *MS GetModuleHandleW(const W *s){
 if(s&&(*s=='A'||*s=='J'))return conflict_fixture==1||(conflict_fixture==2&&slept>=6)?(void*)0x180000000ULL:0;
 return mode==2?0:(void*)0x140000000ULL;
}
static int MS GetModuleHandleExW(unsigned flags,const W *addr,void **out){assert(flags==5&&addr);*out=(void*)1;return 1;}
static void *MS CreateThread(void *a,uint64_t sz,unsigned (MS *fn)(void*),void *arg,unsigned fl,unsigned *id){assert(!a&&!sz&&!fl&&!id);pending=fn;pending_arg=arg;return (void*)0x44;}

#define BASE 0x140000000ULL
#define RUN (BASE+0x03DE1F10)
#define BUILDER (BASE+0x01A67930)
#define RESIDENT (BASE+0x019E4DD0)
#define REQUEST (BASE+0x007A0E80)
#define EQUIP (BASE+0x019E4E60)
#define CTX 0x160110000ULL
#define THREAD 0x160120000ULL
static const uint64_t slot_rvas[]={0x0654FDA8,0x0654FE68,0x065604B8,0x06560578};
static unsigned calls,builds,residencies,requests,equips,in_dispatch,probe_unstable_reads,partner_equips,active_equips;
static unsigned female_case(void){return mode==55||mode==66||mode==70||(mode==56&&slept>=20&&slept<40);}
static uint64_t *slot_ptr(unsigned i){return (uint64_t*)(BASE+slot_rvas[i]);}
static uint64_t MS fake_run(uint64_t a,uint64_t b,uint64_t c,uint64_t d,uint64_t e,uint64_t f){assert(a==CTX&&b==2&&c==3&&d==4&&e==5&&f==6);calls++;return 0x123456789abcdef0ULL;}
/* Accessories already worn before the first armor cycle, then removed
   during the rearmed cycle. Unknown clothing removals must still fail closed. */
static unsigned removal_category_override,removal_item_variant;
static int removal_fixture(void){return rapid_fixture>=18&&rapid_fixture<=23;}
static unsigned removal_category(void){
 if(removal_category_override)return removal_category_override;
 return rapid_fixture==19||rapid_fixture==23?0x36F78B53:rapid_fixture==20?0x0F93A781:0xBCC9A791;
}
static int removal_present(unsigned cut,unsigned end){
 return removal_fixture()&&(slept<cut||((rapid_fixture==22||rapid_fixture==23)&&slept>=end));
}
static unsigned job_gender(void){if(rapid_fixture==11)return active_equips<2;if(rapid_fixture==13)return 0;return mode==67?(builds==0):mode==68?(builds!=0):female_case();}
static unsigned char *MS fake_builder(unsigned char *buf,uint32_t item,uint32_t gender,uint32_t pack){assert(item==0x1234abcd&&gender==job_gender()&&pack==(variant_fixture==2?0x12345678:0x44e21c90));builds++;memcpy(buf,&item,4);memcpy(buf+4,&pack,4);buf[8]=(gender<<4)|1;buf[9]=4;buf[10]=3;buf[11]=mode==41?0:255;return buf;}
static unsigned char MS fake_resident(const unsigned char *buf){assert(buf[0]==0xcd&&buf[1]==0xab&&buf[8]==((rapid_fixture==11?active_equips<2:rapid_fixture==13?0:mode==67?builds==1:mode==68?builds==2:female_case())?0x11:1)&&buf[9]==4&&buf[10]==15&&buf[11]==255);residencies++;if(retry_fixture&&mode>=69)return retry_fixture==4?retry_last_request_build==builds:requests>0;if(retry_fixture==19&&mode==67)return builds==1||requests>0;return mode==45||mode==50?0:mode==47||mode==49?requests>0:1;}
static void check_empty(const unsigned char*p){assert(((uintptr_t)p&15)==0);for(int i=0;i<32;i++)assert(!p[i]);}
static void MS fake_request(unsigned char*out,const unsigned char*key,uint32_t flags,const float*pos,const unsigned char*d,const unsigned char*f){assert(flags==0&&((uintptr_t)pos&15)==0&&key[10]==15);check_empty(d);check_empty(f);requests++;last_request_tick=slept;if(retry_fixture)retry_last_request_build=builds;if(mode!=50&&retry_fixture!=14)memcpy(out,key,12);}
static unsigned char MS fake_equip(void*ped,unsigned char*key,unsigned char m,uint64_t stamp,const unsigned char*d,const unsigned char*f){assert(key[10]==15&&m==1&&stamp==0);
 if(mode==67||mode==68){
  if(ped==(void*)0x160000000ULL){assert(key[8]==1);partner_equips++;}
  else {assert(ped==(void*)0x160200000ULL&&key[8]==0x11);active_equips++;}
 }else if(mode>=69)assert(ped==(void*)(rapid_fixture==13?0x160000000ULL:0x160000100ULL));else assert(ped==(void*)0x160000000ULL);
 check_empty(d);check_empty(f);if(!equips)first_equip_tick=slept;equips++;return mode!=48&&!(mode==53&&equips==1);}
static void page(uint64_t a){void *p=(void*)(a&~4095ULL);void *r=mmap(p,4096,PROT_READ|PROT_WRITE|PROT_EXEC,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE,-1,0);if(r!=p)assert(r==MAP_FAILED);}
static void stub(uint64_t a,void *f){page(a);unsigned char *p=(void*)a;p[0]=0x48;p[1]=0xb8;memcpy(p+2,&f,8);p[10]=0xff;p[11]=0xe0;}
static void setup(void){if(mode<38)return;for(unsigned i=0;i<4;i++){uint64_t *v=slot_ptr(i);page((uint64_t)(v-17));page((uint64_t)v);for(unsigned j=0;j<17;j++)v[j-17L]=BASE+0x1000+j*16;*v=RUN;}if(mode==39)*slot_ptr(1)=BASE+0x1234;stub(RUN,fake_run);stub(BUILDER,fake_builder);stub(RESIDENT,fake_resident);stub(REQUEST,fake_request);stub(EQUIP,fake_equip);}
static int MS VirtualProtect(void *p,uint64_t n,unsigned prot,unsigned *old){assert(n==8);*old=prot==4?2:4;return !(mode==40&&p==slot_ptr(1)&&prot==4);}
static void MS Sleep(unsigned ms){assert(ms==2000||ms==500);slept++;if(slept==700){session_stopped=1;longjmp(session_exit,1);}if(mode>=38&&*slot_ptr(0)!=RUN){typedef uint64_t(MS *Fn)(uint64_t,uint64_t,uint64_t,uint64_t,uint64_t,uint64_t);in_dispatch=1;assert(((Fn)*slot_ptr(0))(CTX,2,3,4,5,6)==0x123456789abcdef0ULL);in_dispatch=0;}}

static uint64_t MS VirtualQuery(const void *p,void *out,uint64_t n){(void)p;(void)out;(void)n;return 0;}
static void rel(unsigned char *b,unsigned off,unsigned dest){uint32_t x=dest-(0x00FE83B0+off+7);memcpy(b+off+3,&x,4);}
static int MS ReadProcessMemory(void *proc,const void *ptr,void *out,uint64_t n,uint64_t *got){
 assert(proc==(void*)-1);*got=0;uint64_t a=(uintptr_t)ptr; if(mode==2||a<0x140000000ULL)return 0; if(mode>=69&&a>=0x160000100ULL&&a<0x160000200ULL){
 if(slept<12)return 0;a=0x160200000ULL+(a-0x160000100ULL);
 }uint64_t r=a-0x140000000ULL;
 unsigned char bytes[208]={0}; unsigned elapsed=slept>=late_start?slept-late_start:0;unsigned phase=elapsed<4?0:elapsed<10?1:2; if(mode>=52)phase=slept<20?phase:slept<24?0:slept<30?1:slept<40?2:slept<44?0:slept<50?1:2;unsigned cycle=slept<20?1:slept<40?2:3;if(mode==54){phase=slept<40?phase:slept<640?0:slept<650?1:2;cycle=slept<20?1:slept<40?2:3;}int worn=(mode==47&&equips)||(mode>=52&&equips>=cycle&&!(mode==53&&cycle==1));if(rapid_fixture&&mode<57){phase=slept<4?0:slept<10?1:slept<(rapid_fixture==4?50:14)?2:slept<(rapid_fixture==4?54:18)?1:2;if(rapid_fixture==5&&slept>=22&&slept<26)phase=1;worn=equips>=(rapid_fixture==5?3:2);}
 uint64_t v=0;uint32_t w=0;uint16_t h=0;
 if(common_fixture&&r==0x02778753){const unsigned char expected[]={ 0x21,0xd0,0x4c,0x8b,0x1d,0x94,0xd3,0x11,0x05,0x48,0x6b,0xd0,0x38 };if(n!=sizeof expected)return 0;memcpy(out,expected,n);*got=n;return 1;}
 if(common_fixture&&r==0x04ecce30){const unsigned char expected[]={ 0x8b,0x0d,0xa6,0x8c,0x9c,0x02,0x48,0x8b,0x05,0xab,0x8c,0x9c,0x02,0x41,0x89,0xca,0x44,0x8d,0x49,0x01,0x45,0x21,0xc2,0x46,0x8b,0x14,0x90,0x45 };if(n!=sizeof expected)return 0;memcpy(out,expected,n);*got=n;return 1;}
 if(common_fixture&&r==0x039997c2){const unsigned char expected[]={ 0x41,0x8b,0x85,0x8c,0x01,0x00,0x00 };if(n!=sizeof expected)return 0;memcpy(out,expected,n);*got=n;return 1;}
 if(common_fixture&&r==0x039997d5){const unsigned char expected[]={ 0x45,0x8b,0xb5,0x74,0x02,0x00,0x00,0x49,0x8b,0x9d,0x90,0x01,0x00,0x00,0x49,0x8b,0xad,0x78,0x02,0x00,0x00 };if(n!=sizeof expected)return 0;memcpy(out,expected,n);*got=n;return 1;}
 if(common_fixture&&r==0x02778784){const unsigned char expected[]={ 0x49,0x89,0x7c,0x13,0x18,0x4d,0x89,0x4c,0x13,0x20,0x49,0x89,0x74,0x13,0x28 };if(n!=sizeof expected)return 0;memcpy(out,expected,n);*got=n;return 1;}
 if(common_fixture&&r==0x0399981d){const unsigned char expected[]={ 0x8b,0x03,0x4c,0x89,0xf9,0x49,0x89,0xed,0x41,0x39,0x45,0x50 };if(n!=sizeof expected)return 0;memcpy(out,expected,n);*got=n;return 1;}
 if(accessory_fixture&&mode>=67&&!in_dispatch){
  if(accessory_fixture==12&&slept==27&&a==0x160030400ULL+0x160&&n==4)return 0;
  if(a==0x160030800ULL+0x160&&n==4){
   if((accessory_fixture==1&&slept==27)||(accessory_fixture==4&&slept>=27&&slept<=45)||
      (accessory_fixture==6&&slept>=28&&slept<=30)||(accessory_fixture==7&&(slept==26||slept==28))||
      (accessory_fixture==8&&slept>=26&&slept<=31))return 0;
   if(accessory_fixture==3&&slept==27&&++accessory_reads>=5)return 0;
  }
  if(accessory_fixture==2&&slept==27&&a==0x160030400ULL+0x160&&n==4)return 0;
 }
 if(observation_fixture&&mode>=69){
  unsigned ap=slept<25?0:slept<30?1:2;
  int gear=ap!=2||((observation_fixture==1||observation_fixture==2)&&equips>=2)||
   (observation_fixture==2&&equips==1&&slept==first_equip_tick)||
   (observation_fixture==4&&equips)||(observation_fixture==7&&equips&&slept>=first_equip_tick+2);
  unsigned item=ap==1?0x4567abcd:observation_fixture==4&&equips?0x9999abcd:0x1234abcd;
  if(observation_fixture==6&&equips&&slept>=first_equip_tick+10&&slept<=first_equip_tick+14&&a==0x160030800ULL+0x160&&n==4)return 0;
  if(a==0x160030800ULL+0x160&&n==4){w=gear?2:1;memcpy(bytes,&w,4);goto probe_read_done;}
  if(a==0x160220000ULL&&n==8){v=0x160270000ULL;memcpy(bytes,&v,8);goto probe_read_done;}
  if(a==0x160270050ULL&&n==8){w=observation_fixture==5&&equips?0x81:0x80;memcpy(bytes,&w,4);w=0x34596CE1;memcpy(bytes+4,&w,4);goto probe_read_done;}
  if(a==0x160220028ULL&&n==8&&gear){v=0x160230000ULL;memcpy(bytes,&v,8);goto probe_read_done;}
  if(a==0x160220030ULL&&n==8&&gear){v=0x160240000ULL;memcpy(bytes,&v,8);goto probe_read_done;}
  if(a==0x160230050ULL&&n==8){w=item;memcpy(bytes,&w,4);w=ap==1?0xF8BB65BE:0xB82D0DBA;memcpy(bytes+4,&w,4);goto probe_read_done;}
  if(a>=0x160240000ULL&&a<0x16024002cULL){uint32_t fields[11]={item,0x44e21c90,0x44e21c90,ap==1?0xF8BB65BE:0xB82D0DBA};unsigned off=a-0x160240000ULL;memcpy(bytes,(unsigned char*)fields+off,n);goto probe_read_done;}
 }
 if(((rapid_fixture==7||rapid_fixture==8||rapid_fixture==9||rapid_fixture==12||(rapid_fixture>=14&&rapid_fixture<=17)||removal_fixture())&&mode>=69)||(rapid_fixture==11&&mode==67)){
  unsigned ap=slept<25?0:slept<30?1:rapid_fixture==12?2:slept<(rapid_fixture==11?36:34)?2:slept<(rapid_fixture==11?40:38)?1:2;
  int gear=ap!=2||(rapid_fixture==11?active_equips>=2:equips>=(rapid_fixture==12?1:2));
  int extra=(rapid_fixture>=14&&rapid_fixture<=17&&slept>=36&&(rapid_fixture!=15||slept<38))||removal_present(36,38);
  if(a==0x160030800ULL+0x160&&n==4){w=(gear?2:1)+extra;memcpy(bytes,&w,4);goto probe_read_done;}
  if(extra&&a==(gear?0x160220050ULL:0x160220028ULL)&&n==8){v=0x160260000ULL;memcpy(bytes,&v,8);goto probe_read_done;}
  if(extra&&a==0x160260050ULL&&n==8){w=0x43212345+(removal_fixture()?removal_item_variant:0);memcpy(bytes,&w,4);w=removal_fixture()?removal_category():rapid_fixture==17?0x34596CE1:0x0F93A781;memcpy(bytes+4,&w,4);goto probe_read_done;}
  if(a==0x160220000ULL&&n==8){v=0x160270000ULL;memcpy(bytes,&v,8);goto probe_read_done;}
  if(a==0x160270050ULL&&n==8){w=(((rapid_fixture==16||rapid_fixture==21)&&slept>=36)||(rapid_fixture==8&&slept>=34)||(rapid_fixture==9&&slept>=36))?0x81:0x80;memcpy(bytes,&w,4);w=removal_fixture()?0xBD42380E:0x34596CE1;memcpy(bytes+4,&w,4);goto probe_read_done;}
  if(a==0x160220028ULL&&n==8&&gear){v=0x160230000ULL;memcpy(bytes,&v,8);goto probe_read_done;}
  if(a==0x160220030ULL&&n==8&&gear){v=0x160240000ULL;memcpy(bytes,&v,8);goto probe_read_done;}
  if(a==0x160230050ULL&&n==8){w=ap==0||ap==2?0x1234abcd:0x4567abcd;memcpy(bytes,&w,4);w=ap==1?0xF8BB65BE:0xB82D0DBA;memcpy(bytes+4,&w,4);goto probe_read_done;}
  if(a>=0x160240000ULL&&a<0x16024002cULL){uint32_t fields[11]={ap==1?0x4567abcd:0x1234abcd,0x44e21c90,0x44e21c90,ap==1?0xF8BB65BE:0xB82D0DBA};unsigned off=a-0x160240000ULL;memcpy(bytes,(unsigned char*)fields+off,n);goto probe_read_done;}
 }
 if(retry_fixture&&mode>=69){
  int changed=retry_fixture==10?slept>=31:requests>0;
  int extra=(retry_fixture==7||retry_fixture==13||retry_fixture==14||retry_fixture==15)?0:retry_fixture==2?!changed:retry_fixture==3||retry_fixture==11?1:retry_fixture==4?(requests&1):changed;
  if(retry_fixture==9&&requests&&slept<=33&&a==0x160030800ULL+0x160&&n==4)return 0;
  if(a==0x160030800ULL+0x160&&n==4){w=extra?2:1;memcpy(bytes,&w,4);goto probe_read_done;}
  if(a==0x160220028ULL&&n==8&&extra){v=0x160260000ULL;memcpy(bytes,&v,8);goto probe_read_done;}
  if(a==0x160260050ULL&&n==8&&extra){w=(retry_fixture==3&&changed)?0x23456789:0x12345678;memcpy(bytes,&w,4);w=retry_fixture==5?0xB7174333:retry_fixture==16?0x9925C067:retry_fixture==17?0xAA762282:retry_fixture==18?0xBF718B3A:0xD49A5421;memcpy(bytes+4,&w,4);goto probe_read_done;}
  if(a==0x16020009cULL&&n==4&&retry_fixture==6&&changed){w=0x60003;memcpy(bytes,&w,4);goto probe_read_done;}
  if(a==0x160200028ULL&&n==8&&retry_fixture==7&&changed)return 0;
 }
 if(retry_fixture==19&&mode==67&&requests&&builds==2&&slept==last_request_tick+1&&a==0x160030400ULL+0x160&&n==4)return 0;
 if(mode>=57){
  int second=mode<69&&slept>=20 && !(mode==60 && slept>=50);
  phase=0; worn=0;
  if(rapid_fixture==13&&a>=0x160030400ULL&&a<0x160090000ULL){phase=slept<25?0:slept<30?1:2;worn=equips>0;}
  if(second && a>=0x160030400ULL && a<0x160090000ULL){
   phase=slept<25?0:slept<30?1:rapid_fixture==11&&slept>=36&&slept<40?1:2;worn=(mode==67||mode==68)?partner_equips>0:equips>0;
  }
  /* A stable second entity with its own ECS entry and clothing storage. */
  if(r==0x0AB56E38 && n==8){v=((rapid_fixture==12||rapid_fixture==13)&&slept>=27)?0x160000100ULL:(accessory_fixture==10&&slept==27)?0x160000008ULL:(mode==63&&in_dispatch&&slept>=31)?0x160000000ULL:second?0x160200000ULL:0x160000000ULL;memcpy(bytes,&v,8);goto probe_read_done;}
  if(a==0x16000009cULL && n==4 && ((mode==58 && second)||(mode==62&&in_dispatch&&slept>=31))){w=0x60003;memcpy(bytes,&w,4);goto probe_read_done;}
  if(a==0x160000028ULL&&n==8&&mode==64&&in_dispatch&&slept>=31){goto probe_read_done;}
  if(a==0x160030400ULL+0x160&&n==4&&mode==65&&second&&slept<25){w=1;memcpy(bytes,&w,4);goto probe_read_done;}
  if((mode==67||mode==68)&&a==0x160200028ULL&&n==8){v=0x160250000ULL;memcpy(bytes,&v,8);goto probe_read_done;}
  if(mode>=69&&(a>=0x160090000ULL&&a<0x160090300ULL||a>=0x160210000ULL&&a<0x160210300ULL)){
   int is_partner=a>=0x160210000ULL;unsigned off=a-(is_partner?0x160210000ULL:0x160090000ULL);
   unsigned role=is_partner?(mode==70?2:1):(mode==70?1:2);
   if((mode==71&&is_partner)||(mode==74&&!is_partner)||(mode==73&&is_partner&&in_dispatch&&slept>=31))role=0;
   uint32_t hash=role==1?0x2fe5af54:role==2?0x257e5bac:0xdeadbeef;
   if(off==0x110&&n==12){for(int j=0;j<3;j++)memcpy(bytes+j*4,&hash,4);goto probe_read_done;}
   if(off==0x170&&n==8){uint32_t pair[2]={role==1?0xff31a8c6:0x2b161c68,role==1?0xd058819f:0x072b3ff4};memcpy(bytes,pair,8);goto probe_read_done;}
   if(off==0x218&&n==4){memcpy(bytes,&hash,4);goto probe_read_done;}
   if(off==0x25c&&n==4){w=role==1?0x1f1bec15:0x080b4e9b;memcpy(bytes,&w,4);goto probe_read_done;}
   if(off==0x264&&n==4){w=(is_partner&&mode==70)?0x12345678:0xF6A70676;memcpy(bytes,&w,4);goto probe_read_done;}
  }
  if((mode==72&&slept>=12)||(accessory_fixture==9&&slept==27)){
   if(a==0x160000230ULL&&n==1){bytes[0]=3;goto probe_read_done;}
   if(a==0x16000029cULL&&n==4){w=0x60003;memcpy(bytes,&w,4);goto probe_read_done;}
   if(a==0x160000220ULL&&n==8){v=0x160210000ULL;memcpy(bytes,&v,8);goto probe_read_done;}
  }
  if(mode>=69&&a==0x160200028ULL&&n==8){v=0x160250000ULL;memcpy(bytes,&v,8);goto probe_read_done;}
  if(a==0x160200030ULL && n==1){bytes[0]=3;goto probe_read_done;}
  if(a==0x16020009cULL && n==4){w=accessory_fixture==5&&slept==27?0x60003:0x60002;memcpy(bytes,&w,4);goto probe_read_done;}
  if(a==0x160200020ULL && n==8){v=0x160210000ULL;memcpy(bytes,&v,8);goto probe_read_done;}
  if(a==0x160210264ULL && n==4){w=0x12345678;memcpy(bytes,&w,4);goto probe_read_done;}
  if(a==0x160010000ULL+2*(2*77+0x12) && n==2){h=2;memcpy(bytes,&h,2);goto probe_read_done;}
  if(a==0x160030800ULL+0x160 && n==4){w=1;memcpy(bytes,&w,4);goto probe_read_done;}
  if(a==0x160030800ULL+0x168 && n==8){v=0x160220000ULL;memcpy(bytes,&v,8);goto probe_read_done;}
  if(a==0x160220000ULL && n==8){v=0x160230000ULL;memcpy(bytes,&v,8);goto probe_read_done;}
  if((mode==67||mode==68||mode>=69)&&a==0x160230050ULL&&n==8){
   unsigned ap=slept<25?0:slept<(mode==67||mode>=69?30:31)?1:2;
   if(retry_fixture==11&&requests)ap=1;
   if(retry_fixture==12&&requests){w=0x9999abcd;memcpy(bytes,&w,4);w=0xB82D0DBA;memcpy(bytes+4,&w,4);goto probe_read_done;}
   w=ap==0||(mode>=69?((retry_fixture==8||retry_fixture==15)?0:equips):active_equips)?0x1234abcd:ap==1?0x4567abcd:(retry_fixture==13&&requests?0x81:0x80);memcpy(bytes,&w,4);
   w=ap==0||(mode>=69?((retry_fixture==8||retry_fixture==15)?0:equips):active_equips)?0xB82D0DBA:ap==1?0xF8BB65BE:0x34596CE1;memcpy(bytes+4,&w,4);goto probe_read_done;
  }
  if((mode==67||mode==68||mode>=69)&&a==0x160220008ULL&&n==8){v=0x160240000ULL;memcpy(bytes,&v,8);goto probe_read_done;}
  if((mode==67||mode==68||mode>=69)&&a==0x16023003cULL&&n==4){w=0x44e21c90;memcpy(bytes,&w,4);goto probe_read_done;}
  if((mode==67||mode==68||mode>=69)&&a>=0x160240000ULL&&a<0x16024002cULL){
   unsigned ap=slept<25?0:slept<(mode==67||mode>=69?30:31)?1:2;
   uint32_t fields[11]={ap==0||(mode>=69?((retry_fixture==8||retry_fixture==15)?0:equips):active_equips)?0x1234abcd:0x4567abcd,0x44e21c90,0x44e21c90,ap==0||(mode>=69?((retry_fixture==8||retry_fixture==15)?0:equips):active_equips)?0xB82D0DBA:0xF8BB65BE};
   unsigned off=a-0x160240000ULL;if(off+n>44)return 0;memcpy(bytes,(unsigned char*)fields+off,n);goto probe_read_done;
  }
  if(a==0x160230050ULL && n==8){w=0x33333333;memcpy(bytes,&w,4);w=0xB82D0DBA;memcpy(bytes+4,&w,4);goto probe_read_done;}
  if(a==0x160050150ULL && n==8 && mode==59 && second){
   w=(++probe_unstable_reads&1)?0x1234abcd:0x4321abcd;
   memcpy(bytes,&w,4);w=0xB82D0DBA;memcpy(bytes+4,&w,4);goto probe_read_done;
  }
  if(a==0x160030400ULL+0x160 && mode==59 && second){w=2;memcpy(bytes,&w,4);goto probe_read_done;}
 }
 if(mode>=38 && a==CTX&&n==8){v=(uint64_t)(slot_ptr(0)-17);memcpy(bytes,&v,8);}
 else if(mode>=38&&a==CTX+8&&n==8){v=THREAD;memcpy(bytes,&v,8);}
 else if(mode>=38&&a==THREAD+0x344&&n==1){bytes[0]=mode==42?1:2;}
 else if(mode>=38&&(n==8||n==144)&&(r==slot_rvas[0]||r==slot_rvas[1]||r==slot_rvas[2]||r==slot_rvas[3]||r==slot_rvas[0]-0x88||r==slot_rvas[1]-0x88||r==slot_rvas[2]-0x88||r==slot_rvas[3]-0x88)){memcpy(bytes,(void*)a,n);}
 else if(r==0&&n==64){bytes[0]='M';bytes[1]='Z';bytes[60]=0x80;}
 else if(r==0x80&&n==88){uint32_t t=1794606036,sz=0x10000000;bytes[0]='P';bytes[1]='E';bytes[4]=0x64;bytes[5]=0x86;memcpy(bytes+8,&t,4);bytes[24]=0x0b;bytes[25]=2;memcpy(bytes+80,&sz,4);}
 else if(r==0x80&&n==24&&mode>=36){bytes[0]='P';bytes[1]='E';bytes[4]=0x64;bytes[5]=0x86;bytes[6]=2;bytes[20]=0xf0;}
 else if(r==0x188&&n==40&&mode>=36){memcpy(bytes,".text",5);w=0x04000000;memcpy(bytes+8,&w,4);w=0x1000;memcpy(bytes+12,&w,4);}
 else if(r==0x1b0&&n==40&&mode>=36){memcpy(bytes,".rdata",6);w=208;memcpy(bytes+8,&w,4);w=0x08000000;memcpy(bytes+12,&w,4);}
 else if(r==0x08000000&&(n==208||n==144)&&mode>=36){for(unsigned j=0;j<17;j++){v=mode==37&&j>=10?0:0x140001000ULL+16*j;memcpy(bytes+8*j,&v,8);}v=0x143DE1F10ULL;memcpy(bytes+136,&v,8);}
 else if(r==0x05172940){unsigned char x[]={0xC5,0xF8,0x57,0xC0,0x48,0x89,0xCA,0xC5,0xF8,0x11,0x01,0x48,0x8B,0x0D,0xE6,0x44,0x9E,0x05,0x48,0x85,0xC9,0x74,0x0B,0x41,0xB8,2,0,0,0,0xE9,0xBE,0x3B,0x13,0xFB};memcpy(bytes,x,sizeof x);}
 else if(r==0x00FE83B0){unsigned char x[]={0x89,0xC8,0x25,0,0,0x3E,0,0x3D,0,0,6,0,0x75,0x3a,0x81,0xe1,0xff,0xff,1,0,0x0f,0xaf,0x0d,0,0,0,0,0x48,0x8b,5,0,0,0,0,0x83,0xc1,0x12,0x0f,0xb7,0x04,0x48,0x48,0x3d,0xff,0xff,0,0,0x74,0x12,0x48,0x8b,0x0d,0,0,0,0,0x48,0x0f,0xaf,0x81,0x28,1,0,0,0x48,0x03,0x81,0x20,1,0,0,0xc3};memcpy(bytes,x,sizeof x);rel(bytes,20,0x0ABBEECC);rel(bytes,27,0x0ABBEED8);rel(bytes,49,0x0ABBEEE8);if(mode==1)bytes[20]=0;}
 else if(r==0x01A67930&&n==128){unsigned char sig[]={0x56,0x57,0x55,0x53,0x48,0x83,0xec,0x28,0x44,0x89,0xc0,0x44,0x89,0xc5,0x89,0x11,0x44,0x89,0x49,0x04,0x66,0xc7,0x41,0x09,0x00,0x03,0x48,0x89,0xce,0xc6,0x41,0x0b,0xff,0x44,0x89,0xcf,0x89,0xd3,0xc0,0xe0,0x04,0x40,0x80,0xe5,0x0f,0xfe,0xc0,0x88,0x41,0x08,0x89,0xe9,0xe8,0x57,0x00,0x3e,0x02,0x84,0xc0,0x75,0x2d,0x89,0xe9,0x89,0xda,0xe8,0x0a,0xff,0xff,0xff,0x84,0xc0,0x74,0x20,0x85,0xff,0x75,0x0c,0xbf,0x90,0x1c,0xe2,0x44,0xc7,0x46,0x04,0x90,0x1c,0xe2,0x44,0x89,0xe9,0x89,0xda,0x41,0x89,0xf8,0xe8,0xaa,0xff,0x3d,0x02,0x84,0xc0,0x75,0x08,0x48,0x89,0xf1,0xe8,0x7e,0x0e,0x78,0x03,0x48,0x89,0xf1,0xe8,0xc6,0x94,0xd3,0xfe,0x48,0x89,0xf0,0x48,0x83,0xc4};memcpy(bytes,sig,sizeof sig);if(mode==13)bytes[0]^=1;}
 else if(r==0x01A679B0&&n==6){unsigned char sig[]={0x28,0x5b,0x5d,0x5f,0x5e,0xc3};memcpy(bytes,sig,sizeof sig);if(mode==13)bytes[0]^=1;}
 else if(r==0x02F800E0&&n==68){unsigned char sig[]={0x41,0x57,0x41,0x56,0x56,0x57,0x55,0x53,0x48,0x81,0xec,0x58,0x01,0x00,0x00,0x48,0x8b,0x41,0x20,0x48,0x89,0xcf,0x4c,0x89,0xce,0x44,0x89,0xc3,0x89,0xd5,0x44,0x8b,0xb0,0x64,0x02,0x00,0x00,0x44,0x89,0xf1,0xe8,0xd3,0xd8,0xf2,0x01,0x34,0x01,0x4c,0x8d,0x7c,0x24,0x34,0x89,0xea,0x41,0x89,0xd9,0x4c,0x89,0xf9,0x41,0x89,0xc0,0xe8,0x0c,0x78,0xae,0xfe};memcpy(bytes,sig,sizeof sig);if(mode==13)bytes[0]^=1;}
 else if(r==0x04EAD9E0&&n==33){unsigned char sig[]={0x48,0x83,0xec,0x28,0xe8,0x07,0x00,0x00,0x00,0x34,0x01,0x48,0x83,0xc4,0x28,0xc3,0x85,0xc9,0x0f,0x95,0xc2,0x81,0xf9,0x76,0x06,0xa7,0xf6,0x0f,0x95,0xc0,0x20,0xd0,0xc3};memcpy(bytes,sig,sizeof sig);if(mode==13)bytes[0]^=1;}
 
 else if(r==0x00065FB0&&n==22){unsigned char sig[]={0x0f,0xb6,0xc1,0x48,0x8d,0x0c,0x40,0xc1,0xe1,0x04,0x48,0x03,0x0d,0xff,0x06,0xaf,0x0a,0xe9,0x9a,0xe4,0xdb,0x03};memcpy(bytes,sig,sizeof sig);if(mode==15)bytes[0]^=1;}
 else if(r==0x03E24460&&n==128){unsigned char sig[]={0x56,0x57,0x53,0x80,0x79,0x28,0x01,0x0f,0x85,0xb1,0x00,0x00,0x00,0x8b,0x41,0x18,0x48,0x85,0xc0,0x74,0x70,0x41,0x89,0xd1,0x4c,0x8b,0x41,0x20,0x41,0x89,0xd2,0x44,0x8d,0x58,0xff,0x41,0x80,0xe1,0x7f,0x41,0xc1,0xea,0x07,0xc4,0xc1,0x79,0x6e,0xc1,0xc4,0xe2,0x79,0x78,0xc0,0x45,0x21,0xda,0x49,0x69,0xf2,0xd0,0x00,0x00,0x00,0xc4,0xc1,0x79,0x6f,0x0c,0x30,0xc5,0xf1,0x74,0xd0,0xc5,0x79,0xd7,0xca,0x45,0x85,0xc9,0x74,0x20,0x4c,0x01,0xc6,0x41,0x0f,0xb7,0xf9,0x48,0x83,0xc6,0x10,0xf3,0x44,0x0f,0xbc,0xcf,0x4b,0x8d,0x1c,0x49,0x39,0x14,0x9e,0x74,0x6d,0xc4,0xe2,0x40,0xf3,0xcf,0x75,0xeb,0xc4,0xe2,0x71,0x08,0xc9,0xc5,0x79,0xd7,0xc9,0x45,0x85,0xc9,0x75,0x09};memcpy(bytes,sig,sizeof sig);if(mode==23)bytes[0]^=1;}
 else if(r==0x03E244E0&&n==128){unsigned char sig[]={0x41,0xff,0xc2,0xeb,0xb0,0x4c,0x8b,0x41,0x20,0x41,0x89,0xc1,0x41,0xc1,0xe1,0x04,0x44,0x89,0xca,0x25,0xff,0xff,0xff,0x0f,0x41,0x83,0xe1,0x0f,0xc1,0xea,0x04,0x48,0x69,0xc0,0xd0,0x00,0x00,0x00,0x41,0xc1,0xe1,0x02,0x48,0x69,0xd2,0xd0,0x00,0x00,0x00,0x47,0x8d,0x0c,0x49,0x4e,0x8d,0x14,0x0a,0x49,0x39,0xc2,0x75,0x04,0x31,0xc0,0xeb,0x12,0x4a,0x8d,0x44,0x0a,0x10,0x41,0x8b,0x44,0x00,0x04,0x48,0x6b,0xc0,0x58,0x48,0x03,0x41,0x10,0x5b,0x5f,0x5e,0xc3,0x41,0xc1,0xe2,0x04,0x45,0x09,0xd1,0x41,0x83,0xf9,0xff,0x74,0xa4,0x89,0xc2,0xc1,0xe2,0x04,0x41,0x39,0xd1,0x74,0xa1,0x45,0x31,0xd2,0x44,0x89,0xce,0x45,0x89,0xcb,0xc1,0xee,0x04,0x41,0x83,0xe3,0x0f,0x48};memcpy(bytes,sig,sizeof sig);if(mode==23)bytes[0]^=1;}
 else if(r==0x03E47940&&n==86){unsigned char sig[]={0x56,0x53,0x48,0x83,0xec,0x28,0x44,0x89,0xc6,0x89,0xcb,0xe8,0x60,0xe6,0x21,0xfc,0x48,0x85,0xc0,0x74,0x38,0x48,0x63,0x50,0x0c,0x48,0x85,0xd2,0x7e,0x20,0x48,0x8b,0x48,0x10,0x48,0x69,0xd2,0xb8,0x00,0x00,0x00,0x45,0x31,0xc0,0x42,0x39,0x34,0x01,0x74,0x17,0x49,0x81,0xc0,0xb8,0x00,0x00,0x00,0x4c,0x39,0xc2,0x75,0xee,0x8b,0x50,0x04,0x85,0xd2,0x74,0x08,0x89,0xd9,0xeb,0xc2,0xb0,0x01,0xeb,0x02,0x31,0xc0,0x48,0x83,0xc4,0x28,0x5b,0x5e,0xc3};memcpy(bytes,sig,sizeof sig);if(mode==23)bytes[0]^=1;}
 
 else if(r==0x03E24560&&n==28){unsigned char sig[]={0x69,0xf6,0xd0,0x00,0x00,0x00,0x4c,0x01,0xc6,0x45,0x3a,0x14,0x33,0x71,0x81,0x41,0xff,0xc1,0x44,0x39,0xca,0x75,0xdb,0x41,0x89,0xd1,0xe9,0x71};memcpy(bytes,sig,sizeof sig);if(mode==29)bytes[0]^=1;}
 else if(r==0x006D2A80&&n==22){unsigned char sig[]={0x0f,0xb6,0xc1,0x48,0x8d,0x0c,0x40,0xc1,0xe1,0x04,0x48,0x03,0x0d,0x9f,0x3c,0x48,0x0a,0xe9,0x2a,0x05,0x75,0x03};memcpy(bytes,sig,sizeof sig);}
 else if(r==0x03E22FC0&&n==128){unsigned char sig[]={0x56,0x57,0x53,0x80,0x79,0x28,0x01,0x0f,0x85,0xb1,0x00,0x00,0x00,0x8b,0x41,0x18,0x48,0x85,0xc0,0x74,0x70,0x41,0x89,0xd1,0x4c,0x8b,0x41,0x20,0x41,0x89,0xd2,0x44,0x8d,0x58,0xff,0x41,0x80,0xe1,0x7f,0x41,0xc1,0xea,0x07,0xc4,0xc1,0x79,0x6e,0xc1,0xc4,0xe2,0x79,0x78,0xc0,0x45,0x21,0xda,0x49,0x69,0xf2,0xd0,0x00,0x00,0x00,0xc4,0xc1,0x79,0x6f,0x0c,0x30,0xc5,0xf1,0x74,0xd0,0xc5,0x79,0xd7,0xca,0x45,0x85,0xc9,0x74,0x20,0x4c,0x01,0xc6,0x41,0x0f,0xb7,0xf9,0x48,0x83,0xc6,0x10,0xf3,0x44,0x0f,0xbc,0xcf,0x4b,0x8d,0x1c,0x49,0x39,0x14,0x9e,0x74,0x71,0xc4,0xe2,0x40,0xf3,0xcf,0x75,0xeb,0xc4,0xe2,0x71,0x08,0xc9,0xc5,0x79,0xd7,0xc9,0x45,0x85,0xc9,0x75,0x09};memcpy(bytes,sig,sizeof sig);if(mode==31)bytes[0]^=1;}
 else if(r==0x03E23040&&n==128){unsigned char sig[]={0x41,0xff,0xc2,0xeb,0xb0,0x4c,0x8b,0x41,0x20,0x41,0x89,0xc1,0x41,0xc1,0xe1,0x04,0x44,0x89,0xca,0x25,0xff,0xff,0xff,0x0f,0x41,0x83,0xe1,0x0f,0xc1,0xea,0x04,0x48,0x69,0xc0,0xd0,0x00,0x00,0x00,0x41,0xc1,0xe1,0x02,0x48,0x69,0xd2,0xd0,0x00,0x00,0x00,0x47,0x8d,0x0c,0x49,0x4e,0x8d,0x14,0x0a,0x49,0x39,0xc2,0x75,0x04,0x31,0xc0,0xeb,0x16,0x4a,0x8d,0x44,0x0a,0x10,0x41,0x8b,0x44,0x00,0x04,0x48,0x8d,0x04,0x80,0x48,0xc1,0xe0,0x04,0x48,0x03,0x41,0x10,0x5b,0x5f,0x5e,0xc3,0x41,0xc1,0xe2,0x04,0x45,0x09,0xd1,0x41,0x83,0xf9,0xff,0x74,0xa0,0x89,0xc2,0xc1,0xe2,0x04,0x41,0x39,0xd1,0x74,0x9d,0x45,0x31,0xd2,0x44,0x89,0xce,0x45,0x89,0xcb,0xc1,0xee,0x04,0x41};memcpy(bytes,sig,sizeof sig);if(mode==31)bytes[0]^=1;}
 else if(r==0x03E230C0&&n==36){unsigned char sig[]={0x83,0xe3,0x0f,0x48,0x69,0xf6,0xd0,0x00,0x00,0x00,0x4c,0x01,0xc6,0x45,0x3a,0x14,0x33,0x0f,0x81,0x79,0xff,0xff,0xff,0x41,0xff,0xc1,0x44,0x39,0xca,0x75,0xd7,0x41,0x89,0xd1,0xe9,0x69};memcpy(bytes,sig,sizeof sig);if(mode==31)bytes[0]^=1;}
 else if(r==0x007A0EE0&&n==16){unsigned char sig[]={0x8B,0x08,0x48,0x89,0x0F,0x8B,0x40,0x08,0x89,0x47,0x08,0x48,0x83,0xC4,0x78,0x5F};memcpy(bytes,sig,sizeof sig);if(mode==51)bytes[0]^=1;}
 else if(r==0x019E4EE0&&n==24){unsigned char sig[]={0x85,0xC9,0x74,0x04,0xFF,0xD2,0xEB,0x02,0xFF,0xD2,0x89,0xD8,0x48,0x81,0xC4,0x90,0x00,0x00,0x00,0x5B,0x5F,0x5E,0xC3,0xCC};memcpy(bytes,sig,sizeof sig);if(mode==51)bytes[0]^=1;}
 else if(r==0x007A0E80&&n==96){unsigned char sig[]={0x56,0x57,0x48,0x83,0xec,0x78,0x4c,0x89,0xc8,0x4c,0x8b,0x8c,0x24,0xb8,0x00,0x00,0x00,0x48,0x89,0xcf,0x48,0x8b,0x8c,0x24,0xb0,0x00,0x00,0x00,0x48,0x89,0xd6,0x48,0x8d,0x54,0x24,0x50,0xc4,0xc1,0x7c,0x10,0x01,0x4c,0x8d,0x4c,0x24,0x30,0xc5,0xfc,0x11,0x02,0xc5,0xfc,0x10,0x01,0x48,0x89,0x54,0x24,0x20,0x44,0x89,0xc2,0x48,0x89,0xf1,0x49,0x89,0xc0,0xc4,0xc1,0x7c,0x11,0x01,0xc5,0xf8,0x77,0xe8,0x2f,0x00,0x00,0x00,0x48,0x85,0xc0,0x48,0x8d,0x05,0x11,0xa8,0x34,0x0a,0x48,0x0f,0x45,0xc6,0x48};memcpy(bytes,sig,sizeof sig);if(mode==34||mode==46)bytes[0]^=1;}
 else if(r==0x019E4DD0&&n==40){unsigned char sig[]={0x56,0x57,0x48,0x83,0xec,0x28,0x48,0x89,0xce,0x48,0x8d,0x7c,0x24,0x20,0x48,0x89,0xf9,0x48,0x89,0xf2,0xe8,0x87,0x23,0x16,0xff,0x8a,0x56,0x0a,0x48,0x89,0xf9,0xe8,0xcc,0x2e,0xdb,0x00,0x90,0x48,0x83,0xc4};memcpy(bytes,sig,sizeof sig);if(mode==34||mode==46)bytes[0]^=1;}
 else if(r==0x019E4E60&&n==128){unsigned char sig[]={0x56,0x57,0x53,0x48,0x81,0xec,0x90,0x00,0x00,0x00,0x48,0x8b,0xb4,0x24,0xd8,0x00,0x00,0x00,0x48,0x8b,0x84,0x24,0xd0,0x00,0x00,0x00,0x4c,0x8d,0x54,0x24,0x70,0x4c,0x8d,0x5c,0x24,0x50,0xc5,0xfc,0x10,0x06,0xc4,0xc1,0x7c,0x11,0x02,0xc5,0xfc,0x10,0x00,0x48,0x8d,0x44,0x24,0x40,0xc4,0xc1,0x7c,0x11,0x03,0x48,0x8b,0x3a,0x48,0x89,0x38,0x8b,0x52,0x08,0x4c,0x89,0x4c,0x24,0x28,0x45,0x31,0xc9,0x4c,0x89,0x54,0x24,0x38,0x4c,0x89,0x5c,0x24,0x30,0x48,0xc7,0x44,0x24,0x20,0x00,0x00,0x00,0x00,0x89,0x50,0x08,0x48,0x89,0xc2,0xc5,0xf8,0x77,0xe8,0x53,0x36,0xd9,0x00,0x84,0xc0,0x75,0x1b,0x48,0x8b,0x56,0x08,0x48,0x85,0xd2,0x74,0x12,0x48,0x8b,0x0e,0x89,0xc3,0x48};memcpy(bytes,sig,sizeof sig);if(mode==34||mode==46)bytes[0]^=1;}
 else if(r==0x03DE1F10&&n==128){unsigned char sig[]={0x41,0x57,0x41,0x56,0x41,0x54,0x56,0x57,0x55,0x53,0x48,0x83,0xec,0x30,0x48,0x8b,0x41,0x08,0x48,0x89,0xce,0xe8,0xf6,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x4c,0x89,0xcb,0x44,0x89,0xc5,0x49,0x89,0xd6,0x44,0x8b,0xb8,0x48,0x03,0x00,0x00,0x8b,0x05,0xe8,0x6b,0x02,0x03,0x48,0x8b,0x04,0xc1,0x80,0xb8,0x08,0x00,0x00,0x00,0x00,0x75,0x05,0xe8,0x3e,0x9a,0x7f,0x01,0xe8,0xa5,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x48,0x8b,0x00,0x80,0xb8,0x48,0x0f,0x00,0x00,0x00,0x75,0x51,0xe8,0x90,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x48,0x8b,0x00,0xc6,0x80,0x48,0x0f,0x00,0x00,0x01,0xe8,0x7d,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x48,0x8b,0x0d,0xf2,0xf9,0xad,0x05,0x48,0x8b};memcpy(bytes,sig,sizeof sig);if(mode==35||(mode==44&&!darner_fixture&&!lmb_fixture)||(transient_run&&slept<late_start))bytes[0]^=1;}
 else if(r==0x03DE1F90&&n==128){unsigned char sig[]={0x00,0x48,0x8d,0x90,0x30,0x0b,0x00,0x00,0x48,0x89,0xc8,0xf0,0x48,0x0f,0xb1,0x15,0xdc,0xf9,0xad,0x05,0x48,0x39,0xc1,0x75,0xd5,0xe8,0x52,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x48,0x8b,0x00,0x48,0x89,0x88,0x40,0x0f,0x00,0x00,0xe8,0x3f,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x48,0x8b,0xbc,0x24,0x90,0x00,0x00,0x00,0x48,0x8b,0x00,0x44,0x89,0xb8,0x38,0x0f,0x00,0x00,0x41,0x8b,0x16,0x85,0xd2,0x0f,0x88,0xc3,0x00,0x00,0x00,0xff,0x46,0x60,0x48,0x8b,0x46,0x48,0x48,0x83,0xc0,0x38,0x48,0x3b,0x46,0x58,0x72,0x01,0xcc,0x4c,0x8b,0xbe,0x90,0x00,0x00,0x00,0x41,0x89,0xec,0x48,0x89,0xda,0x49,0xc1,0xe4,0x03,0x4d,0x89,0xe0,0x4c,0x89,0xf9,0xe8,0x50,0xe5,0x15,0x02};memcpy(bytes,sig,sizeof sig);if(mode==35||(mode==44&&!darner_fixture&&!lmb_fixture)||(transient_run&&slept<late_start))bytes[0]^=1;}
 else if(r==0x03DE2010&&n==128){unsigned char sig[]={0x4c,0x01,0xa6,0x90,0x00,0x00,0x00,0x48,0x89,0xf1,0x45,0x8b,0x06,0x49,0x8b,0x56,0x08,0xe8,0x6a,0x03,0x00,0x00,0x48,0x8b,0x46,0x48,0x48,0x8b,0x5e,0x50,0x48,0x89,0xf1,0x48,0x89,0x46,0x50,0xe8,0xc6,0xdf,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x4c,0x8b,0x30,0x4d,0x8b,0xa6,0x78,0x14,0x00,0x00,0x49,0x89,0xb6,0x78,0x14,0x00,0x00,0xe8,0xec,0x04,0x00,0x00,0x4d,0x89,0xa6,0x78,0x14,0x00,0x00,0x48,0x89,0x5e,0x50,0x48,0x8b,0x86,0x90,0x00,0x00,0x00,0x4c,0x29,0xf8,0x74,0x35,0x80,0x7e,0x10,0x02,0x75,0x2f,0x8b,0x94,0x24,0x98,0x00,0x00,0x00,0x48,0x89,0xc1,0x48,0xc1,0xf9,0x03,0x48,0x39,0xd1,0x4c,0x8d,0x04,0xd5,0x00,0x00,0x00,0x00,0x48,0x89,0xf9,0x4c,0x89,0xfa};memcpy(bytes,sig,sizeof sig);if(mode==35||(mode==44&&!darner_fixture&&!lmb_fixture)||(transient_run&&slept<late_start))bytes[0]^=1;}
 else if(r==0x0AB56730&&n==8&&mode>=11&&mode!=28){v=0x1600e0000ULL;memcpy(bytes,&v,8);}
 else if((a==0x1600e0000ULL||a==0x1600e0030ULL)&&n==48){v=0x160100000ULL;memcpy(bytes+16,&v,8);w=8;memcpy(bytes+24,&w,4);v=0x1600f0000ULL;memcpy(bytes+32,&v,8);bytes[40]=1;}
 else if(a>=0x1600f0000ULL&&a<0x1600f0000ULL+8*208&&n==208){if(mode==32)return 0;unsigned group=(a-0x1600f0000ULL)/208;memset(bytes,0x80,16);if(group==7&&(mode==30||mode==33)){bytes[0]=77;w=mode==30?0x1234abcd:0x9999994d;memcpy(bytes+16,&w,4);w=1;memcpy(bytes+20,&w,4);}}
 else if(r==0x0AB566C0&&n==8&&mode>=11){v=0x1600a0000ULL;memcpy(bytes,&v,8);}
 else if((a==0x1600a0000ULL||a==0x1600a0030ULL)&&n==48&&mode>=11&&mode!=16){v=0x1600c0000ULL;memcpy(bytes+16,&v,8);w=8;memcpy(bytes+24,&w,4);v=0x1600b0000ULL;memcpy(bytes+32,&v,8);bytes[40]=1;}
 else if(a>=0x1600b0000ULL&&a<0x1600b0000ULL+8*208&&n==208){
  if(mode==20)return 0;unsigned group=(a-0x1600b0000ULL)/208;memset(bytes,0x80,16);
  if(group==7&&mode!=22){unsigned slot=mode==21?1:0;if(mode==21){bytes[0]=77;w=0x9999994d;memcpy(bytes+16,&w,4);}bytes[slot]=77;w=0x1234abcd;memcpy(bytes+16+slot*12,&w,4);w=1;memcpy(bytes+20+slot*12,&w,4);bytes[slot+1]=77;w=0x4567abcd;memcpy(bytes+16+(slot+1)*12,&w,4);w=3;memcpy(bytes+20+(slot+1)*12,&w,4);}
  if(group==2&&mode==18){bytes[0]=17;w=0x11111111;memcpy(bytes+16,&w,4);w=2;memcpy(bytes+20,&w,4);}
 }
 else if(a==0x1600c0000ULL+88&&n==24){w=mode==19?0xdeadbeef:0x1234abcd;memcpy(bytes,&w,4);if(mode==18){w=0x11111111;memcpy(bytes+4,&w,4);}w=1;memcpy(bytes+12,&w,4);v=0x1600d0000ULL;memcpy(bytes+16,&v,8);}
 else if(a==0x1600c0000ULL+264&&n==24){w=mode==19?0xdeadbeef:0x4567abcd;memcpy(bytes,&w,4);if(mode==18){w=0x11111111;memcpy(bytes+4,&w,4);}w=1;memcpy(bytes+12,&w,4);v=0x1600d0000ULL;memcpy(bytes+16,&v,8);}
 else if(a==0x1600c0000ULL+176&&n==24){w=0x11111111;memcpy(bytes,&w,4);w=1;memcpy(bytes+12,&w,4);v=0x1600d1000ULL;memcpy(bytes+16,&v,8);}
 else if(a==0x1600d0000ULL&&n==4){w=(mode==17||mode==18||(mode==26&&phase==2))?0xdeadbeef:variant_fixture==2?0x12345678:0x44e21c90;memcpy(bytes,&w,4);}
 else if(a==0x1600d1000ULL&&n==4){w=0x44e21c90;memcpy(bytes,&w,4);}
 else if(r==0x0AB56E38){v=(mode==3||slept<late_start)?0:mode==43&&in_dispatch&&slept>=11?0x160000008ULL:0x160000000ULL;memcpy(bytes,&v,8);}
 else if(a==0x160000020ULL&&mode>=11){v=0x160090000ULL;memcpy(bytes,&v,8);}
 else if(a==0x160090264ULL&&mode>=11){w=(rapid_fixture==3&&slept>=14)?(female_case()?0xF6A70676:0x12345678):(mode==12||female_case()||(mode==27&&phase==2))?0x12345678:0xF6A70676;memcpy(bytes,&w,4);}
 else if(a==0x16005013cULL&&mode>=11){w=mode==14?0xdeadbeef:(variant_fixture==2||(variant_fixture==1&&worn))?0x12345678:0x44e21c90;memcpy(bytes,&w,4);}
 else if(a==0x160000028ULL&&n==8){v=0x160150000ULL;memcpy(bytes,&v,8);}
 else if(a==0x160000030ULL){bytes[0]=3;}
 else if(a==0x16000009cULL){w=0x60001;memcpy(bytes,&w,4);}
 else if(r==0x0ABBEECC){w=77;memcpy(bytes,&w,4);}
 else if(r==0x0ABBEED8){v=0x160010000ULL;memcpy(bytes,&v,8);}
 else if(r==0x0ABBEEE8){v=0x160020000ULL;memcpy(bytes,&v,8);}
 else if(a==0x160010000ULL+2*(77+0x12)){h=1;memcpy(bytes,&h,2);}
 else if(a==0x160020000ULL+0x120){v=0x160030000ULL;memcpy(bytes,&v,8);}
 else if(a==0x160020000ULL+0x128){v=0x400;memcpy(bytes,&v,8);}
 else if(mode<57&&((rapid_fixture>=14&&rapid_fixture<=17&&slept>=16&&(rapid_fixture!=15||slept<18))||removal_present(16,18))&&a==0x160030400ULL+0x160){w=(phase==2&&!worn?1:2)+1;memcpy(bytes,&w,4);}
 else if(mode<57&&((rapid_fixture>=14&&rapid_fixture<=17&&slept>=16&&(rapid_fixture!=15||slept<18))||removal_present(16,18))&&a==(phase==2&&!worn?0x160040028ULL:0x160040050ULL)&&n==8){v=0x160270000ULL;memcpy(bytes,&v,8);}
 else if(((rapid_fixture>=14&&rapid_fixture<=17)||removal_fixture())&&mode<57&&a==0x160270050ULL&&n==8){w=0x43212345+(removal_fixture()?removal_item_variant:0);memcpy(bytes,&w,4);w=removal_fixture()?removal_category():rapid_fixture==17?0x34596CE1:0x0F93A781;memcpy(bytes+4,&w,4);}
 else if(a==0x160030400ULL+0x160){w=(rapid_fixture==6&&phase==1&&slept>=14)?3:phase==2&&mode!=24&&mode!=25&&!(mode==49&&requests)&&!(worn)?1:2;memcpy(bytes,&w,4);}
 else if(a==0x160030400ULL+0x168){v=0x160040000ULL;memcpy(bytes,&v,8);}
 else if(a==0x160040000ULL){v=0x160050000ULL;memcpy(bytes,&v,8);}
 else if(rapid_fixture==6&&a==0x160040050ULL&&n==8){v=0x160270000ULL;memcpy(bytes,&v,8);}
 else if(rapid_fixture==6&&a==0x160270050ULL&&n==8){w=0x43212345;memcpy(bytes,&w,4);w=0xD49A5421;memcpy(bytes+4,&w,4);}
 else if(a==0x160040028ULL&&n==40&&mode>=11){
  uint64_t links[]={0x160050100ULL,0x160060000ULL,0,0x160070000ULL,0x160080000ULL};memcpy(bytes,links,40);
 }
 else if(a==0x160040028ULL){v=0x160050100ULL;memcpy(bytes,&v,8);}
 else if(a==0x160040030ULL){v=0x160060000ULL;memcpy(bytes,&v,8);}
 else if(a==0x160050050ULL){w=(((rapid_fixture==16||rapid_fixture==21)&&slept>=16)||(rapid_fixture==2&&slept>=14)||(rapid_fixture==10&&slept>=16))?0x81:0x80;memcpy(bytes,&w,4);w=removal_fixture()?0xBD42380E:0x34596CE1;memcpy(bytes+4,&w,4);}
 else if(a==0x160050150ULL){w=phase==0|| (phase==2&&(mode==24||(worn)))?0x1234abcd:phase==2&&mode==25?0x33333333:0x4567abcd;memcpy(bytes,&w,4);w=phase==0||phase==2?0xB82D0DBA:0xF8BB65BE;memcpy(bytes+4,&w,4);}
 else if(mode>=11&&a==0x160050100ULL&&n==64){bytes[0]=0x42;}
 else if(mode>=11&&a==0x160050140ULL&&n==64){w=phase==0?0x1234abcd:0x4567abcd;memcpy(bytes+16,&w,4);w=phase==0?0xB82D0DBA:0xF8BB65BE;memcpy(bytes+20,&w,4);}
 else if(mode==11&&a==0x160070000ULL&&n==64){w=phase==0?0x1234abcd:0x4567abcd;memcpy(bytes+4,&w,4);bytes[12]=0x11;bytes[13]=4;bytes[14]=0xf;bytes[15]=0xff;}
 else if(a>=0x160060000ULL&&a<0x16006002cULL){
  unsigned char rec[44]={0};unsigned off=(unsigned)(a-0x160060000ULL);
  if(off+n>44|| (mode==4&&off+n>20))return 0;
  if(mode==8)return 0;
  unsigned pos=mode==6?12:mode==7?20:mode==9?1:0;w=phase==0?0x1234abcd:0x4567abcd;if(mode==5)w=0xdeadbeef;
  memcpy(rec+pos,&w,4);rec[pos+8]=0x11;rec[pos+9]=4;rec[pos+10]=0xf;rec[pos+11]=0xff;
  if(mode==6){memcpy(rec+28,&w,4);rec[32]=0x55;rec[36]=0x11;rec[37]=4;rec[38]=0xf;rec[39]=0xff;}
  if(mode==10){memcpy(rec+20,&w,4);rec[24]=0x22;rec[28]=0x11;rec[29]=4;rec[30]=0xf;rec[31]=0xff;/* conflicting extended candidate must not override a record match */}
  if(mode>=11){uint32_t fields[]={phase==0||(phase==2&&(mode==24||(worn)))?0x1234abcd:phase==2&&mode==25?0x33333333:0x4567abcd,(variant_fixture==2||(variant_fixture==1&&worn))?0x12345678:0x44e21c90,(variant_fixture==2||(variant_fixture==1&&worn))?0x12345678:0x44e21c90,phase==0||phase==2?0xB82D0DBA:0xF8BB65BE,0xa9b35519,1,0x467c46a1,0x6345ba27,0x6345ba27,0xb7174333,0xa9b35519};memcpy(rec,fields,44);}
  memcpy(bytes,rec+off,n);
 }
 else return 0;
 probe_read_done:
 if(late_profile_fixture&&n==128&&r==0x03DE1F10&&slept<12)bytes[127]^=1;
 if(darner_fixture&&n==128&&r>=0x03DE1F10&&r<=0x03DE2010&&(r-0x03DE1F10)%128==0){
  unsigned i=(r-0x03DE1F10)/128;
  if(darner_fixture!=2||i!=1)memcpy(bytes,darner_run[i],128);
  if(darner_fixture==3&&i==2)bytes[127]^=1;
  if(transient_run&&slept<late_start)bytes[0]^=1;
 }
 if(lmb_fixture&&n==128&&r>=0x03DE1F10&&r<=0x03DE2010&&(r-0x03DE1F10)%128==0){
  unsigned i=(r-0x03DE1F10)/128;
  if(i==0)memcpy(bytes,lmb_run0,128);
  if(lmb_fixture==2&&i==0)bytes[127]^=1;
  if(lmb_fixture==3&&i==1)memcpy(bytes,darner_run[1],128);
  if(lmb_fixture==4&&i==2)bytes[127]^=1;
  if(lmb_fixture==5&&i==0&&++lmb_entry_reads>=4)bytes[127]^=1;
  if(transient_run&&slept<late_start)bytes[0]^=1;
 }
 assert(n<=sizeof bytes);memcpy(out,bytes,n);*got=n;return 1;
}
static void *resolve(const char *s){
#define FN(f) if(!strcmp(s,#f))return f
 FN(GetModuleFileNameW); FN(CreateFileW); FN(WriteFile); FN(CloseHandle); FN(DisableThreadLibraryCalls); FN(OutputDebugStringA); FN(GetModuleHandleW); FN(GetModuleHandleExW); FN(CreateThread); FN(Sleep); FN(VirtualQuery); FN(ReadProcessMemory); FN(VirtualProtect);
 fprintf(stderr,"Unexpected %s\n",s);abort();
}
static uint16_t u16(const unsigned char *p){uint16_t v;memcpy(&v,p,2);return v;}
static uint32_t u32(const unsigned char *p){uint32_t v;memcpy(&v,p,4);return v;}
static uint64_t u64(const unsigned char *p){uint64_t v;memcpy(&v,p,8);return v;}
int main(int argc,char **argv){
 assert(argc==3||argc==4); mode=atoi(argv[2]);const char *profile=getenv("AJR_DARNER_FIXTURE");if(profile)darner_fixture=atoi(profile);profile=getenv("AJR_LMB_FIXTURE");if(profile)lmb_fixture=atoi(profile);profile=getenv("AJR_CONFLICT_FIXTURE");if(profile)conflict_fixture=atoi(profile);profile=getenv("AJR_VARIANT_FIXTURE");if(profile)variant_fixture=atoi(profile);profile=getenv("AJR_LATE_PROFILE_FIXTURE");if(profile)late_profile_fixture=atoi(profile);profile=getenv("AJR_COMMON_FIXTURE");if(profile)common_fixture=atoi(profile);profile=getenv("AJR_ACCESSORY_FIXTURE");if(profile)accessory_fixture=atoi(profile);profile=getenv("AJR_RETRY_FIXTURE");if(profile)retry_fixture=atoi(profile);profile=getenv("AJR_RAPID_FIXTURE");if(profile)rapid_fixture=atoi(profile);profile=getenv("AJR_REMOVAL_CATEGORY");if(profile)removal_category_override=(unsigned)strtoul(profile,0,16);profile=getenv("AJR_REMOVAL_VARIANT");if(profile)removal_item_variant=(unsigned)strtoul(profile,0,10);profile=getenv("AJR_OBSERVATION_FIXTURE");if(profile)observation_fixture=atoi(profile);if(argc==4)late_start=atoi(argv[3]);if(mode==61){mode=47;transient_run=1;late_start=400;}setup();FILE *f=fopen(argv[1],"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);unsigned char *b=malloc(n);assert(fread(b,1,n,f)==n);fclose(f);
 unsigned char *p=b+u32(b+0x3c);assert(u32(p)==0x4550 && u16(p+4)==0x8664);
 unsigned char *o=p+24;assert(u16(o)==0x20b);
 unsigned size=u32(o+56);unsigned char *m=mmap(0,size,PROT_READ|PROT_WRITE|PROT_EXEC,MAP_PRIVATE|MAP_ANONYMOUS,-1,0);assert(m!=MAP_FAILED);
 memcpy(m,b,u32(o+60));unsigned char *s=o+u16(p+20);
 for(unsigned i=0;i<u16(p+6);i++,s+=40){unsigned rva=u32(s+12),sz=u32(s+16),off=u32(s+20);if(sz)memcpy(m+rva,b+off,sz);}
 unsigned char *r=m+u32(o+112+5*8),*end=r+u32(o+116+5*8);intptr_t delta=(intptr_t)m-u64(o+24);
 while(r<end){unsigned page=u32(r),len=u32(r+4);assert(len>=8);for(unsigned i=8;i<len;i+=2){unsigned e=u16(r+i);if(e>>12==10){uint64_t val=u64(m+page+(e&4095))+delta;memcpy(m+page+(e&4095),&val,8);}else assert(!(e>>12));}r+=len;}
 for(unsigned char *d=m+u32(o+120);u32(d);d+=20){
 assert(!strcmp((char *)m+u32(d+12),"KERNEL32.dll"));unsigned char *lookup=m+u32(d),*iat=m+u32(d+16);
 for(;u64(lookup);lookup+=8,iat+=8){void *fn=resolve((char *)m+u64(lookup)+2);memcpy(iat,&fn,8);}
 }
 int (MS *entry)(void *,unsigned,void *)=(void *)(m+u32(o+16));
 assert(entry(m,1,0)==1); assert(pending&&opened==0&&closed==1);if(!setjmp(session_exit))pending(pending_arg); assert(opened==1&&closed==(session_stopped?1:2));assert(strstr(logfile,"AutoJacketRestore.log"));assert(strstr(logbuf,"Auto Jacket Restore v1.2.2 (x64)")&&!strstr(logbuf,"Known profiles:")&&!strstr(logbuf,"VODKA 0.9.2"));fprintf(stderr,"%s\n",logbuf);
 if(conflict_fixture){
  assert(strstr(logbuf,"CONFLICT: AOJ/JOA loaded, AJR disabled"));assert(!builds&&!requests&&!equips);
  for(unsigned i=0;i<4;i++)assert(*slot_ptr(i)==RUN);
  if(conflict_fixture==1)assert(!strstr(logbuf,"BRIDGE_INSTALL: OK"));else assert(strstr(logbuf,"BRIDGE_REMOVE slot="));
  puts("Conflict protection passed.");return 0;
 }
 if(variant_fixture==1){assert(equips==1);assert(strstr(logbuf,"RESTORE: VARIANT_MISMATCH"));assert(!strstr(logbuf,"RESTORE: VERIFIED_WORN"));puts("Variant verification passed.");return 0;}
 if(variant_fixture==2){assert(equips==(mode==55?3:1));assert(strstr(logbuf,"RESTORE: VERIFIED_WORN (EXACT PACK)"));assert(!strstr(logbuf,"RESTORE: VARIANT_MISMATCH"));puts("Non-default saved pack passed.");return 0;}
 if(common_fixture){assert(strstr(logbuf,"COMMON_OUTFIT_CAPABILITY: MATCH (READ ONLY)"));assert(strstr(logbuf,"RUNTIME_CAPABILITY: READ_ONLY_FINAL"));assert(!strstr(logbuf,"BRIDGE_INSTALL: OK"));assert(!builds&&!requests&&!equips);for(unsigned i=0;i<4;i++)assert(*slot_ptr(i)==RUN);puts("Unknown runtime with known outfit gate stays read-only.");return 0;}
 if(late_profile_fixture){assert(strstr(logbuf,"RUNTIME_CAPABILITY: READ_ONLY"));assert(strstr(logbuf,"RUNTIME_CAPABILITY: RECOVERED"));assert(strstr(logbuf,"RESTORE: VERIFIED_WORN (EXACT PACK)"));assert(equips==2);puts("Late runtime profile recovery passed.");return 0;}
 if(observation_fixture){
  if(observation_fixture==1||observation_fixture==2){assert(builds==2&&equips==2);assert(strstr(logbuf,"PARTNER_RETRY: ACCEPTED_BUT_OUTER_ABSENT"));assert(strstr(logbuf,"PARTNER_RESTORE: VERIFIED_WORN (EXACT PACK) (OUTFIT DATA ONLY; 3 SAMPLES)"));if(observation_fixture==2)assert(strstr(logbuf,"PARTNER_RESTORE: PROVISIONAL_LOST"));}
  else if(observation_fixture==3){assert(builds==2&&equips==2);assert(strstr(logbuf,"PARTNER_RETRY: UNOBSERVED_LIMIT_REACHED"));assert(!strstr(logbuf,"PARTNER_RESTORE: VERIFIED_WORN"));}
  else if(observation_fixture==7){assert(builds==1&&equips==1);assert(strstr(logbuf,"PARTNER_RESTORE: VERIFIED_WORN (EXACT PACK)"));assert(!strstr(logbuf,"PARTNER_RETRY: ACCEPTED_BUT_OUTER_ABSENT"));}
  else {assert(builds==1&&equips==1);assert(!strstr(logbuf,"PARTNER_RESTORE: VERIFIED_WORN"));if(observation_fixture==5)assert(strstr(logbuf,"PARTNER_RETRY: CORE_OUTFIT_CHANGED (SKIP)"));}
  puts("Stable observation scenario passed.");return 0;
 }
 if(rapid_fixture){
  if(rapid_fixture==20||rapid_fixture==21||rapid_fixture==16||rapid_fixture==17||rapid_fixture==2||rapid_fixture==3||rapid_fixture==4||rapid_fixture==8||rapid_fixture==9||rapid_fixture==10){assert(builds==1&&equips==1);assert(!strstr(logbuf,"RESTORE: VERIFIED_WORN"));}
  else if(rapid_fixture==14||rapid_fixture==15||rapid_fixture==18||rapid_fixture==19||rapid_fixture==22||rapid_fixture==23){assert(builds==2&&equips==2);assert(strstr(logbuf,mode>=69?"PARTNER_RESTORE: VERIFIED_WORN (EXACT PACK)":"RESTORE: VERIFIED_WORN (EXACT PACK)"));assert(strstr(logbuf,"WARDROBE_MEMORY: REARMED"));}
  else if(rapid_fixture==11){assert(active_equips==2&&partner_equips==1&&builds==3&&equips==3);assert(strstr(logbuf,"PARTNER_RESTORE: VERIFIED_WORN (EXACT PACK)"));assert(strstr(logbuf,"WARDROBE_MEMORY: ACTIVE_JACKET_RECOVERED"));assert(strstr(logbuf,"WARDROBE_MEMORY: PARTNER_JACKET_RECOVERED"));}
  else if(rapid_fixture==12||rapid_fixture==13){assert(builds==1&&equips==1);assert(strstr(logbuf,rapid_fixture==12?"WARDROBE_MEMORY: ACTIVE_JACKET_RECOVERED":"WARDROBE_MEMORY: PARTNER_JACKET_RECOVERED"));assert(strstr(logbuf,"RESTORE: VERIFIED_WORN (EXACT PACK)"));}
  else {assert(builds==(rapid_fixture==5?3:2)&&equips==builds);assert(strstr(logbuf,"RESTORE: VERIFIED_WORN (EXACT PACK)"));assert(strstr(logbuf,"WARDROBE_MEMORY: REARMED"));}
  puts("Rapid armor cycle passed.");return 0;
 }
 if(retry_fixture){
  if(retry_fixture==4){assert(builds==3&&requests==3&&!equips);assert(strstr(logbuf,"PARTNER_RETRY: LIMIT_REACHED"));}
  else if(retry_fixture==5||retry_fixture==6||retry_fixture==7||retry_fixture==11||retry_fixture==12||retry_fixture==13||retry_fixture==14){assert(builds==1&&!equips);if(retry_fixture==5||retry_fixture==13)assert(strstr(logbuf,"PARTNER_RETRY: CORE_OUTFIT_CHANGED (SKIP)"));}
  else if(retry_fixture==8||retry_fixture==15){assert(builds==(retry_fixture==8?3:2)&&equips==2);assert(!strstr(logbuf,"PARTNER_RESTORE: VERIFIED_WORN"));assert(strstr(logbuf,"PARTNER_RETRY: ACCEPTED_BUT_OUTER_ABSENT"));}
  else if(retry_fixture==19){assert(builds==3&&equips==2&&active_equips==1&&partner_equips==1);assert(strstr(logbuf,"PARTNER_RETRY: QUEUED attempt=2"));assert(strstr(logbuf,"PARTNER_RESTORE: VERIFIED_WORN (EXACT PACK)"));}
  else {assert(builds==(retry_fixture==10?1:2)&&equips==1);assert(strstr(logbuf,"PARTNER_RESTORE: VERIFIED_WORN (EXACT PACK)"));}
  puts("Interrupted restoration scenario passed.");return 0;
 }
 if(accessory_fixture){
  if(accessory_fixture==4||accessory_fixture==5||accessory_fixture==9||accessory_fixture==10){
   assert(!builds&&!equips);assert(!strstr(logbuf,"PARTNER_RESTORE: VERIFIED_WORN"));assert(strstr(logbuf,"PARTNER_HISTORY: DISCARDED"));
  }else if(accessory_fixture==12){
   assert(builds==2&&equips==2&&active_equips==1&&partner_equips==1);
   assert(strstr(logbuf,"PARTNER_RESTORE: VERIFIED_WORN (EXACT PACK)"));assert(strstr(logbuf,"\nRESTORE: VERIFIED_WORN (EXACT PACK)"));
   assert(strstr(logbuf,"PARTNER_HISTORY: HELD"));assert(strstr(logbuf,"PARTNER_HISTORY: RESUMED"));
  }else {assert(builds==1&&equips==1);assert(strstr(logbuf,"PARTNER_RESTORE: VERIFIED_WORN (EXACT PACK)"));assert(strstr(logbuf,"PARTNER_HISTORY: HELD"));assert(strstr(logbuf,"PARTNER_HISTORY: RESUMED"));}
  puts("Accessory transition scenario passed.");return 0;
 }
 if(lmb_fixture==1)assert(strstr(logbuf,"BRIDGE_DIAGNOSTIC: LMB_SIGNATURES_VERIFIED"));
 if(lmb_fixture>=2){assert(!strstr(logbuf,"BRIDGE_INSTALL: OK"));assert(!builds&&!requests&&!equips);}
 if(darner_fixture==1)assert(strstr(logbuf,"BRIDGE_DIAGNOSTIC: DARNER_SIGNATURES_VERIFIED"));
 if(darner_fixture>=2){assert(!strstr(logbuf,"BRIDGE_INSTALL: OK"));assert(!builds&&!requests&&!equips);}
 if(mode>=57){
  assert(session_stopped && !requests);
  if(mode>=69){
   assert(!strstr(logbuf,"PARTNER_PROBE: PREVIOUS_PLAYER_CANDIDATE"));
   if(mode==69||mode==70){
    assert(builds==1&&equips==1);
    assert(strstr(logbuf,"PARTNER_AUTO: IDENTIFIED ped=0000000160000100"));
    assert(strstr(logbuf,"PARTNER_RESTORE: VERIFIED_WORN"));
   }else if(mode==73){
    assert(!builds&&!equips);
    assert(strstr(logbuf,"PARTNER_AUTO: IDENTIFIED"));
    assert(strstr(logbuf,"ENGINE_KEY_TEST: PLAYER_CHANGED"));
   }else{
    assert(!builds&&!equips);
    assert(!strstr(logbuf,"PARTNER_AUTO: IDENTIFIED"));
   }
   puts("Automatic protagonist scenario passed.");return 0;
  }
  assert(strstr(logbuf,"PARTNER_PROBE: PREVIOUS_PLAYER_CANDIDATE"));
  if(mode==57||mode==60||mode==66){
   assert(builds==1&&equips==1);
   assert(strstr(logbuf,"PARTNER_PROBE: CANDIDATE_READABLE armor=0000 jackets=0001"));
   assert(strstr(logbuf,"PARTNER_PROBE: CANDIDATE_OUTFIT_CHANGED armor=0001 jackets=0000"));
   assert(strstr(logbuf,"PARTNER_PROBE: CANDIDATE_OUTFIT_CHANGED armor=0000 jackets=0000"));
   assert(strstr(logbuf,"PARTNER_RESTORE: VERIFIED_WORN"));
   if(mode==60)assert(strstr(logbuf,"PARTNER_PROBE: PREVIOUS_PLAYER_CANDIDATE ped=0000000160200000"));
   if(mode==66)assert(strstr(logbuf,"ENGINE_KEY_TEST: MATCH CDAB3412901CE24411040FFF"));
  }else if(mode==58||mode==59){
   assert(!builds&&!equips);
   assert(strstr(logbuf,"PARTNER_PROBE: CANDIDATE_LOST"));
   assert(!strstr(logbuf,"PARTNER_PROBE: CANDIDATE_READABLE"));
  }else if(mode==62||mode==63){
   assert(!builds&&!equips);
   assert(strstr(logbuf,"ENGINE_KEY_TEST: PLAYER_CHANGED"));
  }else if(mode==64){
   assert(builds==1&&!equips);
   assert(strstr(logbuf,"RESTORE: PLAYER_OR_OUTFIT_CHANGED_OR_PROXY_MISSING"));
  }else if(mode==67||mode==68){
   assert(builds==2&&equips==2&&active_equips==1&&partner_equips==1);
   assert(strstr(logbuf,"PARTNER_RESTORE: VERIFIED_WORN"));
   assert(strstr(logbuf,"\nRESTORE: VERIFIED_WORN"));
   if(mode==68)assert(strstr(logbuf,"RESTORE: WAITING_FOR_PARTNER_JOB"));
  }else if(mode==65){
   assert(!builds&&!equips);
   assert(strstr(logbuf,"PARTNER_ARMOR_REMOVED: saved outer pieces=0000"));
  }
  printf("Partner scenario %u passed.\n",mode);return 0;
 }
 if(transient_run){assert(strstr(logbuf,darner_fixture?"BRIDGE_DIAGNOSTIC: DARNER_SIGNATURES_VERIFIED":lmb_fixture?"BRIDGE_DIAGNOSTIC: LMB_SIGNATURES_VERIFIED":"BRIDGE_DIAGNOSTIC: ORIGINAL_SIGNATURES_RECOVERED"));assert(strstr(logbuf,"RESTORE: VERIFIED_WORN"));}
 if(mode==0){assert(strstr(logbuf,"MetaPed component slot: 12"));assert(strstr(logbuf,"PLAYER_OUTFIT_READ: OK"));assert(strstr(logbuf,"ARMOR_EQUIPPED: saved outer pieces=0001"));assert(strstr(logbuf,"ARMOR_REMOVED: restore candidates (NOT APPLIED)=0001"));assert(strstr(logbuf,"CDAB34120000000011040FFF"));}if(mode==1)assert(strstr(logbuf,"layout could not be decoded"));if(mode==2)assert(strstr(logbuf,"Game image not found")&&slept==30);if(mode==3){assert(strstr(logbuf,"Still waiting for stable player outfit")&&slept==700);assert(!strstr(logbuf,"BRIDGE_INSTALL: OK"));}if(late_start){assert(strstr(logbuf,"Still waiting for stable player outfit"));assert(strstr(logbuf,"PLAYER_OUTFIT_READ: OK"));}
 if(mode==4||mode==9||mode==10){assert(strstr(logbuf,"key_status=RECORD_MATCH"));assert(strstr(logbuf,"ARMOR_REMOVED: restore candidates (NOT APPLIED)=0001"));}if(mode==5){assert(strstr(logbuf,"key_status=NOT_FOUND"));assert(strstr(logbuf,"record_mask=07FF"));}if(mode==6)assert(strstr(logbuf,"key_status=AMBIGUOUS"));if(mode==7)assert(strstr(logbuf,"key_status=EXTENDED_CANDIDATE"));if(mode==8)assert(strstr(logbuf,"key_status=UNREADABLE"));if(mode>=11){if(mode==13||mode==15||mode==23||mode==29){assert(strstr(logbuf,"ITEM_DATABASE_LAYOUT_SIGNATURES: NOT VERIFIED"));assert(!strstr(logbuf,"ITEM_PACK_VALIDATION"));}else if(mode==14||mode==16){assert(!strstr(logbuf,"ITEM_PACK_VALIDATION"));}else if(mode==17){assert(strstr(logbuf,"result=PACK_NOT_FOUND"));}else if(mode==18){assert(strstr(logbuf,"result=PACK_MATCH_READ_ONLY"));assert(strstr(logbuf,"pack_owner=11111111 depth=01"));}else if(mode==19){assert(strstr(logbuf,"result=RECORD_ID_MISMATCH"));}else if(mode==20){assert(strstr(logbuf,"result=UNREADABLE_OR_UNSUPPORTED"));}else if(mode==22){assert(strstr(logbuf,"result=ITEM_NOT_FOUND"));}else {assert(strstr(logbuf,"result=PACK_MATCH_READ_ONLY"));}assert(strstr(logbuf,"key_status=NOT_FOUND"));assert(strstr(logbuf,"ARMOR_REMOVED: restore candidates (NOT APPLIED)=0001"));if(mode==13){assert(strstr(logbuf,"BODY_LAYOUT_SIGNATURES: NOT VERIFIED"));assert(!strstr(logbuf,"BODY_MATCHED_KEY_CANDIDATE"));}else if(mode==14){assert(strstr(logbuf,"BODY_LAYOUT_SIGNATURES: MATCH"));assert(!strstr(logbuf,"BODY_MATCHED_KEY_CANDIDATE"));}else{assert(strstr(logbuf,"BODY_LAYOUT_SIGNATURES: MATCH"));assert(strstr(logbuf,(mode==12||mode==55)?"PLAYER_BODY_FIELD=12345678 gender=1":"PLAYER_BODY_FIELD=F6A70676 gender=0"));assert(strstr(logbuf,(mode==12||mode==55)?"BODY_MATCHED_KEY_CANDIDATE=CDAB3412901CE24411040FFF":"BODY_MATCHED_KEY_CANDIDATE=CDAB3412901CE24401040FFF"));}}if(mode==11||mode==12||mode==18||mode==21||mode==33){assert(strstr(logbuf,"RESTORE_PREFLIGHT: READY_READ_ONLY"));assert(strstr(logbuf,"result=NOT_LISTED_READ_ONLY"));}if(mode==28||mode==31||mode==32){assert(strstr(logbuf,"RESTORE_PREFLIGHT: EXCLUSION_UNVERIFIED"));assert(!strstr(logbuf,"READY_READ_ONLY"));}if(mode==30){assert(strstr(logbuf,"RESTORE_PREFLIGHT: ITEM_EXCLUDED"));assert(!strstr(logbuf,"READY_READ_ONLY"));}if(mode==24)assert(strstr(logbuf,"RESTORE_PREFLIGHT: ALREADY_WORN"));if(mode==25)assert(strstr(logbuf,"RESTORE_PREFLIGHT: OTHER_OUTER_PIECE"));if(mode==26)assert(strstr(logbuf,"RESTORE_PREFLIGHT: SAVED_PACK_NOT_CONFIRMED"));if(mode==27)assert(strstr(logbuf,"RESTORE_PREFLIGHT: IDENTITY_OR_KEY_UNVERIFIED"));if(mode==29)assert(!strstr(logbuf,"READY_READ_ONLY"));if(mode==35||mode==44){assert(strstr(logbuf,"ORIGINAL_SIGNATURES_STILL_MISMATCH"));assert(strstr(logbuf,"Run actual +00")||strstr(logbuf,"Run actual +80")||strstr(logbuf,"Run actual +100"));assert(!strstr(logbuf,"BRIDGE_INSTALL: OK"));}if(mode>=38){
 if(mode==38||mode==41||mode==42||mode==43||mode>=45){
 assert(strstr(logbuf,"BRIDGE_INSTALL: OK"));assert(strstr(logbuf,"BRIDGE_CALLBACK: OK"));assert(calls>0);
 assert(strstr(logbuf,(mode==38||mode>=45)?"ENGINE_KEY_TEST: MATCH":mode==41?"ENGINE_KEY_TEST: REJECTED_OR_MISMATCH":mode==42?"ENGINE_KEY_TEST: TIMEOUT_NO_ACTIVE_CONTEXT":"ENGINE_KEY_TEST: PLAYER_CHANGED"));
 assert(builds==(mode>=52?3:((mode<=41||mode>=45)?1:0)));
 if(mode>=52){assert(equips==3&&!requests);unsigned count=0;const char *q=logbuf;while((q=strstr(q,"RESTORE: VERIFIED_WORN"))){count++;q++;}assert(count==(mode==53?2:3));if(mode==53)assert(strstr(logbuf,"RESTORE: EQUIP_REFUSED"));if(mode==56){assert(strstr(logbuf,"PLAYER_BODY_FIELD=12345678 gender=1"));assert(strstr(logbuf,"ENGINE_KEY_TEST: MATCH CDAB3412901CE24411040FFF"));assert(strstr(logbuf,"ENGINE_KEY_TEST: MATCH CDAB3412901CE24401040FFF"));}}
 else if(mode==38||mode==47){assert(equips==1);assert(requests==(mode==47));assert(strstr(logbuf,"RESTORE: EQUIP_QUEUED"));assert(strstr(logbuf,mode==47?"RESTORE: VERIFIED_WORN":"RESTORE: NOT_OBSERVED"));}
 else if(mode==45){assert(requests==6&&equips==0);assert(strstr(logbuf,"RESTORE: LOAD_TIMEOUT"));}
 else if(mode==46||mode==51){assert(!requests&&!equips);assert(strstr(logbuf,"RESTORE: SIGNATURE_UNVERIFIED"));}
 else if(mode==48){assert(equips==1&&!requests);assert(strstr(logbuf,"RESTORE: EQUIP_REFUSED"));}
 else if(mode==49){assert(requests==1&&!equips);assert(strstr(logbuf,"RESTORE: PLAYER_OR_OUTFIT_CHANGED_OR_PROXY_MISSING"));}
 else if(mode==50){assert(requests==1&&!equips);assert(strstr(logbuf,"RESTORE: REQUEST_REJECTED"));}
 else assert(!requests&&!equips);
 }else {assert(calls==0&&builds==0);assert(strstr(logbuf,mode==39?"BRIDGE_INSTALL: SLOT_CHANGED_OR_UNREADABLE":mode==40?"BRIDGE_INSTALL: PATCH_FAILED":"BRIDGE_INSTALL: SIGNATURE_UNVERIFIED"));}
 for(unsigned i=0;i<4;i++){if(mode==39||mode==40||mode==44)assert(*slot_ptr(i)==(mode==39&&i==1?BASE+0x1234:RUN));else assert(session_stopped&&*slot_ptr(i)!=RUN&&*slot_ptr(i)==*slot_ptr(0));}}
 assert(entry(m,0,0)==1);assert(entry(m,2,0)==1);assert(opened==1);printf("Mock loader passed.\n%s\n%s",logfile,logbuf);
}
