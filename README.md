## HW 26-1 - A Multi-Threaded RISC-V-Based SoC Simulator

Please provide the commands and all necessary resources for us to reproduce your results. 
```shell
$ BUILD_DIR="build/debug" && \
    cmake -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE=Debug && \
    cmake --build "${BUILD_DIR}" -j $(nproc) --target hw1
$ ./build/debug/bin/hw1 --asm_file_path ./hw1/asm/target_file
```

### HW 26-1-1 Build and Run
Provide screenshots showing that you have pased the following tests and the simulated clock cycles for the following test cases.
- `riscv/asm/load_store_simple.txt`

![](https://course.playlab.tw/md/uploads/022768a6-fc08-4d7d-b756-1c423b673100.png)

- `riscv/asm/full_test.txt`

![](https://course.playlab.tw/md/uploads/cd85e2d8-5cbe-457f-b36a-d49a5da8dd7e.png)

- `riscv/asm/branch_simple.txt`

![](https://course.playlab.tw/md/uploads/4f791145-8923-4daa-bfdc-578b02df3c19.png)

### HW 26-1-2 - Simulation Performance Analysis
Compare the simulation time against the simulator you have done in HW25 and provide your insights and comments.

在 HW25 (single thread) 中以 Burst Mode 1 執行 HW25-3 中的 assembly code 共花費 19522 ticks，平均費時約為 `0.9275621` 秒
在 HW26 (multi-thread) 中以 Burst Mode 1 執行 HW25-3 中的 assembly code 共花費 19522 ticks，平均費時約為 `0.9058204` 秒

在 HW25 (single thread) 中以 Burst Mode 2 執行 HW25-3 中的 assembly code 共花費 14914 ticks，平均費時約為 `0.7550017` 秒
在 HW26 (multi-thread) 中以 Burst Mode 2 執行 HW25-3 中的 assembly code 共花費 14914 ticks，平均費時約為 `0.7732592` 秒

在 HW26-1 中我只有將 HW25 中的部分程式碼修改讓 simulator 能套用在 multi-thread framework (分成 CPU, DMA, AXI4Bus, DataMemory 四個 thread)，並沒有修改各 module 的邏輯與執行方式。由結果來看，multi-thread simulation 的效率取決於 workload 大小，在 cycle 數較少時，multi-thread simulation framework 的額外開銷超過了 multi-thread 帶來的效益，反而變慢；但隨著 cycle 數增多，multi-thread simulation 的優勢會開始超越這些額外開銷，使得 HW26 比 HW25 快。

## HW 26-2 - SIMD instruction modeling 

- Gitlab link - https://course.playlab.tw/git/JTR3267/lab26/-/tree/hw2

### HW 26-2-1 Add Customized Instruction Support in the Emulator

Please provide the commands and all necessary resources for us to reproduce your results. 
```shell
$ BUILD_DIR="build/debug" && \
    cmake -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE=Debug && \
    cmake --build "${BUILD_DIR}" -j $(nproc) --target hw2
$ ./build/debug/bin/hw2 --asm_file_path ./hw2/asm/target_file
```

- Please write your own test bench and verify your own design

```asm
[TODO] paste your test bench here
# sADDI8I8S.vv
main:
addi x28, x0, 17
slli x28, x28, 8
addi x28, x28, 18
slli x28, x28, 8
addi x28, x28, 19
slli x28, x28, 8
addi x28, x28, 25

addi x29, x0, 22
slli x29, x29, 8
addi x29, x29, 23
slli x29, x29, 8
addi x29, x29, 24
slli x29, x29, 8
addi x29, x29, 25

sADDI8I8S.vv x30, x29, x28
hcf
```

[TODO] Run your simulation and take the screenshot of the results. Paste it here.

![](https://course.playlab.tw/md/uploads/0e1cfe96-4fb8-4f39-9d56-2e7e741f04ae.png)

- Please write your own test bench and verify your own design

```asm
[TODO] paste your test bench here
# sADDI16I16S.vv
main:
addi x28, x0, 17
slli x28, x28, 8
addi x28, x28, 18
slli x28, x28, 8
addi x28, x28, 19
slli x28, x28, 8
addi x28, x28, 25

addi x29, x0, 22
slli x29, x29, 8
addi x29, x29, 23
slli x29, x29, 8
addi x29, x29, 24
slli x29, x29, 8
addi x29, x29, 25

sADDI16I16S.vv x30, x29, x28
hcf
```

[TODO] Run your simulation and take the screenshot of the results. Paste it here.

![](https://course.playlab.tw/md/uploads/94732cb6-4ac3-4c95-a96b-a647dfaa0cba.png)

- Please write your own test bench and verify your own design

```asm
[TODO] paste your test bench here
# sSUBI8I8S.vv
main:
addi x28, x0, 17
slli x28, x28, 8
addi x28, x28, 18
slli x28, x28, 8
addi x28, x28, 19
slli x28, x28, 8
addi x28, x28, 25

addi x29, x0, 22
slli x29, x29, 8
addi x29, x29, 23
slli x29, x29, 8
addi x29, x29, 24
slli x29, x29, 8
addi x29, x29, 25

sSUBI8I8S.vv x30, x29, x28
hcf
```

[TODO] Run your simulation and take the screenshot of the results. Paste it here.

![](https://course.playlab.tw/md/uploads/ae998245-c57e-48e2-a970-bbe66cbb5339.png)

- Please write your own test bench and verify your own design

```asm
[TODO] paste your test bench here
# sSUBI16I16S.vv
main:
addi x28, x0, 17
slli x28, x28, 8
addi x28, x28, 18
slli x28, x28, 8
addi x28, x28, 19
slli x28, x28, 8
addi x28, x28, 25

addi x29, x0, 22
slli x29, x29, 8
addi x29, x29, 23
slli x29, x29, 8
addi x29, x29, 24
slli x29, x29, 8
addi x29, x29, 25

sSUBI16I16S.vv x30, x29, x28
hcf
```

[TODO] Run your simulation and take the screenshot of the results. Paste it here.

![](https://course.playlab.tw/md/uploads/2fd0d0a7-3c6f-4fa4-bfca-c3180b001173.png)

- Please write your own test bench and verify your own design

```asm
[TODO] paste your test bench here
# sPMULI8I16S.vv.L
main:
addi x28, x0, 17
slli x28, x28, 8
addi x28, x28, 18
slli x28, x28, 8
addi x28, x28, 19
slli x28, x28, 8
addi x28, x28, 25

addi x29, x0, 22
slli x29, x29, 8
addi x29, x29, 23
slli x29, x29, 8
addi x29, x29, 24
slli x29, x29, 8
addi x29, x29, 25

sPMULI8I16S.vv.L x30, x29, x28
hcf
```

[TODO] Run your simulation and take the screenshot of the results. Paste it here.

![](https://course.playlab.tw/md/uploads/662beafd-47fe-49c9-a454-e28c41634fa6.png)

- Please write your own test bench and verify your own design

```asm
[TODO] paste your test bench here
# sPMULI8I16S.vv.H
main:
addi x28, x0, 17
slli x28, x28, 8
addi x28, x28, 18
slli x28, x28, 8
addi x28, x28, 19
slli x28, x28, 8
addi x28, x28, 25

addi x29, x0, 22
slli x29, x29, 8
addi x29, x29, 23
slli x29, x29, 8
addi x29, x29, 24
slli x29, x29, 8
addi x29, x29, 25

sPMULI8I16S.vv.H x30, x29, x28
hcf
```

[TODO] Run your simulation and take the screenshot of the results. Paste it here.

![](https://course.playlab.tw/md/uploads/41edd4d2-a0b2-4af2-889a-73b8cbf5a644.png)

- Please write your own test bench and verify your own design

```asm
[TODO] paste your test bench here
# sAMULI8I8S.vv.NQ
main:
addi x28, x0, 17
slli x28, x28, 8
addi x28, x28, 18
slli x28, x28, 8
addi x28, x28, 19
slli x28, x28, 8
addi x28, x28, 25

addi x29, x0, 22
slli x29, x29, 8
addi x29, x29, 23
slli x29, x29, 8
addi x29, x29, 24
slli x29, x29, 8
addi x29, x29, 25

sAMULI8I8S.vv.NQ x30, x29, x28
hcf
```

[TODO] Run your simulation and take the screenshot of the results. Paste it here.

![](https://course.playlab.tw/md/uploads/035e4561-cea0-4bfd-9074-c83a2a9825f4.png)

### HW 26-2-2 Create a CFU Playground Simulator 

Please provide the commands and all necessary resources for us to reproduce your results.
```shell
$ BUILD_DIR="build/debug" && \
    cmake -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE=Debug && \
    cmake --build "${BUILD_DIR}" -j $(nproc) --target hw2
$ ./build/debug/bin/hw2 --asm_file_path ./hw2/asm/matrix_mul.txt
```

#### HW27-2-2-1 Prepare a 32x32x32 matrix multiplication test program without SIMD instructions

```asm
[TODO] paste your test program here
.text
_start:
    li   x1, 32
    li   x2, 0x2000
    li   x3, 0x2400

reset_counter_a:
    li   x4, 0x0

initialize_loop_a:
    beq  x4, x1, reset_counter_a
    sb   x4, 0(x2)
    addi x2, x2, 1
    addi x4, x4, 1
    blt  x2, x3, initialize_loop_a

    li   x2, 0x3000
    li   x3, 0x3400

reset_counter_b:
    li   x4, 0x0

initialize_loop_b:
    beq  x4, x1, reset_counter_b
    sb   x4, 0(x2)
    addi x2, x2, 1
    addi x4, x4, 1
    blt  x2, x3, initialize_loop_b

    li x2, 0x2000
    li x3, 0x3000
    li x4, 0x4000

    # i
    li x5, 0
loop_i:
    beq x5, x1, done

    # j
    li x6, 0
loop_j:
    beq x6, x1, next_i

    # k
    li x7, 0
    # tmp result
    li x8, 0

loop_k:
    beq x7, x1, store_c

    # A[i][k]
    slli x9, x5, 5
    add x9, x9, x7
    add x9, x9, x2
    lbu x10, 0(x9)

    # B[k][j]
    slli x9, x7, 5
    add x9, x9, x6
    add x9, x9, x3
    lbu x11, 0(x9)

    mul x12, x10, x11
    add x8, x8, x12

    addi x7, x7, 1
    j loop_k

store_c:
    # C[i][j]
    slli x9, x5, 6
    slli x10, x6, 1
    add x9, x9, x10
    add x9, x9, x4
    sh x8, 0(x9)

    addi x6, x6, 1
    j loop_j

next_i:
    addi x5, x5, 1
    j loop_i

done:
    hcf
```

#### HW27-2-2-2 Run Simulation and Get Results
 Please run the test program on your simulator and paste the simulation results here. 
 
 ![](https://course.playlab.tw/md/uploads/3cfdc7ed-865d-47f7-b2bf-fc939b509ab4.png)

 [memory dump](https://course.playlab.tw/git/JTR3267/lab26/-/blob/hw2/memdump.txt)
 


### HW 26-2-3 Prepare a 32x32x32 matrix multiplication with SIMD instructions

Please provide the commands and all necessary resources for us to reproduce your results. 
```shell
$ BUILD_DIR="build/debug" && \
    cmake -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE=Debug && \
    cmake --build "${BUILD_DIR}" -j $(nproc) --target hw2
$ ./build/debug/bin/hw2 --asm_file_path ./hw2/asm/matrix_mul_simd.txt
```

```asm
[TODO] paste your test program here
.text
_start:
    li   x1, 32
    li   x2, 0x2000
    li   x3, 0x2400

reset_counter_a:
    li   x4, 0x0

initialize_loop_a:
    beq  x4, x1, reset_counter_a
    sb   x4, 0(x2)
    addi x2, x2, 1
    addi x4, x4, 1
    blt  x2, x3, initialize_loop_a

    li   x2, 0x3000
    li   x3, 0x3400

reset_counter_b:
    li   x4, 0x0

initialize_loop_b:
    beq  x4, x1, reset_counter_b
    sb   x4, 0(x2)
    addi x2, x2, 1
    addi x4, x4, 1
    blt  x2, x3, initialize_loop_b

    li x2, 0x2000
    li x3, 0x3000
    li x4, 0x4000

    # i
    li x5, 0
loop_i:
    beq x5, x1, done

    # j
    li x6, 0
loop_j:
    beq x6, x1, next_i

    # k
    li x7, 0
    # tmp result
    li x8, 0

loop_k:
    beq x7, x1, store_c

    # A[i][k]
    slli x9, x5, 5
    add x9, x9, x7
    add x9, x9, x2
    lw x10, 0(x9)

    # B[k][j]
    slli x9, x7, 5
    add x9, x9, x6
    add x9, x9, x3
    lb x11, 96(x9)
    slli x11, x11, 8
    lb x12, 64(x9)
    or x11, x11, x12
    slli x11, x11, 8
    lb x12, 32(x9)
    or x11, x11, x12
    slli x11, x11, 8
    lb x12, 0(x9)
    or x11, x11, x12

    spmuli8i16s.vv.l x12, x10, x11
    spmuli8i16s.vv.h x13, x10, x11
    saddi16i16s.vv x9, x12, x13
    slli x10, x9, 16
    srli x10, x10, 16
    add x8, x8, x10
    srli x9, x9, 16
    add x8, x8, x9

    addi x7, x7, 4
    j loop_k

store_c:
    # C[i][j]
    slli x9, x5, 6
    slli x10, x6, 1
    add x9, x9, x10
    add x9, x9, x4
    sh x8, 0(x9)

    addi x6, x6, 1
    j loop_j

next_i:
    addi x5, x5, 1
    j loop_i

done:
    hcf
```
 Please run the test program on your simulator and paste the simulation results here. 
 
 ![](https://course.playlab.tw/md/uploads/e4013749-ed72-40ec-9542-dfca4785c817.png)
 
 [memory dump](https://course.playlab.tw/git/JTR3267/lab26/-/blob/hw2/memdump.txt)

### HW 26-2-4 Performance Evaluation and Analysis

Please provide the commands and all necessary resources for us to reproduce your results. 
```shell
$ BUILD_DIR="build/debug" && \
    cmake -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE=Debug && \
    cmake --build "${BUILD_DIR}" -j $(nproc) --target hw2
$ ./build/debug/bin/hw2 --asm_file_path ./hw2/asm/target_file
```

Please analyze the impact of SIMD instructions on the performance

假設 memory read latency = 5 cycles，在 32 * 32 * 32 的矩陣乘法中，使用 SIMD instruction 的 asm 在 loop 最內圈的迴圈 loop_k 8 次時 (使用 SIMD instruction 中的 sPMULI8I16S.vv.L, sPMULI8I16S.vv.H 等 instruction，因此單次迴圈中處理 4 組 data) 共需要 71 * 8 + 1 = 569 個 cycles，而沒有使用 SIMD instruction 的 asm 在 loop 最內圈的迴圈 loop_k 32 次時 (單次迴圈處理 1 組 data) 共需要 29 * 32 + 1 = 929 個 cycles，因此在 cycle count 上會相差 (929 - 569) * 32 * 32 = 368640 個 cycles，與模擬結果 1039763 - 671123 = 368640 相同。
