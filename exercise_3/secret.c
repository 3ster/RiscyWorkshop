#include <stdint.h>

static __attribute((noinline)) uint64_t resolve_import(const uint64_t module, const char* func)
{
    register uint64_t a0 asm("a0") = module;
    register uint64_t a1 asm("a1") = (uint64_t)func;
    register uint64_t a7 asm("a7") = 10105;
    asm volatile("scall" : "+r"(a0) : "r"(a1), "r"(a7) : "memory");
    return a0;
}

static __attribute((noinline)) uint64_t host_call(const uint64_t func_addr, const uint64_t** args)
{
    register uint64_t a0 asm("a0") = func_addr;
    register uint64_t a1 asm("a1") = (uint64_t)args;
    register uint64_t a7 asm("a7") = 20000;
    asm volatile("scall" : "+r"(a0) : "r"(a1), "r"(a7) : "memory");
    return a0;
}
static __attribute((noinline)) void print_string(const char* str)
{
    register uint64_t a0 asm("a0") = (uint64_t)str;
    register uint64_t a1 asm("a1") = 0; // unused
    register uint64_t a7 asm("a7") = 10101;
    asm volatile("scall" : "+r"(a0) : "r"(a1), "r"(a7) : "memory");
    // asm volatile("ebreak"); // TODO: replace with proper implementation
}

static __attribute((noinline)) uint64_t exit(int exit_code)
{
    register uint64_t a0 asm("a0") = exit_code;
    register uint64_t a1 asm("a1") = 0; // unused
    register uint64_t a7 asm("a7") = 10000;
    asm volatile("scall" : "+r"(a0) : "r"(a1), "r"(a7) : "memory");
    return a0;
}

__attribute((noinline)) uint64_t memset(uint64_t dst, uint64_t c, uint64_t size)
{
    register uint64_t a0 asm("a0") = dst;
    register uint64_t a1 asm("a1") = c;
    register uint64_t a2 asm("a2") = size;
    register uint64_t a7 asm("a7") = 10007;
    asm volatile("scall" : "+r"(a0) : "r"(a1), "r"(a2), "r"(a7) : "memory");
    return a0;
}

void _start() __attribute__((section(".text.start")));

void _start()
{
    print_string("Hello from RISC-V!");
    uint64_t puts  = resolve_import(0, "puts");
    uint64_t fopen = resolve_import(0, "fopen");
    uint64_t close = resolve_import(0, "fclose");
    uint64_t fread = resolve_import(0, "fread");

    uint64_t* args[13] = {};
    args[0]            = "secret.txt";
    args[1]            = "r";
    print_string("a");
    uint64_t fp          = host_call(fopen, args);
    char*    buffer[128] = {0};
    uint64_t buf_len     = 127;
    args[0]              = buffer;
    args[1]              = (uint64_t*)buf_len;
    args[2]              = (uint64_t*)fp;
    print_string("b");
    host_call(fread, args);
    args[0] = buffer;
    args[1] = 0;
    args[2] = 0;
    print_string("c");
    host_call(puts, args);
    exit(0);
    asm volatile("ebreak");
}
