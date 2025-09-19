# Statistics Calculator (C, OCaml, Python)

This project implements a basic statistics calculator that computes **mean**, **median**, and **mode** for a list of integers.  
It demonstrates three programming paradigms:

- **C**: Procedural programming  
- **OCaml**: Functional programming  
- **Python**: Object-oriented programming  

---

## Folder Structure
```
.
├── C/
│   ├── stats.c          # C implementation (procedural)
│   └── stats            # compiled binary (after build)
├── Ocaml/
│   └── stats.ml         # OCaml implementation (functional)
├── Python/
│   └── stats.py         # Python implementation (OOP)

````

---

## How to Run

### 1. C (Procedural)
Compile and run:

```bash
cd C
cc -std=c11 -O2 -Wall -Wextra -o stats stats.c
./stats 1 2 2 3 5 5 5 8
```

**Expected output:**

```
count: 8
mean : 3.875000
median: 3.500000
mode(s) [1]: 5
```

---

### 2. OCaml (Functional)

Make sure you have [OCaml + OPAM](https://ocaml.org/docs/install) installed. Then:

```bash
cd Ocaml
ocaml stats.ml -- 1 2 2 3 5 5 5 8
```

**Expected output:**

```
Mean: 3.88
Median: 3.50
Mode: 5
```

---

### 3. Python (Object-Oriented)

Run directly with Python 3:

```bash
cd Python
python3 stats.py 1 2 2 3 5 5 5 8
```

**Expected output:**

```
count: 8
mean : 3.875000
median: 3.500000
mode(s) [1]: 5
```

---

## Features

* Calculates **mean**, **median**, and **mode(s)** for any list of integers.
* Shows differences in programming paradigms:

  * **C**: manual memory management, arrays, and sorting.
  * **OCaml**: immutable lists and recursion.
  * **Python**: classes and encapsulation.

---

## References

* Kernighan, B. W., & Ritchie, D. M. (1988). *The C programming language*. Prentice Hall.
* Chailloux, E., Manoury, P., & Pagano, B. (2000). *Developing applications with Objective Caml*.
* Van Rossum, G., & Drake, F. L. (2009). *Python 3 Reference Manual*. CreateSpace.
