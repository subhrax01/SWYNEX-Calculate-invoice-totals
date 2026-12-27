# SWYNEX | Invoice Totals Calculator

A command-line inventory billing program written in **C** for **SWYNEX Internship — Task 1**. It reads product records from a CSV file, checks stock availability, calculates line totals, and reports invoice summaries.

<p align="center">
  <strong>Built with C • CSV File Processing • Inventory Validation • Integer Arithmetic</strong>
</p>

## Overview

The program processes inventory records containing an item ID, product name, quantity, unit price, and available stock. It calculates monetary values using **integer cents** rather than floating-point numbers, helping avoid common floating-point rounding issues.

## Features

- Reads inventory records from a CSV file.
- Calculates each line total using quantity × unit price.
- Checks whether requested quantity exceeds available stock.
- Flags negative quantity, price, or stock values.
- Separates successful rows from rows that need attention.
- Displays the grand total for all processed rows and the total for valid, in-stock rows.
- Accepts a CSV filename through command-line arguments.

## Tech Stack

| Component | Details |
| --- | --- |
| Language | C |
| Standard | C99-compatible |
| Input | CSV |
| Compiler | GCC |
| Environment | Windows / Linux terminal |

## Project Structure

```text
SWYNEX-Calculate-invoice-totals/
├── main.c                 # Program source code
├── practice-data.csv      # Sample inventory input
├── main.exe               # Precompiled Windows executable
├── README.md              # Project documentation
└── .gitignore             # Ignore rules for local build files
```

## Input Format

The CSV file must contain these columns in this order:

```csv
item_id,name,quantity,unit_price,stock
ITEM-0001,Sample B,6,105,24
ITEM-0002,Sample C,6,122,3
```

**Important:** `unit_price` is entered in cents. For example, `105` represents **$1.05**. Keep the five fields in the specified order. The current simple CSV parser expects fields not to contain commas.

## Build and Run

### Windows (GCC)

Open Command Prompt or the VS Code terminal in the project folder:

```bash
gcc main.c -o billing_cli.exe
billing_cli.exe practice-data.csv
```

### Linux / macOS

```bash
gcc main.c -o billing_cli
./billing_cli practice-data.csv
```

If no filename is supplied, the program uses `practice-data.csv` by default:

```bash
billing_cli
```

## How the Calculation Works

For each row:

```text
Line Total (cents) = Quantity × Unit Price (cents)
```

A row is marked:

- **OK** — values are non-negative and requested quantity does not exceed stock.
- **INSUFFICIENT_STOCK** — requested quantity is greater than available stock.
- **INVALID_NEGATIVE** — quantity, unit price, or stock is negative.

The final report shows the total for all rows with valid non-negative numeric values, including insufficient-stock rows, and a separate total for rows marked **OK**.

## Screenshot

A project execution screenshot is included in the repository:

![Program execution screenshot](./Screenshot%202026-12-27%20234346.png)

## Notes and Current Limitations

- The sample CSV contains synthetic practice data.
- The current parser uses comma-separated fields and does not support quoted CSV values containing commas.
- Numeric fields are currently converted with `atoi`; strict malformed-number validation is not yet implemented.
- The program is a command-line tool and does not have a graphical interface.

## Internship Context

**Organization:** SWYNEX Technologies  
**Task:** Task 1 — Calculate Invoice Totals  
**Implementation:** C programming, CSV processing, stock validation, and integer-cent arithmetic.

---

**Author:** [Subhranil Paul](https://github.com/subhrax01)  
**Repository:** [SWYNEX-Calculate-invoice-totals](https://github.com/subhrax01/SWYNEX-Calculate-invoice-totals)
