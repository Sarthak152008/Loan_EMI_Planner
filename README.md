# Loan EMI Eligibility & Amortization Planner

### C++ Console-Based Banking Application

**Developed by:** Sarthak Gautam  
**Branch:** B.Tech – Computer Science & Engineering  
**Language:** C++  
**Project Type:** Banking / Financial Application

---

## 1. Project Overview

The **Loan EMI Eligibility & Amortization Planner** is a console-based banking application developed using C++.

The application calculates monthly loan installments (EMI), checks applicant eligibility based on income and existing financial obligations, and generates a month-wise loan repayment schedule for the first 12 months.

It also supports EMI calculations with processing fees and moratorium periods.

This project demonstrates Object-Oriented Programming, function overloading, constant members, structures, mathematical calculations, and exception handling.

## 2. Problem Statement

Calculating loan EMI and checking loan eligibility manually can be difficult and time-consuming.

A borrower needs to understand:

- How much EMI they need to pay every month.
- How much interest will be charged.
- Whether their monthly income is sufficient.
- How much principal is repaid every month.
- How the outstanding loan balance decreases over time.

This project automates these calculations through a simple C++ console application.

## 3. Project Objectives

- Calculate monthly EMI using the standard EMI formula.
- Implement function overloading for different EMI calculations.
- Calculate EMI with processing fees.
- Calculate EMI with a moratorium period.
- Apply interest-rate slabs using constant members.
- Check loan eligibility using age, salary, and existing obligations.
- Generate a 12-month amortization schedule.
- Handle invalid inputs using exception handling.

## 4. Main Features

| Feature | Description |
|---|---|
| Normal EMI | Calculates EMI using principal, interest rate and tenure. |
| Processing Fee EMI | Calculates EMI after adding the processing fee to the principal. |
| Moratorium EMI | Calculates EMI after a temporary repayment pause. |
| Interest Slabs | Selects an illustrative interest rate based on loan amount. |
| Eligibility Check | Checks age and available EMI capacity. |
| Amortization Schedule | Displays the first 12 months of loan repayment. |
| Exception Handling | Handles invalid inputs and calculation errors. |

## 5. Technologies and Libraries Used

### Programming Language
- C++

### Libraries

| Library | Purpose |
|---|---|
| `<iostream>` | Input and output operations |
| `<string>` | Handling applicant names |
| `<cmath>` | Mathematical calculations using `pow()` |
| `<iomanip>` | Formatting EMI and financial values |
| `<stdexcept>` | Handling invalid arguments |
| `<limits>` | Numeric limits |

## 6. C++ Concepts Used

### 1. Structure

`struct Applicant` stores applicant information:

- Name
- Age
- Monthly salary
- Existing monthly obligations

### 2. Classes and Objects

The project uses two main classes:

**EMICalculator**
- Calculates EMI.
- Selects interest rates.
- Checks eligibility.
- Generates amortization schedules.

**LoanApplication**
- Takes user input.
- Controls application workflow.
- Calls EMI calculation functions.
- Displays results.

### 3. Function Overloading

Function overloading allows multiple functions to have the same name but different parameter lists.

This project implements three overloaded functions:

```cpp
calculateEMI(principal, rate, years);

calculateEMI(principal, rate, years, processingFee);

calculateEMI(principal, rate, years, moratoriumMonths);
```

The compiler selects the appropriate function according to the argument types.

### 4. Constant Members

The `const` keyword is used for fixed project values.

Examples:

```cpp
MAX_EMI_RATIO = 0.40;

RATE_1 = 10.5;
RATE_2 = 11.5;
RATE_3 = 12.5;
```

These values represent illustrative project rules.

### 5. Exception Handling

The project uses:

- `try`
- `throw`
- `catch`

These handle invalid inputs and prevent calculations from continuing with incorrect financial values.

## 7. Interest Rate Slabs

The application selects an annual interest rate according to the principal amount.

| Loan Amount | Annual Interest Rate |
|---|---:|
| Up to ₹5,00,000 | 10.5% |
| Above ₹5,00,000 up to ₹20,00,000 | 11.5% |
| Above ₹20,00,000 | 12.5% |

**Note:** These are illustrative rates used for academic demonstration, not actual bank interest rates.

---

# 8. Financial Formulas

## 8.1 Monthly Interest Rate

Convert the annual interest rate into a monthly decimal rate.

```text
r = R / (12 × 100)
```

Where:

- R = Annual interest rate
- r = Monthly interest rate

Example:

```text
R = 10.5%

r = 10.5 / 1200

r = 0.00875
```

## 8.2 Total Number of Months

```text
n = T × 12
```

Where:

- T = Loan tenure in years
- n = Total number of monthly installments

