# EaseSportRentals 🏐🏹🚴‍♂️

A **C language console application** for managing sport rentals.  
This system supports both **customers** and **staff**, including court/non-court sports, equipment rental, membership discounts, and staff statistics.

---

## 📌 Features

### 👤 Customer
- Enter personal details (name, IC number, phone, age).
- Choose **Court Sports** (Volleyball, Badminton, Netball) or **Non-Court Sports** (Swimming, Archery, Cycling).
- Different pricing for **Weekdays** and **Weekends**.
- Optional **equipment rental** (racket, shuttlecock, goggles, bow, etc.).
- Membership discount (20%).
- Full rental **cost breakdown** with summary.

### 👨‍💼 Staff
- Staff login (ID: `S101`, Password: `staff101`).
- View statistics of all rentals:
  - Highest total rental cost
  - Lowest total rental cost
  - Average rental cost

### ⚙️ Other
- Full **input validation** (prevents crashes from invalid input).
- Supports up to **100 rentals per session**.

---

## 🖥️ Installation & Usage

### 1. Clone the Repository
```bash
git clone https://github.com/<your-username>/EaseSportRentals.git
cd EaseSportRentals
