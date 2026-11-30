# Program Flow and Code Walkthrough

This document explains how the current source code is organised and how the main operations work. It describes the submitted implementation; it does not change or repair the C++ source.

## 1. High-level flow

The application starts in `main()`, which calls `BankSystem()`.

`BankSystem()` repeatedly:
1. Clears the console using `system("cls")`.
2. Displays the menu through `Interface()`.
3. Reads the user's menu choice.
4. Converts the choice to an `enMainMenue` value through `MainMenue()`.
5. Passes that value to `dashboard()`, which dispatches to the selected operation.
6. Pauses before returning to the menu.

The loop condition checks whether `MainMenue(i)` is different from `enMainMenue::Exit`.

## 2. Data model

The `stClientData` structure represents one client record:

| Field | Purpose |
|---|---|
| `AccountNumber` | Client's account identifier |
| `PinCode` | Client PIN |
| `ClientName` | Client name |
| `PhoneNumber` | Contact number |
| `AccountBalance` | Account balance stored as `double` |
| `AccountDeletion` | In-memory flag used when marking a record for deletion |

The `enMainMenue` enumeration names the menu operations, including showing, adding, deleting, updating, finding, exiting, and a transaction value.

## 3. Reading and parsing stored records

The data file name is held in the global constant `ClientDataFile`, set to `BankClientsData.txt`.

- `AllClientsData()` opens the file for input and reads it line by line.
- `SplitString()` splits a line using the `/##/` delimiter.
- `FailDataintoStructViaVector()` maps the resulting fields into an `stClientData` object and converts the balance with `stod()`.
- The resulting client objects are collected in a `vector<stClientData>`.

The expected record layout is:

```text
AccountNumber/##/PinCode/##/ClientName/##/PhoneNumber/##/AccountBalance
```

## 4. Adding a client

The add-client path is:

1. `dashboard()` receives `AddNewClient` and calls `ToAddNewClient()`.
2. `ReadData()` asks for the new client's fields.
3. `CheckAccountNumberRepeatation()` checks the entered account number against the clients already read from the file.
4. The user confirms whether to add the record.
5. Confirmed records are placed in a vector.
6. `PushTheNewClientToTheFile()` serialises each record with `ConvertToOneLine()` and appends it to the data file.

## 5. Deleting a client

The delete-client path is:

1. `DeleteClientByAccountNumber()` reads the current client list.
2. `AccountNumber()` gets the account number to search for.
3. `IsClientexist()` checks whether the account exists.
4. `MarkOfDeletion()` sets the matching record's `AccountDeletion` flag and copies it to a variable for display.
5. `PrintClientData()` displays the selected record for confirmation.
6. If confirmed, `PushAllClientsExceptTheMarkedOneToTheFile()` rewrites the file, skipping records whose deletion flag is true.

The deletion flag is used in memory; the file is rewritten without the selected record.

## 6. Updating a client

The update path is:

1. `UpdateClientByAccountNumber()` loads all records and asks for an account number.
2. `IsClientexist()` checks whether the record exists.
3. The matching record is displayed using `PrintClientData()`.
4. If confirmed, `EnterTheNewData()` collects the replacement PIN, name, phone number, and balance.
5. The updated vector is written back through `PushAllClientsExceptTheMarkedOneToTheFile()`.

## 7. Finding and displaying clients

- `ToFindClient()` loads the records, compares each `AccountNumber` with the requested number, and displays the match.
- `ShowAllClientList()` loads the records and prints them in a formatted table using `setw()` and `left`.
- `PrintClientData()` prints the fields of one client.

## 8. Saving a record

`ConvertToOneLine()` turns a client structure into a delimited text line. The add operation uses append mode (`ios::app`), while delete and update operations open the file for output and rewrite its contents.

## 9. Current implementation notes

These are observations about the submitted source, not changes made to it:

- The menu shown by `Interface()` offers choices 1 through 6, with 6 labelled Exit.
- In `MainMenue()`, case 6 returns `Exit`; the enumeration also contains `Transaction = 6`, so the transaction value is not reachable as a separate menu choice through this mapping.
- `dashboard()` handles the five client-management operations and returns `false` in its default branch. Its handled branches reach the end without an explicit return value, despite the function being declared as returning `bool`.
- The program uses Windows console commands `cls` and `pause>0`.

This walkthrough is intended to help readers understand the current code. It does not claim that every menu path has been tested or that the implementation is free of issues.
