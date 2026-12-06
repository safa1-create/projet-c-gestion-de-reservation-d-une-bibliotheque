# projet-c-gestion-de-reservation-d-une-bibliotheque
# 🏢 Room Reservation Management System

A console-based room reservation management application developed in **C**. This project allows users to manage rooms, organize reservations, calculate booking costs, generate invoices, and track financial statistics.

## 📌 Project Overview

The Room Reservation Management System is designed to simplify the management of room bookings.

It provides an interactive menu that allows users to manage rooms and reservations while ensuring availability, capacity constraints, and automatic price calculations.

The application uses fundamental data structures in C, including linked lists and stacks, as well as file handling for persistent data storage.

## ✨ Features

### 🏠 Room Management
- Add new rooms.
- Display all available rooms.
- Search for a room by name.
- Modify hourly room rates.
- Prevent duplicate room names.
- Validate room capacity and pricing.

### 📅 Reservation Management
- Create new reservations.
- Generate automatic reservation IDs.
- Check room availability.
- Detect overlapping reservations.
- Validate reservation dates and times.
- Verify room capacity.
- Calculate reservation costs automatically.
- Cancel existing reservations.
- Manage reservation statuses.

### 🧾 Invoice Generation
- Automatically generate an invoice after confirming a reservation.
- Include client information, room details, booking date, duration, and total price.
- Save invoices as individual `.txt` files.

### 📊 Statistics
- Calculate revenue for each room.
- Display total revenue.
- Count reservations by month.
- Identify the most popular rooms.
- Sort rooms according to reservation frequency.

### 📚 Operation History
- Record reservation creation and cancellation.
- Display the operation history using a stack.

### 💾 Data Persistence
- Automatically save
