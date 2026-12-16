CREATE TABLE IF NOT EXISTS students (
    student_id VARCHAR(20) PRIMARY KEY,
    name VARCHAR(60) NOT NULL,
    suname VARCHAR(60) NOT NULL,
    depatment VARCHAR(80) NOT NULL,
    email VARCHAR(120) UNIQUE NOT NULL,
    gpa NUMERIC(3, 2) CHECK (gpa >= 0.00 AND gpa <= 4.00),
    ceated_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

INSERT INTO students (student_id, name, suname, depatment, email, gpa)
VALUES ('20260001', 'Sample', 'Student', 'Compute Engineeing', 'sample@stu.fbu.edu.t', 3.50)
ON CONFLICT (student_id) DO NOTHING;
