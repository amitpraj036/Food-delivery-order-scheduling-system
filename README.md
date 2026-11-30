🍔 Food Delivery Order Scheduling System

A terminal-based Food Delivery Order Scheduling System developed in C language using Data Structures and Algorithms (DSA). This project is designed to manage food orders, schedule orders according to priority, and assign delivery agents efficiently.

📌 Project Overview

The Food Delivery Order Scheduling System is a menu-driven console application that simulates how food orders are managed in a delivery service.

The system stores customer orders, prioritizes urgent orders, and manages delivery agents using different data structures.

The main objective of this project is to understand and implement fundamental DSA concepts in a real-world application.

🎯 Objectives

- Manage multiple food orders efficiently.
- Store order details dynamically.
- Schedule orders according to priority.
- Manage delivery agents efficiently.
- Implement Data Structures in a practical application.
- Develop problem-solving and programming skills using C.

🛠️ Technologies Used

- Programming Language: C
- Interface: Terminal / Command Line
- Compiler: GCC
- Data Structures: Linked List, Priority Queue, Circular Queue

📚 Data Structures Used

1. Linked List

Used to store and manage food order records dynamically.

Each order contains information such as:

- Order ID
- Customer Name
- Food Item
- Quantity
- Priority
- Order Status

2. Priority Queue

Used to schedule food orders based on their priority.

Orders with higher priority are processed before normal orders.

Priority levels:

- Normal
- High
- Express

3. Circular Queue

Used to manage delivery agents in a circular order.

It allows available delivery agents to be assigned repeatedly and helps maintain a balanced assignment system.

✨ Features

- Add new food orders
- Display all orders
- Search for an order
- Schedule orders according to priority
- Assign delivery agents
- Update order delivery status
- Manage available delivery agents
- Cancel orders
- Simple terminal-based menu

⚙️ How It Works

1. The user places a new food order.
2. Order details are stored in a Linked List.
3. Orders are scheduled according to their priority.
4. The highest-priority pending order is selected.
5. An available delivery agent is assigned using a Circular Queue.
6. The order status is updated.
7. After delivery, the agent becomes available for another order.

💻 Installation & Execution

Step 1: Clone the Repository

git clone https://github.com/YOUR-USERNAME/Food-delivery-order-scheduling-system.git

Step 2: Navigate to the Project Directory

cd Food-delivery-order-scheduling-system

Step 3: Compile the Program

gcc main.c -o food_delivery

Step 4: Run the Program

Linux / Termux / macOS:

./food_delivery

Windows:

food_delivery.exe

📷 Sample Terminal Menu

========================================
    FOOD DELIVERY ORDER SCHEDULING
========================================

1. Place New Order
2. Display All Orders
3. Display Priority Queue
4. Assign Delivery Agent
5. Complete Delivery
6. Search Order
7. Cancel Order
8. Display Delivery Agents
9. Exit

Enter your choice:

🎓 Academic Project

This project is developed as part of the Data Structures and Algorithms (DSA) academic assignment to demonstrate the practical implementation of Linked List, Priority Queue, and Circular Queue using the C programming language.

🚀 Future Improvements

- Save order information using file handling.
- Improve input validation and error handling.
- Add delivery time estimation.
- Implement more efficient priority scheduling.
- Add order history and reporting.

👨‍💻 Author

Amit Prajapat

Computer Science Engineering Student

Project: Food Delivery Order Scheduling System

---

⭐ If you find this project useful, feel free to explore the code and learn how Data Structures are used in real-world applications.
