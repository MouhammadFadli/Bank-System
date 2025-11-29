# Bank Management System - C++

A simple *C++ Bank Management System* that allows managing clients, user accounts, and financial transactions.  
The system provides a text-based interface and supports full permission control for each user.

---

## 📌 Features
- Add new client  
- Update existing client  
- Delete client  
- Search for client  
- View client list  
- Deposit & withdraw money  
- Display total balances  
- User login system  
- Manage users (add, delete, update, search)  
- Permission-based access control  

---

## 🧩 Project Structure

project-folder/ │── main.cpp │── Clients.txt │── Users.txt └── README.md

---

## 🚀 How to Run
1. Open the project using any C++ compiler such as:
   - CodeBlocks  
   - Visual Studio  
   - Dev-C++  
   - Or use the terminal with g++

2. Compile the program:

g++ main.cpp -o BankSystem

3. Run the program:

./BankSystem

4. The program will start with:
- A login screen  
- Main menu  
- User/Client management based on permissions  

---

## 🔐 Permissions
Each user can be assigned custom permissions:

| Permission Name      | Value |
|----------------------|--------|
| Full Access          | -1     |
| List Clients         | 1      |
| Add Client           | 2      |
| Delete Client        | 4      |
| Update Client        | 8      |
| Find Client          | 16     |
| Transactions         | 32     |
| Manage Users         | 64     |

---

## 🧱 Technologies Used
- *C++*
- Standard libraries: <iostream>, <vector>, <fstream>, <iomanip>
- Text-based data storage (TXT files)

---

## 🎯 Project Goals
This project was created for educational purposes, including:
- Learning file handling in C++
- CRUD operations for real data
- Implementing user roles and permissions
- Building interactive console applications
- Simulating a simple banking system

---

## 👨‍💻 Developer
Created by:  
*[Your Name Here]*

Feel free to replace this with your real name or GitHub username.

---

## 🤝 Contribution
You can contribute by:
- Improving the code  
- Enhancing UI/UX  
- Fixing bugs  
- Adding new features  

Fork the project and open a Pull Request.

---

## 📌 Notes
- The program requires Clients.txt and Users.txt to function.  
- These files must be in the same folder as the executable.  
- The system uses a pure console interface.