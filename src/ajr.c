/* Auto Jacket Restore 1.2.2: shared identity-bound armor-cycle wardrobe memory. */
typedef unsigned long long U64; typedef unsigned int U32; typedef unsigned short U16; typedef unsigned char U8; typedef void *H; typedef int BOOL; typedef U64 SIZE;
#define MS __attribute__((ms_abi))
extern U32 MS GetModuleFileNameW(H,U16*,U32);
extern H MS CreateFileW(const U16*,U32,U32,H,U32,U32,H);
extern BOOL MS WriteFile(H,const void*,U32,U32*,H);
extern BOOL MS CloseHandle(H);
extern BOOL MS DisableThreadLibraryCalls(H);
extern H MS GetModuleHandleW(const U16*);
extern BOOL MS GetModuleHandleExW(U32,const U16*,H*);
extern H MS CreateThread(H,SIZE,U32 (MS *)(H),H,U32,U32*);
extern void MS Sleep(U32);
extern BOOL MS VirtualProtect(void*,SIZE,U32,U32*);
extern BOOL MS ReadProcessMemory(H,const void*,void*,SIZE,SIZE*);
struct MBI { U64 base, allocation; U32 allocationProtect; U16 partition; U16 pad; U64 size; U32 state, protect, type, pad2; };
extern SIZE MS VirtualQuery(const void*,struct MBI*,SIZE);
static const U16 logname[]={ 'A','u','t','o','J','a','c','k','e','t','R','e','s','t','o','r','e','.','l','o','g',0};
static const U16 gameName[]={'g','a','m','e','_','s','c','a','r','l','e','t','t','_','m','a','s','t','e','r','.','e','x','e',0};
static U16 path[2048];
static const U16 aoj_name[]={'A','r','m','o','r','O','v','e','r','J','a','c','k','e','t','.','d','l','l',0};
static const U16 joa_name[]={'J','a','c','k','e','t','O','v','e','r','A','r','m','o','r','.','d','l','l',0};
static volatile U32 conflict_stop;
static int competing_mod(void){return GetModuleHandleW(aoj_name)!=0||GetModuleHandleW(joa_name)!=0;}

/* Keep an explicit relocation so the DLL can be mapped away from its preferred base. */
static void *volatile relocation_anchor __attribute__((used)) = path;
static const char digits[]="0123456789ABCDEF";
static void logtext(H f,const char*s){U32 n=0,w=0;while(s[n])n++;if(n)WriteFile(f,s,n,&w,0);}
static int conflict_detected(H f){
 if(!competing_mod())return 0;
 __atomic_store_n(&conflict_stop,1,__ATOMIC_RELEASE);
 logtext(f,"CONFLICT: AOJ/JOA loaded, AJR disabled; use only one mod.\r\n");
 return 1;
}
static void hex(H f,U64 x,U32 n){char b[17];for(U32 i=0;i<n;i++)b[n-1-i]=digits[(x>>(4*i))&15];b[n]=0;logtext(f,b);}
static int readmem(U64 addr,void *out,SIZE n){SIZE got=0; if(addr<0x10000 || addr>0x7fffffffffffULL-n)return 0;return ReadProcessMemory((H)-1,(const void*)addr,out,n,&got)&&got==n;}
static int same(const U8*a,const U8*b,U32 n){for(U32 i=0;i<n;i++)if(a[i]!=b[i])return 0;return 1;}
static U32 u32(const U8*p){return (U32)p[0]|((U32)p[1]<<8)|((U32)p[2]<<16)|((U32)p[3]<<24);}
static int image(U64 a){U8 dos[64],pe[88];if(!readmem(a,dos,64)||dos[0]!='M'||dos[1]!='Z')return 0;U32 r=u32(dos+60);if(r<64||r>4096||!readmem(a+r,pe,88))return 0;return u32(pe)==0x4550&&pe[4]==0x64&&pe[5]==0x86&&u32(pe+8)==1794606036u&&pe[24]==0x0b&&pe[25]==2&&u32(pe+80)>0x0ABB6918u;}
static U64 find_image(void){U64 base=(U64)GetModuleHandleW(gameName);if(image(base))return base;if(image(0x140000000ULL))return 0x140000000ULL;struct MBI m;U64 a=0x10000,prev=0;for(U32 i=0;i<20000&&a<0x7fffffffffffULL;i++){if(VirtualQuery((void*)a,&m,sizeof m)!=sizeof m||!m.size||m.base+m.size<=a)break;if(m.allocation&&m.allocation!=prev&&m.state==0x1000){prev=m.allocation;if(image(prev))return prev;}a=m.base+m.size;}return 0;}
/* Reference: https://kerosene.gg/research/peds/metaped/ (game 1.0.2.1).
   AJR independently reads documented fields and never invokes game routines. */
static const U8 meta[]={0x89,0xC8,0x25,0,0,0x3E,0,0x3D,0,0,6,0};
static int check(H f,U64 base,U32 rva,const U8 *expected,U32 n,const char* label){U8 b[128];logtext(f,label);logtext(f," RVA=");hex(f,rva,8);logtext(f,": ");if(n>sizeof b||!readmem(base+rva,b,n)){logtext(f,"UNREADABLE\r\n");return 0;}int match=same(b,expected,n);logtext(f,match?"MATCH\r\n":"MISMATCH\r\n");return match;}
static void dump(H f,U64 base,U32 rva,U32 n,const char* label){U8 b[128];logtext(f,label);logtext(f," RVA=");hex(f,rva,8);logtext(f,": ");if(n>sizeof b||!readmem(base+rva,b,n)){logtext(f,"UNREADABLE\r\n");return;}for(U32 i=0;i<n;i++){hex(f,b[i],2);logtext(f," ");}logtext(f,"\r\n");}
/* Exact code fingerprints captured in the user's 0.3.3 run. They gate
   interpretation of player model data, not calls into game code. */
