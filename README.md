# Basics of Software Engineering — Lab 5: Testing of code

Student: Shemet Roksolana, group KN-D226 (NTU "KhPI"), variant 8.

C++ console application (Visual Studio) that tabulates

- y = Σ(i=1..n−1) Σ(j=1..n) (x − i² + j), if x < 0
- y = Σ(i=0..n−1) (x − 1) / (i + 1), if x ≥ 0

on the interval [a, b] with step h. Input from the keyboard or from `input.txt`; results can be saved to a file.

- `Lab5/Lab5.cpp` — program (functions + exception handling with try / throw / catch)
- `Lab5Tests/Lab5Tests.cpp` — Native Unit Test Project (33 tests)

Open `Lab5.sln`, build (Ctrl+Shift+B) and run all tests in Test Explorer.
