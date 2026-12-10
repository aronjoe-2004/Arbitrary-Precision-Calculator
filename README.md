# Arbitrary Precision Calculator (APC) in C

## 📌 Overview

The **Arbitrary Precision Calculator (APC)** is a command-line application developed using C programming to perform arithmetic operations on very large numbers beyond the limits of standard C data types.

The project implements addition, subtraction, multiplication, and division using doubly linked lists, where each node stores a single digit of the number. Dynamic memory allocation is used to handle numbers of varying lengths, enabling high-precision arithmetic operations.

## ✨ Features

- **Addition** – Perform addition on large numbers.
- **Subtraction** – Handle subtraction with borrow operations and sign management.
- **Multiplication** – Multiply large numbers using digit-by-digit multiplication.
- **Division** – Perform division on large numbers.
- **Arbitrary Precision** – Handle numbers beyond standard integer data type limits.
- **Sign Handling** – Support positive and negative operands.
- **Dynamic Memory Allocation** – Allocate memory based on the number of digits.
- **Input Validation** – Validate command-line arguments and arithmetic operators.

## 🛠️ Technologies and Concepts Used

- C Programming
- Data Structures
- Doubly Linked Lists
- Dynamic Memory Allocation
- Pointers
- String Manipulation
- Algorithm Design
- Memory Management
- GCC Compiler

## 📂 Project Structure

```text
APC/
│
├── main.c
├── apc.h
├── list.c
├── addition.c
├── subtraction.c
├── multiplication.c
├── division.c
├── validation.c
└── README.md
```

*Note: Adjust the file structure according to your actual source files.*

## ⚙️ Installation and Execution

### 1. Clone the repository

```bash
git clone <your-repository-url>
```

### 2. Navigate to the project directory

```bash
cd APC
```

### 3. Compile the source files

```bash
gcc *.c -o apc
```

### 4. Run the application

The application accepts two operands and an arithmetic operator through command-line arguments.

**Syntax:**

```bash
./apc operand1 operator operand2
```

**Examples:**

Addition:
```bash
./apc 12345678901234567890 + 98765432109876543210
```

Subtraction:
```bash
./apc 98765432109876543210 - 12345678901234567890
```

Multiplication:
```bash
./apc 12345678901234567890 '*' 987654321
```

Division:
```bash
./apc 98765432109876543210 / 1234567890
```

## 📚 Key Learnings

- Learned to use doubly linked lists for efficient storage and manipulation of large numerical data.
- Gained a strong understanding of implementing arithmetic operations on numbers larger than standard data type limits.
- Faced challenges in implementing arbitrary-precision arithmetic algorithms, particularly managing carry, borrow, sign handling, and magnitude comparison for large numbers.

## 👨‍💻 Author

**Aron Joe**

GitHub: [@aronjoe-2004](https://github.com/aronjoe-2004)
