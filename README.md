# 📘 Address Book Management System

A **menu-driven C application** for managing and organizing contact information efficiently.  
This project demonstrates **structured programming concepts**, **modular design**, and **persistent data handling** using file I/O.

![Language](https://img.shields.io/badge/C-Programming-blue?logo=c)
![Platform](https://img.shields.io/badge/Platform-Linux%20%7C%20Windows-red?logo=linux)
![Status](https://img.shields.io/badge/Status-Stable-success)

---

## 🚀 Features

✅ **Create Contact** — Add new contacts with validation to ensure unique phone numbers and email addresses.  
🔍 **Search Contact** — Search by name, phone number, or email with **exact or partial match** options.  
✏️ **Edit & Delete** — Modify or safely remove existing contact entries.  
📋 **List All Contacts** — Display all saved contacts in a structured table view. Supports sorting by **Name**, **Number**, or **Email**.  
💾 **Persistent Storage** — Automatically saves all contact data to `contacts.csv` and loads it at startup.  

---

## 🛠️ How to Compile and Run

Follow these simple steps to get started:

### 1️⃣ Open a Terminal
Navigate to your project directory containing all source files.

### 2️⃣ Compile the Program
Use GCC to compile all source files:

```bash
gcc *.c
```

### 3️⃣ Run the Program
Execute the compiled file:

```bash
./a.out
```

Once launched, the main menu will guide you through all operations.

---

## 📸 Program Outputs

Below are some sample screenshots showing different operations of the Address Book Management System:

### 🆕 Create Contact
![Create Contact](outputs/create_contact.png)

### 🔍 Search Contact
![Search Contact](outputs/search_contact.png)

### 📋 View All Contacts
![View Contacts](outputs/list_contacts.png)

### ✏️ Edit Contact
![Edit Contact](outputs/edit_contact.png)

### ✏️ Delete Contact
![Delete Contact](outputs/delete_contact.png)

### 💾 Save & Exit
![Save and Exit](outputs/save&exit.png)


---

## 📂 Project Structure

| File | Description |
|------|--------------|
| **main.c** | Contains the main menu loop and controls overall program flow. |
| **contact.c / contact.h** | Defines the `Contact` structure and core logic for adding and validating contacts. |
| **contact_operations.c** | Implements searching, sorting, editing, and deleting functionalities. |
| **file.c / file.h** | Manages file operations for saving/loading data from `contacts.csv`. |
| **contacts.csv** | CSV file that stores all contact data persistently. |

---

## 🧱 Example Usage

```text
===============================
   ADDRESS BOOK MANAGEMENT
===============================
1. Create Contact
2. Search Contact
3. Edit Contact
4. Delete Contact
5. List All Contacts
6. Exit
Enter your choice: _
```

---

## 🧩 Concepts Demonstrated

- Modular Programming in C  
- File Handling (`fopen`, `fclose`, `fprintf`, etc.)  
- Dynamic Data Management using Structures  
- Data Validation and String Manipulation  
- Menu-driven Console Interface  

---

## 🔮 Future Enhancements

- Contact grouping (e.g., Friends, Family, Work)  
- JSON or Binary File Storage options  
- Import/Export contact functionality  
- Enhanced UI with colors and formatting  
- Add backup and restore options  

---

## 👨‍💻 Author

**Sumit Chaudhari**  
📍 Bengaluru, Karnataka, India  
💼 [GitHub Profile](https://github.com/chaudharisumit1112)  

---

⭐ **If you like this project, consider giving it a star on GitHub!**