static const U8 builder_sig[]={0x56,0x57,0x55,0x53,0x48,0x83,0xec,0x28,0x44,0x89,0xc0,0x44,0x89,0xc5,0x89,0x11,0x44,0x89,0x49,0x04,0x66,0xc7,0x41,0x09,0x00,0x03,0x48,0x89,0xce,0xc6,0x41,0x0b,0xff,0x44,0x89,0xcf,0x89,0xd3,0xc0,0xe0,0x04,0x40,0x80,0xe5,0x0f,0xfe,0xc0,0x88,0x41,0x08,0x89,0xe9,0xe8,0x57,0x00,0x3e,0x02,0x84,0xc0,0x75,0x2d,0x89,0xe9,0x89,0xda,0xe8,0x0a,0xff,0xff,0xff,0x84,0xc0,0x74,0x20,0x85,0xff,0x75,0x0c,0xbf,0x90,0x1c,0xe2,0x44,0xc7,0x46,0x04,0x90,0x1c,0xe2,0x44,0x89,0xe9,0x89,0xda,0x41,0x89,0xf8,0xe8,0xaa,0xff,0x3d,0x02,0x84,0xc0,0x75,0x08,0x48,0x89,0xf1,0xe8,0x7e,0x0e,0x78,0x03,0x48,0x89,0xf1,0xe8,0xc6,0x94,0xd3,0xfe,0x48,0x89,0xf0,0x48,0x83,0xc4};
static const U8 builder_tail[]={0x28,0x5b,0x5d,0x5f,0x5e,0xc3};
static const U8 stream_sig[]={0x41,0x57,0x41,0x56,0x56,0x57,0x55,0x53,0x48,0x81,0xec,0x58,0x01,0x00,0x00,0x48,0x8b,0x41,0x20,0x48,0x89,0xcf,0x4c,0x89,0xce,0x44,0x89,0xc3,0x89,0xd5,0x44,0x8b,0xb0,0x64,0x02,0x00,0x00,0x44,0x89,0xf1,0xe8,0xd3,0xd8,0xf2,0x01,0x34,0x01,0x4c,0x8d,0x7c,0x24,0x34,0x89,0xea,0x41,0x89,0xd9,0x4c,0x89,0xf9,0x41,0x89,0xc0,0xe8,0x0c,0x78,0xae,0xfe};
static const U8 gender_sig[]={0x48,0x83,0xec,0x28,0xe8,0x07,0x00,0x00,0x00,0x34,0x01,0x48,0x83,0xc4,0x28,0xc3,0x85,0xc9,0x0f,0x95,0xc2,0x81,0xf9,0x76,0x06,0xa7,0xf6,0x0f,0x95,0xc0,0x20,0xd0,0xc3};
static int body_layout_ok,lookup_layout_ok,db_layout_ok,exclusion_entry_ok,exclusion_layout_ok; static const U8 exclude_sig0[]={0x56,0x57,0x53,0x80,0x79,0x28,0x01,0x0f,0x85,0xb1,0x00,0x00,0x00,0x8b,0x41,0x18,0x48,0x85,0xc0,0x74,0x70,0x41,0x89,0xd1,0x4c,0x8b,0x41,0x20,0x41,0x89,0xd2,0x44,0x8d,0x58,0xff,0x41,0x80,0xe1,0x7f,0x41,0xc1,0xea,0x07,0xc4,0xc1,0x79,0x6e,0xc1,0xc4,0xe2,0x79,0x78,0xc0,0x45,0x21,0xda,0x49,0x69,0xf2,0xd0,0x00,0x00,0x00,0xc4,0xc1,0x79,0x6f,0x0c,0x30,0xc5,0xf1,0x74,0xd0,0xc5,0x79,0xd7,0xca,0x45,0x85,0xc9,0x74,0x20,0x4c,0x01,0xc6,0x41,0x0f,0xb7,0xf9,0x48,0x83,0xc6,0x10,0xf3,0x44,0x0f,0xbc,0xcf,0x4b,0x8d,0x1c,0x49,0x39,0x14,0x9e,0x74,0x71,0xc4,0xe2,0x40,0xf3,0xcf,0x75,0xeb,0xc4,0xe2,0x71,0x08,0xc9,0xc5,0x79,0xd7,0xc9,0x45,0x85,0xc9,0x75,0x09}; static const U8 exclude_sig1[]={0x41,0xff,0xc2,0xeb,0xb0,0x4c,0x8b,0x41,0x20,0x41,0x89,0xc1,0x41,0xc1,0xe1,0x04,0x44,0x89,0xca,0x25,0xff,0xff,0xff,0x0f,0x41,0x83,0xe1,0x0f,0xc1,0xea,0x04,0x48,0x69,0xc0,0xd0,0x00,0x00,0x00,0x41,0xc1,0xe1,0x02,0x48,0x69,0xd2,0xd0,0x00,0x00,0x00,0x47,0x8d,0x0c,0x49,0x4e,0x8d,0x14,0x0a,0x49,0x39,0xc2,0x75,0x04,0x31,0xc0,0xeb,0x16,0x4a,0x8d,0x44,0x0a,0x10,0x41,0x8b,0x44,0x00,0x04,0x48,0x8d,0x04,0x80,0x48,0xc1,0xe0,0x04,0x48,0x03,0x41,0x10,0x5b,0x5f,0x5e,0xc3,0x41,0xc1,0xe2,0x04,0x45,0x09,0xd1,0x41,0x83,0xf9,0xff,0x74,0xa0,0x89,0xc2,0xc1,0xe2,0x04,0x41,0x39,0xd1,0x74,0x9d,0x45,0x31,0xd2,0x44,0x89,0xce,0x45,0x89,0xcb,0xc1,0xee,0x04,0x41}; static const U8 exclude_sig2[]={0x83,0xe3,0x0f,0x48,0x69,0xf6,0xd0,0x00,0x00,0x00,0x4c,0x01,0xc6,0x45,0x3a,0x14,0x33,0x0f,0x81,0x79,0xff,0xff,0xff,0x41,0xff,0xc1,0x44,0x39,0xca,0x75,0xd7,0x41,0x89,0xd1,0xe9,0x69}; static const U8 db_return_sig[]={0x69,0xf6,0xd0,0x00,0x00,0x00,0x4c,0x01,0xc6,0x45,0x3a,0x14,0x33,0x71,0x81,0x41,0xff,0xc1,0x44,0x39,0xca,0x75,0xdb,0x41,0x89,0xd1,0xe9,0x71}; static const U8 exclusion_sig[]={0x0f,0xb6,0xc1,0x48,0x8d,0x0c,0x40,0xc1,0xe1,0x04,0x48,0x03,0x0d,0x9f,0x3c,0x48,0x0a,0xe9,0x2a,0x05,0x75,0x03}; static const U8 db_sig0[]={0x56,0x57,0x53,0x80,0x79,0x28,0x01,0x0f,0x85,0xb1,0x00,0x00,0x00,0x8b,0x41,0x18,0x48,0x85,0xc0,0x74,0x70,0x41,0x89,0xd1,0x4c,0x8b,0x41,0x20,0x41,0x89,0xd2,0x44,0x8d,0x58,0xff,0x41,0x80,0xe1,0x7f,0x41,0xc1,0xea,0x07,0xc4,0xc1,0x79,0x6e,0xc1,0xc4,0xe2,0x79,0x78,0xc0,0x45,0x21,0xda,0x49,0x69,0xf2,0xd0,0x00,0x00,0x00,0xc4,0xc1,0x79,0x6f,0x0c,0x30,0xc5,0xf1,0x74,0xd0,0xc5,0x79,0xd7,0xca,0x45,0x85,0xc9,0x74,0x20,0x4c,0x01,0xc6,0x41,0x0f,0xb7,0xf9,0x48,0x83,0xc6,0x10,0xf3,0x44,0x0f,0xbc,0xcf,0x4b,0x8d,0x1c,0x49,0x39,0x14,0x9e,0x74,0x6d,0xc4,0xe2,0x40,0xf3,0xcf,0x75,0xeb,0xc4,0xe2,0x71,0x08,0xc9,0xc5,0x79,0xd7,0xc9,0x45,0x85,0xc9,0x75,0x09}; static const U8 db_sig1[]={0x41,0xff,0xc2,0xeb,0xb0,0x4c,0x8b,0x41,0x20,0x41,0x89,0xc1,0x41,0xc1,0xe1,0x04,0x44,0x89,0xca,0x25,0xff,0xff,0xff,0x0f,0x41,0x83,0xe1,0x0f,0xc1,0xea,0x04,0x48,0x69,0xc0,0xd0,0x00,0x00,0x00,0x41,0xc1,0xe1,0x02,0x48,0x69,0xd2,0xd0,0x00,0x00,0x00,0x47,0x8d,0x0c,0x49,0x4e,0x8d,0x14,0x0a,0x49,0x39,0xc2,0x75,0x04,0x31,0xc0,0xeb,0x12,0x4a,0x8d,0x44,0x0a,0x10,0x41,0x8b,0x44,0x00,0x04,0x48,0x6b,0xc0,0x58,0x48,0x03,0x41,0x10,0x5b,0x5f,0x5e,0xc3,0x41,0xc1,0xe2,0x04,0x45,0x09,0xd1,0x41,0x83,0xf9,0xff,0x74,0xa4,0x89,0xc2,0xc1,0xe2,0x04,0x41,0x39,0xd1,0x74,0xa1,0x45,0x31,0xd2,0x44,0x89,0xce,0x45,0x89,0xcb,0xc1,0xee,0x04,0x41,0x83,0xe3,0x0f,0x48}; static const U8 db_pack_sig[]={0x56,0x53,0x48,0x83,0xec,0x28,0x44,0x89,0xc6,0x89,0xcb,0xe8,0x60,0xe6,0x21,0xfc,0x48,0x85,0xc0,0x74,0x38,0x48,0x63,0x50,0x0c,0x48,0x85,0xd2,0x7e,0x20,0x48,0x8b,0x48,0x10,0x48,0x69,0xd2,0xb8,0x00,0x00,0x00,0x45,0x31,0xc0,0x42,0x39,0x34,0x01,0x74,0x17,0x49,0x81,0xc0,0xb8,0x00,0x00,0x00,0x4c,0x39,0xc2,0x75,0xee,0x8b,0x50,0x04,0x85,0xd2,0x74,0x08,0x89,0xd9,0xeb,0xc2,0xb0,0x01,0xeb,0x02,0x31,0xc0,0x48,0x83,0xc4,0x28,0x5b,0x5e,0xc3}; static U64 game_base; static const U8 lookup_sig[]={0x0f,0xb6,0xc1,0x48,0x8d,0x0c,0x40,0xc1,0xe1,0x04,0x48,0x03,0x0d,0xff,0x06,0xaf,0x0a,0xe9,0x9a,0xe4,0xdb,0x03};
static void equip_fingerprints(H f,U64 base){
 int a=check(f,base,0x01A67930,builder_sig,sizeof builder_sig,"BuildItemKey");
 int b=check(f,base,0x01A679B0,builder_tail,sizeof builder_tail,"BuildItemKey tail");
 int c=check(f,base,0x02F800E0,stream_sig,sizeof stream_sig,"StreamAndEquipItem body prefix");
 int d=check(f,base,0x04EAD9E0,gender_sig,sizeof gender_sig,"Gender helper");
 body_layout_ok=a&&b&&c&&d;logtext(f,body_layout_ok?"BODY_LAYOUT_SIGNATURES: MATCH (NO CALLS)\r\n":"BODY_LAYOUT_SIGNATURES: NOT VERIFIED (no derived key)\r\n");
 lookup_layout_ok=check(f,base,0x00065FB0,lookup_sig,sizeof lookup_sig,"ItemLookup entry");
 int x=check(f,base,0x03E24460,db_sig0,sizeof db_sig0,"ItemLookup target +00");
 int y=check(f,base,0x03E244E0,db_sig1,sizeof db_sig1,"ItemLookup target +80");
 int z=check(f,base,0x03E47940,db_pack_sig,sizeof db_pack_sig,"Pack check");
 int w=check(f,base,0x03E24560,db_return_sig,sizeof db_return_sig,"ItemLookup return path");
 db_layout_ok=body_layout_ok&&lookup_layout_ok&&x&&y&&z&&w;
 exclusion_entry_ok=check(f,base,0x006D2A80,exclusion_sig,sizeof exclusion_sig,"Builder exclusion entry");
 logtext(f,db_layout_ok?"ITEM_DATABASE_LAYOUT_SIGNATURES: MATCH (NO CALLS)\r\n":"ITEM_DATABASE_LAYOUT_SIGNATURES: NOT VERIFIED\r\n");
 int e0=check(f,base,0x03E22FC0,exclude_sig0,sizeof exclude_sig0,"Exclusion lookup +00");
 int e1=check(f,base,0x03E23040,exclude_sig1,sizeof exclude_sig1,"Exclusion lookup +80");
 int e2=check(f,base,0x03E230C0,exclude_sig2,sizeof exclude_sig2,"Exclusion lookup +100");
 exclusion_layout_ok=exclusion_entry_ok&&e0&&e1&&e2;
 logtext(f,exclusion_layout_ok?"EXCLUSION_LAYOUT_SIGNATURES: MATCH (NO CALLS)\r\n":"EXCLUSION_LAYOUT_SIGNATURES: NOT VERIFIED\r\n");

}
/* Exact code captured on this game build in the user's 0.3.9 log. */
static const U8 request_sig[]={0x56,0x57,0x48,0x83,0xec,0x78,0x4c,0x89,0xc8,0x4c,0x8b,0x8c,0x24,0xb8,0x00,0x00,0x00,0x48,0x89,0xcf,0x48,0x8b,0x8c,0x24,0xb0,0x00,0x00,0x00,0x48,0x89,0xd6,0x48,0x8d,0x54,0x24,0x50,0xc4,0xc1,0x7c,0x10,0x01,0x4c,0x8d,0x4c,0x24,0x30,0xc5,0xfc,0x11,0x02,0xc5,0xfc,0x10,0x01,0x48,0x89,0x54,0x24,0x20,0x44,0x89,0xc2,0x48,0x89,0xf1,0x49,0x89,0xc0,0xc4,0xc1,0x7c,0x11,0x01,0xc5,0xf8,0x77,0xe8,0x2f,0x00,0x00,0x00,0x48,0x85,0xc0,0x48,0x8d,0x05,0x11,0xa8,0x34,0x0a,0x48,0x0f,0x45,0xc6,0x48};
static const U8 run_sig0[]={0x41,0x57,0x41,0x56,0x41,0x54,0x56,0x57,0x55,0x53,0x48,0x83,0xec,0x30,0x48,0x8b,0x41,0x08,0x48,0x89,0xce,0xe8,0xf6,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x4c,0x89,0xcb,0x44,0x89,0xc5,0x49,0x89,0xd6,0x44,0x8b,0xb8,0x48,0x03,0x00,0x00,0x8b,0x05,0xe8,0x6b,0x02,0x03,0x48,0x8b,0x04,0xc1,0x80,0xb8,0x08,0x00,0x00,0x00,0x00,0x75,0x05,0xe8,0x3e,0x9a,0x7f,0x01,0xe8,0xa5,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x48,0x8b,0x00,0x80,0xb8,0x48,0x0f,0x00,0x00,0x00,0x75,0x51,0xe8,0x90,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x48,0x8b,0x00,0xc6,0x80,0x48,0x0f,0x00,0x00,0x01,0xe8,0x7d,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x48,0x8b,0x0d,0xf2,0xf9,0xad,0x05,0x48,0x8b};
static const U8 run_sig1[]={0x00,0x48,0x8d,0x90,0x30,0x0b,0x00,0x00,0x48,0x89,0xc8,0xf0,0x48,0x0f,0xb1,0x15,0xdc,0xf9,0xad,0x05,0x48,0x39,0xc1,0x75,0xd5,0xe8,0x52,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x48,0x8b,0x00,0x48,0x89,0x88,0x40,0x0f,0x00,0x00,0xe8,0x3f,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x48,0x8b,0xbc,0x24,0x90,0x00,0x00,0x00,0x48,0x8b,0x00,0x44,0x89,0xb8,0x38,0x0f,0x00,0x00,0x41,0x8b,0x16,0x85,0xd2,0x0f,0x88,0xc3,0x00,0x00,0x00,0xff,0x46,0x60,0x48,0x8b,0x46,0x48,0x48,0x83,0xc0,0x38,0x48,0x3b,0x46,0x58,0x72,0x01,0xcc,0x4c,0x8b,0xbe,0x90,0x00,0x00,0x00,0x41,0x89,0xec,0x48,0x89,0xda,0x49,0xc1,0xe4,0x03,0x4d,0x89,0xe0,0x4c,0x89,0xf9,0xe8,0x50,0xe5,0x15,0x02};
static const U8 run_sig2[]={0x4c,0x01,0xa6,0x90,0x00,0x00,0x00,0x48,0x89,0xf1,0x45,0x8b,0x06,0x49,0x8b,0x56,0x08,0xe8,0x6a,0x03,0x00,0x00,0x48,0x8b,0x46,0x48,0x48,0x8b,0x5e,0x50,0x48,0x89,0xf1,0x48,0x89,0x46,0x50,0xe8,0xc6,0xdf,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x4c,0x8b,0x30,0x4d,0x8b,0xa6,0x78,0x14,0x00,0x00,0x49,0x89,0xb6,0x78,0x14,0x00,0x00,0xe8,0xec,0x04,0x00,0x00,0x4d,0x89,0xa6,0x78,0x14,0x00,0x00,0x48,0x89,0x5e,0x50,0x48,0x8b,0x86,0x90,0x00,0x00,0x00,0x4c,0x29,0xf8,0x74,0x35,0x80,0x7e,0x10,0x02,0x75,0x2f,0x8b,0x94,0x24,0x98,0x00,0x00,0x00,0x48,0x89,0xc1,0x48,0xc1,0xf9,0x03,0x48,0x39,0xd1,0x4c,0x8d,0x04,0xd5,0x00,0x00,0x00,0x00,0x48,0x89,0xf9,0x4c,0x89,0xfa};
static const U8 resident_sig[]={0x56,0x57,0x48,0x83,0xec,0x28,0x48,0x89,0xce,0x48,0x8d,0x7c,0x24,0x20,0x48,0x89,0xf9,0x48,0x89,0xf2,0xe8,0x87,0x23,0x16,0xff,0x8a,0x56,0x0a,0x48,0x89,0xf9,0xe8,0xcc,0x2e,0xdb,0x00,0x90,0x48,0x83,0xc4};
static const U8 equip_sig[]={0x56,0x57,0x53,0x48,0x81,0xec,0x90,0x00,0x00,0x00,0x48,0x8b,0xb4,0x24,0xd8,0x00,0x00,0x00,0x48,0x8b,0x84,0x24,0xd0,0x00,0x00,0x00,0x4c,0x8d,0x54,0x24,0x70,0x4c,0x8d,0x5c,0x24,0x50,0xc5,0xfc,0x10,0x06,0xc4,0xc1,0x7c,0x11,0x02,0xc5,0xfc,0x10,0x00,0x48,0x8d,0x44,0x24,0x40,0xc4,0xc1,0x7c,0x11,0x03,0x48,0x8b,0x3a,0x48,0x89,0x38,0x8b,0x52,0x08,0x4c,0x89,0x4c,0x24,0x28,0x45,0x31,0xc9,0x4c,0x89,0x54,0x24,0x38,0x4c,0x89,0x5c,0x24,0x30,0x48,0xc7,0x44,0x24,0x20,0x00,0x00,0x00,0x00,0x89,0x50,0x08,0x48,0x89,0xc2,0xc5,0xf8,0x77,0xe8,0x53,0x36,0xd9,0x00,0x84,0xc0,0x75,0x1b,0x48,0x8b,0x56,0x08,0x48,0x85,0xd2,0x74,0x12,0x48,0x8b,0x0e,0x89,0xc3,0x48};
static const U8 request_tail[]={0x8B,0x08,0x48,0x89,0x0F,0x8B,0x40,0x08,0x89,0x47,0x08,0x48,0x83,0xC4,0x78,0x5F};
static const U8 equip_tail[]={0x85,0xC9,0x74,0x04,0xFF,0xD2,0xEB,0x02,0xFF,0xD2,0x89,0xD8,0x48,0x81,0xC4,0x90,0x00,0x00,0x00,0x5B,0x5F,0x5E,0xC3,0xCC};
/* Darner runtime observed 2026-12-26: exactly seven 9-byte TLS
   accesses replace the VODKA helper calls. All other bytes must match.
   No wildcards or mixing of the two complete profiles. */
static int darner_run_matches(H f,U64 game){
 static const U8 offsets[3][4]={{0x15,0x46,0x5b,0x6e},{0x19,0x2c,0xff,0xff},{0x25,0xff,0xff,0xff}};
 static const U8 tls[9]={0x65,0x48,0x8b,0x04,0x25,0x58,0x00,0x00,0x00};
 const U8 *original[3]={run_sig0,run_sig1,run_sig2};
 int valid=1;
 for(U32 i=0;i<3;i++){
  U8 expected[128];
  for(U32 j=0;j<128;j++)expected[j]=original[i][j];
  for(U32 j=0;j<4&&offsets[i][j]!=0xff;j++){
   U32 off=offsets[i][j];
   for(U32 k=0;k<9;k++)expected[off+k]=tls[k];
   if(i==0&&j==0)expected[off+3]=0x0c;
  }
  if(!check(f,game,0x03DE1F10+128*i,expected,sizeof expected,"Darner Run"))valid=0;
 }
 return valid;
}
/* LMB runtime profile observed in the supplied test log:
   exact 128-byte changed entry plus the two unchanged VODKA blocks.
   No wildcard matching or mixing with Darner. */
static const U8 lmb_run_sig0[]={0x41,0x57,0x41,0x56,0x41,0x54,0x56,0x57,0x55,0x53,0x48,0x83,0xec,0x30,0x48,0x8b,0x41,0x08,0x48,0x89,0xce,0x65,0x48,0x8b,0x0c,0x25,0x58,0x00,0x00,0x00,0x4c,0x89,0xcb,0x44,0x89,0xc5,0x49,0x89,0xd6,0x44,0x8b,0xb8,0x48,0x03,0x00,0x00,0x8b,0x05,0xe8,0x6b,0x02,0x03,0x48,0x8b,0x04,0xc1,0xeb,0x0c,0x66,0x0f,0x1f,0x84,0x00,0x00,0x00,0x00,0x00,0x0f,0x1f,0x00,0xe8,0xa5,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x48,0x8b,0x00,0x80,0xb8,0x48,0x0f,0x00,0x00,0x00,0x75,0x51,0xe8,0x90,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x48,0x8b,0x00,0xc6,0x80,0x48,0x0f,0x00,0x00,0x01,0xe8,0x7d,0xe0,0x20,0xfc,0x0f,0x1f,0x40,0x00,0x48,0x8b,0x0d,0xf2,0xf9,0xad,0x05,0x48,0x8b};
static int lmb_run_matches(H f,U64 game,int b,int c){
 return b&&c&&check(f,game,0x03DE1F10,lmb_run_sig0,sizeof lmb_run_sig0,"LMB Run +00");
}
static int run_layout_ok,resident_layout_ok,restore_layout_ok,run_darner,run_lmb;
static void dispatch_evidence(H f,U64 game){
 int a=check(f,game,0x03DE1F10,run_sig0,sizeof run_sig0,"Script context Run +00");
 int b=check(f,game,0x03DE1F90,run_sig1,sizeof run_sig1,"Script context Run +80");
 int c=check(f,game,0x03DE2010,run_sig2,sizeof run_sig2,"Script context Run +100");
 resident_layout_ok=check(f,game,0x019E4DD0,resident_sig,sizeof resident_sig,"IsMetaPedAssetResident");
 int r=check(f,game,0x007A0E80,request_sig,sizeof request_sig,"RequestMetaPedAsset");
 int rt=check(f,game,0x007A0EE0,request_tail,sizeof request_tail,"Request tail");
 int e=check(f,game,0x019E4E60,equip_sig,sizeof equip_sig,"DirectEquipItem");
 int et=check(f,game,0x019E4EE0,equip_tail,sizeof equip_tail,"Equip tail");
 restore_layout_ok=resident_layout_ok&&r&&rt&&e&&et;
 run_layout_ok=a&&b&&c;
 if(!run_layout_ok){run_darner=darner_run_matches(f,game);run_layout_ok=run_darner;if(run_darner)logtext(f,"DISPATCH_PROFILE: DARNER_TLS\r\n");}
 if(!run_layout_ok){run_lmb=lmb_run_matches(f,game,b,c);run_layout_ok=run_lmb;if(run_lmb)logtext(f,"DISPATCH_PROFILE: LMB\r\n");}
 logtext(f,run_layout_ok?"DISPATCH_SIGNATURES: MATCH\r\n":"DISPATCH_SIGNATURES: NOT VERIFIED\r\n");
}
/* Verified worker prefix from the user's v0.2.0 log. */
static const U8 player_sig[]={0xC5,0xF8,0x57,0xC0,0x48,0x89,0xCA,0xC5,0xF8,0x11,0x01,0x48,0x8B,0x0D,0xE6,0x44,0x9E,0x05,0x48,0x85,0xC9,0x74,0x0B,0x41,0xB8,2,0,0,0,0xE9,0xBE,0x3B,0x13,0xFB};
#define PLAYER_GLOBAL 0x0AB56E38u
#define ECS_STRIDE 0x0ABBEECCu
#define ECS_INDICES 0x0ABBEED8u
#define ECS_POOLS 0x0ABBEEE8u
#define MAX_PARTS 256
/* Key evidence is deliberately kept separate from outfit identity. No inferred
   or ambiguous key can be used to equip clothing. */
