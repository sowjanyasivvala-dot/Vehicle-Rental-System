VEHICLE RENTAL SYSTEM (C++)

A console-based **Vehicle Rental Management System** developed using **C++ and Object-Oriented Programming (OOP)** concepts. This project simulates real-world vehicle rental operations such as booking, billing, damage tracking, and vehicle management

FEATURES

 Admin Login System (file-based authentication)
 Add new vehicles (Car/Bike)
 Display all vehicles with status
 Rent vehicles to customers
 Damage tracking (Minor / Major)
 Automatic fine calculation
 Final bill generation (Rent + Fine)
 Return vehicle system
 Delete vehicle (only if not rented)
 File handling for data persistence


 TECHNOLOGIES USED 

  Language: C++
  Concepts: OOP (Encapsulation, Inheritance, Polymorphism, Abstraction)
  Libraries:

   `<iostream>` – input/output
   `<vector>` – dynamic storage
   `<fstream>` – file handling
   `<limits>` – input handling

 PROJECT STRUCTURE


 Vehicle-Rental-System


├── main.cpp          # Main source code
├── vehicles.txt      # Stores vehicle data
├── admin.txt         # Stores admin credentials
└── README.md         # Project documentation

 HOW TO RUN

  1. Open the project in any C++ IDE (Dev-C++, CodeBlocks, VS Code)
  2. Compile the program:

   g++ main.cpp -o rental
   
  3. Run the program:
   
   ./rental
   


DEFAULT LOGIN

Username: admin
Password: 1234



 DEMO FLOW 

 1. Login
 2. Add Vehicle
 3. Rent Vehicle
 4. Report Damage
 5. Return Vehicle (Bill Generated)
 6. Delete Vehicle

 OOP CONCEPTS USED 

   Encapsulation → Data hiding using classes
   Inheritance → Car and Bike derived from Vehicle
   Polymorphism → Different rent calculations
   Abstraction → Abstract base class


  

  AUTHOR:
  SOWJANYA SIVVALA 
  SRM UNIVERSITY AP
  
 VEHICLES SAMPLE DATA

101 HondaCity 1000 0
102 Activa 300 0
103 Swift 800 1
104 Pulsar 400 0
Meaning of Values:
101 → Vehicle ID
HondaCity → Name
1000 → Rent per day
0 / 1 → Status
0 = Available
1 = Rented

LOGIN CREDENTIALS :
admin 
1234
Meaning:
admin → Username
1234 → Password

