static struct WardrobeMemory hold;
static U32 hold_bad;
static void defer_active(H f,const struct Outfit*t,const struct Piece*p){
 if(!t->body_valid||!p->derived_valid||!p->item||!jacket(p->cat)||hasarmor(t)||wardrobe_has_outer(t))return;
 hold.core_n=0;
 for(U32 i=0;i<t->n;i++)if(wardrobe_core_piece(t->part[i].cat)){
  hold.core[hold.core_n].cat=t->part[i].cat;hold.core[hold.core_n++].item=t->part[i].item;
 }
 if(!hold.core_n)return;
 hold.ped=t->ped;hold.ecs=t->ecs;hold.body=t->body_field;hold.model=t->model;
 hold.extra_count=0;hold_bad=0;copy(&hold.piece,p,sizeof *p);hold.valid=1;
 logtext(f,"CLOTHING: WAITING_FOR_OFF\r\n");
}
static int hold_step(H f,const struct Outfit*t,U32 state,int busy){
 if(!hold.valid)return 0;
 if(!t){if(++hold_bad<4)return 0;goto cancel;}
 hold_bad=0;
 if(!t->body_valid||!wardrobe_id(&hold,t->ped,t->ecs,t->model,t->body_field)||
    wardrobe_has_outer(t)||!wardrobe_match_core(f,&hold,t))goto cancel;
 if(hasarmor(t)){
  wardrobe_remember(t,&hold.piece);
  hold.valid=0;logtext(f,"CLOTHING: REARMED\r\n");return 0;
 }
 if(state==3||state==0)goto cancel;
 if(state==2||busy)return 0;
 hold.valid=0;logtext(f,"CLOTHING: OFF_RECHECK\r\n");return 1;
cancel:
 hold.valid=0;logtext(f,"CLOTHING: CANCELLED\r\n");return 0;
}
static void hold_update(H f,const struct Outfit*t){
 if(hold_step(f,t,current_signal(),observed_until||__atomic_load_n(&ajr_dispatch_state,__ATOMIC_ACQUIRE)!=0))
  restore_validated(f,t,&hold.piece,0);
}
