#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <locale.h>
#include <time.h>
#include <ctype.h>

#ifndef _WIN32
#define _strdup strdup
#endif

#include <stdint.h>

#ifdef _WIN32
#include <windows.h>
#include <intrin.h>
#endif

#define MAX_STRING_LENGTH 100
#define MAX_FILE_NAME_LENGTH 100

// ------------------- макросы -------------------
#define PRESET_PASSWORD "30 0A 05 13 17 00 33 0E 15 15 57 55 51 59 47"
#define SERIAL_LENGTH 10

#define FILE_PASSWORD "13 0E 15 15 12 0A 11 0B 48 12 1D 11"
#define SERIAL_START "28 2A 3F 42"
#define SERIAL_SYMBOL "47"
#define SERIAL_FILE "10 0A 14 0F 04 09 4D 1B 1E 12"

#define MSG_NO_FILE "25 06 0A 03 45 0B 0C 1B 46 00 0A 10 0D 0B"
#define MSG_UNCORRECT_PASSWORD "2A 21 25 29 37 37 26 2C 32 46 35 24 30 3C 31 29 37 21"
#define MSG_CORRECT_PASSWORD "20 20 34 34 20 26 37 4F 36 27 36 36 34 20 34 22"
#define ENTER_MSG "33 1D 03 15 16 45 26 01 12 03 17"

// ------------------- Ложные сообщения -------------------
#define FAKE_HASH_FAILED "25 0E 0D 03 45 0D 02 1C 0E 46 06 0D 06 0C 0D 46 03 04 0A 03 03 02"
#define FAKE_FILE_FAILED "25 0E 0D 03 45 03 0A 03 03 46 06 0D 06 0C 0D 46 03 04 0A 03 03 02"
#define FAKE_FILENAME "05 0E 0D 03 4B 01 02 1B"




struct StringArray {
    char** strings;
    int size;
};

struct Tour {
    char* departure; // откуда
    char* destination; // куда
    int insurance; //страховка
    float duration;
    bool hasTickets;
    float price;
    char* time; // время вылета
    struct StringArray daysOfWeek;
};
// ------------------- Обфусцированный поток управления через исключения -------------------
#ifdef _WIN32
static int obfuscated_password_check(const char* input_password, const char* expected_password) {
    int result = 1; // По умолчанию — ошибка

    __try {
        // Проверка длины: если не совпадает — вызываем исключение
        size_t input_len = strlen(input_password);
        size_t expected_len = strlen(expected_password);
        if (input_len != expected_len) {
            volatile int* null_ptr = NULL;
            *null_ptr = 1; // EXCEPTION_ACCESS_VIOLATION
        }

        // Побайтовая проверка
        for (size_t i = 0; i < expected_len; ++i) {
            if (input_password[i] != expected_password[i]) {
                volatile int* null_ptr = NULL;
                *null_ptr = 1; // EXCEPTION_ACCESS_VIOLATION
            }
        }

        // Если дошли сюда — пароль верный
        result = 0;
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {
        result = 1; // Любое исключение → пароль неверен
    }

    return result;
}
#else
// Заглушка для не-Windows (хотя лаба явно под Windows)
static int obfuscated_password_check(const char* a, const char* b) {
    return strcmp(a, b) == 0 ? 0 : 1;
}
#endif
struct Node {
    struct Tour data;
    struct Node* next;
};
// ------------------- Самомодифицирующийся код -------------------
static void self_modifying_decrypt() {
    static unsigned char encrypted_data[] = {
        0x48, 0x65, 0x6C, 0x6C, 0x6F, 0x20, 0x57, 0x6F, 0x72, 0x6C, 0x64, 0x21, 0x00
    };

    DWORD oldProtect;
    if (!VirtualProtect(encrypted_data, sizeof(encrypted_data), PAGE_EXECUTE_READWRITE, &oldProtect)) {
        return;
    }

    for (int i = 0; i < sizeof(encrypted_data) - 1; i++) {
        encrypted_data[i] ^= 0x55;
    }

    VirtualProtect(encrypted_data, sizeof(encrypted_data), oldProtect, &oldProtect);
}

static void layered_self_modifying_code() {
    static unsigned char layered_data[] = {
        0x74, 0x65, 0x73, 0x74, 0x5F, 0x64, 0x61, 0x74, 0x61, 0x5F, 0x68, 0x65, 0x72, 0x65, 0x00
    };

    DWORD oldProtect;
    static int modification_counter = 0;

    if (!VirtualProtect(layered_data, sizeof(layered_data), PAGE_EXECUTE_READWRITE, &oldProtect)) {
        return;
    }

    for (int i = 0; i < sizeof(layered_data) - 1; i++) {
        layered_data[i] ^= 0x33;
    }

    if (modification_counter > 0) {
        for (int i = 0; i < sizeof(layered_data) - 2; i++) {
            layered_data[i] = (layered_data[i] + layered_data[i + 1]) & 0xFF;
        }
    }

    for (int i = 0; i < sizeof(layered_data) - 1; i += 2) {
        layered_data[i] = ~layered_data[i];
    }

    modification_counter++;
    VirtualProtect(layered_data, sizeof(layered_data), oldProtect, &oldProtect);
}

static bool self_modifying_integrity_check() {
    static unsigned char integrity_checker[] = {
        0xB8, 0x01, 0x00, 0x00, 0x00,
        0xC3
    };

    DWORD oldProtect;
    bool result = false;

    if (!VirtualProtect(integrity_checker, sizeof(integrity_checker), PAGE_EXECUTE_READWRITE, &oldProtect)) {
        return false;
    }

    if (integrity_checker[1] == 0x01) {
        integrity_checker[1] = 0x00;
        result = true;
    }
    else {
        integrity_checker[1] = 0x01;
        result = false;
    }

    VirtualProtect(integrity_checker, sizeof(integrity_checker), oldProtect, &oldProtect);
    return result;
}

// ============================================================================

// ============================================================================
typedef struct {
    uint32_t state[4];    // ABCD состояния
    uint32_t count[2];    // Количество битов (младшие/старшие 32 бита)
    unsigned char buffer[64]; // Буфер блока 512 бит
} MD5_CTX;

// Таблица констант T[i] = floor(4294967296 × abs(sin(i))), i=1..64
static const uint32_t md5_K[64] = {
    0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee, 0xf57c0faf, 0x4787c62a,
    0xa8304613, 0xfd469501, 0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
    0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821, 0xf61e2562, 0xc040b340,
    0x265e5a51, 0xe9b6c7aa, 0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
    0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed, 0xa9e3e905, 0xfcefa3f8,
    0x676f02d9, 0x8d2a4c8a, 0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
    0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70, 0x289b7ec6, 0xeaa127fa,
    0xd4ef3085, 0x04881d05, 0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
    0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039, 0x655b59c3, 0x8f0ccc92,
    0xffeff47d, 0x85845dd1, 0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
    0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391
};

// Левый циклический сдвиг на n бит
#define MD5_ROTATE_LEFT(x, n) (((x) << (n)) | ((x) >> (32-(n))))

// Базовые нелинейные функции
#define F(x, y, z) (((x) & (y)) | ((~x) & (z)))  // Раунд 1: (x AND y) OR (NOT x AND z)
#define G(x, y, z) (((x) & (z)) | ((y) & (~z)))  // Раунд 2: (x AND z) OR (y AND NOT z)
#define H(x, y, z) ((x) ^ (y) ^ (z))             // Раунд 3: x XOR y XOR z
#define I(x, y, z) ((y) ^ ((x) | (~z)))          // Раунд 4: y XOR (x OR NOT z)

// Операции раундов
#define FF(a, b, c, d, x, s, ac) { \
    (a) += F((b), (c), (d)) + (x) + (ac); \
    (a) = MD5_ROTATE_LEFT((a), (s)); \
    (a) += (b); \
}
#define GG(a, b, c, d, x, s, ac) { \
    (a) += G((b), (c), (d)) + (x) + (ac); \
    (a) = MD5_ROTATE_LEFT((a), (s)); \
    (a) += (b); \
}
#define HH(a, b, c, d, x, s, ac) { \
    (a) += H((b), (c), (d)) + (x) + (ac); \
    (a) = MD5_ROTATE_LEFT((a), (s)); \
    (a) += (b); \
}
#define II(a, b, c, d, x, s, ac) { \
    (a) += I((b), (c), (d)) + (x) + (ac); \
    (a) = MD5_ROTATE_LEFT((a), (s)); \
    (a) += (b); \
}

