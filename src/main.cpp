#include <iostream>
#include <string>
#include <limits>

#include "InsuranceService.h"
#include "FileManager.h"
#include "Utils.h"
#include "services/IdGenerator.h"
using namespace std;


// ─────────────────────────────────────────────
// UI UTILITIES
// ─────────────────────────────────────────────
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pressEnter() {
    cout << "\nPress Enter to return to menu...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void showHeader(string title) {
    clearScreen();
    cout << ">>> " << title << " <<<\n";
    cout << string(title.length() + 8, '=') << "\n\n";
}

bool isValidEmail(const string& email) {
    return (email.find('@') != string::npos && email.find('.') != string::npos);
}

int getValidatedChoice() {
    int choice;
    while (!(cin >> choice)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a number: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return choice;
}

// ─────────────────────────────────────────────
// WELCOME SCREEN
// ─────────────────────────────────────────────
void welcomeScreen() {
    clearScreen();

    // Get current time
    time_t now = time(0);
    tm* lt = localtime(&now);
    char timeStr[64];
    strftime(timeStr, sizeof(timeStr), "%H:%M:%S  %d %b %Y", lt);

    cout << R"(
                    ___________
                   /           \
    ______________/   PREMIER    \______________
   |                                            |
   |   .-"""-.   AUTOCREST   .-"""-.            |
   |  /  ___  \   INSURANCE  /  ___  \          |
   | |  /   \  |            |  /   \  |         |
   |  \/     \/              \/     \/           |
   |__________________________________________|
          |   .----.    .----.   |
          |__/ .--. \__/ .--. \__|
            |_|    |_||_|    |_|
)";

    cout << "\n    A U T O M O B I L E   I N S U R A N C E   M A N A G E M E N T\n";
    cout << "    " << string(66, static_cast<char>(205)) << "\n\n";  // or use '='

    // Stats bar
    cout << "   +--------------------+--------------------+--------------------+\n";
    cout << "   |     POLICIES       |      CLAIMS        |     RENEWALS       |\n";

    cout << "   +--------------------+--------------------+--------------------+\n\n";

    // Menu box
    cout << "   +----------------------------------------------------------+\n";
    cout << "   |  -- MAIN MENU --                                         |\n";
    cout << "   |                                                          |\n";
    cout << "   |   1.  Staff Login          |\n";
    cout << "   |   2.  Customer Portal      |\n";

    cout << "   |   -------------------------------------------------------|\n";
    cout << "   |   0.  Exit                                               |\n";
    cout << "   +----------------------------------------------------------+\n\n";

    cout << "   Choice: ";
}
// ─────────────────────────────────────────────
// MANAGER MENU
// ─────────────────────────────────────────────
void managerMenu(InsuranceService& service, const Staff& loggedIn) {
    int choice;
    do {
        clearScreen();
        cout << "=== MANAGER DASHBOARD (" << loggedIn.name << ") ===\n";
        cout << "1 | View All Customers\n";
        cout << "2 | Customer Claim History\n";
        cout << "3 | All Inspection Reports\n";
        cout << "4 | Pending Claims\n";
        cout << "5 | Approve / Reject Claim\n";
        cout << "6 | New Customers by Month\n";
        cout << "0 | Logout\n";
        cout << "-----------------------------------\n";
        cout << "Selection: ";
        choice = getValidatedChoice();

        switch (choice) {
        case 1:
            showHeader("ALL CUSTOMERS");
            for (const auto& c : service.getAllCustomers())
               { 
                c.display();
                cout<<"-------"<<endl;
               }

            pressEnter();
            break;

        case 2: {
            showHeader("CUSTOMER CLAIM HISTORY");
            string cid;
            cout << "Enter Customer ID: "; getline(cin, cid);
            auto claims = service.getClaimsByCustomer(cid);
            if (claims.empty())
                cout << "No claims found for this customer.\n";
            else
                for (const auto& c : claims) 
                { 
                    c.display();
                    cout<<"------------"<<endl;
                }
            pressEnter();
            break;
        }

        case 3:
            showHeader("ALL INSPECTION REPORTS");
            for (const auto& i : service.getAllInspections())
                i.display();
            pressEnter();
            break;

        case 4:
            showHeader("PENDING CLAIMS");
            for (const auto& c : service.getPendingClaims())
                c.display();
            pressEnter();
            break;

        case 5: {
            showHeader("APPROVE / REJECT CLAIM");
            string claimId, note;
            cout << "Claim ID: "; getline(cin, claimId);

            if (service.inspectionExists(claimId)) {
                cout << "\n-- Inspection Report --\n";
                service.getInspectionByClaimId(claimId).display();
            }
            else {
                cout << "[!] No inspection report submitted yet for this claim.\n";
                pressEnter();
                break;
            }

            cout << "\n1. Approve  2. Reject\nChoice: ";
            int action = getValidatedChoice();
            cout << "Manager Note: "; getline(cin, note);

            if (action == 1)
                service.approveClaim(claimId, note);
            else
                service.rejectClaim(claimId, note);

            cout << "\nClaim updated successfully!\n";
            pressEnter();
            break;
        }

        case 6: {
            showHeader("NEW CUSTOMERS BY MONTH");
            string ym;
            cout << "Enter Year-Month (YYYY-MM): "; getline(cin, ym);
            auto list = service.reportNewCustomersByMonth(ym);
            if (list.empty())
                cout << "No new customers found for " << ym << ".\n";
            else
                for (const auto& c : list) c.display();
            pressEnter();
            break;
        }

        case 0:
            cout << "\nLogging out...\n";
            break;

        default:
            cout << "Invalid choice.\n";
            pressEnter();
        }
    } while (choice != 0);
}

