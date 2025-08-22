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

📊 Example Output
******* WELCOME TO EASESPORTRENTALS !!!! *******

Choose User Type:
1) Customer
2) Staff
Enter choice: 1

Enter your name         : Ali
Enter your IC number    : 010203040506
Enter your phone number : 0123456789
Enter your age          : 18
...
Grand Total : RM45.00
******************** THANK YOU **********************

---
🔄 Program Flow

flowchart TD
    A[Start] --> B{Choose User Type}
    B -->|Customer| C[Enter Details]
    C --> D[Choose Court/Non-Court Sport]
    D --> E[Choose Weekday/Weekend]
    E --> F[Enter Hours]
    F --> G{Want Equipment?}
    G -->|Yes| H[Choose Equipment]
    G -->|No| I[Skip]
    H --> I
    I --> J{Membership?}
    J --> K[Calculate Total Cost]
    K --> L[Display Summary]
    L --> M[End]
    B -->|Staff| N[Staff Login]
    N --> O[Calculate Statistics]
    O --> M
    
---

## 🖥️ Installation & Usage

### 1. Clone the Repository
```bash
git clone https://github.com/<your-username>/EaseSportRentals.git
cd EaseSportRentals
