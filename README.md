# 🏦 Simple Banking System (C++)

A console-based Banking Management System written in **C++** using procedural programming and file handling to store data persistently.

---

## ✨ Features

### 🔐 Authentication & User Management (New Update)
* **Login System:** Secure user authentication required to access the banking system.
* **Manage Users Menu:** Full CRUD operations (List, Add, Delete, Update, Find) for system users.
* **Bitwise Permissions:** Granular access control using bitwise operators (`&`, `|`) to grant or restrict user access to specific menus and operations.

### 🏦 Main Menu (Client Management)
* **Show Client List:** Display all registered clients and their account details in a formatted table.
* **Add New Client:** Register new clients with unique account number validation.
* **Delete Client:** Remove existing client records safely with confirmation prompts.
* **Update Client Info:** Modify client details (Pin code, Name, Phone, Balance).
* **Find Client:** Search for any client quickly using their Account Number.

### 💳 Transactions Menu
A dedicated transactions module to handle financial operations seamlessly:
* **Deposit:** Add funds to a specific client's account and update the balance immediately in `Clients.txt`.
* **Withdraw:** Deduct funds from a client's account with balance validation to prevent overdrafts.
* **Total Balances:** View a summary table of all client balances along with the total bank balance.

---

## 🛠️ Technologies & Concepts Used
* **Language:** C++
* **Data Storage:** Text File Handling (`fstream` with custom `#//#` record delimiters) for `Clients.txt` and `Users.txt`.
* **Data Structures:** `struct`, `vector`, `enum`
* **Access Control:** Bitwise operations (`&`, `|`) for managing user permissions.
* **Architecture:** Modular functional programming

---

## 🚀 How to Run
1. Clone the repository:
   ```bash
   git clone https://github.com
   ```
2. Open the `.sln` or `.cpp` file in Visual Studio (or any C++ IDE).
3. Ensure `Clients.txt` and `Users.txt` are in the working directory.
4. Build and run the project.

### 🔑 Default Login Credentials
* **Username:** `Admin`
* **Password:** `1234`
