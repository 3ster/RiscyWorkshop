# Exercise 1: VM Obfuscation Basics

Change the working directory:

```sh
cd exercise_1
```

In this exercise we are going to explore the concept of VM obfuscation.

1. Build `minivm.cpp`:
   ```sh
   clang-20 -O3 -fno-slp-vectorize -std=c++17 minivm.cpp -o minivm
   ```
2. Run the VM (`./minivm 1 2 3 4`) and do the following exercises:
   - Extract the active VM bytecode (look at the source code).

   - How many registers does the VM have?
        256
   - Make a list of all the operations and what they do.
        handler_label,
            -  skip 9 bytes
            - (inserts placeholder containing label index to jump to)
        handler_ret,
            -
        handler_add,
            - pop references to dst, op1, op2, add op1 + op2 and save to dst
        handler_movimm,
            - pop reference to dst, fetches 64 bit int to load into dst
        handler_cmp,
            - pop references to dst, op1, op2, compare op1 + op2, save to dst
        handler_jcc,
            - pop reference to next register from bytecode, pop destination label from bytecode, set pc to label
        handler_xor,
            pop dst, op1, op2, store op1 ^ op2 to dst
        handler_or,
            pop dst, op1, op2, store op1 | op2 to dst
        handler_mul,
            pop dst, op1, op2, store op1 * op2 to dst

   - What does the active VM bytecode do? Write it as C pseudocode.
   ```c
   #include <stdio.h>
    int main(int argc, char** argv) {
        int r0, r1, r2, r3, r4, r5, r6;
        r4 = r0 | r1;
        r5 = r2 ^ r3;
        r6 = r4 + r5;
        return r6;
    }
    ```
3. For this exercise you will write your own bytecode. Look at the commented-out example code to figure out how to do it.
   - Implement a function that adds the first two arguments together: `return a + b`
   ```c
   constexpr uint8_t bytecode1[] = {
    ADD(REG(10), REG(0), REG(1)),
    RET(REG(10))
};```
   - Implement a function that multiplies the first two arguments together: `return a * b`
   ```c
   constexpr uint8_t bytecode1[] = {
    MUL(REG(10), REG(0), REG(1)),
    RET(REG(10))
};```
   - Implement a function that implements: `return a - b`
```c
constexpr uint8_t bytecode1[] = {
    MOVIMM(REG(10), 0xffffffffffffffff),
    MUL(REG(11), REG(10), REG(1)),
    ADD(REG(12), REG(11), REG(0)),
    RET(REG(12))
};
```
   - Implement a function that implements: `return a == 42 ? 1337 : 0`
   ```c
   constexpr uint8_t bytecode1[] = {
    MOVIMM(REG(255), 42),
    MOVIMM(REG(254), 1337),
    CMP(REG(253), REG(0), REG(255)),
    JCC(REG(253), 0),
    XOR(REG(254), REG(254), REG(254)),
    LABEL_PLACEHOLDER(0),
    RET(REG(254)),
};```


If you finish early, here are a few bonus exercises (not required):

1. Extend `minivm.cpp` so it becomes possible to implement `fib(n)` (iterative).
2. Implement the `fib(n)` function to verify your new opcodes.
3. Analyze the `minivm` binary in you favorite disassembler/decompiler. Would it be difficult to write a disassembler for the VM bytecode if the opcodes were switched around?
4. Which C++ attribute is responsible for the `jmp reg` opcode at the end of the handler?