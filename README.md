# 🚗 Ride Management System
A console-based Ride Management System built in **C++** using a **Singly Linked List** data structure data.

---

## 📌 About the Project
This project simulates a basic ride management system where an **Admin** can manage rider and vehicle records. All data is stored and managed using a custom **Linked List** implementation — no arrays or built-in containers used.

---

## ✨ Features

- 🔐 **Role-Based Access** — Admin login with password protection
- ➕ **Add Ride** — Store complete rider and vehicle details
- 📋 **Display All Rides** — View all registered rides
- 🔍 **Search Ride** — Find a ride using Ride ID
- ❌ **Delete Ride** — Remove a ride with confirmation prompt
- 🔁 **Duplicate ID Check** — Prevents adding rides with the same ID
- 🎨 **Colored Console UI** — Clean and readable terminal interface
- 🖥️ **Screen Clearing** — Screen clears on every menu transition

---

## 🗂️ Data Stored Per Ride

| Category       | Fields                              |
|----------------|--------------------------------------|
| Ride Info      | Ride ID, Rider Area                  |
| Rider Details  | Name, Phone Number, CNIC             |
| Vehicle Details| Type, Model, Plate Number, Color     |

---

## 🔐 Admin Credentials

| Field    | Value      |
|----------|------------|
| Password | `admin123` |

---

## 🛠️ How to Compile & Run

Make sure you have `g++` installed (MinGW on Windows or GCC on Linux/Mac).

```bash
g++ ride.cpp -o ride
./ride
```

---

## 🧱 Data Structure Used

- **Singly Linked List** — Each ride is a node (`Ride*`) connected via a `next` pointer
- Operations: Insert at tail, Traverse, Search by ID, Delete by ID
- Memory is dynamically allocated (`new`) and freed (`delete`)

---

## 📁 Project Structure

```
ride-management/
│
├── ride.cpp       # Main source code
└── README.md      # Project documentation
```

---

## 🖥️ Tech Stack

- Language: **C++ (Standard C++11)**
- Libraries: `iostream`, `string`, `iomanip`, `windows.h` (Windows only)
- No external libraries or frameworks

---