// ─────────────────────────────────────────────
// SALESMAN MENU
// ─────────────────────────────────────────────
void salesmanMenu(InsuranceService& service, const Staff& loggedIn) {
    int choice;
    do {
        clearScreen();
        cout << "=== SALESMAN DASHBOARD (" << loggedIn.name << ") ===\n";
        cout << "1 | View Policies\n";
        cout << "0 | Logout\n";
        cout << "-----------------------------------\n";
        cout << "Selection: ";
        choice = getValidatedChoice();

        switch (choice) {

        case 1: {
            showHeader("ALL COMPANY POLICIES");
            cout << "1. All employees must enroll in insurance within 30 days of joining." << endl;
            cout << "2. Health insurance covers employee, spouse, and up to 2 children." << endl;
            cout << "3. Premiums are deducted monthly from salary." << endl;
            cout << "4. Claims must be submitted within 15 days of treatment." << endl;
            cout << "5. Pre-existing conditions are covered after 1 year of employment." << endl;
            cout << "6. Policy renewal is automatic unless opted out." << endl;
            cout << "7. Fraudulent claims will result in policy termination." << endl;
            cout << "========================================" << endl;
          
            break;
        }

        case 0:
            cout << "\nLogging out...\n";
            break;

        default:
            cout << "Invalid choice.\n";
            pressEnter();
        }
    } while (choice != 0);
}

// ─────────────────────────────────────────────
// SURVEYOR MENU
// ─────────────────────────────────────────────
void surveyorMenu(InsuranceService& service, const Staff& loggedIn) {
    int choice;
    do {
        clearScreen();
        cout << "=== SURVEYOR DASHBOARD (" << loggedIn.name << ") ===\n";
        cout << "1 | View Pending Claims\n";
        cout << "2 | Submit Inspection Report\n";
        cout << "0 | Logout\n";
        cout << "-----------------------------------\n";
        cout << "Selection: ";
        choice = getValidatedChoice();

        switch (choice) {
        case 1:
            showHeader("PENDING CLAIMS");
            for (const auto& c : service.getPendingClaims())
            {
                            c.display();
                            cout<<"--------------------"<<endl;
            }
            pressEnter();
            break;

        case 2: {
            showHeader("SUBMIT INSPECTION REPORT");
            string iid, claimId, date, report, workshopId, rec;
            double cost;
            cout << "Claim ID       : "; getline(cin, claimId);
            if (service.inspectionExists(claimId)) {
                cout << "[!] Inspection already submitted for this claim.\n";
                pressEnter(); break;
            }
            cout << "Inspection Date: "; getline(cin, date);
            cout << "Report Text    : "; getline(cin, report);
            cout << "Estimated Cost : "; cin >> cost;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Workshop ID    : "; getline(cin, workshopId);
            if (!service.isWorkshopRegistered(workshopId)) {
                cout << "[!] Workshop is not registered.\n";
                pressEnter(); break;
            }
            cout << "Recommendation : "; getline(cin, rec);
            iid=IdGenerator::nextInspectionId();
            cout<<"/nYour inspection id is:"<<iid;
            Inspection ins(iid, claimId, loggedIn.staffId, date, report, cost, workshopId, rec);
            service.submitInspection(ins);
            cout << "\nSuccess: Inspection submitted.\n";
            pressEnter();
            break;
        }

        case 0:
            cout << "\nLogging out...\n";
            break;

        default:
            cout << "Invalid choice.\n";
            pressEnter();
        }
    } while (choice != 0);
}

