# Retail Shop Inventory and Billing System

**C Programming Mini Project – Project 8**

## Description
A menu-driven C application for managing retail shop products, stock, customer billing, payment details, and sales records.

## Features
- Add products with an ID, name, price, quantity, and barcode/QR reference
- Display all products
- Search products by ID
- Update stock quantities
- Generate customer bills
- Apply a 5% discount when the subtotal is at least Rs. 1,000
- Accept cash, card, or UPI payment details
- Display a low-stock warning when quantity is below 5
- Save product data and sales records in files

## Requirements
- Dev-C++ or another C compiler
- A C compiler that supports standard C library functions

## How to compile and run
### Dev-C++
1. Open `main.c` in Dev-C++.
2. Select **Execute → Compile & Run** or press **F11**.
3. Follow the menu displayed in the console.

### GCC
```bash
gcc main.c -o retail_shop
./retail_shop
```

On Windows:
```bash
gcc main.c -o retail_shop.exe
retail_shop.exe
```

## Data files
The program creates these files in its working directory:
- `products.dat` – saved product inventory
- `sales.dat` – saved invoice numbers and sale totals

Keep these files if you want to retain the program's saved data.

## Notes
- The discount is 5% for a bill subtotal of Rs. 1,000 or more.
- The tax rate is initialized to 0% in this version.
- The invoice counter restarts when the program is restarted; sales entries remain in `sales.dat`.
- This is an academic mini-project prototype. Payment details are collected for demonstration only; no real card or UPI transaction is processed.