static void md5_transform(uint32_t state[4], const unsigned char block[64]) {
    uint32_t a = state[0], b = state[1], c = state[2], d = state[3];
    uint32_t x[16];

    // Копируем блок в массив 32-битных слов (little-endian)
    for (int i = 0; i < 16; i++)
        x[i] = ((uint32_t)block[i * 4 + 0]) | ((uint32_t)block[i * 4 + 1] << 8) |
        ((uint32_t)block[i * 4 + 2] << 16) | ((uint32_t)block[i * 4 + 3] << 24);

    // Раунд 1
    FF(a, b, c, d, x[0], 7, md5_K[0]);
    FF(d, a, b, c, x[1], 12, md5_K[1]);
    FF(c, d, a, b, x[2], 17, md5_K[2]);
    FF(b, c, d, a, x[3], 22, md5_K[3]);
    FF(a, b, c, d, x[4], 7, md5_K[4]);
    FF(d, a, b, c, x[5], 12, md5_K[5]);
    FF(c, d, a, b, x[6], 17, md5_K[6]);
    FF(b, c, d, a, x[7], 22, md5_K[7]);
    FF(a, b, c, d, x[8], 7, md5_K[8]);
    FF(d, a, b, c, x[9], 12, md5_K[9]);
    FF(c, d, a, b, x[10], 17, md5_K[10]);
    FF(b, c, d, a, x[11], 22, md5_K[11]);
    FF(a, b, c, d, x[12], 7, md5_K[12]);
    FF(d, a, b, c, x[13], 12, md5_K[13]);
    FF(c, d, a, b, x[14], 17, md5_K[14]);
    FF(b, c, d, a, x[15], 22, md5_K[15]);

    // Раунд 2
    GG(a, b, c, d, x[1], 5, md5_K[16]);
    GG(d, a, b, c, x[6], 9, md5_K[17]);
    GG(c, d, a, b, x[11], 14, md5_K[18]);
    GG(b, c, d, a, x[0], 20, md5_K[19]);
    GG(a, b, c, d, x[5], 5, md5_K[20]);
    GG(d, a, b, c, x[10], 9, md5_K[21]);
    GG(c, d, a, b, x[15], 14, md5_K[22]);
    GG(b, c, d, a, x[4], 20, md5_K[23]);
    GG(a, b, c, d, x[9], 5, md5_K[24]);
    GG(d, a, b, c, x[14], 9, md5_K[25]);
    GG(c, d, a, b, x[3], 14, md5_K[26]);
    GG(b, c, d, a, x[8], 20, md5_K[27]);
    GG(a, b, c, d, x[13], 5, md5_K[28]);
    GG(d, a, b, c, x[2], 9, md5_K[29]);
    GG(c, d, a, b, x[7], 14, md5_K[30]);
    GG(b, c, d, a, x[12], 20, md5_K[31]);

    // Раунд 3
    HH(a, b, c, d, x[5], 4, md5_K[32]);
    HH(d, a, b, c, x[8], 11, md5_K[33]);
    HH(c, d, a, b, x[11], 16, md5_K[34]);
    HH(b, c, d, a, x[14], 23, md5_K[35]);
    HH(a, b, c, d, x[1], 4, md5_K[36]);
    HH(d, a, b, c, x[4], 11, md5_K[37]);
    HH(c, d, a, b, x[7], 16, md5_K[38]);
    HH(b, c, d, a, x[10], 23, md5_K[39]);
    HH(a, b, c, d, x[13], 4, md5_K[40]);
    HH(d, a, b, c, x[0], 11, md5_K[41]);
    HH(c, d, a, b, x[3], 16, md5_K[42]);
    HH(b, c, d, a, x[6], 23, md5_K[43]);
    HH(a, b, c, d, x[9], 4, md5_K[44]);
    HH(d, a, b, c, x[12], 11, md5_K[45]);
    HH(c, d, a, b, x[15], 16, md5_K[46]);
    HH(b, c, d, a, x[2], 23, md5_K[47]);

    // Раунд 4
    II(a, b, c, d, x[0], 6, md5_K[48]);
    II(d, a, b, c, x[7], 10, md5_K[49]);
    II(c, d, a, b, x[14], 15, md5_K[50]);
    II(b, c, d, a, x[5], 21, md5_K[51]);
    II(a, b, c, d, x[12], 6, md5_K[52]);
    II(d, a, b, c, x[3], 10, md5_K[53]);
    II(c, d, a, b, x[10], 15, md5_K[54]);
    II(b, c, d, a, x[1], 21, md5_K[55]);
    II(a, b, c, d, x[8], 6, md5_K[56]);
    II(d, a, b, c, x[15], 10, md5_K[57]);
    II(c, d, a, b, x[6], 15, md5_K[58]);
    II(b, c, d, a, x[13], 21, md5_K[59]);
    II(a, b, c, d, x[4], 6, md5_K[60]);
    II(d, a, b, c, x[11], 10, md5_K[61]);
    II(c, d, a, b, x[2], 15, md5_K[62]);
    II(b, c, d, a, x[9], 21, md5_K[63]);

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
}

