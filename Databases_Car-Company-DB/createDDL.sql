DROP DATABASE IF EXISTS CarCompanyDB;
CREATE DATABASE CarCompanyDB;
USE CarCompanyDB;

CREATE TABLE Role (
    role_id INT AUTO_INCREMENT PRIMARY KEY,
    role_name VARCHAR(50) UNIQUE NOT NULL
);

CREATE TABLE Division (
    division_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) UNIQUE NOT NULL
);

CREATE TABLE Department (
    department_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    division_id INT NOT NULL,
    active BOOLEAN DEFAULT TRUE,
    FOREIGN KEY (division_id) REFERENCES Division(division_id)
);

CREATE TABLE `User` (
    user_id INT AUTO_INCREMENT PRIMARY KEY,
    username VARCHAR(50) UNIQUE NOT NULL,
    password VARCHAR(255) NOT NULL,
    name VARCHAR(100),
    address TEXT,
    email VARCHAR(100) UNIQUE,
    department_id INT,
    role_id INT,
    active BOOLEAN DEFAULT TRUE,
    FOREIGN KEY (role_id) REFERENCES Role(role_id),
    FOREIGN KEY (department_id) REFERENCES Department(department_id)
);

CREATE TABLE Customer (
    customer_id INT AUTO_INCREMENT PRIMARY KEY,
    name VARCHAR(100) NOT NULL,
    address TEXT,
    email VARCHAR(100)
);

-- Phone is digits-only and US-format (10 digits). Width 15 leaves room
-- for international numbers if the policy is later relaxed. is_cell is the
-- IsCell attribute from the ER diagram.
CREATE TABLE CustomerPhone (
    phone_id INT AUTO_INCREMENT PRIMARY KEY,
    customer_id INT,
    phone VARCHAR(15),
    is_cell BOOLEAN DEFAULT FALSE,
    FOREIGN KEY (customer_id) REFERENCES Customer(customer_id)
);

-- VIN uses a synthetic format (literal "VIN" prefix + 14 digits). Real-world
-- VINs are 17 alphanumeric; the synthetic form is documented in the user
-- manual and seeded by loadAll.sql.
CREATE TABLE Vehicle (
    vehicle_id INT AUTO_INCREMENT PRIMARY KEY,
    make VARCHAR(50),
    model VARCHAR(50),
    year INT,
    vin VARCHAR(50) UNIQUE NOT NULL,
    price DECIMAL(10,2),
    mileage INT,
    condition_type VARCHAR(20),
    status VARCHAR(20),
    CONSTRAINT chk_vehicle_condition CHECK (condition_type IN ('New','Used')),
    CONSTRAINT chk_vehicle_status CHECK (status IN ('Available','Sold','Removed')),
    CONSTRAINT chk_vehicle_price CHECK (price IS NULL OR price >= 0),
    CONSTRAINT chk_vehicle_mileage CHECK (mileage IS NULL OR mileage >= 0),
    CONSTRAINT chk_vehicle_year CHECK (year IS NULL OR (year >= 1900 AND year <= 2100))
);

-- Sales.department_id is intentionally retained alongside user_id so that
-- accounting reports can group revenue by sales department directly without
-- joining through User. This is a deliberate denormalization documented in
-- project-info.txt (Design Decisions).
CREATE TABLE Sales (
    sale_id INT AUTO_INCREMENT PRIMARY KEY,
    customer_id INT,
    vehicle_id INT,
    user_id INT,
    department_id INT,
    sale_price DECIMAL(10,2),
    sale_date DATE,
    payment_method VARCHAR(50),
    financing_option BOOLEAN,
    FOREIGN KEY (customer_id) REFERENCES Customer(customer_id),
    FOREIGN KEY (vehicle_id) REFERENCES Vehicle(vehicle_id),
    FOREIGN KEY (user_id) REFERENCES `User`(user_id),
    FOREIGN KEY (department_id) REFERENCES Department(department_id),
    CONSTRAINT chk_sales_price CHECK (sale_price IS NULL OR sale_price >= 0),
    CONSTRAINT chk_sales_payment CHECK (payment_method IN ('Cash','Credit Card','Check','Bank Transfer','Financing'))
);

CREATE TABLE Service (
    service_id INT AUTO_INCREMENT PRIMARY KEY,
    customer_id INT,
    vehicle_id INT,
    user_id INT,
    service_type VARCHAR(100),
    service_date DATE,
    cost DECIMAL(10,2),
    FOREIGN KEY (customer_id) REFERENCES Customer(customer_id),
    FOREIGN KEY (vehicle_id) REFERENCES Vehicle(vehicle_id),
    FOREIGN KEY (user_id) REFERENCES `User`(user_id),
    CONSTRAINT chk_service_cost CHECK (cost IS NULL OR cost >= 0)
);

