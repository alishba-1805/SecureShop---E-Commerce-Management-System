# 🛒 SecureShop — Secure E-Commerce Management System

[![Language](https://img.shields.io/badge/Language-C%2B%2B%2017%2F20-blue.svg?style=for-the-badge&logo=c%2B%2B)](https://en.cppreference.com/)
[![License](https://img.shields.io/badge/License-MIT-green.svg?style=for-the-badge)](LICENSE)
[![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-orange.svg?style=for-the-badge)](https://github.com/alishba-1805/SecureShop---E-Commerce-Management-System)
[![Security Focus](https://img.shields.io/badge/Security-High-red.svg?style=for-the-badge)](https://github.com/alishba-1805/SecureShop---E-Commerce-Management-System)

> **SecureShop** is an advanced console-based E-Commerce simulation designed for educational demonstration of modular C++ software architecture and lightweight security patterns. Built strictly using **Programming Fundamentals (PF)** concepts, it implements high-fidelity business operations without depending on Object-Oriented Programming (OOP) or dynamic Standard Template Library (STL) container classes.

---

## 🗺️ Architectural Topology

The system uses a highly structured multi-module architecture governed by static buffers, file-based persistence, and dynamic arrays. Shared utility mechanisms unify string parsing, logging, and security functions.

```mermaid
flowchart TD
    Main[main.cpp: App Control Loop]
    Utils[main.cpp: Shared Security & IO Utilities]
    Admin[admin.cpp: Admin Portal]
    Employee[employe.cpp: Employee Module]
    Customer[customer.cpp: Customer Portal]
    
    File_Products[(product.txt)]
    File_Users[(records.txt / credentials.txt)]
    File_Logs[(ActivityLogs.txt)]
    
    Main --> Admin
    Main --> Employee
    Main --> Customer
    Main -.-> Utils
    
    Admin --> File_Products
    Admin --> File_Users
    Admin --> File_Logs
    
    Employee --> File_Products
    Employee --> File_Logs
    
    Customer --> File_Products
    Customer --> File_Logs
```

---

## 🌟 Modernized & Secured Features

### 🛡️ 1. Security Architecture (PF-Compliant)
*   **Caesar Cipher Obfuscation:** Critical passwords are mathematically shifted during disk operations to prevent plain-text disclosure.
*   **2FA OTP Simulation:** All administrative and employee log-ins require a unique, high-entropy 6-digit One-Time Password generated in `otp.txt` dynamically.
*   **Security Lockout & Alerts:** Multiple consecutive failed logins trigger dynamic warnings and record structured exceptions in `ActivityLogs.txt`.
*   **Secure Character Masking:** User credential inputs dynamically mask passwords into asterisks (`*`) in real-time, matching modern CLI interfaces.

### 💼 2. Role-Based Portals

#### 🔑 Admin Portal
*   **Advanced User Lifecycle Management:** Securely create, read, update, activate, and delete system credentials for admins, employees, and customers.
*   **Promotion & Marketing System:** Inject percent-off or fixed-discount promo codes tied to specific products or globally valid for overall catalog checkout.
*   **Activity Logs Audit:** Read, analyze, and monitor live structured audit logs detailing user activity timestamps.

#### 👷 Employee Portal
*   **Inventory Restocking & Price Updates:** Control active catalogs, set replenishment guidelines, and update stock counts.
*   **Low Stock Automation Alerts:** Real-time stock monitor marks products with quantities below threshold values.
*   **Customer Support Ticketing:** Access, verify, resolve, and update ticketing queues submitted by customer requests.
*   **Structured Sales Reports:** Compile real-time sales transactions, generate corporate performance summaries, and track individual contributions.

#### 🛒 Customer Portal
*   **Multi-Criteria Search & Filter:** Navigate catalogs by IDs, literal name matches, category constraints, pricing limits, or stock statuses.
*   **Dynamic Cart & Checkouts:** Add multiple quantities of products, view items, delete selections, update quantities, apply automatic tiered discount systems, and generate local structured checkout receipts.
*   **Wishlists & Ticket Support:** Manage favorite items on custom, persistent wishlists and submit support requests directly to the employee portal.

---

## 🛠️ Project File Structure

```bash
pf project/
│
├── main.h               # Global declarations, includes, and shared declarations
├── main.cpp             # Central entry point, main menu router, and shared utility library
│
├── admin.h              # Admin module definitions
├── admin.cpp            # Admin credential, user, promo, and audit operations
│
├── employe.h            # Employee module definitions
├── employe.cpp          # Employee sales tracking, ticketing, and catalog restocking
│
├── customer.h           # Customer module definitions
├── customer.cpp         # Customer wishlist, cart, ticket request, and checkout procedures
│
├── credentials.txt      # Admin access controls
├── records.txt          # Registered user accounts
├── product.txt          # Catalog of active products
├── support.txt          # Customer help tickets
└── notification.txt     # Broadcast announcements
```

---

## 🚀 Build and Run Instructions

### Prerequisites
*   A C++ compiler supporting C++17 or C++20 (e.g., `g++` 10+, `clang++`, or Microsoft Visual C++ compiler).
*   Git CLI tool.

### Compilation
To compile all modules into a single optimized executable, run:

```bash
# Using g++
g++ main.cpp admin.cpp customer.cpp employe.cpp -o secureshop.exe

# Or compile using clang++
clang++ main.cpp admin.cpp customer.cpp employe.cpp -o secureshop.exe
```

### Execution
Run the compiled executable:

```bash
# Windows
.\secureshop.exe

# Unix/macOS
./secureshop
```

---

## 📑 System Upgrades & Modernization Summary

This refactoring completely modernized the legacy codebase:
1.  **Resolved Over 17 Critical Bugs:** Corrected fall-through switch behaviors, type mismatches (char vs int), out-of-bounds array dimensions, file lockouts, and inverted `strcmp` evaluations.
2.  **Redundancy Eliminated:** Moved duplicate search, catalog rendering, and table formatting functions to a clean shared utility layer inside `main.cpp`.
3.  **High-Grade Input Validation:** Upgraded numeric capture pipelines to prevent standard console buffer lockups or input type crash scenarios.
4.  **C++20 Compliance:** Sanitized stream operations to comply with strict C++20 rules for dynamically allocated character streams.

---

## 🤝 Authors & Credits
Developed and modernized by **Alishba Inam** as a core academic project for Programming Fundamentals. 

*   **GitHub Profile:** [@alishba-1805](https://github.com/alishba-1805)
*   **Repository Link:** [SecureShop E-Commerce Management System](https://github.com/alishba-1805/SecureShop---E-Commerce-Management-System)