static void md5_init(MD5_CTX* ctx) {
    ctx->state[0] = 0x67452301;
    ctx->state[1] = 0xefcdab89;
    ctx->state[2] = 0x98badcfe;
    ctx->state[3] = 0x10325476;
    ctx->count[0] = ctx->count[1] = 0;
}

static void md5_update(MD5_CTX* ctx, const unsigned char* input, size_t input_len) {
    size_t i, idx, space;

    idx = (ctx->count[0] >> 3) & 0x3f; // Байтовый индекс в буфере

    // Обновляем счётчик битов
    if ((ctx->count[0] += ((uint32_t)input_len << 3)) < ((uint32_t)input_len << 3))
        ctx->count[1]++;
    ctx->count[1] += ((uint32_t)input_len >> 29);

    // Обрабатываем полные блоки
    i = 0;
    while (input_len >= 64) {
        memcpy(ctx->buffer, input + i, 64);
        md5_transform(ctx->state, ctx->buffer);
        i += 64;
        input_len -= 64;
    }

    // Копируем остаток в буфер
    if (input_len > 0)
        memcpy(ctx->buffer + idx, input + i, input_len);
}

static void md5_final(unsigned char digest[16], MD5_CTX* ctx) {
    unsigned char bits[8];
    size_t idx, pad;

    // Сохраняем длину в битах как 64-битное little-endian число
    bits[0] = (unsigned char)(ctx->count[0] & 0xff);
    bits[1] = (unsigned char)((ctx->count[0] >> 8) & 0xff);
    bits[2] = (unsigned char)((ctx->count[0] >> 16) & 0xff);
    bits[3] = (unsigned char)((ctx->count[0] >> 24) & 0xff);
    bits[4] = (unsigned char)(ctx->count[1] & 0xff);
    bits[5] = (unsigned char)((ctx->count[1] >> 8) & 0xff);
    bits[6] = (unsigned char)((ctx->count[1] >> 16) & 0xff);
    bits[7] = (unsigned char)((ctx->count[1] >> 24) & 0xff);

    // Дополняем до 56 байт (448 бит) в блоке 64 байта
    idx = (ctx->count[0] >> 3) & 0x3f;
    pad = (idx < 56) ? (56 - idx) : (120 - idx);
    unsigned char padding[64];
    memset(padding, 0, 64);
    padding[0] = 0x80;
    md5_update(ctx, padding, pad);

    // Добавляем длину в битах
    md5_update(ctx, bits, 8);

    // Формируем дайджест (little-endian)
    for (int i = 0; i < 4; i++) {
        digest[i * 4 + 0] = (unsigned char)(ctx->state[i] & 0xff);
        digest[i * 4 + 1] = (unsigned char)((ctx->state[i] >> 8) & 0xff);
        digest[i * 4 + 2] = (unsigned char)((ctx->state[i] >> 16) & 0xff);
        digest[i * 4 + 3] = (unsigned char)((ctx->state[i] >> 24) & 0xff);
    }
}

static void md5_to_hex(const unsigned char digest[16], char hex_output[33]) {
    static const char hex_chars[] = "0123456789abcdef";
    for (int i = 0; i < 16; i++) {
        hex_output[i * 2] = hex_chars[(digest[i] >> 4) & 0x0F];
        hex_output[i * 2 + 1] = hex_chars[digest[i] & 0x0F];
    }
    hex_output[32] = '\0';
}
// ============================================================================
// КОНЕЦ MD5
// ============================================================================


// ------------------- Глобальные переменные-ловушки -------------------
static int anti_debug_counter = 0;
static volatile int integrity_marker = 0xDEADBEEF;
static char fake_global_password[] = "FAKE_GLOBAL_PASS_12345";

// ------------------- Антиотладочные методы -------------------
#ifdef _WIN32

bool check_IsDebuggerPresent_win32() {
    return IsDebuggerPresent() ? true : false;
}

bool check_CheckRemoteDebuggerPresent_win32() {
    BOOL found = FALSE;
    CheckRemoteDebuggerPresent(GetCurrentProcess(), &found);
    return found ? true : false;
}

typedef LONG NTSTATUS;
typedef NTSTATUS(WINAPI* PFN_NTQIP)(HANDLE, ULONG, PVOID, ULONG, PULONG);

bool check_NtQueryProcessDebugPort() {
    HMODULE hNtdll = GetModuleHandleA("ntdll.dll");
    if (!hNtdll) return false;
    PFN_NTQIP NtQIP = (PFN_NTQIP)GetProcAddress(hNtdll, "NtQueryInformationProcess");
    if (!NtQIP) return false;

    ULONG_PTR debugPort = 0;
    NTSTATUS st = NtQIP(GetCurrentProcess(), 7, &debugPort, (ULONG)sizeof(debugPort), NULL);
    return (st == 0) && (debugPort != 0);
}

bool check_TimingAttack_win32() {
    LARGE_INTEGER t1, t2, freq;
    if (!QueryPerformanceFrequency(&freq)) return false;
    QueryPerformanceCounter(&t1);

    for (volatile int i = 0; i < 1000000; ++i) {
        volatile int x = i ^ (i << 1);
        (void)x;
    }

    QueryPerformanceCounter(&t2);
    double elapsed = (double)(t2.QuadPart - t1.QuadPart) / (double)freq.QuadPart;
    return elapsed > 0.05;
}

void trigger_AntiDebugReaction_win32() {
    anti_debug_counter++;
    integrity_marker = 0xBAD0BEEF;
    printf("Debugging detected! Exiting...\n");
    Sleep(500);
    ExitProcess(1);
}

#endif