enum { KEY_NONE=0, KEY_RECORD=1, KEY_EXTENDED=2, KEY_AMBIGUOUS=3, KEY_UNREADABLE=4, KEY_NO_RECORD=5 };
struct Piece {U32 item,cat; U8 key[12],derived_key[12]; U8 derived_valid,key_state,key_offset; U16 record_mask; U8 record[44]; U64 entry,definition,record_ptr;};
struct Outfit {U64 ped,model; U32 ecs,n,body_field; U8 body_valid,gender; struct Piece part[MAX_PARTS];};
static struct Outfit a,b,last;
static struct Piece saved[MAX_PARTS];static U32 saved_n; static U32 tick,last_outer_tick;
static U64 saved_ped,saved_model;static U32 saved_ecs,saved_body;static U8 saved_body_valid;
static void zero(void *p,U32 n){U8*b=p;while(n--)*b++=0;}
static void copy(void *d,const void*s,U32 n){U8*a=d;const U8*b=s;while(n--)*a++=*b++;}
/* Parse a constrained leaf getter rather than invoking it. Confirm all three known globals,
   then require matching base/stride displacements to derive the component ID. */
static int get_slot(U64 base){U8 c[112];if(!readmem(base+0x00FE83B0,c,sizeof c)||!same(c,meta,sizeof meta))return -1;int g1=0,g2=0,g3=0,slot=-1;for(int i=0;i<75;i++){if(c[i]==0x0f&&c[i+1]==0xaf&&(c[i+2]&0xc7)==5){U32 dest=0x00FE83B0u+i+7+u32(c+i+3);if(dest==ECS_STRIDE)g1=1;}if(c[i]==0x48&&c[i+1]==0x8b&&(c[i+2]&0xc7)==5){U32 dest=0x00FE83B0u+i+7+u32(c+i+3);if(dest==ECS_INDICES)g2=1;if(dest==ECS_POOLS)g3=1;}if(c[i]==0x48&&c[i+1]==0x0f&&c[i+2]==0xaf){int mode=c[i+3]>>6,rm=c[i+3]&7,reg=(c[i+3]>>3)&7;int il=mode==1?5:mode==2?8:0;if(!il||rm==4)continue;U32 stride=mode==1?(U32)c[i+4]:u32(c+i+4);int j=i+il;if(c[j]!=0x48||c[j+1]!=0x03||(c[j+2]&0x3f)!=(reg*8+rm))continue;int m=c[j+2]>>6;U32 off=m==1?c[j+3]:m==2?u32(c+j+3):m==0?0:0xffffffffu;if(off<77*16&&off%16==0&&stride==off+8){if(slot>=0&&slot!=(int)(off/16))return -1;slot=(int)(off/16);}}}return g1&&g2&&g3?slot:-1;}
static int jacket(U32 c){return c==0xB82D0DBAu||c==0xAD664D61u||c==0x53D302D9u||c==0xE06D30CEu||c==0xECE2D351u||c==0x9DEBFCC2u||c==0x485EE834u||c==0x52B16A2Eu||c==0x995B4F19u||c==0xAC641C9Au||c==0x69BE105Fu||c==0x58FED40Cu;}
static int armor(U32 c){return c==0xF8BB65BEu||c==0xD61925EEu||c==0x67C09EC8u;}
static int hasarmor(const struct Outfit*t){for(U32 i=0;i<t->n;i++)if(armor(t->part[i].cat))return 1;return 0;}
static int less(const struct Piece*a,const struct Piece*b){if(a->cat!=b->cat)return a->cat<b->cat;if(a->item!=b->item)return a->item<b->item;for(U32 i=0;i<12;i++)if(a->key[i]!=b->key[i])return a->key[i]<b->key[i];return 0;}
/* Read the documented 0x14-byte record separately from the extended search
   window. Fallback to small reads so crossing an inaccessible page cannot
   discard a valid key in the readable part. */
static void record_window(U64 address,U8*raw,U16*mask,U32 off,U32 n){
 if(readmem(address+off,raw+off,n)){for(U32 i=off/4;i<(off+n)/4;i++)*mask|=(U16)(1u<<i);return;}
 for(U32 i=off;i<off+n;i+=4)if(readmem(address+i,raw+i,4))*mask|=(U16)(1u<<(i/4));
}
static int valid_window(U16 mask,U32 off){for(U32 i=off/4;i<=(off+11)/4;i++)if(!(mask&(1u<<i)))return 0;return 1;}
static int plausible_key(const U8*k,U32 item){return u32(k)==item&&(k[8]==1||k[8]==0x11)&&k[11]==0xff&&(k[9]==0||k[9]==4)&&(k[10]==3||k[10]==0xf);}
static void recover_key(struct Piece*p,U64 entry,U64 def){
 p->entry=entry;p->definition=def;
 U64 rec=0;if(!readmem(entry+8,&rec,8)){p->key_state=KEY_UNREADABLE;return;}
 p->record_ptr=rec;if(!rec){p->key_state=KEY_NO_RECORD;return;}
 record_window(rec,p->record,&p->record_mask,0,20);
 record_window(rec,p->record,&p->record_mask,20,24);
 if(!p->record_mask){p->key_state=KEY_UNREADABLE;return;}
 /* Prefer the key inside the documented record, while refusing conflicts in
    that record. A matching key only outside it is evidence, not confirmation. */
 for(U32 off=0;off<=32;off++){
  if(!valid_window(p->record_mask,off)||!plausible_key(p->record+off,p->item))continue;
  U8 state=off<=8?KEY_RECORD:KEY_EXTENDED;
  if(p->key_state==KEY_RECORD && state==KEY_EXTENDED)continue;
  if(p->key_state==KEY_AMBIGUOUS)continue;
  if(!p->key_state||(p->key_state==KEY_EXTENDED&&state==KEY_RECORD)){
   copy(p->key,p->record+off,12);p->key_state=state;p->key_offset=(U8)off;
  }else if(!same(p->key,p->record+off,12)){zero(p->key,12);p->key_state=KEY_AMBIGUOUS;}
 }
}
static void read_body(struct Outfit*t,U64 ped){
 U64 model=0,again=0;U32 body=0,body_again=0;
 if(!body_layout_ok||!readmem(ped+0x20,&model,8)||!model||!readmem(model+0x264,&body,4)||!readmem(ped+0x20,&again,8)||again!=model||!readmem(model+0x264,&body_again,4)||body_again!=body)return;
 t->model=model;t->body_field=body;t->gender=(U8)(body!=0&&body!=0xF6A70676u);t->body_valid=1;
}
static void derive_key(struct Piece*p,const struct Outfit*t){
 U32 pack=0;if(!t->body_valid||(p->record_mask&0x1f)!=0x1f||u32(p->record)!=p->item||u32(p->record+12)!=p->cat)return;
 pack=u32(p->record+4);if(!pack||pack==0xffffffffu||pack!=u32(p->record+8))return;
 U32 defpack=0,again=0;U8 record_again[16];U64 def=0,rec=0;
 if(!readmem(p->definition+0x3c,&defpack,4)||defpack!=pack||
    !readmem(p->record_ptr,record_again,sizeof record_again)||!same(record_again,p->record,sizeof record_again)||
    !readmem(p->entry,&def,8)||def!=p->definition||!readmem(p->entry+8,&rec,8)||rec!=p->record_ptr||
    !readmem(def+0x3c,&again,4)||again!=pack)return;
 copy(p->derived_key,p->record,8);p->derived_key[8]=(U8)((t->gender<<4)|1);p->derived_key[9]=4;p->derived_key[10]=0xf;p->derived_key[11]=0xff;p->derived_valid=1;
}
static int snapshot_target(U64 game,int slot,struct Outfit*t,U64 target,U64 anchor){U64 ped=0,indices=0,pools=0,storage=0,es=0,metaobj=0,verify=0;U32 ecs=0,stride=0,count=0,again=0;U8 type=0;U16 dense=0;zero(t,sizeof *t);
 if(!readmem(game+PLAYER_GLOBAL,&ped,8)||!ped)return 0;
 if(target){if(ped!=anchor||ped==target)return 0;ped=target;}
 if(!readmem(ped+0x30,&type,1)||type!=3||!readmem(ped+0x9c,&ecs,4)||(ecs&0x3e0000)!=0x60000)return 0;
 if(!readmem(game+ECS_STRIDE,&stride,4)||stride<=(U32)slot||stride>512||!readmem(game+ECS_INDICES,&indices,8)||!indices||!readmem(game+ECS_POOLS,&pools,8)||!pools)return 0;
 if(!readmem(indices+2*((U64)(ecs&0x1ffff)*stride+slot),&dense,2)||dense==0xffff||!readmem(pools+16*(U64)slot,&storage,8)||!storage||!readmem(pools+16*(U64)slot+8,&es,8)||es<0x170||es>0x10000)return 0;
 read_body(t,ped);
 metaobj=storage+es*dense;if(!readmem(metaobj+0x160,&count,4)||!count||count>MAX_PARTS)return 0;
 for(U32 i=0;i<count;i++){U64 block=0,entry=0,def=0;U32 ids[2];if(!readmem(metaobj+0x168+8*(i/3),&block,8)||!block)return 0;entry=block+0x28*(i%3);if(!readmem(entry,&def,8)||!def||!readmem(def+0x50,ids,8)||!ids[1])return 0;struct Piece *piece=&t->part[t->n++];piece->item=ids[0];piece->cat=ids[1];if(ids[0]&&(jacket(ids[1])||armor(ids[1]))){recover_key(piece,entry,def);derive_key(piece,t);}}
 if(!readmem(metaobj+0x160,&again,4)||again!=count||!readmem(game+PLAYER_GLOBAL,&verify,8)||verify!=(target?anchor:ped)||!readmem(ped+0x9c,&again,4)||again!=ecs)return 0;
 if(t->body_valid){U64 m=0;U32 v=0;if(!readmem(ped+0x20,&m,8)||m!=t->model||!readmem(m+0x264,&v,4)||v!=t->body_field)return 0;}
 {U64 v=0;U32 d=0;U16 idx=0;U8 ty=0;
  if((target&&!t->body_valid)||!readmem(ped+0x30,&ty,1)||ty!=3||
     !readmem(game+ECS_STRIDE,&d,4)||d!=stride||
     !readmem(game+ECS_INDICES,&v,8)||v!=indices||!readmem(game+ECS_POOLS,&v,8)||v!=pools||
     !readmem(indices+2*((U64)(ecs&0x1ffff)*stride+slot),&idx,2)||idx!=dense||
     !readmem(pools+16*(U64)slot,&v,8)||v!=storage||!readmem(pools+16*(U64)slot+8,&v,8)||v!=es||
     !readmem(game+PLAYER_GLOBAL,&v,8)||v!=(target?anchor:ped))return 0;
 }
 t->ped=ped;t->ecs=ecs;for(U32 i=1;i<t->n;i++){struct Piece tmp;copy(&tmp,&t->part[i],sizeof tmp);U32 j=i;while(j&&less(&tmp,&t->part[j-1])){copy(&t->part[j],&t->part[j-1],sizeof tmp);j--;}copy(&t->part[j],&tmp,sizeof tmp);}return 1;}
static int snapshot(U64 game,int slot,struct Outfit*t){return snapshot_target(game,slot,t,0,0);}
static int eq(const struct Outfit*a,const struct Outfit*b){if(a->ped!=b->ped||a->ecs!=b->ecs||a->n!=b->n||a->body_valid!=b->body_valid||(a->body_valid&&(a->model!=b->model||a->body_field!=b->body_field)))return 0;for(U32 i=0;i<a->n;i++){const struct Piece*x=&a->part[i],*y=&b->part[i];if(x->item!=y->item||x->cat!=y->cat||x->key_state!=y->key_state||!same(x->key,y->key,12)||x->derived_valid!=y->derived_valid||(x->derived_valid&&!same(x->derived_key,y->derived_key,12)))return 0;}return 1;}
static void bytes_log(H f,const U8*bytes,U32 n){for(U32 i=0;i<n;i++)hex(f,bytes[i],2);}
static void piece_log(H f,const struct Piece*p){
 logtext(f,"  category=");hex(f,p->cat,8);logtext(f," item=");hex(f,p->item,8);
 if(jacket(p->cat))logtext(f," JACKET/OUTER");if(armor(p->cat))logtext(f," TORSO_ARMOR");
 if(jacket(p->cat)||armor(p->cat)){
  logtext(f," key_status=");switch(p->key_state){case KEY_RECORD:logtext(f,"RECORD_MATCH");break;case KEY_EXTENDED:logtext(f,"EXTENDED_CANDIDATE");break;case KEY_AMBIGUOUS:logtext(f,"AMBIGUOUS");break;case KEY_UNREADABLE:logtext(f,"UNREADABLE");break;case KEY_NO_RECORD:logtext(f,"NULL_RECORD");break;default:logtext(f,"NOT_FOUND");}
  if(p->key_state==KEY_RECORD||p->key_state==KEY_EXTENDED){logtext(f," key=");bytes_log(f,p->key,12);logtext(f," offset=");hex(f,p->key_offset,2);}
 }
 logtext(f,"\r\n");
 if(p->derived_valid){logtext(f,"    BODY_MATCHED_KEY_CANDIDATE=");bytes_log(f,p->derived_key,12);logtext(f," (NOT VALIDATED BY GAME)\r\n");}
 if((jacket(p->cat)||armor(p->cat))&&p->key_state!=KEY_RECORD){
  logtext(f,"    record_mask=");hex(f,p->record_mask,4);logtext(f," record_data=");
  for(U32 i=0;i<44;i++){if(p->record_mask&(1u<<(i/4)))hex(f,p->record[i],2);else logtext(f,"??");if(i%4==3)logtext(f," ");}
  logtext(f,"\r\n");
 }
}
/* Read-only interpretation of the observed table. Never call game routines.
   Group layout: 16 control bytes, then 16 entries of 12 bytes, stride 0xD0.
   A matching slot contains a record index; records have stride 0x58.
   The pack checker follows parent IDs and scans 0xB8-byte pack entries. */
