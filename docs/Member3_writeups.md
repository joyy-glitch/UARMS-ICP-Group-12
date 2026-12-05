# Member 3: Grades, Fees and Reports – Write-ups

## 1. How a faculty member assigns grades

1. The lecturer logs in. The system sees their role is Faculty and opens the Faculty grades menu.
2. They choose "View students and grades in my courses". The system lists every student registered in the courses they teach, with the Enrollment ID and any grade already given.
3. They choose "Enter a grade", type the Enrollment ID and the student's score (0–100).
4. The system checks that the course belongs to this lecturer. If it doesn't, the grade is refused.
5. The system looks up the letter grade for the score in the grading scale (for example, 82 becomes A) and saves the score, letter grade, lecturer and date in the `grades` table.
6. A student can only have one grade per course in a semester. To fix a mistake, the lecturer uses "Change a grade". The letter grade is worked out again automatically.

**Classes involved:** `Faculty` (the user), `GradeManager` (checks and saves), `Grade` (the data), `Enrollment` (the student's place in the course), `DBConnection`.

## 2. How admin staff generate transcripts and the graduating list

**Transcript**

1. The admin logs in and opens the Grades, Fees and Reports menu.
2. They choose "Print a student's transcript" and type the student's ID.
3. The `Transcript` class loads the student's name and programme, then every graded course, oldest semester first.
4. It prints each semester's courses with credits, score and letter grade, then the semester GPA.
5. At the end it prints the CGPA: the sum of (grade point × credits) divided by the total credits.

Students can print their own transcript from their menu, but never another student's.

**Graduating list**

1. The admin chooses "Print the graduating list".
2. The `GraduationReport` class runs one query that works out each active student's CGPA and the credits they have passed.
3. Only students who have passed at least the credits their programme requires are kept.
4. The CGPA is matched to the class of degree bands (First Class, Second Class Upper, and so on).
5. The list prints each student's ID, name, programme, CGPA and class, with the best CGPA first.

## 3. Scalability: handling 10,000+ students

- **The database does the heavy work.** The graduating list is one SQL query that groups and totals inside MySQL. The app does not load every student into C++ and loop over them, so the list stays fast as the number of students grows.
- **Indexes.** Every primary key and foreign key column (student, course, enrollment, fee) is indexed, so finding one student's grades or fees doesn't scan the whole table. Unique keys, such as one grade per enrollment, are indexed too.
- **Only what is needed is loaded.** A transcript loads one student's courses only. A fee balance loads one student's fees only.
- **Rules live in tables, not code.** The grading scale and degree classes are stored in tables. If the university changes them, we update rows instead of changing and rebuilding the program.

## 4. My part of the class diagram

| Class | Attributes | Methods |
| --- | --- | --- |
| Grade | gradeId, enrollmentId, score, letterGrade, gradedBy, gradedOn | getters, setScore(), setGradedBy(), display() |
| GradeManager | — | create(), readById(), readAll(), update(), remove(), letterForScore(), isLecturerOf(), showCourseStudents() |
| Fee | feeId, studentId, semesterId, description, amount, dueDate | getters, setters, display() |
| FeeManager | — | create(), readById(), readAll(), update(), remove(), showStudentFees() |
| Payment | paymentId, feeId, amountPaid, paymentDate, paymentMethod, reference | getters, setters, display() |
| PaymentManager | — | create(), readById(), readAll(), update(), remove() |
| Transcript | studentId, studentName, programmeName, lines (list of TranscriptLine) | load(), calculateCgpa(), print() |
| GraduationReport | rows (list of GraduateRow) | load(), print() |

**Relationships to draw:**

- Enrollment 1 — 0..1 Grade: each registered course gets at most one grade.
- Faculty 1 — 0..* Grade: a lecturer gives many grades (`gradedBy`).
- Student 1 — 0..* Fee: a student can be billed many fees.
- Semester 1 — 0..* Fee: each fee belongs to one semester.
- Fee 1 — 0..* Payment: a fee can be paid in several parts.
- Transcript ◇— 1..* TranscriptLine (aggregation): a transcript is made up of its course lines.
- Transcript → Student, Grade (dependency): a transcript reads one student's grades.
- GraduationReport → Student, Grade, Programme (dependency): it reads them to build the list.
- GradeManager → Grade, FeeManager → Fee, PaymentManager → Payment (dependency): each manager saves and loads its own data class.
- All managers and reports → DBConnection (dependency): they all use the one shared connection.

## 5. Design decisions for the project report

- **Letter grades are never typed by hand.** The system works them out from the score using the grading scale table, so a lecturer can't give a letter that doesn't match the score.
- **Lecturers can only grade their own courses.** Every enter, change and delete checks the course's lecturer first. This is part of our security answer.
- **Graded courses can't be removed.** The database refuses to delete an enrollment that has a grade, and a fee that has payments. This protects records (data integrity).
- **Fee balances are worked out, not stored.** The balance is always the fee amount minus the sum of its payments, so it can never get out of step.