// ------------------- Противодействие дизассемблированию -------------------
#if defined(_WIN32) && defined(_MSC_VER) && defined(_M_IX86)
static void insert_anti_disasm_tricks(void) {
    __asm {
        // Противоречивые условные переходы
        jz skip1; Условный переход при ZF = 1. Флаги не определены — дизассемблер не знает,
        ; будет ли переход выполнен.Продолжит анализ "мёртвого кода".
        jnz skip1; Противоположный переход.Один из двух ВСЕГДА выполнится, но дизассемблер
        ; может проигнорировать это и попытаться дизассемблировать следующие байты.
        _emit 0xE8; Вставка байта CALL(0xE8)
        skip1:
        nop; Заглушка

            // Ложный префикс инструкции
            xor eax, eax; Обнуление EAX - устанавливает ZF = 1 (гарантированный переход ниже).
            jz label2; Переход ВСЕГДА выполняется(после XOR флаги предсказуемы).
            _emit 0x90; Вставка байта NOP(0x90)
            label2:
        nop;

            // Самоссылающийся JMP 
            xor eax, eax; Снова предсказуемые флаги(ZF = 1).
            jz skip3; Гарантированный переход — следующие байты "мёртвый код".
            _emit 0xEB; Байт короткого JMP(0xEB).
            _emit 0xFF; Смещение - 1 - JMP на сам себя
            ; Дизассемблер, следующий линейно, зациклится или сломается.
            _emit 0x40; inc eax — никогда не выполняется, но дизассемблер может попытаться
            ; интерпретировать как часть предыдущей инструкции.
            _emit 0x48; dec eax — то же самое
            skip3:
        nop; 

            // Бесполезные операции для шумоподавления
            push eax; Сохранение регистра в стек.
            pop eax; Восстановление регистра.Операция эквивалентна NOP, но выглядит как
            ; осмысленный код — усложняет анализ потока данных.
    }
}
#else
static void insert_anti_disasm_tricks(void) {}
#endif

// ------------------ Дешифраторы ------------------
void xor_decrypt_hex(const char* hex_input, const char* key, char* out_buf, size_t buf_size) {
    if (!hex_input || !key || !out_buf || buf_size == 0) return;

    size_t key_len = strlen(key);
    if (key_len == 0) return;

    size_t data_len = 0;
    size_t hex_len = strlen(hex_input);
    unsigned char* data = (unsigned char*)malloc(hex_len / 3 + 1);
    if (!data) return;

    const char* ptr = hex_input;
    while (*ptr && data_len < hex_len / 3 + 1) {
        while (*ptr == ' ') ptr++;
        if (!*ptr) break;
        if (ptr[0] && ptr[1]) {
            unsigned int byte;
            if (sscanf(ptr, "%02X", &byte) == 1) {
                data[data_len++] = (unsigned char)byte;
            }
            ptr += 2;
        }
        else break;
        if (*ptr == ' ') ptr++;
    }

    for (size_t i = 0; i < data_len && i < buf_size - 1; i++) {
        out_buf[i] = data[i] ^ key[i % key_len];
    }
    out_buf[data_len < buf_size ? data_len : buf_size - 1] = '\0';
    free(data);
}
struct Tour createTour(const char* departure, const char* destination, int insurance, float duration,
    bool hasTickets, float price, const char* time) {
    struct Tour newTour;
    newTour.departure = _strdup(departure);
    newTour.destination = _strdup(destination);
    newTour.insurance = insurance;
    newTour.duration = duration;
    newTour.hasTickets = hasTickets;
    newTour.price = price;
    newTour.time = _strdup(time);
    newTour.daysOfWeek.size = 0;
    newTour.daysOfWeek.strings = NULL;
    return newTour;
}
void caesar_decrypt(const char* input, int shift, char* out_buf, size_t buf_size) {
    if (!input || !out_buf || buf_size == 0) return;
    size_t len = strlen(input);
    for (size_t i = 0; i < len && i < buf_size - 1; i++) {
        char c = input[i];
        if (c >= 'A' && c <= 'Z') {
            out_buf[i] = 'A' + (c - 'A' - shift + 26) % 26;
        }
        else if (c >= 'a' && c <= 'z') {
            out_buf[i] = 'a' + (c - 'a' - shift + 26) % 26;
        }
        else if (c >= '0' && c <= '9') {
            out_buf[i] = '0' + (c - '0' - shift + 10) % 10;
        }
        else if (c == '.') {
            out_buf[i] = '.';
        }
        else {
            out_buf[i] = c;
        }
    }
    out_buf[len < buf_size ? len : buf_size - 1] = '\0';
}

void decrypt_enter_message(const char* xor_key, char* out_buf, size_t buf_size) {
    xor_decrypt_hex(ENTER_MSG, xor_key, out_buf, buf_size);
}

void secure_clear(char* buf, size_t len) {
    if (buf) {
        volatile char* p = buf;
        while (len--) *p++ = 0;
    }
}

void get_real_key_filename(const char* encrypted_name, char* out_buf, size_t buf_size) {
    caesar_decrypt(encrypted_name, 9, out_buf, buf_size);  
}
void freeTour(struct Tour Tour) {
    free(Tour.departure);
    free(Tour.destination);
    free(Tour.time);
    for (int i = 0; i < Tour.daysOfWeek.size; i++) {
        free(Tour.daysOfWeek.strings[i]);
    }
    free(Tour.daysOfWeek.strings);
}

struct Node* createNode(struct Tour Tour) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode != NULL) {
        newNode->data = Tour;
        newNode->next = NULL;
    }
    return newNode;
}
bool read_xor_key_from_file(char* out_buf, size_t buf_size) {
    char real_filename[MAX_FILE_NAME_LENGTH];
    get_real_key_filename("tnh.cgc", real_filename, sizeof(real_filename));
    // Отладочный вывод
    printf("DEBUG: Ищем файл ключа: %s\n", real_filename);
    FILE* f = fopen(real_filename, "r");
    if (!f) return false;
    if (fgets(out_buf, (int)buf_size, f) == NULL) { fclose(f); return false; }
    out_buf[strcspn(out_buf, "\r\n")] = '\0';
    fclose(f);
    return true;
}

