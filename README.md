# Restaurant Simulator

## Overview

This project implements an event-driven simulation of a restaurant. The restaurant consists of various stations
in which items are processed for a given amount of time, including a prep station, three (mutually exclusive) cooking 
stations (grill, fry, and cold), and a beverage station. Items in the simulation can be food items (which pass through 
prep and cooking stations) or beverage items (which only pass through the beverage station). A menu (which should 
include all items to be used in the simulation) and a list of events (which should specify the usage of the menu items 
in the simulation) are provided in files. The final output includes an event log for the simulation and summary of the 
total earnings, wait time, and losses for the simulation.

This simulation was completed as an end-of-term project for COMP 2400: Programming Paradigms at the University of Manitoba.

---

## File Input

All input for the simulation comes from two files: one for the menu, and one for events. By default, these are read
from `menu.txt` and `events-A1.txt` respectively, but the file directory can be changed in `main.cpp`, in which both
file names are stored as constants.

The contents of `menu.txt` can take two forms: one for food items, and one for beverage items.

For food items, the correct line format is:
```angular2html
name,price,prepTime,grillTime,fryTime,coldTime
```

where exactly one of `grillTime`, `fryTime`, and `coldTime` should be non-zero.

For beverage items, the correct line format is:
```angular2html
name,price,beverageTime
```

\
The lines in the event files must be formatted as follows:
```angular2html
arrivalTime,expiryTime,itemName
```
where `itemName` corresponds to an item in the menu.

---

## Technical Details

This project was written in C++ and tested on Windows 11 Home.

The paradigms used include:

- Imperative programming
- Procedural programming
- Object-oriented programming
- Event-driven programming

---

## Running

The compiler used for this project is clang++ 20.\
To run the program, navigate to the project directory from the command line and type:
```angular2html
clang++ -g -Wpedantic -std=c++20 main.cpp -o main.exe
./main.exe
```

---

## Completed Features

All features were implemented in the solution:

- File input
- Drawing events from the arrival queue and putting them through the appropriate stations
- Combining events into complete orders that get placed in the serve queue
- Order expiry
- An extra variable: beverage service

---

## Experiment

The experiment performed on the simulation involved varying the number of items per order (3 levels: 2, 4, 6) and the
amount of time units between orders (3 levels: 1, 5, 9). This allowed for real-world scenarios to be modelled. For
example, the combination of 2 items/order and 9 time units between orders evaluates the restaurant's performance during
slower periods with lighter orders, while the combination of 6 items/order and 1 time unit between orders evaluates
the restaurant's performance at peak times with larger orders. The results of the experiment will thus allow the
restaurant to determine the ideal number of items in a deal/combo, as well as whether it has sufficient capital to
manage different workloads at peak times.

Each of the 9 parameter combinations was evaluated over 5 trials. The corresponding test files are provided within
the project. The letter in each test file name's suffix indicates the combination being tested, while the number
indicates the trial for that specific combination. The combinations corresponding to each letter are as follows:

- A: 2 items/order, 1 time unit between orders
- B: 4 items/order, 1 time unit between orders
- C: 6 items/order, 1 time unit between orders
- D: 2 items/order, 5 time units between orders
- E: 4 items/order, 5 time units between orders
- F: 6 items/order, 5 time units between orders
- G: 2 items/order, 9 time units between orders
- H: 4 items/order, 9 time units between orders
- I: 6 items/order, 9 time units between orders

For example, the file `events-B3.txt` corresponds the third trial for 4 items/order and 1 time unit between orders.

---

## Author

Michel Préjet \
prejetm@myumanitoba.ca \
Last updated December 2nd, 2025

---

