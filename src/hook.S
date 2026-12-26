.text
.global ajr_run_hook
ajr_run_hook:
  cmpl $0, ajr_dispatch_state(%rip)
  je 1f
  sub $200, %rsp
  mov %rax,32(%rsp)
  mov %rcx,40(%rsp)
  mov %rdx,48(%rsp)
  mov %r8,56(%rsp)
  mov %r9,64(%rsp)
  mov %r10,72(%rsp)
  mov %r11,80(%rsp)
  movdqu %xmm0,88(%rsp)
  movdqu %xmm1,104(%rsp)
  movdqu %xmm2,120(%rsp)
  movdqu %xmm3,136(%rsp)
  movdqu %xmm4,152(%rsp)
  movdqu %xmm5,168(%rsp)
  call ajr_dispatch_tick
  movdqu 88(%rsp),%xmm0
  movdqu 104(%rsp),%xmm1
  movdqu 120(%rsp),%xmm2
  movdqu 136(%rsp),%xmm3
  movdqu 152(%rsp),%xmm4
  movdqu 168(%rsp),%xmm5
  mov 32(%rsp),%rax
  mov 40(%rsp),%rcx
  mov 48(%rsp),%rdx
  mov 56(%rsp),%r8
  mov 64(%rsp),%r9
  mov 72(%rsp),%r10
  mov 80(%rsp),%r11
  add $200,%rsp
1: jmp *ajr_run_original(%rip)
.section .note.GNU-stack,"",@progbits
