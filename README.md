# 🏥 Hospital Patient Management System

A comprehensive C++ console application for managing hospital patients using priority-based triage system. The system implements multiple data structures to efficiently handle patient registration, prioritization, and visit history.

## 📋 Features

- **Patient Registration** with severity levels (1-10)
- **Priority-based Queue Management**:
  - High severity patients (6-10) → Priority BST (Binary Search Tree)
  - Normal patients (1-5) → Circular Queue (FIFO)
- **Doctor Consultation Flow**:
  - Automatically selects highest priority patient first
  - Falls back to normal queue when priority queue is empty
- **Visit History** tracking using Linked List
- **Statistics Dashboard** with real-time metrics
- **Comprehensive Display Options** for waiting patients and history

## 🏗️ Architecture

The system uses three main data structures:

### 1. **Priority BST (Binary Search Tree)**
- Stores high-severity patients (severity 6-10)
- Orders patients by: Severity (higher first) → Arrival time (earlier first)
- Enables O(log n) insertion and O(1) maximum extraction

### 2. **Circular Queue**
- Fixed-size array-based queue (max 50 patients)
- Manages normal patients (severity 1-5)
- Implements FIFO (First In, First Out) principle

### 3. **Linked List (History)**
- Maintains complete patient visit history
- Dynamic memory allocation for unlimited history storage
- Tracks all served patients with timestamps

## 🚀 Getting Started

### Prerequisites
- C++ compiler (supports C++11 or later)
- Windows (uses `<windows.h>` for console functions) or cross-platform compatible

### Compilation
```bash
g++ HospitalManagementSystem.cpp -o HospitalSystem
