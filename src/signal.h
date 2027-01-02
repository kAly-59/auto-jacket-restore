/* Only the worker owns the deferred outfit. The VISE adapter publishes a
   single scalar. 0 absent, 1 observed off, 2 observed on, 3 stream lost. */
static U32 signal_state;
void MS AJR_ClothingSignalV1(U32 state){
 if(state>=1&&state<=3)__atomic_store_n(&signal_state,state,__ATOMIC_RELEASE);
}
static U32 current_signal(void){return __atomic_load_n(&signal_state,__ATOMIC_ACQUIRE);}
static struct Piece queued_piece;
static void defer_active(H,const struct Outfit*,const struct Piece*);
