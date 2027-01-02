/* Standalone observation plugin for the documented VISE native tracer ABI.
 * No game native invocation or game state modification. */
#include <stdint.h>
#include <stddef.h>
#define MS __attribute__((ms_abi))
#define CLOTHING UINT64_C(0x08C4045CB9167622)
typedef struct {const char *data; size_t len;} view;
typedef struct {uint32_t id,generation;} handle;
typedef void(MS *tickfn)(void*,double);
typedef struct {
 uint32_t size; uint16_t abi_major,abi_minor; void*ctx;
 void(MS *log)(void*,int,view);
 int(MS *register_tick)(void*,tickfn,void*,handle*);
 int(MS *unregister_tick)(void*,handle);
} host;
typedef struct {uint32_t size;uint16_t abi_major,abi_minor;view name,version,author;} info;
typedef struct {uint64_t seq,timestamp_us,hash;uint32_t source,arg_count;uint64_t args[4],result; uint32_t is_unnamed;char name[96];} event;
typedef struct {uint64_t total_hits,unique_hashes,recorded_events,retained_events;uint32_t enabled,game_hook_active;} stats;
typedef struct {
 uint32_t size,version;void*ctx;
 uint32_t(MS *is_enabled)(void*);
 void(MS *set_enabled)(void*,uint32_t);
 void(MS *set_flags)(void*,uint32_t,uint32_t,uint32_t,uint32_t);
 int(MS *add_allow)(void*,uint64_t);
 int(MS *add_block)(void*,uint64_t);
 void(MS *clear_filters)(void*);
 void(MS *clear_records)(void*);
 void(MS *stats_fn)(void*,stats*);
 uint32_t(MS *snapshot_recent)(void*,event*,uint32_t);
 void* snapshot_summary;void* dump_to_file;void*record_event;
} tracer;
typedef int(MS *get_bridge)(void*,uint32_t);
_Static_assert(sizeof(event)==176 && offsetof(event,args)==32 && sizeof(stats)==40,"event ABI");
_Static_assert(sizeof(tracer)==112 && offsetof(tracer,snapshot_recent)==80,"tracer ABI");
_Static_assert(sizeof(host)==40 && sizeof(info)==56,"host ABI");
typedef void(MS *publish_fn)(uint32_t);
static const host*h;
static handle token;
static tracer t;
static int registered,owned,started;
static publish_fn publish;
static uint32_t state,ready,frames;
static uint64_t last;
static event recent[64];
static view sv(const char*s){size_t n=0;while(s[n])n++;return (view){s,n};}
static void msg(const char*s){h->log(h->ctx,2,sv(s));}
#ifndef TEST
extern void* MS GetModuleHandleW(const uint16_t*);
extern void* MS GetProcAddress(void*,const char*);
static void* lookup(const uint16_t*name,const char*sym){
 void*m=GetModuleHandleW(name);return m?GetProcAddress(m,sym):0;
}
static get_bridge bridge_fn(void){return (get_bridge)lookup((const uint16_t*)u"vise_core.dll","vise_core_get_native_tracer_bridge");}
static publish_fn connect(void){return (publish_fn)lookup((const uint16_t*)u"AutoJacketRestore.dll","AJR_ClothingSignalV1");}
#else
static get_bridge bridge_fn(void);
static publish_fn connect(void);
#endif
static void send_state(uint32_t s){
 if(s==state)return;
 state=s;if(publish)publish(s);
 msg(s==2?"[AJR Guard] clothing ON":s==1?"[AJR Guard] clothing OFF":"[AJR Guard] signal lost");
}
static void stop(void){
 if(!owned)return;
 send_state(3);t.set_enabled(t.ctx,0);t.clear_filters(t.ctx);owned=0;
}
static int start(void){
 get_bridge get=bridge_fn();
 if(!get||!get(&t,sizeof t)||t.version!=1||t.size<sizeof t||!t.is_enabled||!t.set_enabled||
 !t.set_flags||!t.add_allow||!t.clear_filters||!t.stats_fn||!t.snapshot_recent)return 0;
 if(t.is_enabled(t.ctx))return 0;
 stats s={0};t.stats_fn(t.ctx,&s);if(s.recorded_events||s.total_hits)return 0;
 t.clear_filters(t.ctx);if(t.add_allow(t.ctx,CLOTHING))return 0;
 t.set_flags(t.ctx,0,1,0,0);owned=1;t.set_enabled(t.ctx,1);return 1;
}
static void MS tick(void*unused,double dt){
 (void)unused;(void)dt;
 if(!publish){
  if(frames++%60)return;
  publish=connect();if(!publish){if(frames==1)msg("[AJR Guard] waiting for AJR 1.2.2");return;}
 }
 if(!started){started=1;if(!start()){msg("[AJR Guard] unavailable or tracer busy; normal AJR");return;}}
 if(!owned)return;
 stats s={0};t.stats_fn(t.ctx,&s);
 if(!s.enabled||s.recorded_events<last){stop();return;}
 if(!s.game_hook_active){if(ready)stop();else if(frames++%300==1)msg("[AJR Guard] waiting for game capture");return;}
 if(!ready){ready=1;msg("[AJR Guard] connected");}
 if(s.recorded_events==last)return;
 uint32_t n=t.snapshot_recent(t.ctx,recent,64);
 if(!n||n>64){stop();return;}
 uint32_t next=state;
 for(uint32_t i=0;i<n;i++){
  const event*e=recent+i;if(e->seq<=last)continue;
  if(e->seq!=last+1||e->source!=1||e->hash!=CLOTHING||e->arg_count!=3||(uint32_t)e->args[2]>1){stop();return;}
  last=e->seq;next=(uint32_t)e->args[2]?2:1;
 }
 if(last<s.recorded_events){stop();return;}
 send_state(next);
}
int MS vise_plugin_init(const host*api,info*out){
 if(!api||!out||api->size<sizeof(host)||api->abi_major!=1||!api->log||!api->register_tick||!api->unregister_tick)return 2;
 h=api;*out=(info){sizeof(info),1,0,sv("AJR Clothing Guard"),sv("1.0.0"),sv("AJR")};
 if(h->register_tick(h->ctx,tick,0,&token)!=0)return 8;
 registered=1;return 0;
}
void MS vise_plugin_shutdown(const host*api){
 (void)api;if(registered){h->unregister_tick(h->ctx,token);registered=0;}stop();
}
#ifndef TEST
int MS DllMain(void*m,uint32_t r,void*p){(void)m;(void)r;(void)p;return 1;}
#endif
