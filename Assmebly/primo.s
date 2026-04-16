    .text
    .global primo  
    .type primo, %function    


primo:  cmp r0, #2
        blt stop
        bne not2
        mov pc, lr
not2:   and r1, r0, #1
        cmp r1, #0
        bne odd
nonpr:  mov r0, #0
end:    mov pc, lr
odd:    mov r1, #3
loop:   mul r3, r1, r1
        cmp r3, r0
        bhi  end
        mov r3, r0
resto1: cmp r3, r1
        blo resto2
        sub r3, r3, r1
        b resto1
resto2: cmp r3, #0
        beq nonpr
        add r1, r1, #2
        b loop
stop:   mov r0, #1
        mov pc, lr

