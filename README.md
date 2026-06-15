# Daily Mood & Habit Tracker
A simple console-based daily wellness tracker written in C. It helps teens log their mood, sleep, exercise, screen time, and journal entries each day, and view a running summary of their habits over time.

---

## Features
- **Daily Logging** — Record mood, reason, sleep, exercise, screen time, and a journal note
- **Running Summary** — View all past entries with average mood, sleep, and exercise stats
- **Clear Entries** — Wipe all stored data with a confirmation prompt
- **Persistent Storage** — All entries are saved to a local file and retained between sessions

---

## What Gets Tracked
| Field         | Description                                      |
|---------------|--------------------------------------------------|
| Date          | Auto-captured from system clock (YYYY-MM-DD)     |
| Mood          | Scale of 1 (sad) to 5 (happy)                   |
| Reason        | Short text — what influenced your mood today     |
| Sleep         | Whether you slept at least 7 hours (y/n)         |
| Exercise      | Whether you exercised today (y/n)                |
| Screen Time   | Hours spent on screens                           |
| Journal Entry | Optional free-text note (up to 200 characters)   |

---

## Requirements
- **Language:** C (C99 or later)
- **Compiler:** GCC, Clang, or any standard C compiler
- **OS:** Windows, Linux, or macOS

---

## Project Structure
```
mood-habit-tracker/
├── tracker.c          
├── tracker_data.txt   
└── README.md
```
> `tracker_data.txt` is created automatically when the first entry is saved.

---

## How to Compile & Run
```bash
gcc tracker.c -o tracker
./tracker
```
On Windows:
```bash
gcc tracker.c -o tracker.exe
tracker.exe
```

---

## Menu
```
Teen Mood and Habit Tracker
1. Log Today's Entry
2. View Summary
3. Clear All Entries
4. Exit
```

---

## Example Session
```
Enter your mood (1 - sad to 5 - happy): 4
What made you feel this way? Had a great lunch with friends
Did you sleep at least 7 hours? (y/n): y
Did you exercise today? (y/n): n
How many hours of screen time? 3
Optional journal entry (max 200 chars, press Enter to skip): Felt productive and calm today.

Entry saved successfully!
```

**Summary output:**
```
Weekly Summary

Day 1 (2026-06-15):
Mood: 4
Reason: Had a great lunch with friends
Slept Well: Yes
Exercised: No
Screen Time: 3 hrs
Journal: Felt productive and calm today.

Summary
Total Entries: 1
Average Mood: 4.00
Days with Good Sleep: 1/1
Days Exercised: 0/1
```

---

## Data Storage Format
Each entry is saved as a single pipe-delimited line in `tracker_data.txt`:
```
date|mood|reason|sleptWell|exercised|screenTime|journal
```
Example:
```
2026-06-15|4|Had a great lunch with friends|y|n|3|Felt productive and calm today.
```
> Do not manually edit `tracker_data.txt` — malformed lines may cause the summary reader to skip entries.