static U64 qword(const U8*p){return (U64)u32(p)|((U64)u32(p+4)<<32);}
static int address_add(U64 base,U64 off,U64*result){if(base<0x10000||base>0x7fffffffffffULL||off>0x7fffffffffffULL-base)return 0;*result=base+off;return 1;}
struct DbResult{U32 status,item,record_id,index,pack_owner,depth,record_words[4];U64 group_addr,record_addr;};
enum{DB_UNKNOWN=0,DB_NOT_FOUND=1,DB_RECORD_MISMATCH=2,DB_PACK_MISSING=3,DB_PACK_MATCH=4,DB_LIMIT=5};
static int db_lookup(const U8*h,U32 item,U32 stride,U64*record,U32*index,U64*group){
 U32 n=u32(h+0x18);U64 map=qword(h+0x20),records=qword(h+0x10);if(h[0x28]!=1||!n||n>0x100000u||(n&(n-1))||!map||!records)return -1;
 U32 initial=(item>>7)&(n-1),tag=item&0x7f;for(U32 probe=0;probe<n&&probe<64;probe++){
  U64 addr;U8 bytes[208];if(!address_add(map,(U64)((initial+probe)&(n-1))*208,&addr)||!readmem(addr,bytes,sizeof bytes))return -1;
  int empty=0;for(U32 j=0;j<16;j++){
   if(bytes[j]==0x80)empty=1;
   if(bytes[j]==tag&&u32(bytes+16+j*12)==item){U32 i=u32(bytes+20+j*12);if(i>=0x100000u||!address_add(records,(U64)i*stride,record))return -1;*index=i;*group=addr;return 1;}
  }if(empty)return 0;
 }return -2;
}
static void verify_pack(const U8*h,U32 item,U32 pack,struct DbResult*r){
 zero(r,sizeof *r);r->item=item;U32 visited[8];U32 cur=item;
 for(U32 depth=0;depth<8;depth++){
  for(U32 j=0;j<depth;j++)if(visited[j]==cur){r->status=DB_LIMIT;return;}visited[depth]=cur;
  U64 rec=0,group=0;U32 index=0;int found=db_lookup(h,cur,88,&rec,&index,&group);
  if(found!=1){r->status=found==0?DB_NOT_FOUND:found==-2?DB_LIMIT:DB_UNKNOWN;return;}
  U8 record[24];if(!readmem(rec,record,sizeof record))return;U32 id=u32(record),parent=u32(record+4),count=u32(record+12);U64 packs=qword(record+16);
  if(depth==0){r->record_id=id;r->record_addr=rec;r->group_addr=group;r->index=index;for(U32 i=0;i<4;i++)r->record_words[i]=u32(record+4*i);}
  if(id!=cur){r->status=DB_RECORD_MISMATCH;return;}
  if(count>256){r->status=DB_LIMIT;return;}
  for(U32 k=0;k<count;k++){U64 address;U32 p=0;if(!address_add(packs,(U64)184*k,&address)||!readmem(address,&p,4))return;if(p==pack){r->status=DB_PACK_MATCH;r->pack_owner=cur;r->depth=depth;return;}}
  if(!parent){r->status=DB_PACK_MISSING;return;}cur=parent;
 }r->status=DB_LIMIT;
}
static void database_evidence(H f,const struct Outfit*t){
 if(!db_layout_ok||!t->body_valid||!game_base)return;
 U64 root=0,header_addr=0,again=0;U8 h[48],h2[48];
 if(!readmem(game_base+0x0AB566C0,&root,8)||!address_add(root,(U64)t->gender*48,&header_addr)||!readmem(header_addr,h,sizeof h))return;
 for(U32 i=0;i<t->n;i++){
  const struct Piece*p=&t->part[i];if(!p->derived_valid)continue;
  struct DbResult a,b;U32 pack=u32(p->derived_key+4);verify_pack(h,p->item,pack,&a);verify_pack(h,p->item,pack,&b);
  logtext(f,"ITEM_PACK_VALIDATION item=");hex(f,p->item,8);logtext(f," pack=");hex(f,pack,8);
  if(!readmem(game_base+0x0AB566C0,&again,8)||again!=root||!readmem(header_addr,h2,sizeof h2)||!same(h,h2,sizeof h)||!same((const U8*)&a,(const U8*)&b,sizeof a)){logtext(f," result=UNSTABLE\r\n");continue;}
  const char*status=a.status==DB_PACK_MATCH?"PACK_MATCH_READ_ONLY":a.status==DB_PACK_MISSING?"PACK_NOT_FOUND":a.status==DB_RECORD_MISMATCH?"RECORD_ID_MISMATCH":a.status==DB_NOT_FOUND?"ITEM_NOT_FOUND":a.status==DB_LIMIT?"LIMIT":"UNREADABLE_OR_UNSUPPORTED";
  logtext(f," result=");logtext(f,status);logtext(f," record_id=");hex(f,a.record_id,8);logtext(f," index=");hex(f,a.index,8);logtext(f," pack_owner=");hex(f,a.pack_owner,8);logtext(f," depth=");hex(f,a.depth,2);logtext(f," record_words=");for(U32 j=0;j<4;j++){hex(f,a.record_words[j],8);logtext(f," ");}logtext(f,"\r\n");
 }
}
/* BuildItemKey rejects a non-null result from the exclusion lookup.
   Same hash group format as ItemLookup, but sizeof(record)==0x50.
   Treat unreadable/unsupported/limited/unstable probes as unknown, never clear. */
static int exclusion_check(const struct Outfit*t,U32 item){
 if(!exclusion_layout_ok||!t->body_valid||!game_base)return -1;
 U64 root=0,addr=0,again=0,record1=0,record2=0,group1=0,group2=0;U32 i1=0,i2=0;U8 h[48],h2[48];
 if(!readmem(game_base+0x0AB56730,&root,8)||!address_add(root,(U64)t->gender*48,&addr)||!readmem(addr,h,48))return -1;
 int a=db_lookup(h,item,80,&record1,&i1,&group1),b=db_lookup(h,item,80,&record2,&i2,&group2);
 if(a!=b||record1!=record2||i1!=i2||group1!=group2||!readmem(game_base+0x0AB56730,&again,8)||again!=root||!readmem(addr,h2,48)||!same(h,h2,48))return -1;
 return a==0?0:a==1?1:-1;
}
static void exclusion_evidence(H f,const struct Outfit*t){
 for(U32 i=0;i<t->n;i++)if(t->part[i].derived_valid){U32 item=t->part[i].item;int result=exclusion_check(t,item);logtext(f,"ITEM_EXCLUSION item=");hex(f,item,8);logtext(f,result==0?" result=NOT_LISTED_READ_ONLY\r\n":result==1?" result=EXCLUDED\r\n":" result=UNKNOWN\r\n");}
}
/* Atomic vtable slot redirection, no code patches. The wrapper preserves
   the original call's argument registers/stack and tail-jumps to original Run.
   The guarded dispatcher builds keys, requests assets and equips one item. */
static const U32 run_slots[]={0x0654FDA8,0x0654FE68,0x065604B8,0x06560578};
__attribute__((visibility("hidden"))) U64 ajr_run_original; __attribute__((visibility("hidden"))) volatile U32 ajr_dispatch_state;
extern __attribute__((visibility("hidden"))) void ajr_run_hook(void);
static U32 installed_mask;static int bridge_installed;
static volatile U32 bridge_seen,bridge_context_state,bridge_slot_index,engine_result,resident_result;
static struct Outfit pending_outfit,hook_outfit;
static int metaped_slot;
static U32 restore_result,request_count,poll_count;static U32 observed_until,observed_run,absent_run,observed_tick;
/* Serial and completion events are worker-owned. Cancel is shared with the callback. */
static U32 pending_job_serial,partner_event_serial,partner_event_kind;
static volatile U32 pending_cancelled;
enum { PARTNER_EVENT_ACCEPTED=1, PARTNER_EVENT_RETRY=2, PARTNER_EVENT_CANCEL=3, PARTNER_EVENT_UNOBSERVED=4 };
static U8 request_out[16] __attribute__((aligned(16)));

static U8 engine_key[16] __attribute__((aligned(16)));
struct PendingBuild {U64 ped,model;U32 ecs,body,item,cat,pack,gender;U8 key[12];};
/* Exact model metadata observed on both controlled and companion entities.
   Do not identify protagonists by body field, clothing, ECS index or adjacency.
   Unknown variants fail closed for automatic discovery; explicit switches
   retain the original validated-identity path. */
static U32 model_role(U64 model){
 U32 h[3],pair[2],id=0,detail=0;
 if(!model||!readmem(model+0x110,h,sizeof h)||!readmem(model+0x170,pair,sizeof pair)||
    !readmem(model+0x218,&id,4)||!readmem(model+0x25c,&detail,4)||
    h[0]!=h[1]||h[0]!=h[2]||h[0]!=id)return 0;
 if(id==0x2fe5af54u&&pair[0]==0xff31a8c6u&&pair[1]==0xd058819fu&&detail==0x1f1bec15u)return 1;
 if(id==0x257e5bacu&&pair[0]==0x2b161c68u&&pair[1]==0x072b3ff4u&&detail==0x080b4e9bu)return 2;
 return 0;
}
static U32 pending_auto_role;
static int partner_auto;
static struct PendingBuild pending_build;
static U64 pending_anchor,pending_anchor_model;
static U32 pending_anchor_ecs,pending_anchor_body;
static void partner_event(U32 kind){if(pending_anchor){partner_event_serial=pending_job_serial;partner_event_kind=kind;}}
static int identity_matches(U64 ped,U32 ecs,U64 model,U32 body){
 U64 m=0;U32 e=0,b=0;U8 type=0;
 return ped&&model&&readmem(ped+0x30,&type,1)&&type==3&&
 readmem(ped+0x9c,&e,4)&&e==ecs&&(e&0x3e0000)==0x60000&&
 readmem(ped+0x20,&m,8)&&m==model&&readmem(m+0x264,&b,4)&&b==body;
}
static int pending_target_matches(void){
 U64 active=0;
 if(!readmem(game_base+PLAYER_GLOBAL,&active,8))return 0;
 if(pending_anchor){
  if(active!=pending_anchor||active==pending_build.ped||
     !identity_matches(active,pending_anchor_ecs,pending_anchor_model,pending_anchor_body))return 0;
 }else if(active!=pending_build.ped)return 0;
 if(pending_anchor){
  if(pending_auto_role&&(model_role(pending_build.model)!=pending_auto_role||model_role(pending_anchor_model)!=3-pending_auto_role))return 0;
  return identity_matches(pending_build.ped,pending_build.ecs,pending_build.model,pending_build.body);
 }
 U64 model=0;U32 ecs=0,body=0;
 return readmem(active+0x9c,&ecs,4)&&ecs==pending_build.ecs&&readmem(active+0x20,&model,8)&&model==pending_build.model&&readmem(model+0x264,&body,4)&&body==pending_build.body;
}
/* A mismatch cannot authorize a game call. Only a verified target can be considered for a fresh worker retry. */
enum { SNAP_INVALID=0, SNAP_MATCH=1, SNAP_CHANGED=2 };
static int pending_snapshot_status(void){
 if(__atomic_load_n(&pending_cancelled,__ATOMIC_ACQUIRE)||(pending_anchor&&!pending_target_matches()))return SNAP_INVALID;
 int readable=snapshot_target(game_base,metaped_slot,&hook_outfit,pending_anchor?pending_build.ped:0,pending_anchor);
 if(pending_anchor&&!pending_target_matches())return SNAP_INVALID;
 if(!readable||!eq(&hook_outfit,&pending_outfit))return pending_anchor?SNAP_CHANGED:SNAP_INVALID;
 return SNAP_MATCH;
}
static int context_slot(U64 ctx,U32 *idx,U8 *state){
 U64 vt=0,thread=0;if(!readmem(ctx,&vt,8)||!readmem(ctx+8,&thread,8)||!thread||!readmem(thread+0x344,state,1))return 0;
 for(U32 i=0;i<4;i++)if(vt==game_base+run_slots[i]-0x88){*idx=i;return 1;}return 0;
}
static int fingerprint(U32 rva,const U8*sig,U32 n){U8 buf[128];return n<=sizeof buf&&readmem(game_base+rva,buf,n)&&same(buf,sig,n);}

