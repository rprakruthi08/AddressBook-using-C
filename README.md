# AddressBook using C

A menu-driven command-line **Address Book** application written in C that lets you store, search, edit, delete, sort, and persist contact details (Name, Mobile Number, and Email) in a local text file.

## Features

- **Add Contacts** — Add one or more contacts with real-time input validation and duplicate checking.
- **Search Contacts** — Case-insensitive prefix search by **Name**, **Mobile Number**, or **Email**.
- **Edit Contacts** — Update a contact's Name, Mobile Number, Email, or all three fields at once.
- **Delete Contacts** — Remove a matching contact found by Name, Mobile Number, or Email.
- **Display Contacts** — List all saved contacts in a formatted table, sorted alphabetically by Name.
- **File Persistence** — Load contacts from `contacts.txt` on startup and save changes back to disk.
- **Colored CLI Output** — Uses ANSI escape codes for readable prompts and status messages.

## Validation Rules

- **Name:** Alphabetic characters and spaces only; cannot start with a space.
- **Mobile Number:** Exactly 10 digits, starting with `6`, `7`, `8`, or `9`; must be unique.
- **Email:** Lowercase, must contain exactly one `@` and one `.`, must end with a `.com` domain containing only lowercase letters, username cannot be digits only; must be unique.

> Stores up to **100 contacts** (`contact_details[100]` in `contact.h`).

## Project Structure

```text
.
├── main.c                # Program entry point and main menu loop
├── contact.h             # Struct definitions and function declarations
├── contact.c             # CRUD operations, sorting, and file I/O
├── validation.c          # Name, mobile number, and email validation
├── duplicate.c           # Duplicate mobile and email checks
├── contacts.example.txt  # Sample contact data format (safe placeholder data)
├── .gitignore            # Excludes compiled binaries and local contacts.txt
└── README.md
```

## Getting Started

### Prerequisites

- A C compiler such as **GCC** (Linux/macOS) or **MinGW / TDM-GCC** (Windows).
  *(Note: the project uses `strcasecmp`/`strncasecmp`, which are supported by GCC, Clang, and MinGW.)*

### 1. Create your local contacts file

Copy the sample file so the program has a valid `contacts.txt` on startup:

**Windows (PowerShell):**
```powershell
Copy-Item contacts.example.txt contacts.txt
```

**Linux / macOS:**
```bash
cp contacts.example.txt contacts.txt
```

> `contacts.txt` is listed in `.gitignore` so your personal contacts are never committed to Git.

### 2. Compile

```bash
gcc main.c contact.c validation.c duplicate.c -o addressbook
```

### 3. Run

**Windows (PowerShell):**
```powershell
.\addressbook.exe
```

**Linux / macOS:**
```bash
./addressbook
```

## Menu Usage

1. **Add contact** — Enter Name, Mobile Number, and Email.
2. **Search contact** — Search by Name, Mobile Number, or Email.
3. **Edit contact** — Find a contact and update individual or all fields.
4. **Delete contact** — Find and remove a contact.
5. **Display contact** — View all contacts sorted alphabetically.
6. **Save contact** — Write current contacts to `contacts.txt`.
7. **Exit** — Close the program *(select option `6` first to save your changes)*.

## File Format (`contacts.txt`)

The first line holds the contact count prefixed with `#`, followed by comma-separated records:

```text
#<count>
<Name>,<Mobile Number>,<Email>
```
