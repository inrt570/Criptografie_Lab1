#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

typedef unsigned char u8;

static const int IP[64] = {
    58, 50, 42, 34, 26, 18, 10, 2, 60, 52, 44, 36, 28, 20, 12, 4,
    62, 54, 46, 38, 30, 22, 14, 6, 64, 56, 48, 40, 32, 24, 16, 8,
    57, 49, 41, 33, 25, 17, 9, 1, 59, 51, 43, 35, 27, 19, 11, 3,
    61, 53, 45, 37, 29, 21, 13, 5, 63, 55, 47, 39, 31, 23, 15, 7};

static const int FP[64] = {
    40, 8, 48, 16, 56, 24, 64, 32, 39, 7, 47, 15, 55, 23, 63, 31,
    38, 6, 46, 14, 54, 22, 62, 30, 37, 5, 45, 13, 53, 21, 61, 29,
    36, 4, 44, 12, 52, 20, 60, 28, 35, 3, 43, 11, 51, 19, 59, 27,
    34, 2, 42, 10, 50, 18, 58, 26, 33, 1, 41, 9, 49, 17, 57, 25};

static const int EX[48] = {
    32, 1, 2, 3, 4, 5, 4, 5, 6, 7, 8, 9,
    8, 9, 10, 11, 12, 13, 12, 13, 14, 15, 16, 17,
    16, 17, 18, 19, 20, 21, 20, 21, 22, 23, 24, 25,
    24, 25, 26, 27, 28, 29, 28, 29, 30, 31, 32, 1};

static const int PP[32] = {
    16, 7, 20, 21, 29, 12, 28, 17, 1, 15, 23, 26, 5, 18, 31, 10,
    2, 8, 24, 14, 32, 27, 3, 9, 19, 13, 30, 6, 22, 11, 4, 25};

static const int PC1[56] = {
    57, 49, 41, 33, 25, 17, 9, 1, 58, 50, 42, 34, 26, 18,
    10, 2, 59, 51, 43, 35, 27, 19, 11, 3, 60, 52, 44, 36,
    63, 55, 47, 39, 31, 23, 15, 7, 62, 54, 46, 38, 30, 22,
    14, 6, 61, 53, 45, 37, 29, 21, 13, 5, 28, 20, 12, 4};

static const int PC2[48] = {
    14, 17, 11, 24, 1, 5, 3, 28, 15, 6, 21, 10,
    23, 19, 12, 4, 26, 8, 16, 7, 27, 20, 13, 2,
    41, 52, 31, 37, 47, 55, 30, 40, 51, 45, 33, 48,
    44, 49, 39, 56, 34, 53, 46, 42, 50, 36, 29, 32};

static const int SH[16] = {1, 1, 2, 2, 2, 2, 2, 2, 1, 2, 2, 2, 2, 2, 2, 1};

