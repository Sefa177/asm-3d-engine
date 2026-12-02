; Pure x86-64 NASM Software Rasterizer (System V AMD64 ABI)
; Exports:
;   void asm_clear_buffer(uint32_t *buf, size_t pixel_count, uint32_t color)
;   void asm_put_pixel(uint32_t *buf, int width, int height, int x, int y, uint32_t color)
;   void asm_draw_line(uint32_t *buf, int width, int height, int x0, int y0, int x1, int y1, uint32_t color)

section .text
global asm_clear_buffer
global asm_put_pixel
global asm_draw_line

; rdi = buf, rsi = pixel_count, edx = color
asm_clear_buffer:
    mov eax, edx
    mov rcx, rsi
    shr rcx, 1              ; 2 pixels (64 bits) per iteration
    mov rdx, rax
    shl rdx, 32
    or  rax, rdx            ; rax = [color | color]
    rep stosq
    test rsi, 1
    jz .done
    stosd
.done:
    ret

; rdi = buf, esi = width, edx = height, ecx = x, r8d = y, r9d = color
asm_put_pixel:
    test ecx, ecx
    js .oob
    test r8d, r8d
    js .oob
    cmp ecx, esi
    jge .oob
    cmp r8d, edx
    jge .oob

    mov eax, r8d
    imul eax, esi
    add eax, ecx            ; index = y * width + x
    mov [rdi + rax*4], r9d
.oob:
    ret

; rdi = buf, esi = width, edx = height, ecx = x0, r8d = y0, r9d = x1, [rsp+8] = y1, [rsp+16] = color
asm_draw_line:
    push rbx
    push r12
    push r13
    push r14
    push r15

    ; Stack offsets after 5 pushes (40 bytes) + return addr (8 bytes) = 48
    mov r10d, [rsp + 48]    ; y1
    mov r11d, [rsp + 56]    ; color

    ; dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1
    mov eax, r9d
    sub eax, ecx
    mov r12d, 1             ; sx = 1
    jge .dx_pos
    neg eax
    mov r12d, -1            ; sx = -1
.dx_pos:
    mov ebx, eax            ; ebx = dx

    ; dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1
    mov eax, r10d
    sub eax, r8d
    mov r13d, 1             ; sy = 1
    jge .dy_pos
    neg eax
    mov r13d, -1            ; sy = -1
.dy_pos:
    neg eax
    mov r14d, eax           ; r14d = dy (negative)

    mov r15d, ebx
    add r15d, r14d          ; r15d = err = dx + dy

.loop:
    ; Inline bounds-checked pixel plot at (ecx, r8d)
    test ecx, ecx
    js .skip_px
    test r8d, r8d
    js .skip_px
    cmp ecx, esi
    jge .skip_px
    cmp r8d, edx
    jge .skip_px

    mov eax, r8d
    imul eax, esi
    add eax, ecx
    mov [rdi + rax*4], r11d
.skip_px:

    cmp ecx, r9d
    jne .step
    cmp r8d, r10d
    je .end_line

.step:
    mov eax, r15d
    shl eax, 1              ; e2 = 2 * err

    cmp eax, r14d           ; if (e2 >= dy)
    jl .check_y
    add r15d, r14d          ; err += dy
    add ecx, r12d           ; x0 += sx
.check_y:
    cmp eax, ebx            ; if (e2 <= dx)
    jg .loop
    add r15d, ebx           ; err += dx
    add r8d, r13d           ; y0 += sy
    jmp .loop

.end_line:
    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx
    ret