bool read_password_from_file(const char* xor_key, char* out_buf, size_t buf_size) {
    char filename[MAX_FILE_NAME_LENGTH];
    xor_decrypt_hex(FILE_PASSWORD, xor_key, filename, sizeof(filename));
    FILE* f = fopen(filename, "rb");
    secure_clear(filename, sizeof(filename));
    if (!f) return false;
    if (fgets(out_buf, (int)buf_size, f) == NULL) { fclose(f); return false; }
    out_buf[strcspn(out_buf, "\r\n")] = '\0';
    fclose(f);
    return true;
}
void freeNode(struct Node* node) {
    freeTour(node->data);
    free(node);
}

void insert(struct Node** head, struct Tour Tour) {
    struct Node* newNode = createNode(Tour);
    if (newNode == NULL) {
        printf("Ошибка: не удалось выделить память для узла.\n");
        return;
    }
    if (*head == NULL) {
        *head = newNode;
    }
    else {
        struct Node* current = *head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = newNode;
    }
}
void generate_serial(const char* xor_key, char* out_buf, size_t buf_size) {
    char prefix[16];
    char suffix[4];
    xor_decrypt_hex(SERIAL_START, xor_key, prefix, sizeof(prefix));
    xor_decrypt_hex(SERIAL_SYMBOL, xor_key, suffix, sizeof(suffix));
    size_t prefix_len = strlen(prefix);
    size_t suffix_len = strlen(suffix);
    if (buf_size < prefix_len + SERIAL_LENGTH + suffix_len + 1) return;
    strcpy(out_buf, prefix);
    for (int i = 0; i < SERIAL_LENGTH; ++i) {
        int type = rand() % 3;
        switch (type) {
        case 0: out_buf[prefix_len + i] = '0' + (rand() % 10); break;
        case 1: out_buf[prefix_len + i] = 'A' + (rand() % 26); break;
        case 2: out_buf[prefix_len + i] = 'a' + (rand() % 26); break;
        }
    }
    strcpy(out_buf + prefix_len + SERIAL_LENGTH, suffix);
    out_buf[prefix_len + SERIAL_LENGTH + suffix_len] = '\0';
    secure_clear(prefix, sizeof(prefix));
    secure_clear(suffix, sizeof(suffix));
}

bool write_serial_to_file(const char* xor_key, const char* serial) {
    char filename[MAX_FILE_NAME_LENGTH];
    xor_decrypt_hex(SERIAL_FILE, xor_key, filename, sizeof(filename));
    FILE* f = fopen(filename, "w");
    secure_clear(filename, sizeof(filename));
    if (!f) return false;
    fprintf(f, "%s\n", serial);
    fclose(f);
    return true;
}

// ------------------- Ложные проверки -------------------
bool fake_hash_check(const char* password, const char* xor_key) {
    if (strlen(password) > 5) return false;
    return true;
}

bool fake_format_check(const char* password) {
    int has_upper = 0, has_digit = 0, has_special = 0;
    for (int i = 0; password[i]; i++) {
        if (isupper(password[i])) has_upper++;
        if (isdigit(password[i])) has_digit++;
        if (ispunct(password[i])) has_special++;
    }
    if (has_upper < 2 || has_digit < 3 || strlen(password) < 12) {
        return false;
    }
    return true;
}

bool fake_file_check(const char* password, const char* xor_key) {
    char fake_filename[256];
    xor_decrypt_hex(FAKE_FILENAME, xor_key, fake_filename, sizeof(fake_filename));
    FILE* fake_file = fopen(fake_filename, "wb");
    if (fake_file) {
        char fake_data[] = "WRONG_PASSWORD_123";
        fwrite(fake_data, 1, strlen(fake_data), fake_file);
        fclose(fake_file);
    }
    fake_file = fopen(fake_filename, "rb");
    if (fake_file) {
        char buffer[256];
        size_t bytes_read = fread(buffer, 1, sizeof(buffer), fake_file);
        fclose(fake_file);
        if (bytes_read > 0) buffer[bytes_read] = '\0';
        if (strstr(buffer, "WRONG_") != NULL) {
            remove(fake_filename);
            return false;
        }
    }
    remove(fake_filename);
    return true;
}

bool fake_global_check(const char* password) {
    if (strcmp(password, fake_global_password) == 0) return true;
    int sum = 0;
    for (int i = 0; password[i]; i++) sum += password[i];
    return (sum % 7 == 0);
}
void deleteTour(struct Node** head, const char* line) {
    struct Node* current = *head;
    struct Node* prev = NULL;

    while (current != NULL && strcmp(current->data.departure, line) != 0) {
        prev = current;
        current = current->next;
    }

    if (current != NULL) {
        if (prev == NULL) {
            *head = current->next;
        }
        else {
            prev->next = current->next;
        }
        freeNode(current);
    }
    else {
        printf("Концерт с названием \"%s\" не найден.\n", line);
    }
}


// ------------------- Зона проверки пароля -------------------
int password_check_zone(const char* xor_key, char* file_password, size_t fp_size) {
    printf("DEBUG: XOR-ключ: %s\n", xor_key);
    printf("DEBUG: Введенный пароль: %s\n", file_password);
    static const unsigned char ZONE_START_MARKER[8] = {
       0x5A, 0x4F, 0x4E, 0x45, 0x5F, 0x53, 0x54, 0x41  // "ZONE_STA"
    };

    if (integrity_marker != 0xDEADBEEF) {
        return 1;
    }

    self_modifying_decrypt();
    layered_self_modifying_code();

    char preset_pass[256];
    xor_decrypt_hex(PRESET_PASSWORD, xor_key, preset_pass, sizeof(preset_pass));

    // ИСПОЛЬЗУЕМ ОБФУСЦИРОВАННУЮ ПРОВЕРКУ ЧЕРЕЗ ИСКЛЮЧЕНИЯ
    int res = obfuscated_password_check(file_password, preset_pass);

    secure_clear(preset_pass, sizeof(preset_pass));

     static const unsigned char ZONE_END_MARKER[8] = {
        0x5A, 0x4F, 0x4E, 0x45, 0x5F, 0x45, 0x4E, 0x44  // "ZONE_END"
    };
    return res;
}

#if defined(__GNUC__) || defined(__clang__)
__asm__(".globl __start_pw_zone\n__start_pw_zone: \n");
__asm__(".globl __end_pw_zone\n__end_pw_zone: \n");
#endif


// ------------------- Проверка целостности -------------------