/* AOJ common outfit/queue gate, evaluated in read-only mode. Diagnostic only: this does not authorize an equip call. */
static const U8 outfit_cap_sig3[]={0x21,0xd0,0x4c,0x8b,0x1d,0x94,0xd3,0x11,0x05,0x48,0x6b,0xd0,0x38};
static const U8 outfit_cap_sig4[]={0x8b,0x0d,0xa6,0x8c,0x9c,0x02,0x48,0x8b,0x05,0xab,0x8c,0x9c,0x02,0x41,0x89,0xca,0x44,0x8d,0x49,0x01,0x45,0x21,0xc2,0x46,0x8b,0x14,0x90,0x45};
static const U8 outfit_cap_sig6[]={0x41,0x8b,0x85,0x8c,0x01,0x00,0x00};
static const U8 outfit_cap_sig7[]={0x45,0x8b,0xb5,0x74,0x02,0x00,0x00,0x49,0x8b,0x9d,0x90,0x01,0x00,0x00,0x49,0x8b,0xad,0x78,0x02,0x00,0x00};
static const U8 outfit_cap_sig8[]={0x49,0x89,0x7c,0x13,0x18,0x4d,0x89,0x4c,0x13,0x20,0x49,0x89,0x74,0x13,0x28};
static const U8 outfit_cap_sig9[]={0x8b,0x03,0x4c,0x89,0xf9,0x49,0x89,0xed,0x41,0x39,0x45,0x50};
static void common_outfit_evidence(H f){
 U32 n=0;
 n+=fingerprint(0x02778753,outfit_cap_sig3,sizeof outfit_cap_sig3);
 n+=fingerprint(0x04ecce30,outfit_cap_sig4,sizeof outfit_cap_sig4);
 n+=fingerprint(0x039997c2,outfit_cap_sig6,sizeof outfit_cap_sig6);
 n+=fingerprint(0x039997d5,outfit_cap_sig7,sizeof outfit_cap_sig7);
 n+=fingerprint(0x02778784,outfit_cap_sig8,sizeof outfit_cap_sig8);
 n+=fingerprint(0x0399981d,outfit_cap_sig9,sizeof outfit_cap_sig9);
 logtext(f,"COMMON_OUTFIT_CAPABILITY: ");logtext(f,n==6?"MATCH (READ ONLY)\r\n":"UNVERIFIED (READ ONLY)\r\n");
}
#include "signal.h"
static void restore_step(void){
 if(__atomic_load_n(&conflict_stop,__ATOMIC_ACQUIRE)||__atomic_load_n(&pending_cancelled,__ATOMIC_ACQUIRE)){restore_result=3;return;}
 if(!restore_layout_ok||!fingerprint(0x019E4DD0,resident_sig,sizeof resident_sig)||!fingerprint(0x007A0E80,request_sig,sizeof request_sig)||!fingerprint(0x007A0EE0,request_tail,sizeof request_tail)||!fingerprint(0x019E4E60,equip_sig,sizeof equip_sig)||!fingerprint(0x019E4EE0,equip_tail,sizeof equip_tail)){restore_result=4;return;}
 int snap=pending_snapshot_status();if(snap!=SNAP_MATCH){restore_result=snap==SNAP_CHANGED?7:3;return;}
 typedef U8(MS *Resident)(const U8*);
 typedef void(MS *Request)(U8*,const U8*,U32,const float*,const void*,const void*);
 typedef U8(MS *Equip)(void*,U8*,U8,U64,const void*,const void*);
 U8 empty_done[32] __attribute__((aligned(16)))={0},empty_failed[32] __attribute__((aligned(16)))={0};
 float pos[4] __attribute__((aligned(16)))={0};
 if(((Resident)(game_base+0x019E4DD0))(engine_key)){
  resident_result=1;
  U64 proxy=0;if(!readmem(pending_build.ped+0x28,&proxy,8)||!proxy){restore_result=3;return;}
  if(pending_anchor){U64 again=0;snap=pending_snapshot_status();
   if(snap!=SNAP_MATCH){restore_result=snap==SNAP_CHANGED?7:3;return;}
   if(!readmem(pending_build.ped+0x28,&again,8)||again!=proxy){restore_result=3;return;}}
  if(__atomic_load_n(&pending_cancelled,__ATOMIC_ACQUIRE)){restore_result=3;return;}
  if(!pending_anchor&&current_signal()==2){restore_result=8;return;}
  restore_result=((Equip)(game_base+0x019E4E60))((void*)pending_build.ped,engine_key,1,0,empty_done,empty_failed)?1:5;
  return;
 }
 resident_result=2;
 if(poll_count++>=12){restore_result=6;return;}
 if((poll_count&1)==1){
  if(__atomic_load_n(&pending_cancelled,__ATOMIC_ACQUIRE)){restore_result=3;return;}
  zero(request_out,sizeof request_out);
  ((Request)(game_base+0x007A0E80))(request_out,engine_key,0,pos,empty_done,empty_failed);request_count++;
  if(!same(request_out,engine_key,12)){restore_result=2;return;}
 }
}
void MS __attribute__((used,noinline)) ajr_dispatch_tick(U64 ctx){
 if(__atomic_load_n(&conflict_stop,__ATOMIC_ACQUIRE))return;
 U32 state=__atomic_load_n(&ajr_dispatch_state,__ATOMIC_ACQUIRE);if(state!=1&&state!=2&&state!=5)return;
 U32 idx=0;U8 thread_state=0;if(!context_slot(ctx,&idx,&thread_state))return;
 if(state==1){U32 want=1;if(__atomic_compare_exchange_n(&ajr_dispatch_state,&want,3,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE)){bridge_context_state=thread_state;bridge_slot_index=idx;__atomic_store_n(&bridge_seen,1,__ATOMIC_RELEASE);__atomic_store_n(&ajr_dispatch_state,0,__ATOMIC_RELEASE);}return;}
 /* Only perform our one-shot key check on the verified Run callback when
    the thread is in a documented active state and the player still matches. */
 if(thread_state!=2&&thread_state!=3)return;
 U32 want=state;if(!__atomic_compare_exchange_n(&ajr_dispatch_state,&want,3,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE))return;
 if(state==5){restore_step();__atomic_store_n(&ajr_dispatch_state,6,__ATOMIC_RELEASE);return;}
 if(__atomic_load_n(&pending_cancelled,__ATOMIC_ACQUIRE)||!pending_target_matches()){engine_result=3;goto finish;}
 if(pending_anchor){int snap=pending_snapshot_status();if(snap!=SNAP_MATCH){engine_result=snap==SNAP_CHANGED?5:3;goto finish;}}
 /* Builder's body + all three eligibility checks were validated read-only.
    It takes no ped pointer and returns the address of the supplied buffer. */
 U8 check_bytes[128];if(!readmem(game_base+0x01A67930,check_bytes,sizeof builder_sig)||!same(check_bytes,builder_sig,sizeof builder_sig)){engine_result=4;goto finish;}
 zero(engine_key,sizeof engine_key);
 typedef U8*(MS *Builder)(U8*,U32,U32,U32);
 U8*ret=((Builder)(game_base+0x01A67930))(engine_key,pending_build.item,pending_build.gender,pending_build.pack);
 if(ret!=engine_key||u32(engine_key)==0){engine_result=2;goto finish;}
 U8 expected[12];copy(expected,pending_build.key,12);expected[10]=3;
 engine_result=same(engine_key,expected,12)?1:2;
 if(engine_result==1){
  if(!resident_layout_ok||!fingerprint(0x019E4DD0,resident_sig,sizeof resident_sig)){resident_result=3;restore_result=4;goto finish;}
  engine_key[10]=0x0f; /* full LOD mask, as verified in the original worn record */
  restore_step();
 }
 finish:__atomic_store_n(&ajr_dispatch_state,4,__ATOMIC_RELEASE);
}
static int update_slot(U64 slot,U64 expected,U64 replacement){
 U64 actual=0;if((slot&7)||!readmem(slot,&actual,8)||actual!=expected)return 0;
 U32 old=0;if(!VirtualProtect((void*)slot,8,4,&old))return 0;
 U64 want=expected;int changed=__atomic_compare_exchange_n((U64*)slot,&want,replacement,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE);
 U32 dummy=0;int protected=VirtualProtect((void*)slot,8,old,&dummy);
 /* Return -1 if a successful pointer update could not restore protection;
    caller tracks the changed slot and rolls back. */
 return changed?(protected?1:-1):0;
}
static void remove_bridge(H f){
 __atomic_store_n(&ajr_dispatch_state,0,__ATOMIC_RELEASE);
 for(U32 i=0;i<4;i++)if(installed_mask&(1u<<i)){
  int result=update_slot(game_base+run_slots[i],(U64)ajr_run_hook,ajr_run_original);
  logtext(f,"BRIDGE_REMOVE slot=");hex(f,i,1);logtext(f,result==1?" OK\r\n":result==-1?" POINTER_RESTORED_PROTECTION_WARNING\r\n":" NOT_CHANGED_OR_FAILED\r\n");if(result)installed_mask&=~(1u<<i);
 }bridge_installed=0;
}
/* Re-read exact known signatures after the game has a stable outfit.
   Never accept changed code based on a partial match. */
static void recheck_run_at_ready(H f){
 if(run_layout_ok&&!run_darner&&!run_lmb) return;
 logtext(f,"BRIDGE_DIAGNOSTIC: rechecking after player initialization\r\n");
 int a=check(f,game_base,0x03DE1F10,run_sig0,sizeof run_sig0,"Run ready +00");
 int b=check(f,game_base,0x03DE1F90,run_sig1,sizeof run_sig1,"Run ready +80");
 int c=check(f,game_base,0x03DE2010,run_sig2,sizeof run_sig2,"Run ready +100");
 run_layout_ok=a&&b&&c;run_darner=0;run_lmb=0;
 if(run_layout_ok){logtext(f,"BRIDGE_DIAGNOSTIC: ORIGINAL_SIGNATURES_RECOVERED\r\n");return;}
 run_darner=darner_run_matches(f,game_base);run_layout_ok=run_darner;
 if(run_darner){logtext(f,"BRIDGE_DIAGNOSTIC: DARNER_SIGNATURES_VERIFIED\r\n");return;}
 run_lmb=lmb_run_matches(f,game_base,b,c);run_layout_ok=run_lmb;
 if(run_lmb){logtext(f,"BRIDGE_DIAGNOSTIC: LMB_SIGNATURES_VERIFIED\r\n");return;}
 logtext(f,"BRIDGE_DIAGNOSTIC: ORIGINAL_SIGNATURES_STILL_MISMATCH (no hook)\r\n");
 if(!a)dump(f,game_base,0x03DE1F10,sizeof run_sig0,"Run actual +00");
 if(!b)dump(f,game_base,0x03DE1F90,sizeof run_sig1,"Run actual +80");
 if(!c)dump(f,game_base,0x03DE2010,sizeof run_sig2,"Run actual +100");
 for(U32 i=0;i<4;i++){
  U64 ptr=0;
  logtext(f,"BRIDGE_DIAGNOSTIC: slot RVA=");hex(f,run_slots[i],8);
  if(readmem(game_base+run_slots[i],&ptr,8)){
   logtext(f," pointer=");hex(f,ptr,16);
   if(ptr>=game_base&&ptr-game_base<0x10000000ULL){logtext(f," target RVA=");hex(f,ptr-game_base,8);}
  }else logtext(f," UNREADABLE");
  logtext(f,"\r\n");
 }
}
static int install_bridge(H f){
 if(!run_layout_ok||!body_layout_ok||!db_layout_ok||!exclusion_layout_ok){logtext(f,"BRIDGE_INSTALL: SIGNATURE_UNVERIFIED\r\n");return 0;}
 ajr_run_original=game_base+0x03DE1F10;
 /* Refuse conflicts anywhere, before any patch. Confirm all preceding vtable
    pointers in the actual game image and exact original function pointer. */
 for(U32 i=0;i<4;i++){U8 v[144];if(!readmem(game_base+run_slots[i]-0x88,v,sizeof v)||qword(v+0x88)!=ajr_run_original){logtext(f,"BRIDGE_INSTALL: SLOT_CHANGED_OR_UNREADABLE\r\n");return 0;}U32 count=0;for(U32 j=0;j<17;j++){U64 x=qword(v+j*8);if(x>=game_base+0x1000&&x<game_base+0x06500000u)count++;}if(count<14){logtext(f,"BRIDGE_INSTALL: VTABLE_UNVERIFIED\r\n");return 0;}}
 for(U32 i=0;i<4;i++){int result=update_slot(game_base+run_slots[i],ajr_run_original,(U64)ajr_run_hook);if(result)installed_mask|=1u<<i;if(result!=1){logtext(f,"BRIDGE_INSTALL: PATCH_FAILED (ROLLBACK)\r\n");remove_bridge(f);return 0;}}
 bridge_installed=1;__atomic_store_n(&ajr_dispatch_state,1,__ATOMIC_RELEASE);logtext(f,"BRIDGE_INSTALL: OK (4 DATA SLOTS, NO CODE PATCH)\r\n");return 1;
}
static int queue_builder(H f,const struct Outfit*t,const struct Piece*p,const struct Outfit*anchor){
 if(__atomic_load_n(&conflict_stop,__ATOMIC_ACQUIRE)||!bridge_installed||!__atomic_load_n(&bridge_seen,__ATOMIC_ACQUIRE)||observed_until||__atomic_load_n(&ajr_dispatch_state,__ATOMIC_ACQUIRE)!=0){logtext(f,"ENGINE_KEY_TEST: BRIDGE_NOT_READY_OR_BUSY\r\n");return 0;}
 pending_auto_role=0;
 if(anchor&&partner_auto){
  U32 ar=model_role(anchor->model),pr=model_role(t->model);
  if(!ar||pr!=3-ar){logtext(f,"PARTNER_RESTORE: MODEL_IDENTITY_UNVERIFIED\r\n");return 0;}
  pending_auto_role=pr;
 }
 if(!anchor)copy(&queued_piece,p,sizeof *p);
 pending_anchor=anchor?anchor->ped:0;pending_anchor_ecs=anchor?anchor->ecs:0;pending_anchor_model=anchor?anchor->model:0;pending_anchor_body=anchor?anchor->body_field:0;
 pending_build.ped=t->ped;pending_build.model=t->model;pending_build.ecs=t->ecs;pending_build.body=t->body_field;pending_build.item=p->item;pending_build.cat=p->cat;pending_build.pack=u32(p->derived_key+4);pending_build.gender=t->gender;copy(pending_build.key,p->derived_key,12);copy(&pending_outfit,t,sizeof pending_outfit);engine_result=resident_result=restore_result=request_count=poll_count=0;
 if(++pending_job_serial==0)pending_job_serial=1;
 __atomic_store_n(&pending_cancelled,0,__ATOMIC_RELEASE);
 __atomic_store_n(&ajr_dispatch_state,2,__ATOMIC_RELEASE);logtext(f,"ENGINE_KEY_TEST: QUEUED (RESTORE TEST)\r\n");if(anchor)logtext(f,"PARTNER_RESTORE: QUEUED\r\n");return 1;
}
static void report_bridge(H f){
 static U32 reported_seen,wait_ticks,last_requests;
 if(__atomic_load_n(&bridge_seen,__ATOMIC_ACQUIRE)&&!reported_seen){reported_seen=1;logtext(f,"BRIDGE_CALLBACK: OK slot=");hex(f,bridge_slot_index,1);logtext(f," thread_state=");hex(f,bridge_context_state,2);logtext(f,"\r\n");}
 U32 state=__atomic_load_n(&ajr_dispatch_state,__ATOMIC_ACQUIRE);
 if(state==2||state==5){if(++wait_ticks>=8){U32 want=state;if(__atomic_compare_exchange_n(&ajr_dispatch_state,&want,0,0,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE)){wait_ticks=0;partner_event(PARTNER_EVENT_CANCEL);logtext(f,"ENGINE_KEY_TEST: TIMEOUT_NO_ACTIVE_CONTEXT\r\n");}}}
 else if(state==4||state==6){
  wait_ticks=0;
  if(state==4){last_requests=0;logtext(f,engine_result==1?"ENGINE_KEY_TEST: MATCH ":engine_result==2?"ENGINE_KEY_TEST: REJECTED_OR_MISMATCH ":engine_result==3?"ENGINE_KEY_TEST: PLAYER_CHANGED ":engine_result==5?"ENGINE_KEY_TEST: OUTFIT_CHANGED_BEFORE_REQUEST ":"ENGINE_KEY_TEST: SIGNATURE_CHANGED ");bytes_log(f,engine_key,12);logtext(f,"\r\n");}
  if(engine_result!=1){partner_event(engine_result==5?PARTNER_EVENT_RETRY:PARTNER_EVENT_CANCEL);__atomic_store_n(&ajr_dispatch_state,0,__ATOMIC_RELEASE);return;}
  if(request_count!=last_requests){last_requests=request_count;logtext(f,"ASSET_REQUEST_COUNT=");hex(f,request_count,2);logtext(f,"\r\n");}
  if(!restore_result){__atomic_store_n(&ajr_dispatch_state,5,__ATOMIC_RELEASE);return;}
  if(restore_result==8&&!pending_anchor){defer_active(f,&pending_outfit,&queued_piece);__atomic_store_n(&ajr_dispatch_state,0,__ATOMIC_RELEASE);return;}
  logtext(f,restore_result==1?"RESTORE: EQUIP_QUEUED\r\n":restore_result==2?"RESTORE: REQUEST_REJECTED\r\n":restore_result==3?"RESTORE: PLAYER_OR_OUTFIT_CHANGED_OR_PROXY_MISSING\r\n":restore_result==4?"RESTORE: SIGNATURE_UNVERIFIED\r\n":restore_result==5?"RESTORE: EQUIP_REFUSED\r\n":restore_result==7?"RESTORE: OUTFIT_CHANGED_BEFORE_EQUIP\r\n":"RESTORE: LOAD_TIMEOUT\r\n");
  if(restore_result==1){observed_until=tick+12;observed_run=absent_run=observed_tick=0;}
  partner_event(restore_result==1?PARTNER_EVENT_ACCEPTED:restore_result==7?PARTNER_EVENT_RETRY:PARTNER_EVENT_CANCEL);
  __atomic_store_n(&ajr_dispatch_state,0,__ATOMIC_RELEASE);
 }
}
/* A wardrobe entry is not a render probe. Require consecutive fresh samples,
   and retry an accepted companion equip only if stable samples show NO outer piece. */
