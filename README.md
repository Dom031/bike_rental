# 🚲 Bike Rental Tracker – C++ Console Application

This project was developed for the **Software Techniques (6COM2014)** module and implements a rental management system for a small bike shop. It supports daily rental tracking for both push bikes and electric bikes, automatic resets for each day, and revenue calculation.

---

## 🧾 Features

- Tracks rentals and returns of bikes throughout the day
- Differentiates between **electric bikes** and **push bikes**
- Automatically recharges electric bikes and resets availability daily
- Generates rental and revenue reports via console output
- Uses `.txt` files for input and output
- Structured with `.h` and `.cpp` files to follow **best practices in separation of concerns**
- Includes unit tests using **Catch2**
- Project documentation generated using **Doxygen**

---

## 🛠️ Requirements

- **Language**: C++
- **Test Framework**: [Catch2](https://github.com/catchorg/Catch2)
- **Documentation**: [Doxygen](https://www.doxygen.nl/index.html)
- **Build Tool**: Any C++ compiler supporting C++11+

---

## 📁 Project Structure

```bash
bike-rental/
├── include/           # Header files for classes and utilities
├── src/               # Implementation (.cpp) files
├── test/              # Unit tests using Catch2
├── input/             # Sample rental input data
├── output/            # Generated daily reports
├── docs/              # Doxygen output
└── main.cpp           # Program entry point

---