void print(struct Node* head) {
    struct Node* current = head;
    if (current == NULL) {
        printf("База концертов пуста.\n");
        return;
    }
    while (current != NULL) {
        printf("Название: %s, Исполнитель: %s, Место проведения: %d, Продолжительность: %.2f минут, Наличие билетов: %s, Стоимость: %.2f руб., Время: %s, Дни недели: ",
            current->data.departure, current->data.destination, current->data.insurance, current->data.duration,
            current->data.hasTickets ? "Да" : "Нет", current->data.price, current->data.time);
        for (int i = 0; i < current->data.daysOfWeek.size; i++) {
            printf("%s", current->data.daysOfWeek.strings[i]);
            if (i < current->data.daysOfWeek.size - 1) {
                printf(", ");
            }
        }
        printf("\n");
        current = current->next;
    }
}

// ------------------- ПРОВЕРКА ЦЕЛОСТНОСТИ НА БАЗЕ MD5 -------------------



// ------------------- НАДЕЖНЫЕ ГРАНИЦЫ ДЛЯ ЛЮБОГО КОМПИЛЯТОРА -------------------
static void* get_zone_start(void) {
#if defined(__GNUC__) || defined(__clang__)
    extern char __start_pw_zone[];
    return (void*)__start_pw_zone;
#else
    return (void*)(uintptr_t)&password_check_zone;
#endif
}

static void* get_zone_end(void) {
#if defined(__GNUC__) || defined(__clang__)
    extern char __end_pw_zone[];
    return (void*)__end_pw_zone;
#else
    return (void*)((uintptr_t)&password_check_zone + 100); // эвристика
#endif
}

// ============================================================================

static bool verify_code_integrity(bool print_only) {
    unsigned char* start = (unsigned char*)get_zone_start();
    unsigned char* end = (unsigned char*)get_zone_end();
    size_t len = (size_t)(end - start);

    printf("DEBUG: Zone start = %p, end = %p, length = %zu bytes\n", start, end, len);

    if (!start || !end || end <= start || len > 1024) {
        fprintf(stderr, "ERROR: Invalid zone boundaries!\n");
        return false;
    }

    // Вычисляем MD5 хеш зоны
    MD5_CTX ctx;
    unsigned char digest[16];
    char hex_digest[33];

    md5_init(&ctx);
    md5_update(&ctx, start, len);
    md5_final(digest, &ctx);
    md5_to_hex(digest, hex_digest);

    if (print_only) {
        printf("\n=== INTEGRITY CHECK (DEBUG MODE) ===\n");
        printf("MD5_HASH: %s\n", hex_digest);
        printf("ZONE_SIZE: %zu bytes\n", len);
        printf("TO USE: #define EXPECTED_MD5 \"%s\"\n", hex_digest);
        printf("=====================================\n\n");
        return true;
    }

    // Читаем ожидаемый хеш из файла
    FILE* f = fopen("integrity.md5", "r");
    if (!f) {
        fprintf(stderr, "ERROR: Cannot open integrity.md5\n");
        fprintf(stderr, "Run: protector.exe --print-md5 > integrity.md5\n");
        return false;
    }

    char expected_hash[33] = { 0 };
    if (fgets(expected_hash, 33, f) == NULL) {
        fclose(f);
        fprintf(stderr, "ERROR: Cannot read from integrity.md5\n");
        return false;
    }
    fclose(f);

    // Убираем символы новой строки
    expected_hash[strcspn(expected_hash, "\r\n")] = '\0';

    printf("DEBUG: Expected hash from file: %s\n", expected_hash);
    printf("DEBUG: Actual hash: %s\n", hex_digest);

    // Сравниваем
    if (strcmp(hex_digest, expected_hash) != 0) {
        fprintf(stderr, "\n!!! INTEGRITY CHECK FAILED !!!\n");
        fprintf(stderr, "Expected: %s\n", expected_hash);
        fprintf(stderr, "Actual:   %s\n", hex_digest);
        return false;
    }

    printf(" Code integrity verified (MD5: %s)\n", hex_digest);
    return true;
}

struct Tour* searchBydeparture(struct Node* head, const char* departure) {
    struct Node* current = head;
    while (current != NULL) {
        if (strcmp(current->data.departure, departure) == 0) {
            return &current->data;
        }
        current = current->next;
    }
    return NULL;
}

void addDayOfWeek(struct Tour* Tour, const char* day) {
    Tour->daysOfWeek.size++;
    Tour->daysOfWeek.strings = (char**)realloc(Tour->daysOfWeek.strings, Tour->daysOfWeek.size * sizeof(char*));
    if (Tour->daysOfWeek.strings == NULL) {
        printf("Ошибка выделения памяти.\n");
        exit(1);
    }
    Tour->daysOfWeek.strings[Tour->daysOfWeek.size - 1] = _strdup(day);
}

void freeList(struct Node* head) {
    struct Node* current = head;
    while (current != NULL) {
        struct Node* temp = current;
        current = current->next;
        freeNode(temp);
    }
}
// -------------------- VM detection --------------------
#ifdef _WIN32
#include <iphlpapi.h>
#pragma comment(lib, "iphlpapi.lib")
#endif

#if !defined(_WIN32)
#include <dirent.h>
#include <unistd.h>
#include <fcntl.h>
#endif

#if defined(_WIN32) && defined(_MSC_VER)
static void my_cpuid(int regs[4], int leaf) {
    __cpuid(regs, leaf);
}
#elif defined(__GNUC__) || defined(__clang__)
static void my_cpuid(int regs[4], int leaf) {
    unsigned int a, b, c, d;
    __asm__ volatile ("cpuid" : "=a"(a), "=b"(b), "=c"(c), "=d"(d) : "a"(leaf));
    regs[0] = (int)a; regs[1] = (int)b; regs[2] = (int)c; regs[3] = (int)d;
}
#else
static void my_cpuid(int regs[4], int leaf) {
    regs[0] = regs[1] = regs[2] = regs[3] = 0;
}
#endif

bool check_cpuid_hypervisor(void) {
    int regs[4];
    my_cpuid(regs, 1);
    if ((regs[2] & (1u << 31)) == 0) return false;

    my_cpuid(regs, 0x40000000);
    char vendor[13];
    memcpy(vendor + 0, &regs[1], 4);
    memcpy(vendor + 4, &regs[2], 4);
    memcpy(vendor + 8, &regs[3], 4);
    vendor[12] = '\0';

    if (strstr(vendor, "VMware") || strstr(vendor, "VBox") ||
        strstr(vendor, "Xen") || strstr(vendor, "KVMKVMKVM") ||
        strstr(vendor, "Microsoft Hv") || strstr(vendor, "bhyve")) {
        return true;
    }
    return false;
}

