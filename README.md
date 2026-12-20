# Postfix Expression to Assembly Code Generator

A simple compiler back-end project developed in **C** that converts postfix (Reverse Polish Notation) arithmetic expressions into assembly-style instructions using stack-based processing and automatic register allocation.

## 📌 Project Overview

The **Postfix Expression to Assembly Code Generator** demonstrates how a compiler translates arithmetic expressions into low-level assembly instructions.

The program takes a space-separated postfix expression as input, processes it using a stack, and generates corresponding assembly-style instructions such as `MOV`, `ADD`, `SUB`, `MUL`, and `DIV`.

It also manages CPU registers automatically by allocating registers when needed and reusing them when intermediate results are no longer required.

## ✨ Features

- **Postfix Expression Processing:** Reads and tokenizes space-separated postfix expressions.
- **Stack-Based Evaluation:** Uses a dedicated stack to track registers containing intermediate values.
- **Automatic Register Allocation:** Assigns available registers dynamically.
- **Register Reusability:** Frees and reuses registers when they are no longer needed.
- **Assembly Code Generation:** Generates assembly-style instructions for basic arithmetic operations.
- **Peak Register Tracking:** Displays the maximum number of registers used simultaneously.
- **Error Handling:** Detects empty expressions, stack underflow, register overflow, and invalid postfix expressions.

## ⚙️ Supported Operations

| Postfix Operator | Assembly Instruction |
|---|---|
| `+` | ADD |
| `-` | SUB |
| `*` | MUL |
| `/` | DIV |

## 🛠️ Technologies Used

- **Programming Language:** C
- **Compiler:** GCC
- **Concepts:** Stack, Register Allocation, Tokenization, Arithmetic Operations, Compiler Code Generation

## 📂 Project Structure

```text
Postfix-Expression-to-Assembly/
│
├── postfix_to_assembly.c
├── Postfix_to_assembly_report.pdf
└── README.md
```

## 🚀 How to Run

### 1. Clone the Repository

```bash
git clone https://github.com/your-username/Postfix-Expression-to-Assembly.git
```

### 2. Navigate to the Project Directory

```bash
cd Postfix-Expression-to-Assembly
```

### 3. Compile the C Program

```bash
gcc postfix_to_assembly.c -o postfix_to_assembly
```

### 4. Run the Program

**On Windows:**
```bash
postfix_to_assembly.exe
```

**On Linux/macOS:**
```bash
./postfix_to_assembly
```

## 💻 Sample Input and Output

### Example 1

**Input:**
```text
a b + c *
```

**Generated Assembly Code:**
```asm
MOV   R0, a
MOV   R1, b
ADD   R0, R0, R1
MOV   R1, c
MUL   R0, R0, R1
```

**Final Result:**
```text
Final result is in register R0
Peak registers used: 2
```

### Example 2

**Input:**
```text
x y * z a + -
```

**Generated Assembly Code:**
```asm
MOV   R0, x
MOV   R1, y
MUL   R0, R0, R1
MOV   R1, z
MOV   R2, a
ADD   R1, R1, R2
SUB   R0, R0, R1
```

**Final Result:**
```text
Final result is in register R0
Peak registers used: 3
```

## 🔄 How It Works

1. **Input:** The user enters a postfix expression containing operands and arithmetic operators.
2. **Tokenization:** The expression is divided into individual tokens.
3. **Operand Processing:** When an operand is found, the program allocates a free register, generates a `MOV` instruction, and pushes the register onto the stack.
4. **Operator Processing:** When an operator is encountered, two registers are popped from the stack.
5. **Instruction Generation:** The corresponding arithmetic instruction is generated using the two operand registers.
6. **Register Management:** The right operand register is freed, while the left register stores the intermediate result.
7. **Final Result:** The program displays the register containing the final result and the peak number of registers used.

## 🎯 Learning Objectives

This project demonstrates practical applications of fundamental computer architecture and compiler design concepts:

- Understanding postfix expressions and Reverse Polish Notation.
- Implementing stack-based expression processing.
- Understanding intermediate code generation.
- Learning basic assembly instruction formats.
- Understanding register allocation and register reuse.
- Exploring how compilers translate expressions into low-level instructions.

---

⭐ If you find this project useful for learning compiler code generation and register allocation, feel free to explore the source code!
