# Bank Management System

A console-based bank client management system written in C++.

## Overview

This project manages client records using a text file for persistent storage. It provides a menu-driven interface for common client-management operations.

## Features

- Display the list of stored clients
- Add a new client
- Delete a client by account number
- Update client information
- Find a client by account number
- Store client records in `BankClientsData.txt`

## Built With

- C++
- Standard Library: `iostream`, `string`, `fstream`, `vector`, and `iomanip`

## Project Structure

```text
Bank-Management-System/
├── Project 1 - Bank System.cpp
├── BankClientsData.txt
├── Project 1 - Bank System.vcxproj.filters
├── Project 1 - Bank System.vcxproj.user
├── .gitignore
└── README.md
```

## Getting Started

1. Clone or download this repository.
2. Open the project source in Visual Studio, or create a C++ console project and add the source file.
3. Keep `BankClientsData.txt` in the program's working directory.
4. Build and run the application.

## Data File Format

Each client record is stored on a separate line. Fields are separated by `/##/`:

```text
AccountNumber/##/PinCode/##/ClientName/##/PhoneNumber/##/AccountBalance
```

The included records are sample data for development and practice.

## Documentation

- [Program Flow](docs/PROGRAM_FLOW.md): explains the menu flow and the sequence of client-management operations.
- [Data File and Persistence](docs/DATA_FILE_AND_PERSISTENCE.md): explains the client record format, parsing, and file updates.

## Related Project

See [Bank Management System Extension](https://github.com/abogazee515-droid/Bank-Management-System-Extension-) for the extended version with deposit, withdrawal, and total-balance functionality.

## Notes

- This repository preserves the original source code as submitted.
- The program reads and writes client records through the local text data file.
- The transaction option is not implemented in the current menu workflow.

## License

No license has been specified for this project yet.