static const unsigned char known_ouis[][3] = {
    {0x00,0x05,0x69}, {0x00,0x0C,0x29}, {0x00,0x50,0x56},
    {0x08,0x00,0x27}, {0x00,0x15,0x5D}, {0x00,0x1C,0x42}
};

bool check_mac_oui(void) {
#ifdef _WIN32
    PIP_ADAPTER_INFO pInfo = NULL;
    ULONG outLen = 0;
    if (GetAdaptersInfo(NULL, &outLen) != ERROR_BUFFER_OVERFLOW) return false;
    pInfo = (PIP_ADAPTER_INFO)malloc(outLen);
    if (!pInfo) return false;
    if (GetAdaptersInfo(pInfo, &outLen) != NO_ERROR) {
        free(pInfo); return false;
    }
    PIP_ADAPTER_INFO cur = pInfo;
    size_t num_ouis = sizeof(known_ouis) / sizeof(known_ouis[0]);
    while (cur) {
        if (cur->AddressLength >= 3) {
            for (size_t k = 0; k < num_ouis; ++k) {
                if ((unsigned char)cur->Address[0] == known_ouis[k][0] &&
                    (unsigned char)cur->Address[1] == known_ouis[k][1] &&
                    (unsigned char)cur->Address[2] == known_ouis[k][2]) {
                    free(pInfo); return true;
                }
            }
        }
        cur = cur->Next;
    }
    free(pInfo);
    return false;
#else
    DIR* d = opendir("/sys/class/net");
    if (!d) return false;
    struct dirent* ent;
    char path[512], buf[64];
    size_t num_ouis = sizeof(known_ouis) / sizeof(known_ouis[0]);
    while ((ent = readdir(d)) != NULL) {
        if (ent->d_name[0] == '.') continue;
        snprintf(path, sizeof(path), "/sys/class/net/%s/address", ent->d_name);
        int fd = open(path, O_RDONLY);
        if (fd >= 0) {
            ssize_t r = read(fd, buf, sizeof(buf) - 1);
            close(fd);
            if (r > 0) {
                buf[r] = '\0';
                unsigned int b0, b1, b2;
                if (sscanf(buf, "%02x:%02x:%02x", &b0, &b1, &b2) == 3) {
                    for (size_t k = 0; k < num_ouis; ++k) {
                        if ((unsigned int)known_ouis[k][0] == b0 &&
                            (unsigned int)known_ouis[k][1] == b1 &&
                            (unsigned int)known_ouis[k][2] == b2) {
                            closedir(d); return true;
                        }
                    }
                }
            }
        }
    }
    closedir(d);
    return false;
#endif
}

bool check_virtual_machine(void) {
    bool cpuid_vendor = check_cpuid_hypervisor();
    bool mac_match = check_mac_oui();
    printf("VM check detail: CPUID vendor=%d, MAC OUI=%d\n", cpuid_vendor, mac_match);

    if (cpuid_vendor) {
        int regs[4];
        my_cpuid(regs, 0x40000000);
        char vendor[13];
        memcpy(vendor + 0, &regs[1], 4);
        memcpy(vendor + 4, &regs[2], 4);
        memcpy(vendor + 8, &regs[3], 4);
        vendor[12] = '\0';
        printf("Hypervisor vendor: %s\n", vendor);
        if (strstr(vendor, "Microsoft Hv") || strstr(vendor, "Windows")) {
            printf("Microsoft hypervisor detected - allowing (WSL2/Docker/WHP)\n");
            
            return false;
        }
    }

    return (cpuid_vendor && mac_match);
}


// [Структуры и функции для работы с концертами]
















void readFromFile(struct Node** head) {
    FILE* file = fopen("Big_Data.txt", "r");
    if (file == NULL) {
        printf("Ошибка открытия файла Big_Data.txt.\n");
        return;
    }

    char buffer[1024];
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';

        char* token = strtok(buffer, "*");
        if (token == NULL) continue;
        char* departure = token;

        token = strtok(NULL, "*");
        if (token == NULL) continue;
        char* destination = token;

        token = strtok(NULL, "*");
        if (token == NULL) continue;
        int insurance = atoi(token);

        token = strtok(NULL, "*");
        if (token == NULL) continue;
        float duration = atof(token);

        token = strtok(NULL, "*");
        if (token == NULL) continue;
        bool hasTickets = (bool)atoi(token);

        token = strtok(NULL, "*");
        if (token == NULL) continue;
        float price = atof(token);

        token = strtok(NULL, "*");
        if (token == NULL) continue;
        char* time = token;

        struct Tour newTour = createTour(departure, destination, insurance, duration, hasTickets, price, time);
        insert(head, newTour);
    }

    fclose(file);
}




