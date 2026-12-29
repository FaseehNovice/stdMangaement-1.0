# Student Management System (C)

A command-line program for managing student records. Each record holds a roll number, a name, and the student's courses with grades. Records are stored in `stdRecords.txt`.

## Features

- Add a new student
- Search for a student by roll number
- Update a record
- Delete a record
- Delete all records, after asking you to confirm
- Coloured output in the terminal

## Building

```bash
gcc stdmanagement.c -o stdmanagement
./stdmanagement
```

Run it from the repo folder so it finds `stdRecords.txt`.
