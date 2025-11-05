# 🌐 Subnet Calculator (C++ | Computer Networks)

This project is a **C++ Subnet Calculator** that demonstrates how concepts from **Computer Networks** can be implemented programmatically.  
It allows users to input an IP address with a prefix (CIDR format) and calculates important subnet information such as subnet mask, network address, broadcast address, and the number of usable hosts.

---

## ⚙️ Features
- Convert dotted decimal IP to integer and vice versa  
- Convert integer to binary representation  
- Calculate subnet mask from prefix  
- Display network, broadcast, first and last host addresses  
- Count usable hosts per subnet  
- Handles `/31` and `/32` special cases  
- Includes detailed code comments for learning  

---

## 🧠 Concepts Used
- Bitwise operations  
- File handling and string manipulation  
- Loops, conditionals, and modular programming  
- Network addressing and subnetting (IPv4)  
- CIDR (Classless Inter-Domain Routing)

---

## 🚀 How to Run

1. **Compile the code**
   ```bash
   g++ subnetcalculator.cpp -o subnetcalculator


2.Run the program

./subnetcalculator


3.Example Input

192.168.1.10/24

4.Example output:
IP Address: 192.168.1.10
IP Binary:  11000000 10101000 00000001 00001010
Subnet Mask: 255.255.255.0 (/24)
Mask Binary: 11111111 11111111 11111111 00000000
Network: 192.168.1.0
Broadcast: 192.168.1.255
First Host: 192.168.1.1
Last Host:  192.168.1.254
Usable Hosts: 254
---------------------------


📚 Learning Outcome

This project strengthens understanding of:

IPv4 addressing and subnetting

Bitwise operations in C++

Data conversion and binary manipulation


👩‍💻 Author

Shravni Patil