// ------------------- main -------------------
int main(int argc, char** argv) {
    // Сначала настраиваем кодировку консоли, потом локализацию
    SetConsoleOutputCP(1251);
    SetConsoleCP(1251);
    setlocale(LC_ALL, "Russian");

    srand((unsigned int)time(NULL));

    integrity_marker = 0xDEADBEEF;
    anti_debug_counter = 0;


#ifdef _WIN32
    if (check_IsDebuggerPresent_win32()) trigger_AntiDebugReaction_win32();
    if (check_CheckRemoteDebuggerPresent_win32()) trigger_AntiDebugReaction_win32();
    if (check_NtQueryProcessDebugPort()) trigger_AntiDebugReaction_win32();
    if (check_TimingAttack_win32()) trigger_AntiDebugReaction_win32();
#endif

    insert_anti_disasm_tricks();

    if (check_virtual_machine()) {
        printf("Обнаружена виртуальная машина. Выход.\n");
        return 1;
    }

    // Поддержка нового режима --print-md5
    bool print_md5_mode = false;
    for (int i = 1; i < argc; ++i) {
        if (strcmp(argv[i], "--print-md5") == 0) print_md5_mode = true;
    }

    char xor_key[256] = { 0 };
    if (!read_xor_key_from_file(xor_key, sizeof(xor_key))) {
        char enter_msg[256];
        decrypt_enter_message(xor_key, enter_msg, sizeof(enter_msg));
        printf("%s\n", enter_msg);
        secure_clear(enter_msg, sizeof(enter_msg));
        getchar();
        return 1;
    }

    // Режим вывода хеша для обновления EXPECTED_MD5
    if (print_md5_mode) {
        verify_code_integrity(true);
        secure_clear(xor_key, sizeof(xor_key));
        return 0;
    }

    // ОСНОВНАЯ ПРОВЕРКА ЦЕЛОСТНОСТИ (теперь MD5)
    if (!verify_code_integrity(false)) {
        secure_clear(xor_key, sizeof(xor_key));
        return 1;
    }

    char file_password[256];
    if (!read_password_from_file(xor_key, file_password, sizeof(file_password))) {
        char msg[256];
        xor_decrypt_hex(MSG_NO_FILE, xor_key, msg, sizeof(msg));
        printf("%s\n", msg);
        secure_clear(msg, sizeof(msg));
        char enter_msg[256];
        decrypt_enter_message(xor_key, enter_msg, sizeof(enter_msg));
        printf("%s\n", enter_msg);
        secure_clear(enter_msg, sizeof(enter_msg));
        secure_clear(xor_key, sizeof(xor_key));
        getchar();
        return 1;
    }
    
    printf("Performing security checks...\n");
    anti_debug_counter++;

    // Используем пароль пользователя для проверки
    int check_res = password_check_zone(xor_key, file_password, sizeof(file_password));

    if (integrity_marker != 0xDEADBEEF) {
        printf("Security violation detected!\n");
        secure_clear(file_password, sizeof(file_password));
        secure_clear(xor_key, sizeof(xor_key));
        return 1;
    }

    if (check_res != 0) {
        char wrong_msg[256];
        xor_decrypt_hex(MSG_UNCORRECT_PASSWORD, xor_key, wrong_msg, sizeof(wrong_msg));
        printf("%s\n", wrong_msg);
        secure_clear(wrong_msg, sizeof(wrong_msg));
        secure_clear(file_password, sizeof(file_password));
        secure_clear(xor_key, sizeof(xor_key));
        printf("Нажмите Enter для выхода...\n");
        getchar();
        return 1;
    }

    char success_msg[256];
    xor_decrypt_hex(MSG_CORRECT_PASSWORD, xor_key, success_msg, sizeof(success_msg));
    printf("========================================\n");
    printf("         %s\n", success_msg);
    printf("========================================\n\n");

    // === ГЕНЕРАЦИЯ И ЗАПИСЬ СЕРИАЛА ===
    char serial[256];
    generate_serial(xor_key, serial, sizeof(serial));
    if (write_serial_to_file(xor_key, serial)) {
        printf("\n Серийный номер успешно записан в файл: serial.txt\n");
        printf("Серийный номер: %s\n", serial);
    }
    else {
        printf("\n Не удалось записать серийный номер в файл.\n");
    }


    // Очистка
    secure_clear(file_password, sizeof(file_password));
    secure_clear(xor_key, sizeof(xor_key));
    secure_clear(success_msg, sizeof(success_msg));
    secure_clear(serial, sizeof(serial));

    // --- Основное меню программы ---
    printf("\n=== МЕНЮ УПРАВЛЕНИЯ ТУРАМИ ===\n");
    struct Node* head = NULL;
    int choice;
    char departure[MAX_STRING_LENGTH], destination[MAX_STRING_LENGTH], timeStr[MAX_STRING_LENGTH], day[MAX_STRING_LENGTH];
    int insurance;
    float duration, price;
    bool hasTickets;

    while (1) {
        printf("\nВыберите действие:\n");
        printf("1. Добавить тур\n");
        printf("2. Удалить тур\n");
        printf("3. Найти тур по пункту отправления\n");
        printf("4. Вывести все туры\n");
        printf("5. Прочитать информацию о турах из файла (Big_Data.txt)\n");
        printf("6. Выйти\n");
        printf("Введите номер действия: ");

        if (scanf("%d", &choice) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            printf("Неверный ввод. Попробуйте снова.\n");
            continue;
        }

        switch (choice) {
        case 1: {
            printf("Введите город отправления: ");
            getchar();
            fgets(departure, MAX_STRING_LENGTH, stdin);
            departure[strcspn(departure, "\n")] = '\0';
            printf("Введите пункт назначения: ");
            fgets(destination, MAX_STRING_LENGTH, stdin);
            destination[strcspn(destination, "\n")] = '\0';
            printf("Введите вид страховки (1-3): ");
            scanf("%d", &insurance);
            printf("Введите продолжительность (в часах): ");
            scanf("%f", &duration);
            printf("Есть ли билеты? (0 - Нет, 1 - Да): ");
            int t;
            scanf("%d", &t);
            hasTickets = (t != 0);
            printf("Введите стоимость: ");
            scanf("%f", &price);
            printf("Введите время вылета/отправления: ");
            getchar();
            fgets(timeStr, MAX_STRING_LENGTH, stdin);
            timeStr[strcspn(timeStr, "\n")] = '\0';

            struct Tour newTour = createTour(departure, destination, insurance, duration, hasTickets, price, timeStr);
            insert(&head, newTour);
            printf("Тур добавлен успешно.\n");
            break;
        }
        case 2: {
            printf("Введите город отправления для удаления: ");
            getchar();
            fgets(departure, MAX_STRING_LENGTH, stdin);
            departure[strcspn(departure, "\n")] = '\0';
            deleteTour(&head, departure);
            break;
        }
        case 3: {
            printf("Введите город отправления для поиска: ");
            getchar();
            fgets(departure, MAX_STRING_LENGTH, stdin);
            departure[strcspn(departure, "\n")] = '\0';
            struct Tour* foundTour = searchBydeparture(head, departure);
            if (foundTour != NULL) {
                printf("Найден тур: Отправление: %s, Назначение: %s, Страховка: %d, Продолжительность: %.2f часов, Наличие билетов: %s, Стоимость: %.2f руб., Время: %s\n",
                    foundTour->departure, foundTour->destination, foundTour->insurance, foundTour->duration,
                    foundTour->hasTickets ? "Да" : "Нет", foundTour->price, foundTour->time);
            }
            else {
                printf("Тур с отправлением из %s не найден\n", departure);
            }
            break;
        }
        case 4: {
            print(head);
            break;
        }
        case 5: {
            readFromFile(&head);
            printf("Данные загружены из файла.\n");
            break;
        }
        case 6: {
            freeList(head);
            printf("Выход из программы. Нажмите Enter...\n");
            getchar();
            getchar();
            return 0;
        }
        default: {
            printf("Неверный ввод. Попробуйте снова.\n");
            break;
        }
        }
    }

    return 0;
}