#define OBSERVATION_SAMPLES 3u
static void observation_gap(void){observed_run=absent_run=observed_tick=0;}
static void observe_restore(H f,const struct Outfit*t){
 if(!observed_until)return;
 if(t->ped!=pending_build.ped||t->ecs!=pending_build.ecs||!t->body_valid||t->model!=pending_build.model||t->body_field!=pending_build.body||hasarmor(t)){logtext(f,"RESTORE: OBSERVATION_CANCELLED\r\n");observed_until=0;observation_gap();return;}
 if(observed_tick+1!=tick)observation_gap();
 observed_tick=tick;
 U32 outer=0,exact=0,unverified=0,mismatch=0;
 for(U32 i=0;i<t->n;i++){
  const struct Piece*p=&t->part[i];
  if(!jacket(p->cat))continue;
  outer++;
  if(p->cat!=pending_build.cat||p->item!=pending_build.item)continue;
  if(!p->derived_valid){unverified=1;continue;}
  if(same(p->derived_key,pending_build.key,12))exact++;
  else mismatch=1;
 }
 if(outer==1&&exact==1){
  if(!observed_run)logtext(f,pending_anchor?"PARTNER_RESTORE: EXACT_PACK_SEEN (PROVISIONAL)\r\n":"RESTORE: EXACT_PACK_SEEN (PROVISIONAL)\r\n");
  if(++observed_run>=OBSERVATION_SAMPLES){logtext(f,pending_anchor?"PARTNER_RESTORE: VERIFIED_WORN (EXACT PACK) (OUTFIT DATA ONLY; 3 SAMPLES)\r\n":"RESTORE: VERIFIED_WORN (EXACT PACK) (OUTFIT DATA ONLY; 3 SAMPLES)\r\n");observed_until=0;return;}
 }else{
  if(observed_run)logtext(f,pending_anchor?"PARTNER_RESTORE: PROVISIONAL_LOST\r\n":"RESTORE: PROVISIONAL_LOST\r\n");
  observed_run=0;
 }
 if(!outer)absent_run++;else absent_run=0;
 if(tick>=observed_until){
  if(unverified)logtext(f,pending_anchor?"PARTNER_RESTORE: VARIANT_UNVERIFIED\r\n":"RESTORE: VARIANT_UNVERIFIED\r\n");
  else if(mismatch)logtext(f,pending_anchor?"PARTNER_RESTORE: VARIANT_MISMATCH\r\n":"RESTORE: VARIANT_MISMATCH\r\n");
  else if(!outer){logtext(f,"RESTORE: NOT_OBSERVED\r\n");if(pending_anchor&&absent_run>=OBSERVATION_SAMPLES)partner_event(PARTNER_EVENT_UNOBSERVED);}
  else logtext(f,"RESTORE: OUTFIT_NOT_CONFIRMED (NO RETRY)\r\n");
  observed_until=0;
 }
}
static int restore_validated(H f,const struct Outfit*t,const struct Piece*p,const struct Outfit*anchor){
 for(U32 i=0;i<t->n;i++)if(jacket(t->part[i].cat)){logtext(f,t->part[i].item==p->item&&t->part[i].cat==p->cat?"RESTORE_PREFLIGHT: ALREADY_WORN (SKIP)\r\n":"RESTORE_PREFLIGHT: OTHER_OUTER_PIECE (SKIP)\r\n");return 0;}
 if(hasarmor(t)||!db_layout_ok||!p->derived_valid||!t->body_valid){logtext(f,"RESTORE_PREFLIGHT: IDENTITY_OR_KEY_UNVERIFIED (SKIP)\r\n");return 0;}
 U64 root=0,addr=0,again=0;U8 h[48],h2[48];struct DbResult a,b;
 if(!readmem(game_base+0x0AB566C0,&root,8)||!address_add(root,(U64)t->gender*48,&addr)||!readmem(addr,h,48)){logtext(f,"RESTORE_PREFLIGHT: DATABASE_UNREADABLE\r\n");return 0;}
 U32 pack=u32(p->derived_key+4);verify_pack(h,p->item,pack,&a);verify_pack(h,p->item,pack,&b);
 if(!readmem(game_base+0x0AB566C0,&again,8)||again!=root||!readmem(addr,h2,48)||!same(h,h2,48)||!same((const U8*)&a,(const U8*)&b,sizeof a)||a.status!=DB_PACK_MATCH){logtext(f,"RESTORE_PREFLIGHT: SAVED_PACK_NOT_CONFIRMED (SKIP)\r\n");return 0;}
 int excluded=exclusion_check(t,p->item);if(excluded!=0){logtext(f,excluded==1?"RESTORE_PREFLIGHT: ITEM_EXCLUDED (SKIP)\r\n":"RESTORE_PREFLIGHT: EXCLUSION_UNVERIFIED (SKIP)\r\n");return 0;}
 logtext(f,"RESTORE_PREFLIGHT: READY_READ_ONLY item=");hex(f,p->item,8);logtext(f," key=");bytes_log(f,p->derived_key,12);logtext(f," (GUARDED EQUIP)\r\n");return queue_builder(f,t,p,anchor);
}
/* One bounded armor-cycle memory per exact live protagonist identity. The memory is
   independent from the currently scheduled equip job and survives quick armor re-equips.
   Never infer an absent jacket: only record a previously observed, verified jacket. */
#define WARDROBE_OFF_TICKS 30u
#define WARDROBE_MISSING_TICKS 12u
struct WardrobeCore {U32 cat,item;};
struct WardrobeMemory {
 U64 ped,model;U32 ecs,body,role,last_seen,off_until,removed_tick,core_n;
 U8 valid,armor_on,extra_count;struct Piece piece;struct WardrobeCore core[MAX_PARTS];
};
static struct WardrobeMemory wardrobe_memory[2];
static int active_from_memory,partner_from_memory;
/* Documented MetaPed gear categories (JOAAT of category names).
   Match category, not item ID: variants share the same category.
   The 2026-12-30 session identified headphones and bag straps.
   Keep the existing accessory list and add explicit headgear, bags and
   carrying equipment; unknown categories are intentionally not exempted. */
static int wardrobe_accessory(U32 cat){
 switch(cat){
  case 0xD49A5421u: case 0x9925C067u: case 0xAA762282u: case 0xBF718B3Au: /* previous */
  case 0xBCC9A791u: /* headphones */
  case 0x36F78B53u: /* bagstraps */
  case 0xA0D27180u: /* backpacks */
  case 0x8D150D40u: /* handbags */
  case 0xB57E3AA1u: /* dufflebags */
  case 0xBC87A0F7u: /* slings */
  case 0x9BD332FBu: /* holstersshoulder */
  case 0xE193801Eu: /* holstersleg */
  case 0xECA1A362u: /* holstersarm */
  case 0x1ED4D745u: /* parachutes */
  case 0x119F1244u: /* helmets */
  case 0x7505EF42u: /* masks */
  case 0x7A4CDFC3u: /* goggles */
  case 0xB8F8D0AEu: /* bandanas */
   return 1;
  default:return 0;
 }
}
static int wardrobe_core_piece(U32 cat){return !armor(cat)&&!jacket(cat)&&!wardrobe_accessory(cat);}
static int wardrobe_id(const struct WardrobeMemory*w,U64 ped,U32 ecs,U64 model,U32 body){return w->valid&&w->ped==ped&&w->ecs==ecs&&w->model==model&&w->body==body;}
static void wardrobe_forget(U64 ped,U32 ecs,U64 model,U32 body){for(U32 i=0;i<2;i++)if(wardrobe_id(&wardrobe_memory[i],ped,ecs,model,body))wardrobe_memory[i].valid=0;}
static struct WardrobeMemory*wardrobe_find(const struct Outfit*t){
 if(!t->body_valid)return 0;
 for(U32 i=0;i<2;i++){
  struct WardrobeMemory*w=&wardrobe_memory[i];
  if(w->valid&&(tick-w->last_seen>=WARDROBE_MISSING_TICKS||(!w->armor_on&&tick>=w->off_until)))w->valid=0;
  if(wardrobe_id(w,t->ped,t->ecs,t->model,t->body_field))return w;
  if(w->valid&&w->ped==t->ped)w->valid=0;
 }
 return 0;
}
/* A weapon/bag transition can insert new categories into the sorted outfit
   without replacing any original clothing. Compare the original pairs as
   a subsequence and reject missing, replaced or duplicate original categories.
   Limit unknown additions to four, matching the observed session transition.
   Never change the remembered jacket or its identity on this path. */
#define WARDROBE_EXTRA_LIMIT 4u
static int wardrobe_match_core(H f,struct WardrobeMemory*w,const struct Outfit*t){
 U32 n=0,extra=0,last_extra_cat=0;
 for(U32 i=0;i<t->n;i++)if(wardrobe_core_piece(t->part[i].cat)){
  U32 cat=t->part[i].cat,item=t->part[i].item;
  if(n<w->core_n&&w->core[n].cat==cat&&w->core[n].item==item){n++;continue;}
  if((n<w->core_n&&cat>=w->core[n].cat)||(n&&cat==w->core[n-1].cat)||
     (extra&&cat==last_extra_cat)||!item||extra>=WARDROBE_EXTRA_LIMIT){
   logtext(f,"WARDROBE_MEMORY: CORE_DIFFERENCE old_cat=");hex(f,n<w->core_n?w->core[n].cat:0,8);logtext(f," new_cat=");hex(f,cat,8);logtext(f,"\r\n");return 0;
  }
  extra++;last_extra_cat=cat;
 }
 if(!n||n!=w->core_n){logtext(f,"WARDROBE_MEMORY: CORE_PIECE_MISSING\r\n");return 0;}
 if(extra!=w->extra_count){
  if(extra){logtext(f,"WARDROBE_MEMORY: CORE_ADDITIONS_PRESERVED count=");hex(f,extra,4);logtext(f,"\r\n");}
  w->extra_count=(U8)extra;
 }
 return 1;
}
static int wardrobe_has_outer(const struct Outfit*t){for(U32 i=0;i<t->n;i++)if(jacket(t->part[i].cat))return 1;return 0;}
static struct WardrobeMemory*wardrobe_follow(H f,const struct Outfit*t){
 struct WardrobeMemory*w=wardrobe_find(t);if(!w)return 0;
 if(wardrobe_has_outer(t)){
  /* A provisional sighting must not erase the armor-cycle memory. A different
     outer, identity, or core change still invalidates it immediately. */
  U32 outer=0,exact=0;
  if(observed_until&&pending_build.ped==t->ped&&pending_build.ecs==t->ecs&&pending_build.model==t->model&&pending_build.body==t->body_field&&!hasarmor(t)){
   for(U32 i=0;i<t->n;i++)if(jacket(t->part[i].cat)){outer++;if(t->part[i].item==w->piece.item&&t->part[i].cat==w->piece.cat&&t->part[i].derived_valid&&same(t->part[i].derived_key,w->piece.derived_key,12)&&same(t->part[i].derived_key,pending_build.key,12))exact++;}
  }
  if(outer!=1||exact!=1){w->valid=0;return 0;}
 }
 if(!wardrobe_match_core(f,w,t)){w->valid=0;logtext(f,"WARDROBE_MEMORY: CORE_CHANGED (DISCARDED)\r\n");return 0;}
 int on=hasarmor(t);w->last_seen=tick;
 if(on&&!w->armor_on){w->armor_on=1;w->off_until=0;logtext(f,"WARDROBE_MEMORY: REARMED (SAME IDENTITY)\r\n");}
 else if(!on&&w->armor_on){w->armor_on=0;w->off_until=tick+WARDROBE_OFF_TICKS;w->removed_tick=tick;}
 return w;
}
static void wardrobe_remember(const struct Outfit*t,const struct Piece*p){
 if(!t->body_valid||!p->derived_valid||!p->item||!jacket(p->cat)||wardrobe_has_outer(t))return;
 U32 n=0;for(U32 i=0;i<t->n;i++)if(wardrobe_core_piece(t->part[i].cat))n++;
 if(!n)return;
 struct WardrobeMemory*w=wardrobe_find(t);U32 role=model_role(t->model);
 if(!w){for(U32 i=0;i<2;i++)if(wardrobe_memory[i].valid&&role&&wardrobe_memory[i].role==role)wardrobe_memory[i].valid=0;
  for(U32 i=0;i<2;i++)if(!wardrobe_memory[i].valid){w=&wardrobe_memory[i];break;}
 }
 if(!w){w=wardrobe_memory[0].last_seen<=wardrobe_memory[1].last_seen?&wardrobe_memory[0]:&wardrobe_memory[1];}
 w->valid=1;w->ped=t->ped;w->ecs=t->ecs;w->model=t->model;w->body=t->body_field;w->role=role;w->last_seen=tick;
 w->armor_on=hasarmor(t);w->off_until=w->armor_on?0:tick+WARDROBE_OFF_TICKS;w->removed_tick=0;w->core_n=0;w->extra_count=0;copy(&w->piece,p,sizeof *p);
 for(U32 i=0;i<t->n;i++)if(wardrobe_core_piece(t->part[i].cat)){w->core[w->core_n].cat=t->part[i].cat;w->core[w->core_n++].item=t->part[i].item;}
}
static int wardrobe_recover_active(H f,const struct Outfit*t,const struct WardrobeMemory*w){
 if(!w||!w->valid||!wardrobe_id(w,t->ped,t->ecs,t->model,t->body_field))return 0;
 saved_n=1;copy(&saved[0],&w->piece,sizeof saved[0]);saved_ped=t->ped;saved_ecs=t->ecs;saved_model=t->model;saved_body=t->body_field;saved_body_valid=t->body_valid;last_outer_tick=tick;active_from_memory=1;
 logtext(f,"WARDROBE_MEMORY: ACTIVE_JACKET_RECOVERED\r\n");return 1;
}
#include "defer.h"
static struct Piece active_retry_piece;
static U64 active_retry_ped,active_retry_model;
static U32 active_retry_ecs,active_retry_body,active_retry_until;
static void active_retry_tick(H f,const struct Outfit*t){
 if(!active_retry_until)return;
 if(tick>=active_retry_until||!t->body_valid||t->ped!=active_retry_ped||t->ecs!=active_retry_ecs||t->model!=active_retry_model||t->body_field!=active_retry_body||hasarmor(t)){active_retry_until=0;return;}
 for(U32 i=0;i<t->n;i++)if(jacket(t->part[i].cat)){active_retry_until=0;return;}
 if(observed_until||__atomic_load_n(&ajr_dispatch_state,__ATOMIC_ACQUIRE)!=0)return;
 active_retry_until=0;if(current_signal()==2){defer_active(f,t,&active_retry_piece);return;}restore_validated(f,t,&active_retry_piece,0);
}
static void restore_preflight(H f,const struct Outfit*t){
 if(!saved_n){logtext(f,"RESTORE_PREFLIGHT: NO_SAVED_JACKET\r\n");return;}
 if(saved_n!=1){logtext(f,"RESTORE_PREFLIGHT: MULTIPLE_OUTER_PIECES (SKIP)\r\n");return;}
 if(!saved_body_valid||!t->body_valid||saved_ped!=t->ped||saved_ecs!=t->ecs||saved_model!=t->model||saved_body!=t->body_field){logtext(f,"RESTORE_PREFLIGHT: IDENTITY_OR_KEY_UNVERIFIED (SKIP)\r\n");return;}
 wardrobe_remember(t,&saved[0]);
 if(current_signal()==2){active_retry_until=0;defer_active(f,t,&saved[0]);return;}
 if(pending_job_serial&&(observed_until||__atomic_load_n(&ajr_dispatch_state,__ATOMIC_ACQUIRE)!=0)){
  copy(&active_retry_piece,&saved[0],sizeof active_retry_piece);active_retry_ped=t->ped;active_retry_model=t->model;active_retry_ecs=t->ecs;active_retry_body=t->body_field;active_retry_until=tick+24;
  logtext(f,pending_anchor?"RESTORE: WAITING_FOR_PARTNER_JOB\r\n":"RESTORE: WAITING_FOR_PREVIOUS_JOB\r\n");return;
 }
 restore_validated(f,t,&saved[0],0);
}
static void detect(H f,const struct Outfit*t){struct WardrobeMemory*w=wardrobe_find(t);if(t->ped!=last.ped||t->ecs!=last.ecs||(last.body_valid&&t->body_valid&&last.model!=t->model)){saved_n=0;last_outer_tick=0;active_from_memory=0;logtext(f,"PLAYER_CHANGED (memory reset)\r\n");}int prev=last.ped==t->ped&&last.ecs==t->ecs&&(!last.body_valid||!t->body_valid||last.model==t->model)&&hasarmor(&last),now=hasarmor(t);if(active_from_memory&&!w){saved_n=0;active_from_memory=0;}logtext(f,"OUTFIT_CHANGED: count=");hex(f,t->n,4);logtext(f,now?" armor=ON\r\n":" armor=OFF\r\n");
 if(t->body_valid){logtext(f,"PLAYER_BODY_FIELD=");hex(f,t->body_field,8);logtext(f," gender=");hex(f,t->gender,1);logtext(f,"\r\n");}else logtext(f,"PLAYER_BODY_FIELD: UNVERIFIED\r\n");database_evidence(f,t);exclusion_evidence(f,t);for(U32 i=0;i<t->n;i++)if(jacket(t->part[i].cat)||armor(t->part[i].cat)){piece_log(f,&t->part[i]);}if(!prev&&now){if(tick-last_outer_tick>4)saved_n=0;
 if(!saved_n)wardrobe_recover_active(f,t,w);
 if(saved_n==1&&saved_body_valid&&t->body_valid&&saved_ped==t->ped&&saved_ecs==t->ecs&&saved_model==t->model&&saved_body==t->body_field)wardrobe_remember(t,&saved[0]);
 if(!pending_anchor&&pending_job_serial&&pending_build.ped==t->ped&&pending_build.ecs==t->ecs&&pending_build.model==t->model&&pending_build.body==t->body_field)__atomic_store_n(&pending_cancelled,1,__ATOMIC_RELEASE);
 logtext(f,"ARMOR_EQUIPPED: saved outer pieces=");hex(f,saved_n,4);logtext(f,"\r\n");for(U32 i=0;i<saved_n;i++)piece_log(f,&saved[i]);}if(!now&&(prev||(w&&w->removed_tick==tick))){if(!saved_n&&w&&w->removed_tick==tick)wardrobe_recover_active(f,t,w);logtext(f,"ARMOR_REMOVED: restore candidates (NOT APPLIED)=");hex(f,saved_n,4);logtext(f,"\r\n");for(U32 i=0;i<saved_n;i++)piece_log(f,&saved[i]);restore_preflight(f,t);saved_n=0;active_from_memory=0;}if(!now){U32 n=0;for(U32 i=0;i<t->n;i++)if(jacket(t->part[i].cat)&&t->part[i].item)copy(&saved[n++],&t->part[i],sizeof saved[0]);if(n){saved_n=n;active_from_memory=0;last_outer_tick=tick;saved_ped=t->ped;saved_ecs=t->ecs;saved_model=t->model;saved_body=t->body_field;saved_body_valid=t->body_valid;}else if(tick-last_outer_tick>4)saved_n=0;}copy(&last,t,sizeof last);}
