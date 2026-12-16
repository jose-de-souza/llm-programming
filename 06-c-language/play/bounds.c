/* bounds.c — why C demands precision: the machine does EXACTLY what
 * you said, even when you said something you didn't mean.
 *
 *   gcc -Wall -Wextra -O2 -o bounds bounds.c && ./bounds
 *
 * Read this one slowly; it is the chapter's core lesson.
 *
 * An array in C is a row of mailboxes with NO fence at the end.
 * `char name[8]` reserves boxes 0..7 — but C never checks that you
 * stay inside them. Write to box 9 and C cheerfully writes to box 9,
 * which belongs to WHATEVER VARIABLE HAPPENS TO LIVE NEXT DOOR.
 * No error. No warning at runtime. Just a neighbour, changed.
 *
 * Below you'll watch it happen in slow motion, then learn the two
 * habits that make it impossible. The C standard calls out-of-bounds
 * writing "undefined behavior" — officially, ANYTHING may happen.
 * What usually happens is this quiet corruption, which is worse than
 * a crash, because a crash at least tells you where it hurts.
 */
#include <stdio.h>
#include <string.h>

/* Two variables that will sit next to each other in memory.
 * Think of it as a hotel: name[] has rooms 0..7, and the int
 * `balance` checked into the very next room.                      */
struct account {
    char name[8];      /* bytes 0..7  of the struct                */
    int  balance;      /* bytes 8..11 — name's immediate neighbour */
};

static void show(const struct account *a) {
    printf("    name bytes: ");
    for (int i = 0; i < 8; i++) {
        unsigned char c = (unsigned char)a->name[i];
        printf("%c", c >= 32 && c < 127 ? c : '.');
    }
    printf("   balance: %d\n", a->balance);
}

int main(void) {
    printf("=== Act 1: the invisible character every string carries ===\n\n");
    /* "hi" looks like 2 characters. It is 3: h, i, and '\\0' — the
     * NUL terminator, a zero byte meaning "the string stops here".
     * Every string function (printf, strlen, strcpy...) just walks
     * forward until it meets that zero. Lose it, and they walk on
     * into the neighbours' memory, reading garbage until they
     * stumble over a zero that belongs to someone else.           */
    char greeting[3] = "hi";
    printf("  \"hi\" occupies %zu boxes: 'h' 'i' '\\0'\n", sizeof greeting);
    printf("  strlen counts to the zero: %zu\n", strlen(greeting));
    printf("  RULE 1: a string of N letters needs N+1 boxes. Forgetting\n"
           "  the +1 is the most classic beginner bug in C.\n\n");

    printf("=== Act 2: writing past the end corrupts the neighbour ===\n\n");
    struct account acc;
    memset(&acc, 0, sizeof acc);
    acc.balance = 100;

    printf("  before: a well-behaved 7-letter name (7+1 fits in 8):\n");
    memcpy(acc.name, "alberto", 8);               /* 7 letters + \0 */
    show(&acc);

    /* Build an all-letters name LONGER than 8 at runtime, then copy it
     * with no bounds check — the mistake this whole file exists for. */
    char visitor[16] = "maximiliano";             /* 11 letters + \0 */
    printf("\n  now copy an 11-letter name into the SAME 8 boxes,\n"
           "  using a copy with no size limit (the bug):\n");
    memcpy(acc.name, visitor, strlen(visitor) + 1);   /* writes 12 bytes! */
    show(&acc);
    printf("    ^^ the balance CHANGED. Nobody touched it. The 9th,\n"
           "    10th, 11th, 12th bytes of the name landed in balance's\n"
           "    mailboxes: those letters, read as a number, are the new\n"
           "    'balance'. This is a BUFFER OVERFLOW — and in C, nothing\n"
           "    stops it at runtime. The program keeps running, wrong.\n\n");
    printf("    and the number is no mystery (chapter 4: bytes ARE\n"
           "    numbers). The spill was 'a','n','o','\\0' = hex %02x %02x\n"
           "    %02x %02x; read little-endian as an int that is\n"
           "    0x%08x = %d — the 'random' balance, decoded.\n\n",
           "ano"[0], "ano"[1], "ano"[2], 0,
           (unsigned)acc.balance, acc.balance);

    printf("=== Act 3: the two habits that make it impossible ===\n\n");
    struct account safe;
    memset(&safe, 0, sizeof safe);
    safe.balance = 100;

    /* HABIT 1: every copy carries the DESTINATION's size.
     * snprintf promises: never write more than (size-1) characters
     * plus the terminator, no matter how long the source is.       */
    snprintf(safe.name, sizeof safe.name, "%s", visitor);
    printf("  snprintf(name, sizeof name, ...):\n");
    show(&safe);
    printf("    the name was TRUNCATED to fit (7 letters + \\0) and the\n"
           "    balance is untouched. Truncation is a visible flaw;\n"
           "    corruption is an invisible one. Choose visible.\n\n");

    /* HABIT 2: better still, check first and handle the too-big case
     * as what it is — an input error, with a real answer.           */
    if (strlen(visitor) + 1 > sizeof safe.name)
        printf("  or check first: \"name too long (max %zu)\" — an honest\n"
               "  error message beats both truncation and corruption.\n\n",
               sizeof safe.name - 1);

    printf("why this one lesson carries so much history: a program's\n"
           "control information (chapter 4: return addresses, pointers)\n"
           "lives in the same memory as its data. For decades, overflow\n"
           "bugs like Act 2 let carefully-chosen input overwrite that\n"
           "control information — the mechanism behind the 1988 Morris\n"
           "worm and a large share of all security failures since.\n"
           "Studies at Microsoft and Google attribute ~70%% of their\n"
           "serious vulnerabilities to memory-safety bugs; the function\n"
           "gets() was so unfixable it was EXPELLED from the C standard\n"
           "(use fgets, which takes a size). Every mitigation since —\n"
           "stack canaries, ASLR, Rust's borrow checker — is the industry\n"
           "building the fence C left out. Until then, YOU are the fence:\n"
           "every copy carries a size. That is the whole discipline.\n");
    return 0;
}