Example:

```text
T = 5 years

n = 5 × 12 = 60 months
```

## 8.3 Standard EMI Formula

The project uses the reducing-balance EMI formula.

\[
EMI = \frac{P \times r \times (1+r)^n}{(1+r)^n-1}
\]

Where:

- P = Principal amount
- r = Monthly interest rate
- n = Total number of monthly installments

For zero interest:

```text
EMI = P / n
```

## 8.4 EMI with Processing Fee

```text
Adjusted Principal = P + F
```

Where:

- P = Original principal
- F = Processing fee

The standard EMI formula is then applied to the adjusted principal.

**Project assumption:** The processing fee is added to the principal. Actual banks may charge it separately.

## 8.5 EMI with Moratorium

During the moratorium period, no regular EMI is paid in this model. Interest is added to the outstanding balance.

```text
Adjusted Principal = P × (1 + r)^m
```

```text
Remaining Months = n - m
```

The revised EMI is calculated using:

\[
EMI = \frac{A \times r \times (1+r)^{n-m}}{(1+r)^{n-m}-1}
\]

Where:

- A = Adjusted principal
- m = Moratorium months
- n = Original total months
- r = Monthly interest rate

The moratorium must be shorter than the total loan tenure.

## 8.6 Maximum EMI Capacity

The project uses a sample income ratio of 40%.

```text
Maximum EMI Capacity = Monthly Salary × 0.40
```

Example:

```text
Monthly Salary = ₹50,000

Maximum EMI Capacity = 50,000 × 0.40

Maximum EMI Capacity = ₹20,000
```

## 8.7 Available EMI Capacity

```text
Available EMI Capacity =
Maximum EMI Capacity - Existing Obligations
```

Example:

```text
Maximum EMI Capacity = ₹20,000

Existing Obligations = ₹5,000

Available EMI Capacity = ₹15,000
```

## 8.8 Loan Eligibility

The applicant is considered eligible under the project's sample rules if:

1. Age is between 21 and 60 years.
2. Available EMI capacity is positive.
3. Proposed EMI is less than or equal to available EMI capacity.

These are educational assumptions, not universal bank eligibility rules.

## 8.9 Monthly Interest Calculation

```text
Monthly Interest = Opening Balance × r
```

## 8.10 Principal Repayment

```text
Principal Repaid = EMI - Monthly Interest
```

## 8.11 Closing Balance

```text
Closing Balance = Opening Balance - Principal Repaid
```

## 8.12 Next Month Opening Balance

```text
Next Opening Balance = Previous Closing Balance
```

During moratorium:

```text
Closing Balance = Opening Balance + Monthly Interest
```

---

# 9. How the Program Works

The complete program follows this workflow:

1. Start the application.
2. Create a `LoanApplication` object.
3. Enter applicant details.
4. Enter monthly salary and existing obligations.
5. Enter loan principal and tenure.
6. Select the applicable interest rate.
7. Choose an EMI calculation method.
8. Call the corresponding overloaded `calculateEMI()` function.
9. Calculate the monthly EMI.
10. Check loan eligibility.
11. If eligible, generate the first 12 months of the amortization schedule.
12. Display the final result.
13. Handle invalid inputs through exception handling.

---

# 10. How to Install and Run

## Requirements

- Windows, Linux or macOS
- C++ compiler (GCC / MinGW)
- VS Code or any C++ IDE

## Step 1: Create Project Folder

Create a folder:

```text
Loan_EMI_Planner
```

## Step 2: Create Source File

Inside the folder, create:

```text
main.cpp
```

Paste the complete C++ project source code into this file.

## Step 3: Open Terminal

Open the terminal inside the project directory.

## Step 4: Compile the Program

```bash
g++ -std=c++11 main.cpp -o loan
```

## Step 5: Run the Program

**Windows:**

```bash
.\loan.exe
```

**Linux / macOS:**

```bash
./loan
```

---

# 11. How to Use the Application

When the program starts:

1. Enter applicant name.
2. Enter applicant age.
3. Enter monthly salary.
4. Enter existing monthly obligations.
5. Enter loan principal.
6. Enter loan tenure in years.
7. Select one of the three EMI calculation methods.

### Available Options

```text
1. Normal EMI Calculation

2. EMI with Processing Fee

3. EMI with Moratorium
```

For option 2, enter the processing fee.

For option 3, enter the moratorium duration in months.

The application calculates EMI and checks eligibility. If the applicant is eligible, the first 12 months of the repayment schedule are displayed.

---

# 12. Sample Input and Expected Output

### Sample Applicant Details

```text
Name: Rahul

Age: 25

Monthly Salary: 50000

Existing Obligations: 5000

Loan Principal: 500000

Loan Tenure: 5 Years

Calculation Method: 1
```

