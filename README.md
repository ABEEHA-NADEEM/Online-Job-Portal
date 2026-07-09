# 💼 JobXpert – Online Job Portal (DSA Project)

## Overview

**JobXpert** is a console-based Online Job Portal developed in **C++** as a **Data Structures and Algorithms (DSA)** project. It simulates a recruitment platform where recruiters can post jobs, users can submit CVs and apply for jobs, and HR managers can schedule interviews for shortlisted candidates.

The project demonstrates the practical implementation of core data structures and algorithms while solving a real-world recruitment problem.

---

## Features

### 👤 User

* Register and login with password authentication
* Submit a complete CV
* View available job postings
* Apply for jobs
* Search jobs based on experience
* Receive notifications for:

  * Shortlisting
  * Interview schedules

### 👨‍💼 Recruiter

* Secure login
* Post new job openings
* View all submitted applications
* Process applications
* Shortlist eligible candidates automatically

### 🧑‍💼 HR Manager

* Secure login
* View shortlisted candidates
* Sort shortlisted candidates
* Schedule interviews
* View all scheduled interviews

---

## Data Structures Used

| Data Structure                | Purpose                                                         |
| ----------------------------- | --------------------------------------------------------------- |
| **Vector**                    | Stores job postings, scheduled interviews, users                |
| **Custom Queue**              | Maintains job applications in FIFO order                        |
| **Custom Singly Linked List** | Stores shortlisted candidates                                   |
| **Unordered Map**             | Stores user passwords and notifications                         |
| **Pair**                      | Represents candidate name with experience and job title with CV |

---

## Algorithms Implemented

### Merge Sort

Used to sort shortlisted candidates efficiently.

**Time Complexity:** `O(n log n)`

---

### Linear Search

Used to:

* Find job postings
* Search users
* Verify shortlisted candidates

**Time Complexity:** `O(n)`

---

### FIFO Queue Processing

Applications are processed in the exact order they are received.

---

## Project Workflow

1. Recruiter posts job openings.
2. User registers and logs in.
3. User submits CV.
4. User applies for a job.
5. Applications enter a queue.
6. Recruiter processes applications.
7. Eligible candidates are shortlisted.
8. HR schedules interviews.
9. Candidates receive notifications.

---

## Eligibility Criteria

Applicants are shortlisted only if they satisfy all of the following:

* Required qualification
* Minimum experience
* Age limit

---

## Project Structure

```
JobXpert
│
├── Job
├── CV
├── CustomQueue (Template)
├── CustomLinkedList (Template)
├── Recruiter
├── User
├── JobPortal
└── main()
```

---

## Technologies Used

* C++
* Object-Oriented Programming (OOP)
* Templates
* STL (Vector, Unordered Map)
* Function Objects (Callbacks/Lambda Functions)
* Windows Console (`conio.h`, `windows.h`)

---

## Object-Oriented Concepts

* Classes and Objects
* Encapsulation
* Composition
* Templates
* Const Functions
* Lambda Expressions
* Modular Design

---

## Functional Modules

### Authentication

* Recruiter login
* HR login
* User registration
* User login
* Password masking using `_getch()`

### CV Management

Users can submit:

* Name
* Age
* Qualification
* Experience
* Skills
* Contact Number
* City
* Email
* Address

### Job Management

Recruiters can:

* Create jobs
* Define eligibility criteria
* View applications
* Process applicants

### Interview Management

HR Managers can:

* View shortlisted candidates
* Schedule interviews
* View interview schedule

### Notification System

Candidates receive notifications when:

* Shortlisted
* Interview scheduled

---

## Learning Outcomes

This project demonstrates the implementation of:

* Queue using Templates
* Singly Linked List
* Merge Sort on Linked List
* Object-Oriented Programming
* Authentication System
* Recruitment Workflow Simulation
* Generic Programming in C++
* Real-world DSA application

---

## Future Improvements

* File handling for permanent data storage
* Database integration (MySQL)
* Resume upload (PDF)
* Advanced job filtering
* Search by skills and location
* Admin dashboard
* GUI implementation
* Email notifications
* Job recommendation system
* Company profiles

---
## Sample Workflow

```
Main Menu
│
├── Recruiter Login
│      ├── Post Jobs
│      ├── View Applications
│      ├── Process Applications
│      └── View Shortlisted Candidates
│
├── User Login
│      ├── Submit CV
│      ├── Apply for Job
│      ├── Search Jobs
│      └── Check Notifications
│
└── HR Manager Login
       ├── View Shortlisted Candidates
       ├── Schedule Interviews
       └── View Scheduled Interviews


This project is intended for educational purposes as part of a university Data Structures and Algorithms course.
