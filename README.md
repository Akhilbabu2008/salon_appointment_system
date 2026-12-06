# Salon Appointment Management System

## Project Description

The Salon Appointment Management System is a menu-driven application developed using the C programming language. It helps manage salon appointments by allowing users to book, view, search, cancel, and update appointments.

## Features

- Book a salon appointment by entering customer details
- Choose from available salon services and view their prices
- Select an available stylist
- Check stylist availability for a selected date and time
- Choose a payment option: Pay Now or Pay At Salon
- Generate a unique booking ID for each appointment
- View all booked appointments
- Search for an appointment using its booking ID
- Cancel an appointment
- Update appointment status

## Technologies Used

- C Programming Language
- Standard C libraries: `stdio.h` and `string.h`

## Available Services

| Service | Price |
|---|---:|
| Haircut | Rs. 200 |
| Hair Spa | Rs. 500 |
| Facial | Rs. 400 |
| Manicure | Rs. 300 |
| Hair Coloring | Rs. 800 |

## Available Stylists

- Meena
- Priya
- Anjali

## How to Run

1. Download or clone this repository.
2. Open a terminal in the project folder.
3. Compile the source file using a C compiler:

   ```bash
   gcc salon_appointment_system.c -o salon_appointment_system
   ```

4. Run the program:

   **Windows:**
   ```bash
   salon_appointment_system.exe
   ```

   **Linux / macOS:**
   ```bash
   ./salon_appointment_system
   ```

## Files Included

- `salon_appointment_system.c` – C source code of the application
- `Salon Appointment System presentation.pdf` – Project presentation
- `Salon Appointment System Documentation.pdf` – Project documentation

## Note

This program stores appointment data in memory while it is running. Bookings are not saved permanently after the program exits.

## Author

Akhil Babu
