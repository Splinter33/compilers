```text
piros@DESKTOP-A8U66A6:/mnt/c/Users/piros/Desktop/COMPILATORS/compilers/lab6$ file sus
sus: ELF 64-bit LSB executable, x86-64, version 1 (SYSV), dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2, BuildID[sha1]=13bb296b4c5377f764ebbb9fde15b813fb25e51c, for GNU/Linux 3.2.0, not stripped
piros@DESKTOP-A8U66A6:/mnt/c/Users/piros/Desktop/COMPILATORS/compilers/lab6$ readelf -h sus
ELF Header:
  Magic:   7f 45 4c 46 02 01 01 00 00 00 00 00 00 00 00 00
  Class:                             ELF64
  Data:                              2's complement, little endian
  Version:                           1 (current)
  OS/ABI:                            UNIX - System V
  ABI Version:                       0
  Type:                              EXEC (Executable file)
  Machine:                           Advanced Micro Devices X86-64
  Version:                           0x1
  Entry point address:               0x400390
  Start of program headers:          64 (bytes into file)
  Start of section headers:          10584 (bytes into file)
  Flags:                             0x0
  Size of this header:               64 (bytes)
  Size of program headers:           56 (bytes)
  Number of program headers:         13
  Size of section headers:           64 (bytes)
  Number of section headers:         32
  Section header string table index: 31
piros@DESKTOP-A8U66A6:/mnt/c/Users/piros/Desktop/COMPILATORS/compilers/lab6$ readelf --dyn-syms --wide sus

Symbol table '.dynsym' contains 5 entries:
   Num:    Value          Size Type    Bind   Vis      Ndx Name
     0: 0000000000000000     0 NOTYPE  LOCAL  DEFAULT  UND
     1: 0000000000000000     0 FUNC    GLOBAL DEFAULT  UND __libc_start_main@GLIBC_2.34 (2)
     2: 0000000000000000     0 FUNC    GLOBAL DEFAULT  UND puts@GLIBC_2.2.5 (3)
     3: 0000000000000000     0 FUNC    GLOBAL DEFAULT  UND __isoc23_scanf@GLIBC_2.38 (4)
     4: 0000000000000000     0 NOTYPE  WEAK   DEFAULT  UND __gmon_start__
piros@DESKTOP-A8U66A6:/mnt/c/Users/piros/Desktop/COMPILATORS/compilers/lab6$ readelf -V sus

Version symbols section '.gnu.version' contains 5 entries:
 Addr: 0x000000000040111a  Offset: 0x0000111a  Link: 8 (.dynsym)
  000:   0 (*local*)       2 (GLIBC_2.34)    3 (GLIBC_2.2.5)   4 (GLIBC_2.38)
  004:   0 (*local*)

Version needs section '.gnu.version_r' contains 1 entry:
 Addr: 0x0000000000401128  Offset: 0x00001128  Link: 9 (.dynstr)
  000000: Version: 1  File: libc.so.6  Cnt: 3
  0x0010:   Name: GLIBC_2.38  Flags: none  Version: 4
  0x0020:   Name: GLIBC_2.2.5  Flags: none  Version: 3
  0x0030:   Name: GLIBC_2.34  Flags: none  Version: 2
piros@DESKTOP-A8U66A6:/mnt/c/Users/piros/Desktop/COMPILATORS/compilers/lab6$ strings -a sus
)kLSw
PTE1
/lib64/ld-linux-x86-64.so.2
puts
__isoc23_scanf
__libc_start_main
libc.so.6
GLIBC_2.38
GLIBC_2.2.5
GLIBC_2.34
__gmon_start__
Welcome to your first test!
Please input the password:
WARNING: Please input password twice
Well done, you are a master hacker!
Wrong password, try agian!
;*3$"
GCC: (GNU) 16.1.1 20260515 (Red Hat 16.1.1-2)
GCC: (GNU) 16.2.1 20260819 (Red Hat 16.2.1-2)
AV:4p1314
RV:running gcc 16.1.1 20260515
BV:annobin gcc 16.1.1 20260515
GW:0x7d60562 ../sysdeps/x86/abi-note.c
SP:3
SC:1
CF:8 ../sysdeps/x86/abi-note.c
FL:0 ../sysdeps/x86/abi-note.c
GA:1
PI:4
SE:0
iS:0
GW:0x7d60562 init.c
CF:8 init.c
FL:0 init.c
GW:0x7d60562 static-reloc.c
SP:0 static-reloc.c
CF:8 static-reloc.c
FL:0 static-reloc.c
crt1.o
__abi_tag
crtbegin.o
deregister_tm_clones
__do_global_dtors_aux
completed.0
__do_global_dtors_aux_fini_array_entry
frame_dummy
__frame_dummy_init_array_entry
thefirsttest.c
crtend.o
__FRAME_END__
_DYNAMIC
__GNU_EH_FRAME_HDR
_GLOBAL_OFFSET_TABLE_
__libc_start_main@GLIBC_2.34
puts@GLIBC_2.2.5
_edata
_fini
__isoc23_scanf@GLIBC_2.38
__data_start
__gmon_start__
__dso_handle
_IO_stdin_used
_end
_dl_relocate_static_pie
__bss_start
main
__TMC_END__
_init
.symtab
.strtab
.shstrtab
.note.gnu.build-id
.init
.text
.fini
.interp
.gnu.hash
.dynsym
.dynstr
.gnu.version
.gnu.version_r
.rela.dyn
.rela.plt
.rodata
.eh_frame_hdr
.eh_frame
.note.gnu.property
.note.ABI-tag
.init_array
.fini_array
.dynamic
.got
.got.plt
.data
.bss
.comment
.annobin.notes
.gnu.build.attributes
piros@DESKTOP-A8U66A6:/mnt/c/Users/piros/Desktop/COMPILATORS/compilers/lab6$ objdump -d -Mintel --disassemble=main sus

sus:     file format elf64-x86-64


Disassembly of section .init:

Disassembly of section .plt:

Disassembly of section .text:

0000000000400476 <main>:
  400476:       55                      push   rbp
  400477:       48 89 e5                mov    rbp,rsp
  40047a:       48 83 ec 10             sub    rsp,0x10
  40047e:       bf d8 11 40 00          mov    edi,0x4011d8
  400483:       e8 e8 fe ff ff          call   400370 <puts@plt>
  400488:       bf f4 11 40 00          mov    edi,0x4011f4
  40048d:       e8 de fe ff ff          call   400370 <puts@plt>
  400492:       bf 10 12 40 00          mov    edi,0x401210
  400497:       e8 d4 fe ff ff          call   400370 <puts@plt>
  40049c:       48 8d 45 fc             lea    rax,[rbp-0x4]
  4004a0:       48 89 c6                mov    rsi,rax
  4004a3:       bf 35 12 40 00          mov    edi,0x401235
  4004a8:       b8 00 00 00 00          mov    eax,0x0
  4004ad:       e8 ce fe ff ff          call   400380 <__isoc23_scanf@plt>
  4004b2:       8b 45 fc                mov    eax,DWORD PTR [rbp-0x4]
  4004b5:       3d c9 b3 ab 72          cmp    eax,0x72abb3c9
  4004ba:       75 0c                   jne    4004c8 <main+0x52>
  4004bc:       bf 40 12 40 00          mov    edi,0x401240
  4004c1:       e8 aa fe ff ff          call   400370 <puts@plt>
  4004c6:       eb 0a                   jmp    4004d2 <main+0x5c>
  4004c8:       bf 64 12 40 00          mov    edi,0x401264
  4004cd:       e8 9e fe ff ff          call   400370 <puts@plt>
  4004d2:       b8 00 00 00 00          mov    eax,0x0
  4004d7:       c9                      leave
  4004d8:       c3                      ret

Disassembly of section .fini:
piros@DESKTOP-A8U66A6:/mnt/c/Users/piros/Desktop/COMPILATORS/compilers/lab6$ readelf -p .rodata sus

String dump of section '.rodata':
  [    10]  Welcome to your first test!
  [    2c]  Please input the password:
  [    48]  WARNING: Please input password twice
  [    6d]  %d\n
  [    78]  Well done, you are a master hacker!
  [    9c]  Wrong password, try agian!

piros@DESKTOP-A8U66A6:/mnt/c/Users/piros/Desktop/COMPILATORS/compilers/lab6$ objdump -s -j .rodata sus

sus:     file format elf64-x86-64

Contents of section .rodata:
 4011c8 01000200 00000000 00000000 00000000  ................
 4011d8 57656c63 6f6d6520 746f2079 6f757220  Welcome to your
 4011e8 66697273 74207465 73742100 506c6561  first test!.Plea
 4011f8 73652069 6e707574 20746865 20706173  se input the pas
 401208 73776f72 643a0000 5741524e 494e473a  sword:..WARNING:
 401218 20506c65 61736520 696e7075 74207061   Please input pa
 401228 7373776f 72642074 77696365 0025640a  ssword twice.%d.
 401238 00000000 00000000 57656c6c 20646f6e  ........Well don
 401248 652c2079 6f752061 72652061 206d6173  e, you are a mas
 401258 74657220 6861636b 65722100 57726f6e  ter hacker!.Wron
 401268 67207061 7373776f 72642c20 74727920  g password, try
 401278 61676961 6e2100                      agian!.
piros@DESKTOP-A8U66A6:/mnt/c/Users/piros/Desktop/COMPILATORS/compilers/lab6$ printf '%d\n' 0x72abb3c9
1923855305
piros@DESKTOP-A8U66A6:/mnt/c/Users/piros/Desktop/COMPILATORS/compilers/lab6$ printf '%s\n' 1923855305 | ./sus
Welcome to your first test!
Please input the password:
WARNING: Please input password twice
Well done, you are a master hacker!
```