static const int SB[8][4][16] = {
    {{14, 4, 13, 1, 2, 15, 11, 8, 3, 10, 6, 12, 5, 9, 0, 7},
     {0, 15, 7, 4, 14, 2, 13, 1, 10, 6, 12, 11, 9, 5, 3, 8},
     {4, 1, 14, 8, 13, 6, 2, 11, 15, 12, 9, 7, 3, 10, 5, 0},
     {15, 12, 8, 2, 4, 9, 1, 7, 5, 11, 3, 14, 10, 0, 6, 13}},
    {{15, 1, 8, 14, 6, 11, 3, 4, 9, 7, 2, 13, 12, 0, 5, 10},
     {3, 13, 4, 7, 15, 2, 8, 14, 12, 0, 1, 10, 6, 9, 11, 5},
     {0, 14, 7, 11, 10, 4, 13, 1, 5, 8, 12, 6, 9, 3, 2, 15},
     {13, 8, 10, 1, 3, 15, 4, 2, 11, 6, 7, 12, 0, 5, 14, 9}},
    {{10, 0, 9, 14, 6, 3, 15, 5, 1, 13, 12, 7, 11, 4, 2, 8},
     {13, 7, 0, 9, 3, 4, 6, 10, 2, 8, 5, 14, 12, 11, 15, 1},
     {13, 6, 4, 9, 8, 15, 3, 0, 11, 1, 2, 12, 5, 10, 14, 7},
     {1, 10, 13, 0, 6, 9, 8, 7, 4, 15, 14, 3, 11, 5, 2, 12}},
    {{7, 13, 14, 3, 0, 6, 9, 10, 1, 2, 8, 5, 11, 12, 4, 15},
     {13, 8, 11, 5, 6, 15, 0, 3, 4, 7, 2, 12, 1, 10, 14, 9},
     {10, 6, 9, 0, 12, 11, 7, 13, 15, 1, 3, 14, 5, 2, 8, 4},
     {3, 15, 0, 6, 10, 1, 13, 8, 9, 4, 5, 11, 12, 7, 2, 14}},
    {{2, 12, 4, 1, 7, 10, 11, 6, 8, 5, 3, 15, 13, 0, 14, 9},
     {14, 11, 2, 12, 4, 7, 13, 1, 5, 0, 15, 10, 3, 9, 8, 6},
     {4, 2, 1, 11, 10, 13, 7, 8, 15, 9, 12, 5, 6, 3, 0, 14},
     {11, 8, 12, 7, 1, 14, 2, 13, 6, 15, 0, 9, 10, 4, 5, 3}},
    {{12, 1, 10, 15, 9, 2, 6, 8, 0, 13, 3, 4, 14, 7, 5, 11},
     {10, 15, 4, 2, 7, 12, 9, 5, 6, 1, 13, 14, 0, 11, 3, 8},
     {9, 14, 15, 5, 2, 8, 12, 3, 7, 0, 4, 10, 1, 13, 11, 6},
     {4, 3, 2, 12, 9, 5, 15, 10, 11, 14, 1, 7, 6, 0, 8, 13}},
    {{4, 11, 2, 14, 15, 0, 8, 13, 3, 12, 9, 7, 5, 10, 6, 1},
     {13, 0, 11, 7, 4, 9, 1, 10, 14, 3, 5, 12, 2, 15, 8, 6},
     {1, 4, 11, 13, 12, 3, 7, 14, 10, 15, 6, 8, 0, 5, 9, 2},
     {6, 11, 13, 8, 1, 4, 10, 7, 9, 5, 0, 15, 14, 2, 3, 12}},
    {{13, 2, 8, 4, 6, 15, 11, 1, 10, 9, 3, 14, 5, 0, 12, 7},
     {1, 15, 13, 8, 10, 3, 7, 4, 12, 5, 6, 11, 0, 14, 9, 2},
     {7, 11, 4, 1, 9, 12, 14, 2, 0, 6, 10, 13, 15, 3, 5, 8},
     {2, 1, 14, 7, 4, 10, 8, 13, 15, 12, 9, 0, 3, 5, 6, 11}}};

static void print_bits(const char *label, const u8 *b, int n, int g)
{
    printf("%s", label);
    for (int i = 0; i < n; i++)
    {
        if (g && i && i % g == 0)
            putchar(' ');
        putchar('0' + b[i]);
    }
    putchar('\n');
}

static void print_hex(const char *label, const u8 *b, int n)
{
    printf("%s", label);
    for (int i = 0; i < n; i += 4)
        printf("%X", b[i] * 8 + b[i + 1] * 4 + b[i + 2] * 2 + b[i + 3]);
    putchar('\n');
}

static void print_table(const char *name, const int *t, int n, int cols)
{
    printf("Tabelul %s:\n", name);
    for (int i = 0; i < n; i++)
    {
        printf("%3d", t[i]);
        if ((i + 1) % cols == 0 || i == n - 1)
            putchar('\n');
    }
}

