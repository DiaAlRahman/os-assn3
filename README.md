# Project Number/Title

* Authors:
Preethi Jeny - A1886777
Dia Al Rahman - A1882857

* Group name: The Punctual Group

## Overview

Implement mergesort via parallelisation. There's a cutoff level until which threads are to be split after which single threads are to be used. The main.py files runs the mergesort.c file for levels 0-8 for 100,000,000 elements. The python file then produces the mergesort_results.csv which details the time taken for the different levels.

## Manifest

* main.py - runs the test_mergesort.c file for levels 0-8 for 100,000,000 elements and produces mergesort_results.csv
* test_mergesort.c - imports mergesort.c and runs it for a given level and number of elements
* mergesort.c - contains the implementation of mergesort via parallelisation
* mergesort_results.csv - contains the results of running main.py

* Makefile - to compile mergesort.c
* basic_mergesort.c - contains the implementation of mergesort without parallelisation
* .d and .o files - generated during compilation, can be ignored or deleted
* README.md - this file

## Building the project

Simply type into the terminal:

```bash
python3 main.py
```

## Features and usage

To run the mergesort program, type into the terminal:

```bash
make clean
make run
./test_mergesort <level> <num_elements>
```

Where level is the level of parallelisation (0-8) and num_elements is the number of elements to be sorted.

## Testing

The Makefile contains commands clean: to clean the directory, and all: to compile all the necessary files. 'make all' fails if there are any compilation errors, and shows any warnings.
The current iteration of test-mergesort.c provided by the instructor outputs in the terminal whether the sorting was successful or not. The program is simple enough that it was sufficient to verify the correctness of the implementation only via the output provided by test-mergesort.c.

## Known Bugs

No known bugs.

## Reflection and Self Assessment

Sorting was failing initially due to incorrect implementation of the merge function. This was fixed by re-implementing the merge function. The core issue was that the merge function was not copying the correct elements nor was it storing the correct elements in the temporary array. This was fixed by ensuring that the correct indices were being used to copy elements from the original array to the temporary array and vice versa.
Later on, this is not an explicit bug but a performance issue. The performance stopping at 4s, but the minimal required time is 2s. So a filter was placed before thread creation and joining steps, at the same place as the filter for the cutoff level.

## Sources Used

basic_mergesort.c and main.py are AI generated as they are essentially boiler plate repeatable code.
[Unix Threads in C - Code Vault](https://www.youtube.com/watch?v=d9s_d28yJq0&list=PLfqABt5AS4FmuQf70psXrsMLEDQXNkLq2)
This external link is a playlist from Code Vault that presents how threads work in C. It was crucial information to succeed in this project.