/* Read-only companion discovery and identity validation. */
struct ProbeIdentity { U64 ped,model; U32 ecs,body; };
struct ProbePart { U32 cat,item; };
struct ProbeOutfit { U32 total,n,armor_n,jacket_n; struct ProbePart part[MAX_PARTS]; };
static struct ProbeIdentity probe_active,probe_candidate;
static struct ProbeOutfit probe_a,probe_b,probe_last;
static U32 probe_failures;
static int probe_readable;
static int probe_identity_matches(const struct ProbeIdentity *id){
 U64 model=0; U32 ecs=0,body=0; U8 type=0;
 return id->ped && id->model &&
  readmem(id->ped+0x30,&type,1) && type==3 &&
  readmem(id->ped+0x9c,&ecs,4) && ecs==id->ecs && (ecs&0x3e0000)==0x60000 &&
  readmem(id->ped+0x20,&model,8) && model==id->model &&
  readmem(model+0x264,&body,4) && body==id->body;
}
static int probe_read(U64 game,int slot,const struct ProbeIdentity *id,struct ProbeOutfit *o){
 U64 indices=0,pools=0,storage=0,es=0,addr=0,dense_addr=0,active=0,check_ptr=0;
 U32 stride=0,count=0,again=0; U16 dense=0,check_dense=0;
 zero(o,sizeof *o);
 if(!probe_identity_matches(id) || !readmem(game+PLAYER_GLOBAL,&active,8) || !active || active==id->ped) return 0;
 if(slot<0 || !readmem(game+ECS_STRIDE,&stride,4) || stride<=(U32)slot || stride>512 ||
    !readmem(game+ECS_INDICES,&indices,8) || !readmem(game+ECS_POOLS,&pools,8) ||
    !address_add(indices,2*((U64)(id->ecs&0x1ffff)*stride+(U32)slot),&dense_addr) ||
    !readmem(dense_addr,&dense,2) || dense==0xffff ||
    !address_add(pools,16*(U64)slot,&addr) || !readmem(addr,&storage,8) ||
    !readmem(addr+8,&es,8) || es<0x170 || es>0x10000 ||
    !address_add(storage,es*dense,&addr) ||
    !readmem(addr+0x160,&count,4) || !count || count>MAX_PARTS) return 0;
 o->total=count;
 for(U32 i=0;i<count;i++){
  U64 block=0,entry=0,def=0; U32 ids[2];
  if(!readmem(addr+0x168+8*(i/3),&block,8) ||
     !address_add(block,0x28*(i%3),&entry) ||
     !readmem(entry,&def,8) || !def || !readmem(def+0x50,ids,8) || !ids[1]) return 0;
  if(!jacket(ids[1]) && !armor(ids[1])) continue;
  struct ProbePart part={ids[1],ids[0]};
  U32 j=o->n++;
  while(j && (o->part[j-1].cat>part.cat || (o->part[j-1].cat==part.cat && o->part[j-1].item>part.item))){
   o->part[j]=o->part[j-1]; j--;
  }
  o->part[j]=part;
  if(jacket(ids[1])&&ids[0]) o->jacket_n++;
  if(armor(ids[1])) o->armor_n++;
 }
 if(!readmem(addr+0x160,&again,4) || again!=count ||
    !readmem(game+ECS_STRIDE,&again,4) || again!=stride ||
    !readmem(game+ECS_INDICES,&check_ptr,8) || check_ptr!=indices ||
    !readmem(game+ECS_POOLS,&check_ptr,8) || check_ptr!=pools ||
    !readmem(dense_addr,&check_dense,2) || check_dense!=dense ||
    !readmem(pools+16*(U64)slot,&check_ptr,8) || check_ptr!=storage ||
    !readmem(pools+16*(U64)slot+8,&check_ptr,8) || check_ptr!=es ||
    !probe_identity_matches(id) || !readmem(game+PLAYER_GLOBAL,&check_ptr,8) || check_ptr!=active) return 0;
 return 1;
}
static void probe_log_id(H f,const char *label,const struct ProbeIdentity *id){
 logtext(f,label);logtext(f," ped=");hex(f,id->ped,16);logtext(f," ecs=");hex(f,id->ecs,8);
 logtext(f," model=");hex(f,id->model,16);logtext(f," body=");hex(f,id->body,8);logtext(f,"\r\n");
}
/* The 0x100-spaced neighborhood is only a bounded discovery mechanism.
   A candidate must have the exact opposite protagonist model, a distinct
   live ECS handle and stable identity, then pass the usual full outfit checks. */
static int automatic_partner(const struct Outfit*active,struct ProbeIdentity*out){
 U32 role=model_role(active->model),n=0;U64 ped=0;
 if(!role||!active->body_valid||!identity_matches(active->ped,active->ecs,active->model,active->body_field)||
    !readmem(game_base+PLAYER_GLOBAL,&ped,8)||ped!=active->ped)return 0;
 for(int k=-8;k<=8;k++){
  if(!k)continue;
  U64 candidate=k<0?active->ped-(U64)(-k)*0x100:active->ped+(U64)k*0x100;
  struct ProbeIdentity id={0};U8 ty=0;
  if(candidate<0x10000||candidate>0x7fffffffffffULL-0x1000||candidate==active->ped||
     !readmem(candidate+0x30,&ty,1)||ty!=3||!readmem(candidate+0x9c,&id.ecs,4)||
     (id.ecs&0x1ffffu)==(active->ecs&0x1ffffu)||(id.ecs&0x3e0000)!=0x60000||
     !readmem(candidate+0x20,&id.model,8)||id.model==active->model||model_role(id.model)!=3-role||
     !readmem(id.model+0x264,&id.body,4))continue;
  id.ped=candidate;
  if(!probe_identity_matches(&id)||model_role(id.model)!=3-role)continue;
  if(++n==1)*out=id;
 }
 if(!readmem(game_base+PLAYER_GLOBAL,&ped,8)||ped!=active->ped||
    !identity_matches(active->ped,active->ecs,active->model,active->body_field)||model_role(active->model)!=role)return 0;
 return n==1?1:n>1?-1:0;
}
/* Independent companion wardrobe history: transient outfit reads are not identity changes.
   A paused history cannot schedule a restore until both full snapshots agree again.
   Keep only an already observed armor-on cycle with one verified jacket, for at most 6s. */
#define PARTNER_HOLD_TICKS 12u
static struct Outfit partner_full_a,partner_full_b;
static struct ProbeIdentity partner_history_id,partner_history_anchor;
static struct Piece partner_saved;
static U32 partner_saved_n,partner_previous_armor,partner_last_outer,partner_wait_until;
static U32 partner_gap_tick;
#define PARTNER_RETRY_LIMIT 3u
#define PARTNER_RETRY_WINDOW 30u
static U32 partner_attempts,partner_job_id,partner_retry_at,partner_unobserved_retry;
static struct Outfit partner_retry_base;
static int partner_history_valid,partner_history_auto,partner_gap_active;
static int same_identity(const struct ProbeIdentity*a,const struct ProbeIdentity*b){
 return a->ped==b->ped&&a->model==b->model&&a->ecs==b->ecs&&a->body==b->body;
}
static void clear_partner_transaction(void){
 if(partner_job_id&&pending_job_serial==partner_job_id)__atomic_store_n(&pending_cancelled,1,__ATOMIC_RELEASE);
 partner_wait_until=partner_attempts=partner_job_id=partner_retry_at=partner_unobserved_retry=0;
}
static void reset_partner_history(void){
 clear_partner_transaction();
 partner_history_valid=partner_history_auto=partner_gap_active=0;
 partner_saved_n=partner_previous_armor=partner_last_outer=partner_gap_tick=0;partner_from_memory=0;
}
static int partner_history_matches(void){
 return partner_history_valid&&same_identity(&partner_history_id,&probe_candidate)&&
        same_identity(&partner_history_anchor,&probe_active)&&
        (!partner_history_auto||partner_auto);
}
static int can_hold_partner_history(U64 game){
 U64 current=0;U32 role=0;
 if(!partner_history_matches()||(!partner_previous_armor&&(!partner_wait_until||tick>=partner_wait_until))||partner_saved_n!=1||!partner_saved.derived_valid||
    (partner_gap_active&&tick-partner_gap_tick>=PARTNER_HOLD_TICKS)||
    partner_history_id.ped==partner_history_anchor.ped||
    !readmem(game+PLAYER_GLOBAL,&current,8)||current!=partner_history_anchor.ped||
    !probe_identity_matches(&partner_history_anchor)||!probe_identity_matches(&partner_history_id))return 0;
 if(partner_history_auto){role=model_role(partner_history_anchor.model);if(!role||model_role(partner_history_id.model)!=3-role)return 0;}
 return 1;
}
static void pause_partner_history(H f,U64 game){
 if(!can_hold_partner_history(game)){
  if(partner_gap_active||(partner_history_valid&&(partner_previous_armor||partner_wait_until)&&partner_saved_n))
   logtext(f,"PARTNER_HISTORY: DISCARDED (identity or bounded read window not verified)\r\n");
  if(partner_history_valid)wardrobe_forget(partner_history_id.ped,partner_history_id.ecs,partner_history_id.model,partner_history_id.body);
  reset_partner_history();return;
 }
 if(!partner_gap_active){partner_gap_active=1;partner_gap_tick=tick;
  logtext(f,"PARTNER_HISTORY: HELD (temporary outfit read instability)\r\n");}
}
static void partner_probe(H f,U64 game,int slot,const struct Outfit *current){
 if(!current->body_valid) return;
 struct ProbeIdentity now={current->ped,current->model,current->ecs,current->body_field};
 if(!probe_active.ped || probe_active.ped!=now.ped || probe_active.ecs!=now.ecs ||
    probe_active.model!=now.model || probe_active.body!=now.body){
  probe_log_id(f,"PARTNER_PROBE: ACTIVE", &now);
  zero(&probe_candidate,sizeof probe_candidate);partner_auto=0;
  if(probe_active.ped && probe_active.ped!=now.ped && probe_active.ecs!=now.ecs){
   probe_candidate=probe_active;
   probe_log_id(f,"PARTNER_PROBE: PREVIOUS_PLAYER_CANDIDATE", &probe_candidate);
  }
  probe_active=now;probe_readable=0;probe_failures=0;
 }
 struct ProbeIdentity found={0};int result=automatic_partner(current,&found);
 if(result==1){
  if(!same((const U8*)&found,(const U8*)&probe_candidate,sizeof found)){
   probe_candidate=found;probe_readable=0;probe_failures=0;
   probe_log_id(f,"PARTNER_AUTO: IDENTIFIED", &found);
  }else if(!partner_auto)probe_log_id(f,"PARTNER_AUTO: IDENTIFIED", &found);
  partner_auto=1;
 }else if(partner_auto||result<0){
  if(probe_candidate.ped)wardrobe_forget(probe_candidate.ped,probe_candidate.ecs,probe_candidate.model,probe_candidate.body);
  if(probe_candidate.ped)logtext(f,result<0?"PARTNER_AUTO: AMBIGUOUS (SKIP)\r\n":"PARTNER_AUTO: IDENTITY_LOST\r\n");
  zero(&probe_candidate,sizeof probe_candidate);probe_readable=0;probe_failures=0;partner_auto=0;
 }
 if(!probe_candidate.ped) return;
 if(!probe_read(game,slot,&probe_candidate,&probe_a) ||
    !probe_read(game,slot,&probe_candidate,&probe_b) ||
    !same((const U8*)&probe_a,(const U8*)&probe_b,sizeof probe_a)){
  if(++probe_failures>=4&&!can_hold_partner_history(game)){
   logtext(f,"PARTNER_PROBE: CANDIDATE_LOST (switch again to reacquire)\r\n");
   zero(&probe_candidate,sizeof probe_candidate);probe_readable=0;partner_auto=0;
  }
  return;
 }
 probe_failures=0;
 if(!probe_readable || !same((const U8*)&probe_last,(const U8*)&probe_b,sizeof probe_b)){
  logtext(f,probe_readable?"PARTNER_PROBE: CANDIDATE_OUTFIT_CHANGED":"PARTNER_PROBE: CANDIDATE_READABLE");
  logtext(f," armor=");hex(f,probe_b.armor_n,4);logtext(f," jackets=");hex(f,probe_b.jacket_n,4);
  logtext(f," pieces=");hex(f,probe_b.total,4);logtext(f,"\r\n");
  for(U32 i=0;i<probe_b.n;i++){
   logtext(f,"PARTNER_PROBE: PIECE category=");hex(f,probe_b.part[i].cat,8);
   logtext(f," item=");hex(f,probe_b.part[i].item,8);logtext(f,"\r\n");
  }
  copy(&probe_last,&probe_b,sizeof probe_last);probe_readable=1;
 }
}
/* Only explicitly recognized accessory categories may differ on a retry.
   The original full-snapshot equality check remains in every actual equip callback. */