static void print_sbox(int j)
{
    printf("Cutia S%d:\n", j + 1);
    printf("      ");
    for (int c = 0; c < 16; c++)
        printf("%3d", c);
    putchar('\n');
    for (int r = 0; r < 4; r++)
    {
        printf("  %d : ", r);
        for (int c = 0; c < 16; c++)
            printf("%3d", SB[j][r][c]);
        putchar('\n');
    }
}

static void permute(const u8 *in, const int *t, int n, u8 *out)
{
    for (int i = 0; i < n; i++)
        out[i] = in[t[i] - 1];
}

static void xorb(const u8 *a, const u8 *b, u8 *out, int n)
{
    for (int i = 0; i < n; i++)
        out[i] = a[i] ^ b[i];
}

static void rotl(u8 *b, int n, int s)
{
    u8 tmp[64];
    for (int i = 0; i < n; i++)
        tmp[i] = b[(i + s) % n];
    memcpy(b, tmp, n);
}

static void bytes_to_bits(const u8 *by, int nb, u8 *bits)
{
    for (int i = 0; i < nb; i++)
        for (int k = 0; k < 8; k++)
            bits[i * 8 + k] = (by[i] >> (7 - k)) & 1;
}

static void read_line(const char *prompt, char *buf, int size)
{
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(buf, size, stdin))
        exit(0);
    size_t l = strlen(buf);
    while (l > 0 && (buf[l - 1] == '\n' || buf[l - 1] == '\r'))
        buf[--l] = 0;
}

static int read_int(const char *prompt, int lo, int hi)
{
    char line[128];
    for (;;)
    {
        read_line(prompt, line, sizeof line);
        char *end;
        long v = strtol(line, &end, 10);
        if (end != line && *end == 0 && v >= lo && v <= hi)
            return (int)v;
        printf("Valoare invalida. Introduceti un numar intre %d si %d.\n", lo, hi);
    }
}

