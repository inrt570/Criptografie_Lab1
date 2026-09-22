#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>
#include <wctype.h>
#include <locale.h>

#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

#define N 31
#define BUF_SIZE 1024

wchar_t alfabetMAJ[] = L"AĂÂBCDEFGHIÎJKLMNOPQRSȘTȚUVWXYZ";
wchar_t alfabetMIN[] = L"aăâbcdefghiîjklmnopqrsștțuvwxyz";

int windex(const wchar_t *s, wchar_t c) {
    const wchar_t *p = wcschr(s, c);
    if (p == NULL) return -1;
    return (int)(p - s);
}

wchar_t *clean(const wchar_t *text) {
    size_t len = wcslen(text);
    wchar_t *output = malloc((len + 1) * sizeof(wchar_t));
    size_t oi = 0;

    for (size_t i = 0; i < len; i++) {
        wchar_t c = text[i];
        if (c == L' ') continue;

        if (windex(alfabetMAJ, c) != -1) {
            output[oi++] = c;
            continue;
        }

        int idxMin = windex(alfabetMIN, c);
        if (idxMin != -1) {
            output[oi++] = alfabetMAJ[idxMin];
            continue;
        }

        free(output);
        return NULL;
    }

    output[oi] = L'\0';
    return output;
}

wchar_t *make_alphabet(const wchar_t *key2) {
    wchar_t *alfabet_cheie = malloc((N + 1) * sizeof(wchar_t));
    size_t ai = 0;
    size_t klen = wcslen(key2);

    for (size_t i = 0; i < klen; i++) {
        wchar_t c = key2[i];
        int found = 0;
        for (size_t j = 0; j < ai; j++) {
            if (alfabet_cheie[j] == c) { found = 1; break; }
        }
        if (!found) alfabet_cheie[ai++] = c;
    }

    for (int i = 0; i < N; i++) {
        wchar_t c = alfabetMAJ[i];
        int found = 0;
        for (size_t j = 0; j < ai; j++) {
            if (alfabet_cheie[j] == c) { found = 1; break; }
        }
        if (!found) alfabet_cheie[ai++] = c;
    }

    alfabet_cheie[ai] = L'\0';
    return alfabet_cheie;
}

wchar_t *caesar(const wchar_t *text, int key, const wchar_t *alfabet, int operatie) {
    size_t len = wcslen(text);
    wchar_t *rezultat = malloc((len + 1) * sizeof(wchar_t));

    for (size_t i = 0; i < len; i++) {
        int x = windex(alfabet, text[i]);
        int y;
        if (operatie == 1)
            y = ((x + key) % N + N) % N;
        else
            y = ((x - key) % N + N) % N;
        rezultat[i] = alfabet[y];
    }
    rezultat[len] = L'\0';
    return rezultat;
}

void read_line(wchar_t *buffer, int size) {
    fgetws(buffer, size, stdin);
    buffer[wcscspn(buffer, L"\n")] = L'\0';
}

int main(void) {
#ifdef _WIN32
    _setmode(_fileno(stdout), _O_U16TEXT);
    _setmode(_fileno(stdin), _O_U16TEXT);
#else
    setlocale(LC_ALL, "");
#endif

    wchar_t buffer[BUF_SIZE];

    while (1) {
        wprintf(L"Selectati o optiune:\n");
        wprintf(L"1. Cifru cezar cu 1 cheie\n");
        wprintf(L"2. Cifru cezar cu 2 chei\n");
        wprintf(L"0. End\n");
        read_line(buffer, BUF_SIZE);

        if (wcscmp(buffer, L"0") == 0) break;
        if (wcscmp(buffer, L"1") != 0 && wcscmp(buffer, L"2") != 0) {
            wprintf(L"Choose 0, 1 or 2\n");
            continue;
        }
        int option = (wcscmp(buffer, L"1") == 0) ? 1 : 2;

        int operatie = 0;
        while (1) {
            wprintf(L"1 - criptare, 2 - decriptare: ");
            read_line(buffer, BUF_SIZE);
            if (wcscmp(buffer, L"1") == 0) { operatie = 1; break; }
            if (wcscmp(buffer, L"2") == 0) { operatie = 2; break; }
            wprintf(L"Type 1 or 2\n");
        }

        int key1 = 0;
        while (1) {
            wprintf(L"Cheia 1 (numar de la 1 la 30): ");
            read_line(buffer, BUF_SIZE);

            int valid = 1;
            size_t blen = wcslen(buffer);
            if (blen == 0) valid = 0;
            for (size_t i = 0; i < blen; i++)
                if (!iswdigit(buffer[i])) valid = 0;

            if (valid) {
                key1 = (int)wcstol(buffer, NULL, 10);
                if (key1 >= 1 && key1 <= 30) break;
            }
            wprintf(L"Cheia trebuie sa fie un numar intre 1 si 30\n");
        }

        wchar_t *alfabet = alfabetMAJ;
        wchar_t *alfabet_alocat = NULL;

        if (option == 2) {
            wchar_t *key2 = NULL;
            while (1) {
                wprintf(L"Cheia 2 (minim 7 litere): ");
                read_line(buffer, BUF_SIZE);

                wchar_t *cleaned = clean(buffer);
                int has_space = (wcschr(buffer, L' ') != NULL);

                if (has_space || cleaned == NULL || wcslen(buffer) < 7) {
                    wprintf(L"Cheia trebuie sa includa doar litere, fara spatii, "
                            L"si cu o lungime minim de 7 caractere\n");
                    if (cleaned) free(cleaned);
                } else {
                    key2 = cleaned;
                    break;
                }
            }
            alfabet_alocat = make_alphabet(key2);
            alfabet = alfabet_alocat;
            free(key2);
            wprintf(L"Alfabet rezultat: %ls\n", alfabet);
        }

        wchar_t *text = NULL;
        while (1) {
            wprintf(L"Text: ");
            read_line(buffer, BUF_SIZE);
            text = clean(buffer);
            if (text == NULL || wcslen(text) == 0) {
                wprintf(L"Text invalid, folositi doar litere ale alfabetului roman (A-Z)\n");
                if (text) free(text);
            } else {
                break;
            }
        }

        wchar_t *rezultat = caesar(text, key1, alfabet, operatie);
        if (operatie == 1)
            wprintf(L"Mesaj criptat: %ls\n", rezultat);
        else
            wprintf(L"Mesaj decriptat: %ls\n", rezultat);

        free(text);
        free(rezultat);
        if (alfabet_alocat) free(alfabet_alocat);
    }

    return 0;
}
