CREATE TABLE Students (student_id INT, student_name VARCHAR(20));
CREATE TABLE Subjects (subject_name VARCHAR(20));
CREATE TABLE Examinations (student_id INT, subject_name VARCHAR(20));

INSERT INTO Students VALUES (1, 'Alice'), (2, 'Bob'), (13, 'John'), (6, 'Alex');
INSERT INTO Subjects VALUES ('Math'), ('Physics'), ('Programming');
INSERT INTO Examinations VALUES
  (1, 'Math'), (1, 'Physics'), (1, 'Programming'),
  (2, 'Programming'), (1, 'Physics'), (1, 'Math'),
  (13, 'Math'), (13, 'Programming'), (13, 'Physics'),
  (2, 'Math'), (1, 'Math'),
  -- Not in the statement: an exam row for a student who is not in Students. It must not appear
  -- in the output and must not inflate anyone's count. The grid comes from Students only.
  (99, 'Math'),
  -- Not in the statement: an exam for a subject that is not in Subjects, same reasoning.
  (2, 'Chemistry');
