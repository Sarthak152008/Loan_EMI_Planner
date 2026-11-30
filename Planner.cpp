
#include <iostream>
#include <string>
#include <cmath>
#include <iomanip>
#include <stdexcept>
#include <limits>

using namespace std;

// ==========================================
// 1. APPLICANT STRUCTURE
// ==========================================

struct Applicant {

    string name;
    int age;
    double monthlySalary;
    double existingObligations;

};


// ==========================================
// 2. EMI CALCULATOR CLASS
// ==========================================

class EMICalculator {

private:

    // Constant eligibility and interest rate values

    const double MAX_EMI_RATIO = 0.40;

    const double RATE_1 = 10.5;
    const double RATE_2 = 11.5;
    const double RATE_3 = 12.5;

    const double SLAB_1 = 500000;
    const double SLAB_2 = 2000000;

public:

    // Select interest rate according to loan amount

    double getInterestRate(double principal) {

        if (principal <= SLAB_1)
            return RATE_1;

        else if (principal <= SLAB_2)
            return RATE_2;

        else
            return RATE_3;
    }


    // OVERLOADING 1: NORMAL EMI

    double calculateEMI(double principal,
                        double annualRate,
                        int years) {

        double r = annualRate / (12 * 100);

        int n = years * 12;

        double factor = pow(1 + r, n);

        double emi = (principal * r * factor) / (factor - 1);

        return emi;
    }


    // OVERLOADING 2: EMI WITH PROCESSING FEE

    double calculateEMI(double principal,
                        double annualRate,
                        int years,
                        double processingFee) {

        double newPrincipal = principal + processingFee;

        return calculateEMI(newPrincipal, annualRate, years);
    }


    // OVERLOADING 3: EMI WITH MORATORIUM

    double calculateEMI(double principal,
                        double annualRate,
                        int years,
                        int moratoriumMonths) {

        int totalMonths = years * 12;

        if (moratoriumMonths >= totalMonths)
            throw invalid_argument(
                "Moratorium must be less than loan tenure."
            );

        double r = annualRate / (12 * 100);

        // Calculate outstanding amount after moratorium

        double newPrincipal =
            principal * pow(1 + r, moratoriumMonths);

        // Calculate remaining repayment months

        int remainingMonths =
            totalMonths - moratoriumMonths;

        double factor = pow(1 + r, remainingMonths);

        double emi = (newPrincipal * r * factor) / (factor - 1);

        return emi;
    }


    // CHECK LOAN ELIGIBILITY

    bool checkEligibility(Applicant a, double emi) {

        double maximumEMI =
            a.monthlySalary * MAX_EMI_RATIO;

        double availableEMI =
            maximumEMI - a.existingObligations;

        return (a.age >= 21 && a.age <= 60) && (availableEMI >= emi);
    }


    // CALCULATE AVAILABLE EMI CAPACITY

    double getAvailableEMI(Applicant a) {

        double maximumEMI =
            a.monthlySalary * MAX_EMI_RATIO;

        double availableEMI =
            maximumEMI - a.existingObligations;

        if (availableEMI < 0)
            return 0;

        return availableEMI;
    }


    // DISPLAY MAXIMUM EMI RATIO

    double getMaxRatio() const {

        return MAX_EMI_RATIO;
    }


    // GENERATE AMORTIZATION SCHEDULE

    void printSchedule(double principal,
                    double annualRate,
                    double emi,
                    int moratoriumMonths) {

        double r = annualRate / (12 * 100);

        double balance = principal;

        cout << "\n";
        cout << "=============== 12 MONTH AMORTIZATION SCHEDULE ===============\n";

        cout << left
            << setw(8) << "Month"
            << setw(15) << "Opening"
            << setw(13) << "EMI"
            << setw(13) << "Interest"
            << setw(13) << "Principal"
            << setw(15) << "Closing"
            << endl;

        cout << string(77, '-') << endl;

        for (int month = 1; month <= 12; month++) {

            double openingBalance = balance;

            double interest = balance * r;

            double payment = 0;

            double principalPaid = 0;

            // Moratorium period

            if (month <= moratoriumMonths) {

                payment = 0;

                principalPaid = 0;

                balance = balance + interest;

            }

            // Normal EMI repayment

            else {

                payment = emi;

                if (payment > balance + interest)
                    payment = balance + interest;

                principalPaid = payment - interest;

                balance = balance - principalPaid;

                if (balance < 0.01)
                    balance = 0;
            }

            cout << left
                << setw(8) << month
                << setw(15) << fixed << setprecision(2) << openingBalance
                << setw(13) << payment
                << setw(13) << interest
                << setw(13) << principalPaid
                << setw(15) << balance
                << endl;
        }

        cout << string(77, '-') << endl;
    }

};


// ==========================================
// 3. LOAN APPLICATION CLASS
// ==========================================

class LoanApplication {

private:

    Applicant applicant;

    EMICalculator calculator;

    double principal;
    int years;

    double annualRate;
    double emi;

    int choice;

    double processingFee;
    int moratoriumMonths;


    // INPUT VALIDATION FUNCTIONS

    double readDouble(string message) {

        double value;

        cout << message;

        if (!(cin >> value))
            throw invalid_argument("Please enter a valid number.");

        return value;
    }


    int readInt(string message) {

        int value;

        cout << message;

        if (!(cin >> value))
            throw invalid_argument("Please enter a valid integer.");

        return value;
    }


    void validatePositive(double value, string message) {

        if (value <= 0)
            throw invalid_argument(message);
    }