CREATE TABLE ServiceParts (
    part_id INT AUTO_INCREMENT PRIMARY KEY,
    service_id INT,
    part_name VARCHAR(100),
    part_cost DECIMAL(10,2),
    FOREIGN KEY (service_id) REFERENCES Service(service_id),
    CONSTRAINT chk_serviceparts_cost CHECK (part_cost IS NULL OR part_cost >= 0)
);

CREATE TABLE Loan (
    loan_id INT AUTO_INCREMENT PRIMARY KEY,
    customer_id INT,
    vehicle_id INT,
    amount DECIMAL(10,2),
    interest_rate DECIMAL(5,2),
    term INT,
    monthly_payment DECIMAL(10,2),
    approval_status VARCHAR(20),
    FOREIGN KEY (customer_id) REFERENCES Customer(customer_id),
    FOREIGN KEY (vehicle_id) REFERENCES Vehicle(vehicle_id),
    CONSTRAINT chk_loan_status CHECK (approval_status IN ('Pending','Approved','Rejected','Paid')),
    CONSTRAINT chk_loan_amount CHECK (amount IS NULL OR amount > 0),
    CONSTRAINT chk_loan_interest CHECK (interest_rate IS NULL OR interest_rate >= 0),
    CONSTRAINT chk_loan_term CHECK (term IS NULL OR term > 0),
    CONSTRAINT chk_loan_monthly CHECK (monthly_payment IS NULL OR monthly_payment > 0)
);

-- LoanPayment intentionally has no remaining_balance column; outstanding
-- balance is computed dynamically as Loan.amount - SUM(LoanPayment.amount)
-- to avoid two sources of truth.
CREATE TABLE LoanPayment (
    payment_id INT AUTO_INCREMENT PRIMARY KEY,
    loan_id INT,
    payment_date DATE,
    amount DECIMAL(10,2),
    payment_method VARCHAR(50),
    FOREIGN KEY (loan_id) REFERENCES Loan(loan_id),
    CONSTRAINT chk_loanpayment_amount CHECK (amount IS NULL OR amount > 0),
    CONSTRAINT chk_loanpayment_method CHECK (payment_method IN ('Cash','Credit Card','Check','Bank Transfer'))
);

-- Accounting.reference_type / reference_id link an entry back to its source
-- row (Sales.sale_id, Service.service_id, LoanPayment.payment_id) so the
-- audit trail is preserved. Polymorphic reference, so no FK constraint.
CREATE TABLE Accounting (
    transaction_id INT AUTO_INCREMENT PRIMARY KEY,
    type VARCHAR(50),
    amount DECIMAL(10,2),
    transaction_date DATE,
    department_id INT,
    reference_type VARCHAR(20),
    reference_id INT,
    FOREIGN KEY (department_id) REFERENCES Department(department_id),
    CONSTRAINT chk_accounting_type CHECK (type IN ('Sales','Service','Loan','Expense','Other'))
);

CREATE INDEX idx_department_name ON Department(name);
CREATE INDEX idx_department_division_active ON Department(division_id, active);

CREATE INDEX idx_user_name ON `User`(name);
CREATE INDEX idx_user_department ON `User`(department_id);
CREATE INDEX idx_user_role_active ON `User`(role_id, active);

CREATE INDEX idx_customer_name ON Customer(name);
CREATE INDEX idx_customer_email ON Customer(email);
CREATE INDEX idx_customerphone_customer ON CustomerPhone(customer_id);
CREATE INDEX idx_customerphone_phone ON CustomerPhone(phone);

CREATE INDEX idx_vehicle_make_model ON Vehicle(make, model);
CREATE INDEX idx_vehicle_year ON Vehicle(year);
CREATE INDEX idx_vehicle_status ON Vehicle(status);

CREATE INDEX idx_sales_date ON Sales(sale_date);
CREATE INDEX idx_sales_customer ON Sales(customer_id);
CREATE INDEX idx_sales_vehicle ON Sales(vehicle_id);
CREATE INDEX idx_sales_department ON Sales(department_id);

CREATE INDEX idx_service_date ON Service(service_date);
CREATE INDEX idx_service_customer ON Service(customer_id);
CREATE INDEX idx_service_vehicle ON Service(vehicle_id);
CREATE INDEX idx_service_type ON Service(service_type);

CREATE INDEX idx_loan_status ON Loan(approval_status);
CREATE INDEX idx_loan_customer ON Loan(customer_id);
CREATE INDEX idx_loan_vehicle ON Loan(vehicle_id);

CREATE INDEX idx_loanpayment_date ON LoanPayment(payment_date);
CREATE INDEX idx_loanpayment_loan ON LoanPayment(loan_id);

CREATE INDEX idx_accounting_date ON Accounting(transaction_date);
CREATE INDEX idx_accounting_type ON Accounting(type);
CREATE INDEX idx_accounting_department ON Accounting(department_id);
CREATE INDEX idx_accounting_reference ON Accounting(reference_type, reference_id);
