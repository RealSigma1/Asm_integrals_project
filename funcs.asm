section .data
    const_ln2 dq 0.6931471805599453   ; ln(2)
    minus_third dq -0.3333333333333333

section .text
global f1, f2, f3, ff1, ff2, ff3

; f1(x) = 2^x + 1
f1:
    push ebp
    mov ebp, esp
    finit
    fld qword [ebp + 8]     
    fld st0                 
    frndint                 
    fld st1                
    fsub st0, st1          
    f2xm1                  
    fld1                    
    faddp st1, st0         
    fscale                 
    fld1                    
    faddp st1, st0          
    leave
    ret

; f2(x) = x^5
f2:
    push ebp
    mov ebp, esp
    finit
    fld qword [ebp + 8]    
    fld st0                
    fmul st0, st0           
    fld st0                 
    fmul st0, st0          
    fmul st0, st2          
    leave
    ret

; f3(x) = (1 - x) / 3
f3:
    push ebp
    mov ebp, esp
    finit
    fld1                    
    fld qword [ebp + 8]     
    fsubp st1, st0          
    push 3
    fild dword [esp]        
    add esp, 4
    fdivp st1, st0          
    leave
    ret

; ff1(x) = d/dx(2^x + 1) = 2^x * ln(2)
ff1:
    push ebp
    mov ebp, esp
    finit
    fld qword [ebp + 8]     
    fld st0                 
    frndint                 
    fld st1                 
    fsub st0, st1           
    f2xm1                  
    fld1                    
    faddp st1, st0          
    fscale                  
    fld qword [const_ln2]   
    fmulp st1, st0          
    leave
    ret

; ff2(x) = d/dx(x^5) = 5 * x^4
ff2:
    push ebp
    mov ebp, esp
    finit
    fld qword [ebp + 8]     
    fld st0                 
    fmul st0, st0           
    fld st0               
    fmul st0, st0           
    push 5
    fild dword [esp]       
    add esp, 4
    fmulp st1, st0          
    leave
    ret

; ff3(x) = d/dx((1 - x)/3) = -1/3
ff3:
    push ebp
    mov ebp, esp
    finit
    fld qword [minus_third] 
    leave
    ret