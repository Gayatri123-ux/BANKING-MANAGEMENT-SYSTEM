# Banking Management System using C

## 1. Project Description

The Banking Management System is a menu-driven application developed using C programming. It helps manage bank accounts and transactions.

## 2. Features

- Create New Account
- Update Account Details
- Delete Account
- View Account Details
- Deposit Money
- Withdraw Money
- View All Accounts
- Transaction History
- Save and Load Account Data

## 3. Project Structure

| File Name | Description |
|---|---|
| `bank.c` | Main C program |
| `customersDetails.dat` | Stores account and transaction data |

## 4. Data Structure

The project uses structures and arrays to store account details and transaction information.

- Maximum 100 bank accounts.
- Maximum 100 transactions per account.

## 5. Concepts Used

- C Programming
- Structures
- Arrays
- Functions
- Loops
- Switch Case
- File Handling

## 6. Compilation and Execution

Compile the program:

```bash
gcc bank.c -o bank
```

Run the program:

```bash
./bank
```

## 7. File Handling

The project uses binary file handling to save and load account information using:

- `fwrite()`
- `fread()`
- `fopen()`
- `fclose()`

Data is stored in `customersDetails.dat`.

## 8. Expected Output

```text
===== BANKING MANAGEMENT SYSTEM =====

1. Create Account
2. Update Account
3. Delete Account
4. View Account
5. Deposit Money
6. Withdraw Money
7. View All Accounts
8. Transaction History
9. Exit

Enter Your Choice:
```

## 9. Author

**Gayatri Patil**

## 10. Purpose

This project is developed for learning C programming concepts and file handling.
