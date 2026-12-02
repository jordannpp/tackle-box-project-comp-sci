# Fishing Tackle Box Tracker

**Name:** Jordan Figueroa Pompa  
**Course:** COP 2006 - Programming I  
**Group members:** Jordan Figueroa Pompa (individual project)

## About

A C++ console program that helps keep track of fishing tackle, estimate restocking costs, and plan what to pack for a fishing trip.

## Features

- Add, view, search, edit, and remove tackle.
- Update quantities when tackle is purchased, used, or lost.
- Set a restock target and estimate the cost of missing items.
- Compare the restock estimate with a budget.
- Keep a packing list and show a summary of the tackle box.
- Check incorrect numeric input and reject duplicate item names.

## How to run on Windows

A C++ compiler with the `g++` command must be installed and available in your terminal.

Open a terminal in the folder containing `TackleBox.cpp`. Compile with:

```powershell
g++ TackleBox.cpp -o TackleBox.exe
```

If compiling finishes without an error, run:

```powershell
.\TackleBox.exe
```

Enter a menu number and press Enter. Choose `0` from the main menu to exit.

## Notes

- The program holds up to 30 item entries.
- Prices are entered per piece, or per spool for fishing line.
- Restock estimates use the entered prices and do not include tax.
- Packing marks items for a trip without subtracting them from stock.
- Data is kept only while the program is open. Closing it clears the entries.
