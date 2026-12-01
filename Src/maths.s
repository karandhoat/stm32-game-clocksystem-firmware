// Math routines for Calculator app
.syntax unified
.cpu cortex-m33
.thumb
.section .text

// uint32_t Increment(uint32_t num);
.global Increment
.type Increment, %function
Increment:
    add r0, r0, #1
    bx lr

// uint32_t Decrement(uint32_t num);
.global Decrement
.type Decrement, %function
Decrement:
    sub r0, r0, #1
    bx lr

// uint32_t GCD(uint32_t a, uint32_t b);
// Retrieved from Lecture 9, Slide 13
.global GCD
.type GCD, %function
GCD:
    CMP r0, r1
    IT HI
    SUBHI r0, r0, r1
    IT LO
    SUBLO r1, r1, r0
    BNE GCD
    BX LR

// uint32_t Fibonacci(uint32_t n);
// Machine Generated using Gemini AI - gemini.google.com, 
// Prompt: Write an ARM Cortex-M33 assembly subroutine using GNU syntax to calculate the nth Fibonacci number. 
// The subroutine must be named 'Fibonacci', use a recursive algorithm, and strictly follow the AAPCS calling 
// convention, taking one uint32_t argument in r0 and returning the uint32_t result in r0.
.global Fibonacci
.type Fibonacci, %function
Fibonacci:
    PUSH {r4, r5, lr}   // Save preserved registers and return address to stack
    CMP r0, #0          // Check if n == 0
    BEQ fib_done        // Return 0
    CMP r0, #1          // Check if n == 1
    BEQ fib_done        // Return 1

    MOV r4, r0          // Save n in r4 (preserved register)
    SUB r0, r4, #1      // Prepare n - 1
    BL Fibonacci        // Branch with Link to call Fib(n-1)
    MOV r5, r0          // Store result of Fib(n-1) in r5

    SUB r0, r4, #2      // Prepare n - 2
    BL Fibonacci        // Branch with Link to call Fib(n-2)
    ADD r0, r0, r5      // Return Fib(n-1) + Fib(n-2) in r0

fib_done:
    POP {r4, r5, pc}    // Restore registers and pop LR directly into PC to return



// void Sort(uint32_t *arr, uint32_t n);
// Compiler-generated
.global Sort
.type Sort, %function
Sort:
    push    {r4, lr}
    mov     r4, r1
    mov.w   r12, #0
    b.n     .L_Sort_cond1
.L_Sort_loop1:
    add.w   r12, r12, #1
.L_Sort_cond1:
    subs    r3, r4, #1
    cmp     r3, r12
    bls.n   .L_Sort_end
    movs    r3, #0
.L_Sort_loop2:
    sub.w   r2, r4, r12
    subs    r2, #1
    cmp     r2, r3
    bls.n   .L_Sort_loop1
    mov.w   lr, r3, lsl #2
    ldr.w   r2, [r0, r3, lsl #2]
    adds    r3, #1
    ldr.w   r1, [r0, r3, lsl #2]
    cmp     r2, r1
    bls.n   .L_Sort_loop2
    str.w   r1, [r0, lr]
    str.w   r2, [r0, r3, lsl #2]
    b.n     .L_Sort_loop2
.L_Sort_end:
    pop     {r4, pc}



// uint32_t Math4(uint32_t op, uint32_t a, uint32_t b);
// op: 0=Add, 1=Sub, 2=Mul, 3=Div
// Hand Written
.global Math4
.type Math4, %function
Math4:
    CMP r0, #0
    BEQ .L_Add
    CMP r0, #1
    BEQ .L_Sub
    CMP r0, #2
    BEQ .L_Mul
    CMP r0, #3
    BEQ .L_Div
    BX LR

.L_Add:
    ADD r0, r1, r2
    BX LR
.L_Sub:
    SUB r0, r1, r2
    BX LR
.L_Mul:
    MUL r0, r1, r2
    BX LR
.L_Div:
    UDIV r0, r1, r2
    BX LR




// uint32_t Average(uint32_t *arr, uint32_t n);
// Hand Written
.global Average
.type Average, %function
Average:
    CMP r1, #0
    BEQ .L_Avg_Zero
    PUSH {r4, r5, lr}
    MOV r2, #0
    MOV r3, #0
.L_Avg_Loop:
    CMP r3, r1
    BGE .L_Avg_Done
    LDR r4, [r0, r3, lsl #2]
    ADD r2, r2, r4
    ADD r3, r3, #1
    B .L_Avg_Loop
.L_Avg_Done:
    MOV r4, #10
    MUL r2, r2, r4
    UDIV r0, r2, r1
    POP {r4, r5, pc}
.L_Avg_Zero:
    MOV r0, #0
    BX LR



 // uint32_t Factorial(uint32_t n);
 // Received from Classmates, Group #:328
.global Factorial
.type Factorial, %function
Factorial:
	movs r1, #1 //base case = 1
FactorialLoop:
	cmp r0, #1 // checks if operand <= 1 (base case)
	bls FactorialDone
	mul r1, r1, r0   // performs factorial math
	subs r0, r0, #1  // decrements operand
	b FactorialLoop  //loop
FactorialDone:
	mov r0, r1   //place result in r1
	bx lr    //return result




