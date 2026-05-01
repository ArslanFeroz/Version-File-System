# Versioned File System (C++)

This project is basically a small simulation of a file system that supports **version control**.

Instead of just storing files normally, every file keeps track of its **history (versions)**. So whenever you update a file, the old version is still preserved. You can view it, analyze it, or even restore the system to a previous state.

Think of it like a very simplified version of Git, but implemented using **data structures from scratch**.

---

## What this project does

- Create files and store their content
- Keep multiple versions of each file
- Track file history (size, timestamps, versions)
- Search files by name or content
- Create and restore snapshots (full system backup)
- Save the system to disk and load it back
- Delete files along with all their versions

---

## How it works (in simple terms)

The whole system is built using trees:

- Files are stored in a **BST (Binary Search Tree)** based on filename  
- Each file has its own **AVL Tree** storing versions (based on timestamp)  
- Snapshots are stored using a **linked list**


---

## Main Features

### File Operations
- Create a new file
- Add new versions (commit changes)
- Delete file (removes all versions)

### Version Management
- Store every change as a new version
- Print all versions of a file
- Get a version using timestamp (exact or closest)

### Searching
- Search files by name pattern
- Search content across all versions

### Snapshots
- Take a full system backup
- Restore system to a previous state

### Storage Analysis
- Total files
- Total versions
- Total size
- Largest file

### Persistence
- Save system to a file (`filesystem_backup.txt`)
- Load system back from file

---

## Files in this project

- `Header.h` → core implementation (all classes and logic)  
- `Source.cpp` → testing file (runs all operations) :contentReference[oaicite:2]{index=2}  
- `filesystem_backup.txt` → saved system data :contentReference[oaicite:3]{index=3}  
- `data1.txt`, `data2.txt` → exported file versions  

---