static int retry_accessory(U32 cat){return wardrobe_accessory(cat);}
static void retry_core_difference(H f,const struct Piece*a,const struct Piece*b){
 logtext(f,"PARTNER_RETRY: CORE_DIFFERENCE old_cat=");hex(f,a?a->cat:0,8);logtext(f," old_item=");hex(f,a?a->item:0,8);
 logtext(f," new_cat=");hex(f,b?b->cat:0,8);logtext(f," new_item=");hex(f,b?b->item:0,8);logtext(f,"\r\n");
}
static int retry_same_core(H f,const struct Outfit*a,const struct Outfit*b){
 if(a->ped!=b->ped||a->model!=b->model||a->ecs!=b->ecs||!a->body_valid||!b->body_valid||a->body_field!=b->body_field||a->gender!=b->gender)return 0;
 U32 i=0,j=0;
 for(;;){
  while(i<a->n&&retry_accessory(a->part[i].cat))i++;
  while(j<b->n&&retry_accessory(b->part[j].cat))j++;
  if(i==a->n||j==b->n){if(i==a->n&&j==b->n)return 1;retry_core_difference(f,i<a->n?&a->part[i]:0,j<b->n?&b->part[j]:0);return 0;}
  const struct Piece*x=&a->part[i++],*y=&b->part[j++];
  if(armor(x->cat)||jacket(x->cat)||armor(y->cat)||jacket(y->cat)||x->cat!=y->cat||x->item!=y->item){retry_core_difference(f,x,y);return 0;}
 }
}
static void partner_retry_tick(H f,const struct Outfit*t,const struct Outfit*active){
 if(tick>=partner_wait_until){logtext(f,"PARTNER_RESTORE: WAIT_TIMEOUT\r\n");clear_partner_transaction();partner_saved_n=0;return;}
 if(partner_job_id){
  if(partner_event_serial!=partner_job_id)return;
  if(partner_event_kind==PARTNER_EVENT_ACCEPTED){
   /* Accepted equip is not repeated while observation is pending. */
   if(!observed_until||pending_job_serial!=partner_job_id){clear_partner_transaction();partner_saved_n=0;}
   return;
  }
  if(partner_event_kind==PARTNER_EVENT_UNOBSERVED){
   if(partner_unobserved_retry){logtext(f,"PARTNER_RETRY: UNOBSERVED_LIMIT_REACHED\r\n");clear_partner_transaction();partner_saved_n=0;return;}
   partner_unobserved_retry=1;logtext(f,"PARTNER_RETRY: ACCEPTED_BUT_OUTER_ABSENT\r\n");
  }else if(partner_event_kind!=PARTNER_EVENT_RETRY){clear_partner_transaction();partner_saved_n=0;return;}
  partner_job_id=0;
  if(partner_attempts>=PARTNER_RETRY_LIMIT){logtext(f,"PARTNER_RETRY: LIMIT_REACHED\r\n");clear_partner_transaction();partner_saved_n=0;return;}
  partner_retry_at=tick+2;logtext(f,"PARTNER_RETRY: WAIT_STABLE_OUTFIT\r\n");
 }
 if(tick<partner_retry_at||active_retry_until||observed_until||__atomic_load_n(&ajr_dispatch_state,__ATOMIC_ACQUIRE)!=0||!bridge_installed||!__atomic_load_n(&bridge_seen,__ATOMIC_ACQUIRE))return;
 if(partner_attempts&&!retry_same_core(f,&partner_retry_base,t)){
  logtext(f,"PARTNER_RETRY: CORE_OUTFIT_CHANGED (SKIP)\r\n");clear_partner_transaction();partner_saved_n=0;return;
 }
 if(!restore_validated(f,t,&partner_saved,active)){clear_partner_transaction();partner_saved_n=0;return;}
 if(!partner_attempts){copy(&partner_retry_base,t,sizeof partner_retry_base);partner_wait_until=tick+PARTNER_RETRY_WINDOW;}
 else {logtext(f,"PARTNER_RETRY: QUEUED attempt=");hex(f,partner_attempts+1,1);logtext(f,"\r\n");}
 partner_attempts++;partner_job_id=pending_job_serial;
}
static void partner_restore_tick(H f,U64 game,int slot,const struct Outfit*active){
 if(!active->body_valid||!probe_readable||probe_failures||!probe_candidate.ped||
    !snapshot_target(game,slot,&partner_full_a,probe_candidate.ped,active->ped)||
    !snapshot_target(game,slot,&partner_full_b,probe_candidate.ped,active->ped)||
    !eq(&partner_full_a,&partner_full_b)||!partner_full_b.body_valid||
    partner_full_b.ecs!=probe_candidate.ecs||partner_full_b.model!=probe_candidate.model||
    partner_full_b.body_field!=probe_candidate.body){if(pending_anchor)observation_gap();pause_partner_history(f,game);return;}
 const struct Outfit*t=&partner_full_b;struct WardrobeMemory*w=wardrobe_follow(f,t);
 if(!partner_history_matches()||(partner_gap_active&&tick-partner_gap_tick>=PARTNER_HOLD_TICKS)){
  if(partner_gap_active||(partner_history_valid&&(partner_previous_armor||partner_wait_until)&&partner_saved_n))
   logtext(f,"PARTNER_HISTORY: DISCARDED (identity changed or read window expired)\r\n");
  reset_partner_history();partner_history_valid=1;partner_history_id=probe_candidate;partner_history_anchor=probe_active;partner_history_auto=partner_auto;
 }else if(partner_gap_active){
  partner_gap_active=0;partner_gap_tick=0;
  logtext(f,"PARTNER_HISTORY: RESUMED (same verified protagonists)\r\n");
 }
 if(partner_auto)partner_history_auto=1;
 if(pending_anchor&&observed_until){
  if(active->ped==pending_anchor&&t->ped==pending_build.ped)observe_restore(f,t);
  else {logtext(f,"PARTNER_RESTORE: OBSERVATION_CANCELLED\r\n");observed_until=0;}
 }
 U32 now=hasarmor(t),n=0;const struct Piece*outer=0;
 if(partner_from_memory&&!w){clear_partner_transaction();partner_saved_n=0;partner_from_memory=0;}
 for(U32 i=0;i<t->n;i++)if(jacket(t->part[i].cat)&&t->part[i].item){outer=&t->part[i];n++;}
 if(now){
  if(!partner_previous_armor){if(partner_wait_until){clear_partner_transaction();partner_saved_n=0;}else if(tick-partner_last_outer>4)partner_saved_n=0;
   if(!partner_saved_n&&w&&w->valid){partner_saved_n=1;copy(&partner_saved,&w->piece,sizeof partner_saved);partner_last_outer=tick;partner_from_memory=1;logtext(f,"WARDROBE_MEMORY: PARTNER_JACKET_RECOVERED\r\n");}
   if(partner_saved_n==1)wardrobe_remember(t,&partner_saved);
   logtext(f,"PARTNER_ARMOR_EQUIPPED: saved outer pieces=");hex(f,partner_saved_n,4);logtext(f,"\r\n");}
 }else{
  if(partner_previous_armor||(w&&w->removed_tick==tick)){
   if(!partner_saved_n&&w&&w->removed_tick==tick){partner_saved_n=1;copy(&partner_saved,&w->piece,sizeof partner_saved);partner_from_memory=1;}
   logtext(f,"PARTNER_ARMOR_REMOVED: saved outer pieces=");hex(f,partner_saved_n,4);logtext(f,"\r\n");clear_partner_transaction();if(partner_saved_n==1&&!n){wardrobe_remember(t,&partner_saved);partner_wait_until=tick+12;}else partner_saved_n=0;}
  if(n){
   /* Keep the same transaction through provisional observations. Never overwrite
      the original saved piece or schedule another equip while an outer is visible. */
   if(!(observed_until&&pending_anchor&&partner_job_id==pending_job_serial&&partner_event_serial==partner_job_id&&partner_event_kind==PARTNER_EVENT_ACCEPTED&&pending_build.ped==t->ped)){
    clear_partner_transaction();partner_saved_n=n;partner_from_memory=0;partner_last_outer=tick;if(n==1)copy(&partner_saved,outer,sizeof partner_saved);
   }
  }
  else if(partner_wait_until)partner_retry_tick(f,t,active);
  else if(tick-partner_last_outer>4)partner_saved_n=0;
 }
 partner_previous_armor=now;
}
static U32 MS worker(H self){H pinned=0;if(!GetModuleHandleExW(5,(const U16*)(U64)worker,&pinned))return 0;U32 n=GetModuleFileNameW(self,path,2048),start=0;if(!n||n>=2048)return 0;for(U32 i=0;i<n;i++)if(path[i]=='\\'||path[i]=='/')start=i+1;if(start+sizeof(logname)/2>2048)return 0;for(U32 i=0;i<sizeof(logname)/2;i++)path[start+i]=logname[i];H f=CreateFileW(path,0x40000000,1,0,2,0x80,0);if(f==(H)-1)return 0;
 logtext(f,"Auto Jacket Restore v1.2.2 (x64)\r\nGame hooks: 4 verified vtable slots only; Game writes: guarded single-piece equip\r\nWaiting for game image...\r\n");U64 game=0;for(U32 i=0;i<30;i++){if(conflict_detected(f))goto end;game=find_image();if(game)break;Sleep(2000);}if(!game){logtext(f,"Game image not found.\r\n");goto end;}
 if(!check(f,game,0x05172940,player_sig,sizeof player_sig,"Player worker")||!check(f,game,0x00FE83B0,meta,sizeof meta,"MetaPed resolver"))goto end;
 int slot=get_slot(game);if(slot<0){logtext(f,"MetaPed layout could not be decoded.\r\n");dump(f,game,0x00FE83B0,96,"MetaPed getter bytes");goto end;}logtext(f,"MetaPed component slot: ");hex(f,slot,2);logtext(f,"\r\n");game_base=game;metaped_slot=slot;equip_fingerprints(f,game);dispatch_evidence(f,game);logtext(f,"Waiting for active player (session-long)...\r\n");
 /* Keep the 0.5.2 snapshot and equality checks intact. A menu or slow
   loading screen must not permanently stop the mod. */
 U32 invalid=0,wait=0,first_ok=0,second_ok=0;
 for(;;){
  if(conflict_detected(f))goto end;
  if(snapshot(game,slot,&a)){first_ok++;if(snapshot(game,slot,&b)){second_ok++;if(eq(&a,&b))break;}}
  Sleep(500);
  if(++wait==120){logtext(f,"Still waiting for stable player outfit (60s window): first_reads=");hex(f,first_ok,4);logtext(f," second_reads=");hex(f,second_ok,4);logtext(f,"\r\n");wait=first_ok=second_ok=0;}
 }
 if(conflict_detected(f))goto end;
 recheck_run_at_ready(f);install_bridge(f);
 U32 runtime_retry=run_layout_ok?0:1;
 common_outfit_evidence(f);
 logtext(f,run_layout_ok?"RUNTIME_CAPABILITY: KNOWN_PROFILE\r\n":"RUNTIME_CAPABILITY: READ_ONLY (unknown profile; bounded recheck)\r\n");
 logtext(f,"PLAYER_OUTFIT_READ: OK\r\nWatching clothing changes for the entire game session.\r\nPARTNER_AUTO: automatic identification enabled; switch fallback for unknown models.\r\n");detect(f,&b);partner_probe(f,game,slot,&b);
 for(;;){Sleep(500);tick++;if(conflict_detected(f))goto end;report_bridge(f);if(!snapshot(game,slot,&a)||!snapshot(game,slot,&b)||!eq(&a,&b)){hold_update(f,0);observation_gap();if(observed_until&&tick>=observed_until){logtext(f,"RESTORE: NOT_OBSERVED\r\n");observed_until=0;}pause_partner_history(f,game);active_retry_until=0;if(++invalid>=4){zero(&last,sizeof last);saved_n=0;invalid=0;}continue;}invalid=0;
 if(runtime_retry&&tick>=runtime_retry*20){
  logtext(f,"RUNTIME_CAPABILITY: RECHECK\r\n");recheck_run_at_ready(f);
  if(run_layout_ok){equip_fingerprints(f,game);dispatch_evidence(f,game);if(run_layout_ok){if(conflict_detected(f))goto end;install_bridge(f);runtime_retry=0;logtext(f,bridge_installed?"RUNTIME_CAPABILITY: RECOVERED\r\n":"RUNTIME_CAPABILITY: BRIDGE_UNAVAILABLE\r\n");}}
  if(runtime_retry){runtime_retry++;if(runtime_retry>3){runtime_retry=0;logtext(f,"RUNTIME_CAPABILITY: READ_ONLY_FINAL\r\n");}}
 }
 hold_update(f,&b);wardrobe_follow(f,&b);partner_probe(f,game,slot,&b);if(!pending_anchor)observe_restore(f,&b);if(!eq(&last,&b))detect(f,&b);else if(!hasarmor(&b)){for(U32 k=0;k<b.n;k++)if(jacket(b.part[k].cat)&&b.part[k].item){last_outer_tick=tick;break;}}active_retry_tick(f,&b);partner_restore_tick(f,game,slot,&b);if(pending_anchor&&observed_until&&tick>=observed_until){logtext(f,"PARTNER_RESTORE: NOT_OBSERVED\r\n");observed_until=0;}}end:if(installed_mask){
 if(__atomic_load_n(&conflict_stop,__ATOMIC_ACQUIRE)){
  for(U32 i=0;i<8&&__atomic_load_n(&ajr_dispatch_state,__ATOMIC_ACQUIRE)==3;i++)Sleep(500);
  if(__atomic_load_n(&ajr_dispatch_state,__ATOMIC_ACQUIRE)!=3)remove_bridge(f);
 }else remove_bridge(f);
 }logtext(f,"Probe ended.\r\n");CloseHandle(f);return 0;}
BOOL MS DllMain(H self,U32 reason,H reserved){(void)reserved;if(reason==1){DisableThreadLibraryCalls(self);H t=CreateThread(0,0,worker,self,0,0);if(t)CloseHandle(t);}return 1;}
