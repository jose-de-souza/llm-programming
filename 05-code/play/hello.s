# hello.s — x86-64 Linux, GNU assembler (AT&T syntax)
# assemble:  as -o hello.o hello.s
# link:      ld -o hello hello.o
    .global _start
    .section .text
_start:
    mov $1,   %rax        # syscall number 1 = write
    mov $1,   %rdi        # file descriptor 1 = stdout
    lea msg(%rip), %rsi   # address of the string
    mov $len, %rdx        # length in bytes
    syscall
    mov $60,  %rax        # syscall number 60 = exit
    xor %rdi, %rdi        # exit status 0
    syscall
    .section .rodata
msg:
    .ascii "Hello, world!\n"
    len = . - msg
