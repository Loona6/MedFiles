# 🩺 MedFiles

**MedFiles** is a C-based console application designed to manage patient and appointment records for small healthcare centres or clinics.  It provides efficient CRUD (Create, Read, Update, Delete) operations for both patients and appointments, ensuring organized and accessible medical data.

---

## 📘 Table of Contents
- [Overview](#overview)
- [Features](#features)
- [How to Run](#how-to-run)
- [Future Improvements](#future-improvements)
- [Contributors](#contributors)
- [License](#license)

---

## 🩹 Overview

 MedFiles is a C-based console system for hospital management, providing secure staff login with **SHA256 encryption.** Key features include managing patient records in CSV, booking appointments, generating patient-specific **PDF prescriptions**, and handling billing. Built with sha256.h for security and pdfgen.h for PDF creation, functionalities are role-specific for admins, medical, and support staff.

---

## ⚙️ Features 

### 👩‍💼 Admin Mode

1. Add doctor and support staff accounts, and view both lists.
2. Add, delete and view hospital ambulance services.

### 🩺 Medical Staff Mode

1. Maintain a personal patient list: each doctor sees only their own patients, sorted by name or date.
2. Search patients by contact number.
3. Write clinical notes and **generate a prescription PDF** in `Patients/<patient ID>/`.
4. View scheduled appointments.

### 🧑‍🔧 Support Staff Mode

1. View, book and unbook ambulances.
2. Book lab tests and calculate lab and cabin bills.
3. Book, view and clear (today's) appointments for a doctor.
4. View billing history.

---

## 🗂️ Project Layout

```
src/            application code
  main.c        login screen
  menus.c       menu for each role
  auth.c        login, passwords, accounts
  staff.c       doctor and support staff records
  patients.c    patient lists
  appointments.c
  ambulance.c
  billing.c     lab tests, cabins, billing history
  notes.c       prescription PDFs
  storage.c     shared CSV and text file helpers
  ui.c          all console input and output helpers
third_party/    pdfgen (public domain) and SHA-256
```

Data files are read from and written to the working directory, so run the program from the project root.

Passwords are stored as SHA-256 hashes (unsalted), which is suitable for coursework only.

---

## 🚀 How to Run

### Code::Blocks (Windows)

1. Clone the repository: `git clone https://github.com/Loona6/MedFiles.git`
2. Open **`MedFiles.cbp`**.
3. Press **F9** (Build and Run).

### Terminal

With GCC and Make:

```
make
./medfiles
```

On Windows without Make:

```
gcc -Ithird_party src/*.c third_party/*.c -o medfiles.exe
```

---

## 🔮 Future Improvements

- GUI version using C++ or Qt
- Integration with a database (MySQL / SQLite)
- Exporting patient data as PDF or CSV
-  Advanced security features and integration

---

## 👩‍💻 Contributors

- [@Loona6](https://github.com/Loona6)
- [@sasasaee](https://github.com/sasasaee)
- [@Rahatut](https://github.com/Rahatut)

---

## 🪪 License

This project is for **academic purposes only** and is not intended for commercial use.  
All source code and materials are shared under the terms of this repository.