    // GET APPLICANT DETAILS

    void getApplicantDetails() {

        cout << "\n========== APPLICANT REGISTRATION ==========\n";

        cout << "Enter applicant name: ";

        getline(cin >> ws, applicant.name);

        if (applicant.name.empty())
            throw invalid_argument("Applicant name cannot be empty.");

        applicant.age = readInt("Enter age: ");

        validatePositive(
            applicant.age,
            "Age must be greater than zero."
        );

        applicant.monthlySalary =
            readDouble("Enter monthly salary: Rs. ");

        validatePositive(
            applicant.monthlySalary,
            "Salary must be greater than zero."
        );

        applicant.existingObligations =
            readDouble("Enter existing monthly obligations: Rs. ");

        if (applicant.existingObligations < 0)
            throw invalid_argument(
                "Existing obligations cannot be negative."
            );
    }


    // GET LOAN DETAILS

    void getLoanDetails() {

        cout << "\n========== LOAN DETAILS ==========\n";

        principal =
            readDouble("Enter loan amount: Rs. ");

        validatePositive(
            principal,
            "Loan amount must be greater than zero."
        );

        years = readInt("Enter loan tenure in years: ");

        validatePositive(
            years,
            "Loan tenure must be greater than zero."
        );

        if (years > 50)
            throw invalid_argument(
                "Loan tenure cannot exceed 50 years."
            );

        annualRate = calculator.getInterestRate(principal);

        cout << "\nSelected Interest Rate: " << annualRate << "% per annum\n";
    }


    // SELECT EMI CALCULATION METHOD

    void selectEMIMethod() {

        cout << "\n========== EMI CALCULATION METHOD ==========\n";

        cout << "1. Normal EMI\n";
        cout << "2. EMI with Processing Fee\n";
        cout << "3. EMI with Moratorium\n";

        choice = readInt("Enter your choice: ");

        if (choice < 1 || choice > 3)
            throw invalid_argument("Invalid menu choice.");

        processingFee = 0;

        moratoriumMonths = 0;


        // METHOD 1: NORMAL EMI

        if (choice == 1) {

            emi = calculator.calculateEMI(
                principal,
                annualRate,
                years
            );
        }


        // METHOD 2: PROCESSING FEE

        else if (choice == 2) {

            processingFee =
                readDouble("Enter processing fee: Rs. ");

            if (processingFee < 0)
                throw invalid_argument(
                    "Processing fee cannot be negative."
                );

            emi = calculator.calculateEMI(
                principal,
                annualRate,
                years,
                processingFee
            );
        }


        // METHOD 3: MORATORIUM

        else if (choice == 3) {

            moratoriumMonths =
                readInt("Enter moratorium months: ");

            if (moratoriumMonths < 0)
                throw invalid_argument(
                    "Moratorium cannot be negative."
                );

            if (moratoriumMonths >= years * 12)
                throw invalid_argument(
                    "Moratorium must be less than total loan months."
                );

            emi = calculator.calculateEMI(
                principal,
                annualRate,
                years,
                moratoriumMonths
            );
        }
    }


    // DISPLAY FINAL RESULT

    void displayResult() {

        cout << fixed << setprecision(2);

        cout << "\n========== LOAN APPLICATION RESULT ==========\n";

        cout << "Applicant Name: " << applicant.name << endl;

        cout << "Age: " << applicant.age << endl;

        cout << "Monthly Salary: Rs. " << applicant.monthlySalary << endl;

        cout << "Existing Obligations: Rs. " << applicant.existingObligations << endl;

        cout << "Loan Amount: Rs. " << principal << endl;

        cout << "Annual Interest Rate: " << annualRate << "%" << endl;

        cout << "Tenure: " << years << " years" << endl;

        cout << "Monthly EMI: Rs. " << emi << endl;

        if (choice == 2) {

            cout << "Processing Fee: Rs. " << processingFee << endl;
        }

        if (choice == 3) {

            cout << "Moratorium Period: " << moratoriumMonths << " months" << endl;
        }

        cout << "Maximum EMI Ratio: " << calculator.getMaxRatio() * 100 << "%" << endl;

        cout << "Available EMI Capacity: Rs. " << calculator.getAvailableEMI(applicant) << endl;


        // CHECK ELIGIBILITY

        if (calculator.checkEligibility(applicant, emi)) {

            cout << "\nAPPLICATION STATUS: LOAN ELIGIBLE\n";

            // Include processing fee in schedule principal

            double schedulePrincipal = principal;

            if (choice == 2)
                schedulePrincipal += processingFee;

            calculator.printSchedule(
                schedulePrincipal,
                annualRate,
                emi,
                moratoriumMonths
            );

        }

        else {

            cout << "\nAPPLICATION STATUS: LOAN NOT ELIGIBLE\n";

            if (applicant.age < 21 || applicant.age > 60)
                cout << "Reason: Age criteria not satisfied.\n";

            if (calculator.getAvailableEMI(applicant) < emi)
                cout << "Reason: Insufficient EMI capacity.\n";
        }
    }


public:

    // MAIN APPLICATION FUNCTION

    void run() {

        getApplicantDetails();

        getLoanDetails();

        selectEMIMethod();

        displayResult();
    }

};


// ==========================================
// 4. MAIN FUNCTION
// ==========================================

int main() {

    try {

        LoanApplication application;

        application.run();

    }

    catch (const exception& e) {

        cout << "\nERROR: " << e.what() << endl;

        cout << "Please restart the application with valid inputs.\n";
    }

    return 0;
}

