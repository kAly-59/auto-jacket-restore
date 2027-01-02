#define TEST
#include "guard.c"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static int checks,enabled,allow_fail,bridge_fail,bad_version,reg_fail,status,filter_calls,clear_calls,flags_calls,enable_calls,unreg_calls,logs,transitions,gaps;
static uint64_t allowed;static uint64_t allow_list[32];static int fail_at;static int key_logs; static event fake_events[4096];static uint32_t count;
#define CHECK(x) do{assert(x);checks++;}while(0)
static uint32_t MS is_on(void*p){(void)p;return enabled;}
static void MS set_on(void*p,uint32_t v){(void)p;enabled=v;enable_calls++;}
static void MS flags(void*p,uint32_t a,uint32_t b,uint32_t c,uint32_t d){(void)p;CHECK(!a&&b==1&&!c&&!d);flags_calls++;}
static int MS allow(void*p,uint64_t x){(void)p;allowed=x;allow_list[filter_calls++]=x;return (fail_at&&filter_calls==fail_at)?5:allow_fail;}
static void MS clear(void*p){(void)p;clear_calls++;}
static void MS records(void*p){(void)p;count=0;}
static void MS getstats(void*p,stats*s){(void)p;*s=(stats){count,1,count,count,enabled,status};}
static uint32_t MS snap(void*p,event*out,uint32_t cap){(void)p;CHECK(cap==64);memcpy(out,fake_events,count*sizeof(event));return count;}
static int MS bridge(void*out,uint32_t sz){CHECK(sz==sizeof(tracer));if(bridge_fail)return 0;*(tracer*)out=(tracer){sizeof(tracer),bad_version?2:1,0,is_on,set_on,flags,allow,0,clear,records,getstats,snap,0,0,0};return 1;}
static void MS logger(void*p,int l,view v){(void)p;CHECK(l==2);CHECK(v.len==strlen(v.data));logs++;if(strstr(v.data,"CLOTHING_KEY"))key_logs++;else if(strstr(v.data,"[AJR LAW Trace] seq="))transitions++;if(strstr(v.data,"event gap"))gaps++;}
static int MS reg(void*p,tickfn fn,void*u,handle*out){(void)p;(void)u;CHECK(fn==tick);*out=(handle){12,1};return reg_fail;}
static int MS unreg(void*p,handle v){(void)p;CHECK(v.id==12&&v.generation==1);unreg_calls++;return 0;}
static host api={sizeof(host),1,0,0,logger,reg,unreg};
static unsigned reported;
static void MS report(uint32_t s){reported=s;}
static get_bridge bridge_fn(void){return bridge;}
static publish_fn connect(void){return report;}
static void reset(void){
 started=owned=ready=frames=state=last=reported=enabled=filter_calls=clear_calls=enable_calls=allow_fail=bad_version=bridge_fail=count=0;
 publish=0;status=1;
}
int main(void){
 info i;CHECK(!vise_plugin_init(&api,&i));
 reset();enabled=1;tick(0,0);CHECK(!owned&&!clear_calls&&enabled);
 reset();allow_fail=1;tick(0,0);CHECK(!enabled);
 reset();bad_version=1;tick(0,0);CHECK(!enabled);
 for(unsigned bits=0;bits<256;bits++){
  reset();tick(0,0);CHECK(owned&&allowed==CLOTHING&&filter_calls==1);
  for(unsigned k=0;k<8;k++){
   unsigned flag=(bits>>k)&1;
   fake_events[k]=(event){.seq=k+1,.source=1,.arg_count=3,.hash=CLOTHING,.args={0x200000001ULL,0x200000000ULL,flag}};
   count++;tick(0,0);CHECK(reported==flag+1);tick(0,0);CHECK(reported==flag+1);
  }
  status=0;tick(0,0);CHECK(reported==3&&!owned&&!enabled);
 }
 reset();tick(0,0);count=1;fake_events[0].seq=2;tick(0,0);CHECK(reported==3&&!enabled);
 reset();tick(0,0);count=1;fake_events[0].seq=1;fake_events[0].args[2]=3;tick(0,0);CHECK(reported==3&&!enabled);
 vise_plugin_shutdown(&api);printf("PASS adapter %d checks\n",checks);
}