// ─────────────────────────────────────────────
// CUSTOMER PORTAL
// ─────────────────────────────────────────────
void customerPortal(InsuranceService& service) {
    clearScreen();
    cout << "=== CUSTOMER PORTAL ===\n";
    cout << "1 | Register as New Customer\n";
    cout << "2 | Existing Customer Login\n";
    cout << "0 | Back\n";
    cout << "Selection: ";
    int choice = getValidatedChoice();

    if (choice == 0) return;

    if (choice == 1) {
        // NEW CUSTOMER REGISTRATION
        showHeader("NEW CUSTOMER REGISTRATION");
        string id, name, phone, email, address;
        cout << "Name        : "; getline(cin, name);
        cout << "Phone       : "; getline(cin, phone);
        while (true) {
            cout << "Email       : "; getline(cin, email);
            if (isValidEmail(email)) break;
            cout << "[!] Invalid email. Must contain '@' and '.'\n";
        }
        cout << "Address     : "; getline(cin, address);
        string jdate = Utils::today();
        id=IdGenerator::nextCustomerId();
        Customer c(id, name, phone, email, address, jdate);
        service.addCustomer(c);
        cout << "\nSuccess: Welcome! Your Customer ID is " << id << ". Join Date: " << jdate << "\n";
        pressEnter();
        return;
    }

    if (choice == 2) {
        // EXISTING CUSTOMER
        showHeader("CUSTOMER LOGIN");
        string cid;
        cout << "Enter Your Customer ID: "; getline(cin, cid);
        if (!service.customerExists(cid)) {
            cout << "[!] Customer ID not found. Please register first.\n";
            pressEnter();
            return;
        }

        Customer loggedIn = service.getCustomer(cid);
        cout << "Welcome, " << loggedIn.name << "!\n";

        int c2;
        do {
            clearScreen();
            cout << "=== CUSTOMER MENU (" << loggedIn.name << ") ===\n";
            cout << "1 | Register Vehicle\n";
            cout << "2 | File Claim\n";
            cout << "3 | View My Claims\n";
            cout << "0 | Logout\n";
            cout << "-----------------------------------\n";
            cout << "Selection: ";
            c2 = getValidatedChoice();

            switch (c2) {
            case 1: {
                showHeader("REGISTER VEHICLE");
                string id, make, model, yearStr, plate, vType;
                cout << "Make        : "; getline(cin, make);
                cout << "Model       : "; getline(cin, model);
                cout << "Year        : "; getline(cin, yearStr);
                cout << "Plate No.   : "; getline(cin, plate);
                cout << "Type (Car/Motorcycle/Truck): "; getline(cin, vType);
                try {
                    id=IdGenerator::nextVehicleId();
                    Vehicle v(id, cid, make, model, stoi(yearStr), plate, vType);
                    service.addVehicle(v);
                    cout << "\nSuccess: Vehicle registered.\n";
                }
                catch (...) {
                    cout << "\n[!] Invalid year.\n";
                }
                pressEnter();
                break;
            }

            case 2: {
                showHeader("FILE CLAIM");
                string claimId, policyId, desc, date;
                double amount;
                cout << "Policy ID   : "; getline(cin, policyId);
                if (!service.policyExists(policyId)) {
                    cout << "[!] Policy not found.\n"; pressEnter(); break;
                }
                cout << "Description : "; getline(cin, desc);
                cout << "Claim Amount: "; 
                while (true) {//only integers allowed
                //rejects garbage input safely
                //prevents crash / infinite loop bugs

                    if (cin >> amount && amount > 0) {
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');

                        break;
                    }

                    cout << "[!] Invalid amount. Enter a positive integer.\n";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                }
                                
                
                date = Utils::today();
                claimId=IdGenerator::nextClaimId();
                Claim cl(claimId, policyId, cid, desc, date, amount);
                service.fileClaim(cl);
                cout << "\nSuccess: Claim filed on " << date << ".\n";
                break;
            }

            case 3: {
                showHeader("MY CLAIMS");
                auto claims = service.getClaimsByCustomer(cid);
                if (claims.empty())
                    cout << "No claims found.\n";
                else
                    for (const auto& cl : claims) 
                    {
                        cl.display();
                        cout<<"----------------"<<endl;
                    }
                pressEnter();
                break;
            }

            case 0:
                cout << "\nLogging out...\n";
                break;

            default:
                cout << "Invalid choice.\n";
                pressEnter();
            }
        } while (c2 != 0);
    }
}

// ─────────────────────────────────────────────
// MAIN
// ─────────────────────────────────────────────
int main() {
    FileManager::initDataFiles();
    InsuranceService service;


    int choice;
    do {
        welcomeScreen();
        choice = getValidatedChoice();

        if (choice == 0) break;

        if (choice == 1) {
            // STAFF LOGIN
            showHeader("STAFF LOGIN");
            string staffId, password;
            cout << "Staff ID : "; getline(cin, staffId);
            cout << "Password : "; getline(cin, password);

            Staff loggedIn = service.login(staffId, password);
            if (loggedIn.staffId.empty()) {
                cout << "\n[!] Invalid credentials.\n";
                pressEnter();
                continue;
            }

            cout << "\nWelcome, " << loggedIn.name << " (" << loggedIn.role << ")!\n";
            cout << "Press Enter to continue...";
            cin.get();

            if (loggedIn.role == "Manager")
                managerMenu(service, loggedIn);
            else if (loggedIn.role == "Salesman")
                salesmanMenu(service, loggedIn);
            else if (loggedIn.role == "Surveyor")
                surveyorMenu(service, loggedIn);
            else
                cout << "[!] Unknown role. Access denied.\n";

        }
        else if (choice == 2) {
            customerPortal(service);
        }

    } while (choice != 0);

    clearScreen();
    cout << "\nSaving data...\n";
    service.saveAll();
    cout << "Goodbye!\n";

    return 0;
}