### Expected Calculation

```text
Annual Interest Rate: 10.5%

Monthly Interest Rate: 0.00875

Total Months: 60

Calculated EMI: ₹10,746.95

Maximum EMI Capacity: ₹20,000

Available EMI Capacity: ₹15,000

Eligibility Status: ELIGIBLE
```

### Sample Amortization Schedule

| Month | Opening Balance | Interest | Principal Repaid | Closing Balance |
|---:|---:|---:|---:|---:|
| 1 | 500000.00 | 4375.00 | 6371.95 | 493628.05 |
| 2 | 493628.05 | 4319.25 | 6427.70 | 487200.35 |
| 3 | 487200.35 | 4263.00 | 6483.95 | 480716.40 |

The application displays up to 12 months.

---

# 13. Input Validation and Exception Handling

The project validates the following inputs:

| Input | Validation |
|---|---|
| Principal | Must be greater than zero |
| Salary | Must be greater than zero |
| Tenure | Must be greater than zero |
| Existing Obligations | Must be zero or positive |
| Processing Fee | Must be zero or positive |
| Moratorium | Must be zero or positive and shorter than total tenure |
| Age | Outside 21–60 means ineligible |
| Menu Option | Must be a valid option |

If an invalid value is entered, the application throws an exception and displays an error message.

---

# 14. Testing Scenarios

| Test Case | Input | Expected Result |
|---|---|---|
| Valid loan | Positive principal and tenure | EMI calculated |
| Zero principal | Principal = 0 | Invalid input |
| Negative salary | Salary < 0 | Invalid input |
| Zero processing fee | Fee = 0 | Valid calculation |
| Negative processing fee | Fee < 0 | Invalid input |
| Zero moratorium | Moratorium = 0 | Normal repayment |
| Excessive moratorium | Moratorium ≥ total months | Invalid input |
| Age below minimum | Age = 18 | Ineligible |
| Low income | Available EMI below proposed EMI | Ineligible |
| Invalid menu | Incorrect option | Error handled |

---

# 15. Project Limitations and Assumptions

- This is an educational banking application, not a real loan approval system.
- Interest rates are illustrative values.
- The maximum EMI ratio is assumed to be 40%.
- Age eligibility is assumed to be 21–60 years.
- Processing fees are added to principal in this simplified model.
- Moratorium interest is compounded monthly.
- The application displays only the first 12 months of repayment.
- Credit score, employment stability, collateral and actual lender policies are not evaluated.

Actual loan terms and eligibility depend on the bank or financial institution.

---

# 16. Viva Questions and Answers

**Q1. What is EMI?**

EMI stands for Equated Monthly Installment. It is the fixed monthly payment made by a borrower to repay a loan.

**Q2. What is the reducing-balance method?**

Interest is calculated on the outstanding principal amount. As the principal decreases, the interest portion generally decreases.

**Q3. Why is the pow() function used?**

The EMI formula contains an exponential term, so pow() from the cmath library is used.

**Q4. What is function overloading?**

Function overloading allows multiple functions to have the same name but different parameter lists.

**Q5. Why are constant members used?**

Constant members protect fixed values such as interest rates and the maximum EMI ratio from modification.

**Q6. What is a moratorium?**

A moratorium is a temporary pause in regular loan repayment. Interest may continue to accumulate during this period.

**Q7. What is amortization?**

Amortization is the process of repaying a loan gradually through periodic payments.

**Q8. Why is exception handling used?**

It helps detect invalid inputs and display meaningful error messages.

**Q9. What is the difference between principal and interest?**

Principal is the borrowed amount, while interest is the cost charged for borrowing that amount.

**Q10. Which C++ library is used for mathematical calculations?**

The `<cmath>` library is used for mathematical functions such as pow().

---

# 17. Future Enhancements

The project can be improved by adding:

- Complete loan repayment schedule.
- Total interest and total payment calculation.
- File handling to save applicant records.
- Multiple loan types.
- GUI-based interface.
- Database connectivity using MySQL.
- Real bank interest-rate integration.
- PDF generation of loan reports.

---

# 18. Conclusion

The Loan EMI Eligibility & Amortization Planner demonstrates how C++ programming can be applied to a practical banking problem.

It combines financial mathematics with Object-Oriented Programming concepts such as classes, objects, structures, function overloading, constant members and exception handling.

The application calculates EMI, checks sample loan eligibility and generates a repayment schedule.

This project provides practical experience in software development, financial calculations and C++ programming.

---

**Developed by: Sarthak Gautam**  
**B.Tech – Computer Science & Engineering**  
**Project: Loan EMI Eligibility & Amortization Planner**
