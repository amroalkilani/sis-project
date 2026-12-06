CREATE TABLE IF NOT EXISTS students (
    student_id VARCHAR(20) PRIMARY KEY,
    full_name VARCHAR(100) NOT NULL,
    email VARCHAR(120) UNIQUE NOT NULL,
    department VARCHAR(80) NOT NULL,
    gpa NUMERIC(3, 2) CHECK (gpa >= 0.00 AND gpa <= 4.00),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);
INSERT INTO students (student_id, full_name, email, department, gpa)
VALUES ('20260001', 'Sample Student', 'sample@stu.fbu.edu.tr', 'Computer Engineering', 3.50)
ON CONFLICT (student_id) DO NOTHING;
