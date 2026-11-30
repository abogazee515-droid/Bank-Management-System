# Client Data File and Persistence

This note explains how the submitted program stores client records in `BankClientsData.txt`.

## Record layout

One client is represented by one text line with five fields separated by the literal delimiter `/##/`:

1. Account number
2. PIN code
3. Client name
4. Phone number
5. Account balance

Example layout (illustrative only):

```text
A100/##/1234/##/Example Client/##/0123456789/##/2500.000000
```

## Loading data

`AllClientsData()` opens the file with `ios::in`. It reads each non-empty line and passes it to `FailDataintoStructViaVector()`.

That function calls `SplitString()`, which repeatedly finds the `/##/` delimiter and stores the text between delimiters in a vector. The fields are then assigned to an `stClientData` object. The balance string is converted to a number with `stod()`.

## Writing data

`ConvertToOneLine()` serialises the fields in the same order and joins them with `/##/`.

- Adding a client uses `ios::out | ios::app`, so the new record is appended to the existing file.
- Deleting or updating a client uses output mode to rewrite the file from the in-memory vector.
- During deletion, records marked with `AccountDeletion == true` are omitted from the rewritten file.

## Important behaviour to understand

The application loads records into a vector when an operation begins. The vector is the in-memory working copy for that operation; the text file is the persistent storage between runs.

The parser expects the fields to be present in the expected order. The current source accesses vector positions 0 through 4 directly and does not validate the number of fields before doing so. It also expects the balance field to be convertible by `stod()`.

The included `BankClientsData.txt` is sample data supplied for this learning project. Do not use real account credentials or personal information in a public repository.
