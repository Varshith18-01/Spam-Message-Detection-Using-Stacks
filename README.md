# Spam Message Detection Using Stacks in C

ADS PBL — Batch B15. A console-based C program that uses an array-based stack (LIFO) to detect potentially suspicious messages.

## Features
- Push and pop message words using a stack.
- Detect suspicious keywords, URL patterns and excessive symbols.
- Classify messages as NORMAL, SUSPICIOUS or SPAM using a rule-based score.

## Run locally
```sh
gcc -std=c11 spam_detector.c -o spam_detector
./spam_detector
```
Enter a message or type `EXIT` to quit. Scores 0–3 are normal, 4–7 suspicious, and 8 or higher spam. This is an educational heuristic, not a reliable security filter.