static void read_text8(const char *prompt, u8 *out)
{
    char line[256];
    static const char letters[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    read_line(prompt, line, sizeof line);
    size_t l = strlen(line);
    if (l == 0)
    {
        for (int i = 0; i < 8; i++)
            out[i] = (u8)letters[rand() % 52];
        printf("Text generat aleatoriu: %.8s\n", (char *)out);
        return;
    }
    for (int i = 0; i < 8; i++)
        out[i] = (i < (int)l) ? (u8)line[i] : (u8)' ';
    printf("Text folosit (8 simboluri): ");
    for (int i = 0; i < 8; i++)
        putchar(out[i]);
    putchar('\n');
}

static void read_bits(const char *prompt, int n, u8 *b)
{
    char line[512], s[512];
    for (;;)
    {
        read_line(prompt, line, sizeof line);
        int len = 0;
        for (int i = 0; line[i]; i++)
            if (!isspace((unsigned char)line[i]))
                s[len++] = line[i];
        s[len] = 0;
        if (len == 0 || (len == 1 && (s[0] == 'r' || s[0] == 'R')))
        {
            for (int i = 0; i < n; i++)
                b[i] = rand() & 1;
            print_bits("Date generate aleatoriu: ", b, n, 0);
            return;
        }
        int okbin = (len == n), okhex = (len == n / 4);
        for (int i = 0; i < len; i++)
        {
            if (s[i] != '0' && s[i] != '1')
                okbin = 0;
            if (!isxdigit((unsigned char)s[i]))
                okhex = 0;
        }
        if (okbin)
        {
            for (int i = 0; i < n; i++)
                b[i] = s[i] - '0';
            return;
        }
        if (okhex)
        {
            for (int i = 0; i < len; i++)
            {
                int v = isdigit((unsigned char)s[i]) ? s[i] - '0' : toupper((unsigned char)s[i]) - 'A' + 10;
                for (int k = 0; k < 4; k++)
                    b[i * 4 + k] = (v >> (3 - k)) & 1;
            }
            return;
        }
        printf("Date invalide: se cer %d biti (0/1) sau %d cifre hexazecimale (sau Enter pentru generare aleatorie).\n", n, n / 4);
    }
}

static void key_plus(const u8 *key64, u8 *kp)
{
    permute(key64, PC1, 56, kp);
}

static void cd_at(const u8 *kp, int i, u8 *C, u8 *D, int verbose)
{
    memcpy(C, kp, 28);
    memcpy(D, kp + 28, 28);
    if (verbose)
    {
        print_bits("C0 = ", C, 28, 7);
        print_bits("D0 = ", D, 28, 7);
    }
    for (int r = 1; r <= i; r++)
    {
        rotl(C, 28, SH[r - 1]);
        rotl(D, 28, SH[r - 1]);
        if (verbose)
        {
            printf("Runda %d: deplasare ciclica la stanga cu %d pozitie(i)\n", r, SH[r - 1]);
            printf("C%d = ", r);
            print_bits("", C, 28, 7);
            printf("D%d = ", r);
            print_bits("", D, 28, 7);
        }
    }
}

static void round_key(const u8 *kp, int i, u8 *K, int verbose)
{
    u8 C[28], D[28], CD[56];
    cd_at(kp, i, C, D, verbose);
    memcpy(CD, C, 28);
    memcpy(CD + 28, D, 28);
    permute(CD, PC2, 48, K);
}

static void all_keys(const u8 *kp, u8 K[16][48], int verbose)
{
    u8 C[28], D[28], CD[56];
    memcpy(C, kp, 28);
    memcpy(D, kp + 28, 28);
    if (verbose)
    {
        print_bits("C0 = ", C, 28, 7);
        print_bits("D0 = ", D, 28, 7);
    }
    for (int i = 1; i <= 16; i++)
    {
        rotl(C, 28, SH[i - 1]);
        rotl(D, 28, SH[i - 1]);
        memcpy(CD, C, 28);
        memcpy(CD + 28, D, 28);
        permute(CD, PC2, 48, K[i - 1]);
        if (verbose)
        {
            printf("--- Runda %d (deplasare %d) ---\n", i, SH[i - 1]);
            printf("C%-2d = ", i);
            print_bits("", C, 28, 7);
            printf("D%-2d = ", i);
            print_bits("", D, 28, 7);
            printf("K%-2d = ", i);
            print_bits("", K[i - 1], 48, 6);
        }
    }
}

static void sbox_one(const u8 *B, int j, u8 *out4, int verbose)
{
    int r = B[0] * 2 + B[5];
    int c = B[1] * 8 + B[2] * 4 + B[3] * 2 + B[4];
    int v = SB[j][r][c];
    for (int k = 0; k < 4; k++)
        out4[k] = (v >> (3 - k)) & 1;
    if (verbose)
    {
        printf("B%d = %d%d%d%d%d%d  linia = %d%d (%d)  coloana = %d%d%d%d (%d)  S%d(B%d) = %d = %d%d%d%d\n",
               j + 1, B[0], B[1], B[2], B[3], B[4], B[5],
               B[0], B[5], r, B[1], B[2], B[3], B[4], c,
               j + 1, j + 1, v, out4[0], out4[1], out4[2], out4[3]);
    }
}

static void sbox_layer(const u8 *B48, u8 *out32, int verbose)
{
    for (int j = 0; j < 8; j++)
        sbox_one(B48 + j * 6, j, out32 + j * 4, verbose);
}

static void print_blocks6(const u8 *x)
{
    for (int j = 0; j < 8; j++)
    {
        printf("B%d = ", j + 1);
        for (int k = 0; k < 6; k++)
            putchar('0' + x[j * 6 + k]);
        putchar('\n');
    }
}

static void f_function(const u8 *K, const u8 *R, u8 *out32, int verbose)
{
    u8 ER[48], X[48], S[32];
    permute(R, EX, 48, ER);
    xorb(K, ER, X, 48);
    if (verbose)
    {
        print_bits("E(R)        = ", ER, 48, 6);
        print_bits("K           = ", K, 48, 6);
        print_bits("K + E(R)    = ", X, 48, 6);
    }
    sbox_layer(X, S, verbose);
    if (verbose)
        print_bits("S1(B1)...S8(B8) = ", S, 32, 4);
    permute(S, PP, 32, out32);
    if (verbose)
        print_bits("P(S)        = ", out32, 32, 4);
}

static void task_2_1(void)
{
    u8 key[8], kb[64], kp[56];
    read_text8("Cheia (8 simboluri, Enter = aleator): ", key);
    bytes_to_bits(key, 8, kb);
    printf("Coduri ASCII: ");
    for (int i = 0; i < 8; i++)
        printf("%c=%d ", key[i], key[i]);
    putchar('\n');
    print_bits("Cheia pe 64 biti = ", kb, 64, 8);
    print_table("PC-1", PC1, 56, 7);
    key_plus(kb, kp);
    print_bits("K+ (56 biti) = ", kp, 56, 7);
    print_hex("K+ hex = ", kp, 56);
}

static void task_2_2(void)
{
    u8 kp[56], C[28], D[28];
    read_bits("K+ (56 biti sau 14 cifre hex, Enter = aleator): ", 56, kp);
    int i = read_int("i (0..16): ", 0, 16);
    print_table("deplasarilor", SH, 16, 16);
    cd_at(kp, i, C, D, 1);
    printf("Rezultat:\n");
    printf("C%d = ", i);
    print_bits("", C, 28, 7);
    printf("D%d = ", i);
    print_bits("", D, 28, 7);
}

static void task_2_3(void)
{
    u8 kp[56], K[48];
    read_bits("K+ (56 biti sau 14 cifre hex, Enter = aleator): ", 56, kp);
    int i = read_int("i (1..16): ", 1, 16);
    print_table("deplasarilor", SH, 16, 16);
    print_table("PC-2", PC2, 48, 6);
    round_key(kp, i, K, 1);
    printf("Rezultat:\n");
    printf("K%d = ", i);
    print_bits("", K, 48, 6);
    print_hex("K hex = ", K, 48);
}

static void task_2_4(void)
{
    u8 m[8], mb[64], ip[64];
    read_text8("Mesajul (8 simboluri, Enter = aleator): ", m);
    bytes_to_bits(m, 8, mb);
    printf("Coduri ASCII: ");
    for (int i = 0; i < 8; i++)
        printf("%c=%d ", m[i], m[i]);
    putchar('\n');
    print_bits("Mesajul pe 64 biti = ", mb, 64, 8);
    print_table("IP", IP, 64, 8);
    permute(mb, IP, 64, ip);
    print_bits("IP(m) = ", ip, 64, 8);
    print_bits("L0 = ", ip, 32, 8);
    print_bits("R0 = ", ip + 32, 32, 8);
    printf("L1 = R0\n");
    print_bits("L1 = ", ip + 32, 32, 8);
    print_hex("L1 hex = ", ip + 32, 32);
}

static void task_2_5(void)
{
    u8 kp[56], K[16][48];
    read_bits("K+ (56 biti sau 14 cifre hex, Enter = aleator): ", 56, kp);
    print_table("deplasarilor", SH, 16, 16);
    print_table("PC-2", PC2, 48, 6);
    all_keys(kp, K, 1);
    printf("Rezumat chei de runda:\n");
    for (int i = 0; i < 16; i++)
    {
        printf("K%-2d = ", i + 1);
        print_bits("", K[i], 48, 6);
    }
}

static void task_2_6(void)
{
    u8 K[48], R[32], ER[48], X[48];
    read_bits("Ki (48 biti sau 12 cifre hex, Enter = aleator): ", 48, K);
    read_bits("R(i-1) (32 biti sau 8 cifre hex, Enter = aleator): ", 32, R);
    print_table("E", EX, 48, 6);
    permute(R, EX, 48, ER);
    xorb(K, ER, X, 48);
    print_bits("R(i-1)      = ", R, 32, 4);
    print_bits("E(R(i-1))   = ", ER, 48, 6);
    print_bits("Ki          = ", K, 48, 6);
    print_bits("Ki + E(R)   = ", X, 48, 6);
    printf("Rezultat:\n");
    print_blocks6(X);
    print_bits("B1B2...B8 = ", X, 48, 6);
}

static void task_2_7(void)
{
    u8 B[48], S[32];
    read_bits("B1B2...B8 (48 biti sau 12 cifre hex, Enter = aleator): ", 48, B);
    for (int j = 0; j < 8; j++)
        print_sbox(j);
    print_blocks6(B);
    sbox_layer(B, S, 1);
    printf("Rezultat:\n");
    print_bits("S1(B1)S2(B2)...S8(B8) = ", S, 32, 4);
    print_hex("hex = ", S, 32);
}

static void task_2_8(void)
{
    u8 L[32], S[32], PS[32], R[32];
    read_bits("L(k-1) (32 biti sau 8 cifre hex, Enter = aleator): ", 32, L);
    read_bits("Rezultatul cutiilor-S (32 biti sau 8 cifre hex, Enter = aleator): ", 32, S);
    print_table("P", PP, 32, 8);
    permute(S, PP, 32, PS);
    xorb(L, PS, R, 32);
    print_bits("L(k-1)      = ", L, 32, 4);
    print_bits("S-box       = ", S, 32, 4);
    print_bits("P(S-box)    = ", PS, 32, 4);
    printf("Rk = L(k-1) + P(S-box)\n");
    printf("Rezultat:\n");
    print_bits("Rk = ", R, 32, 4);
    print_hex("Rk hex = ", R, 32);
}

static void task_2_9(void)
{
    u8 X[48], out[4];
    read_bits("Ki + E(R(i-1)) (48 biti sau 12 cifre hex, Enter = aleator): ", 48, X);
    int j = read_int("j (1..8): ", 1, 8);
    print_blocks6(X);
    print_sbox(j - 1);
    sbox_one(X + (j - 1) * 6, j - 1, out, 1);
    printf("Rezultat:\n");
    printf("S%d(B%d) = ", j, j);
    print_bits("", out, 4, 0);
}

static void task_2_10(void)
{
    u8 S[32], L[32], PS[32], R[32];
    read_bits("S1(B1)...S8(B8) (32 biti sau 8 cifre hex, Enter = aleator): ", 32, S);
    read_bits("L(i-1) (32 biti sau 8 cifre hex, Enter = aleator): ", 32, L);
    print_table("P", PP, 32, 8);
    permute(S, PP, 32, PS);
    xorb(L, PS, R, 32);
    print_bits("S1(B1)...S8(B8) = ", S, 32, 4);
    print_bits("P(S)            = ", PS, 32, 4);
    print_bits("L(i-1)          = ", L, 32, 4);
    printf("Ri = L(i-1) + P(S)\n");
    printf("Rezultat:\n");
    print_bits("Ri = ", R, 32, 4);
    print_hex("Ri hex = ", R, 32);
}

static void task_2_11(void)
{
    u8 L[32], R[32], pre[64], out[64];
    read_bits("L16 (32 biti sau 8 cifre hex, Enter = aleator): ", 32, L);
    read_bits("R16 (32 biti sau 8 cifre hex, Enter = aleator): ", 32, R);
    print_table("FP (IP^-1)", FP, 64, 8);
    memcpy(pre, R, 32);
    memcpy(pre + 32, L, 32);
    print_bits("R16L16 = ", pre, 64, 8);
    permute(pre, FP, 64, out);
    printf("Rezultat:\n");
    print_bits("Blocul criptat (binar) = ", out, 64, 8);
    print_hex("Blocul criptat (hex)    = ", out, 64);
}

static void task_full(void)
{
    u8 key[8], kb[64], kp[56], K[16][48], m[8], mb[64], ip[64], L[32], R[32], fo[32], nr[32], pre[64], out[64];
    read_text8("Cheia (8 simboluri, Enter = aleator): ", key);
    read_text8("Mesajul (8 simboluri, Enter = aleator): ", m);
    bytes_to_bits(key, 8, kb);
    bytes_to_bits(m, 8, mb);
    key_plus(kb, kp);
    all_keys(kp, K, 0);
    print_bits("Cheia   = ", kb, 64, 8);
    print_bits("Mesaj   = ", mb, 64, 8);
    print_bits("K+      = ", kp, 56, 7);
    permute(mb, IP, 64, ip);
    print_bits("IP(m)   = ", ip, 64, 8);
    memcpy(L, ip, 32);
    memcpy(R, ip + 32, 32);
    for (int i = 1; i <= 16; i++)
    {
        printf("=== Runda %d ===\n", i);
        print_bits("K  = ", K[i - 1], 48, 6);
        f_function(K[i - 1], R, fo, 1);
        xorb(L, fo, nr, 32);
        memcpy(L, R, 32);
        memcpy(R, nr, 32);
        printf("L%-2d = ", i);
        print_bits("", L, 32, 4);
        printf("R%-2d = ", i);
        print_bits("", R, 32, 4);
    }
    memcpy(pre, R, 32);
    memcpy(pre + 32, L, 32);
    permute(pre, FP, 64, out);
    print_bits("Criptograma (binar) = ", out, 64, 8);
    print_hex("Criptograma (hex)    = ", out, 64);
}

int main(void)
{
    srand((unsigned)time(NULL));
    for (;;)
    {
        printf("\n===== DES - Lucrare de laborator nr. 4 =====\n");
        printf(" 1  (2.1)  Cheia -> K+\n");
        printf(" 2  (2.2)  K+ -> Ci, Di\n");
        printf(" 3  (2.3)  K+ -> cheia de runda Ki\n");
        printf(" 4  (2.4)  Mesaj -> L1\n");
        printf(" 5  (2.5)  K+ -> toate cele 16 chei de runda\n");
        printf(" 6  (2.6)  Ki, R(i-1) -> B1B2...B8\n");
        printf(" 7  (2.7)  B1B2...B8 -> S1(B1)...S8(B8)\n");
        printf(" 8  (2.8)  L(k-1), iesirea cutiilor-S -> Rk\n");
        printf(" 9  (2.9)  Ki + E(R(i-1)), j -> Sj(Bj)\n");
        printf("10  (2.10) S1(B1)...S8(B8), L(i-1) -> Ri\n");
        printf("11  (2.11) L16, R16 -> blocul criptat (hex)\n");
        printf("12         Criptare completa DES (un bloc)\n");
        printf(" 0         Iesire\n");
        int c = read_int("Alegeti: ", 0, 12);
        printf("\n");
        switch (c)
        {
        case 0:
            return 0;
        case 1:
            task_2_1();
            break;
        case 2:
            task_2_2();
            break;
        case 3:
            task_2_3();
            break;
        case 4:
            task_2_4();
            break;
        case 5:
            task_2_5();
            break;
        case 6:
            task_2_6();
            break;
        case 7:
            task_2_7();
            break;
        case 8:
            task_2_8();
            break;
        case 9:
            task_2_9();
            break;
        case 10:
            task_2_10();
            break;
        case 11:
            task_2_11();
            break;
        case 12:
            task_full();
            break;
        }
    }
}
