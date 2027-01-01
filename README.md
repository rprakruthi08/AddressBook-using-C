# AddressBook using C

[![Build](https://github.com/rprakruthi08/AddressBook-using-C/actions/workflows/build.yml/badge.svg)](https://github.com/rprakruthi08/AddressBook-using-C/actions/workflows/build.yml)

A modular, menu-driven command-line **Address Book** application written in C. It supports full CRUD operations (Create, Read, Update, Delete), real-time input validation, duplicate prevention, alphabetical sorting, and flat-file persistence.

---

## Key Features

- **Add Contacts** — Interactive entry loop with immediate validation and duplicate checks on mobile number and email.
- **Search Contacts** — Case-insensitive prefix search by **Name**, **Mobile Number**, or **Email**.
- **Edit Contacts** — Update Name, Mobile Number, Email, or all three fields at once while preventing duplicates against other records.
- **Delete Contacts** — Locate matching records and remove the selected contact by shifting array entries.
- **Display Contacts** — Alphabetically sorts contacts (case-insensitive by Name) and prints a formatted table.
- **Persistent Storage** — Loads contacts from `contacts.txt` at startup and saves changes back to disk on demand.
- **Readable Terminal UI** — Color-coded ANSI prompts, menus, success states, and validation errors.

---

## Architecture

The codebase separates menu orchestration, core CRUD/file I/O, validation, and duplicate detection into dedicated modules sharing a common header (`contact.h`):

```mermaid
flowchart LR
    M["main.c<br/>CLI Menu Loop"] --> C["contact.c<br/>CRUD, Sort & File I/O"]
    C --> V["validation.c<br/>Format Checks"]
    C --> D["duplicate.c<br/>Uniqueness Checks"]
    C --> F[("contacts.txt<br/>Local Storage")]
    H["contact.h<br/>Structs & Prototypes"] -.-> M
    H -.-> C
    H -.-> V
    H -.-> D
```

### Data Model

| Struct | Fields | Capacity / Limits |
| --- | --- | --- |
| `Contacts` | `Name[32]`, `Mobile_number[11]`, `Mail_ID[35]` | 1 record |
| `AddressBook` | `contact_details[100]`, `contact_count` | Up to 100 contacts |

---

## Validation Rules

| Field | Rules |
| --- | --- |
| **Name** | Letters (`A–Z`, `a–z`) and spaces only; cannot start with a space. |
| **Mobile Number** | Digits only, exactly 10 digits, starting with `6`, `7`, `8`, or `9`; must be unique. |
| **Email** | Lowercase only, exactly one `@` and one `.`, must contain `.com` after `@`, non-empty lowercase domain, username cannot be digits only; must be unique. |

---

## Project Structure

```text
.
├── .github/workflows/build.yml  # GitHub Actions CI build & smoke test
├── main.c                       # Entry point and interactive menu loop
├── contact.h                    # Struct definitions and function declarations
├── contact.c                    # CRUD operations, sorting, and file I/O
├── validation.c                 # Name, mobile number, and email validation
├── duplicate.c                  # Duplicate mobile number and email checks
├── contacts.example.txt         # Safe placeholder data matching validation rules
├── Makefile                     # Portable build/run/clean targets
├── .gitignore                   # Excludes binaries and private contacts.txt
└── README.md
```

---

## Getting Started

### Prerequisites

- **GCC** (Linux/macOS) or **MinGW / TDM-GCC** (Windows)
- **Make** (optional — `make` on Linux/macOS or `mingw32-make` on Windows)

### 1. Prepare the local contacts file

Copy the sample file so the program has a valid `contacts.txt` on first run:

```powershell
# Windows (PowerShell)
Copy-Item contacts.example.txt contacts.txt
```

```bash
# Linux / macOS
cp contacts.example.txt contacts.txt
```

> `contacts.txt` is listed in `.gitignore` so personal contact data stays on your local machine and is never committed to Git.

### 2. Build & Run with Make

```bash
# Linux / macOS
make
make run
```

```powershell
# Windows (MinGW / TDM-GCC)
mingw32-make
mingw32-make run
```

To remove the compiled executable:

```bash
make clean          # Linux / macOS
mingw32-make clean  # Windows
```

### Alternative: Build directly with GCC

```bash
gcc -Wall -O2 main.c contact.c validation.c duplicate.c -o addressbook
./addressbook       # Linux / macOS
.\addressbook.exe   # Windows (PowerShell)
```

---

## Menu Reference

| Option | Action | Details |
| :---: | --- | --- |
| `1` | Add contact | Add one or more validated, unique contacts |
| `2` | Search contact | Case-insensitive prefix search by Name, Mobile, or Email |
| `3` | Edit contact | Modify Name, Mobile, Email, or all fields |
| `4` | Delete contact | Search and remove a selected contact |
| `5` | Display contact | Show all contacts sorted alphabetically by Name |
| `6` | Save contact | Write current contacts to `contacts.txt` |
| `7` | Exit | Exit the program *(select option `6` first to persist changes)* |

---

## Storage Format (`contacts.txt`)

The first line stores the total record count prefixed with `#`, followed by comma-separated entries:

```text
#<count>
<Name>,<Mobile Number>,<Email>
```

Example (`contacts.example.txt`):

```text
#3
Alice Example,9876543210,alice@example.com
Bob Demo,8765432109,bob@example.com
Charlie Test,7654321098,charlie@example.com
```

---

## Design Notes & Known Limitations

- **Fixed capacity:** Stores up to 100 contacts in a static array (`contact_details[100]`).
- **Explicit save required:** Option `7` displays `"Save and Exit..."` but exits immediately without calling `save_contacts()` — run option `6` before exiting to persist edits.
- **Working directory:** `contacts.txt` is opened relative to the directory from which the binary is run.
- **Input buffers:** `create_contact()` uses smaller local buffers (`name[20]`, `mail[30]`) than the struct fields (`Name[32]`, `Mail_ID[35]`), and `loadContactsFromFile()` leaves `contact_count` uninitialized if `contacts.txt` is missing.
- **Portability:** Uses `strcasecmp`/`strncasecmp` (available on GCC, Clang, and MinGW).

## Possible Improvements

- Replace fixed arrays with dynamic memory allocation (or a linked list) and add bounds checks on `scanf` calls.
- Initialize `contact_count = 0` when `contacts.txt` does not exist and optionally auto-save on exit.
- Support international phone formats and broader email TLDs (`.org`, `.in`, subdomains).
- Add automated unit tests for validation and duplicate-detection modules.
