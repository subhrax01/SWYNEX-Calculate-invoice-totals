# SWYNEX Calculate Invoice Totals (Inventory Billing CLI)

## Overview
A C command-line tool that reads typed inventory inputs (`item_id`, `name`, `quantity`, `unit_price`, `stock`) from CSV and calculates invoice totals strictly in **integer cents** to avoid floating-point rounding errors.

> **Note:** All input datasets (`practice-data.csv` / `mock-input.json`) are synthetic practice data provided by SWYNEX Technologies.

## Tools & Setup
- **Language:** C (C99/C11)
- **Compiler / IDE:** GCC / Dev-C++ on Windows
- **Build & Run:**
  ```bash
  gcc main.c -o billing_cli
  ./billing_cli practice-data.csv
