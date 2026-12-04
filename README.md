# OS_T1_V02_Abduyoqupov — 1-topshiriq, 2-variant

C tili asoslari, kompilyatsiya bosqichlari va pointerlar.

## A qism — Hello World 4 bosqichda

```bash
gcc -E hello.c -o hello.i   # 1. preprotsessor
gcc -S hello.i -o hello.s   # 2. kompilyatsiya: assembler kodi
gcc -c hello.s -o hello.o   # 3. assemblerlash: obyekt fayl
gcc hello.o -o hello        # 4. linking: bajariluvchi fayl
./hello
```

## B qism

**1-masala** (`masala1.c`) — Eratosfen g'alviri yordamida N gacha (2 ≤ N ≤ 10000) tub sonlarni chiqarish va sanash.

**2-masala** (`masala2.c`) — xuddi shu g'alvir, lekin massiv elementlariga `[]` ishlatmasdan, faqat `*(p + i)` bilan murojaat qilinadi.

```bash
gcc -Wall -Wextra -o masala1 masala1.c
./masala1

gcc -Wall -Wextra -o masala2 masala2.c
./masala2
```
