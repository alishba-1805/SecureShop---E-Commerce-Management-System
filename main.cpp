// ============================================================
//  SecureShop — E-Commerce Management System
//  Main Entry Point & Shared Utility Functions
//  Programming Fundamentals Project (C++ — No OOP / No DS)
// ============================================================

#include "main.h"
using namespace std;

// ============================================================
//  SHARED CONSTANTS
// ============================================================
const int CIPHER_SHIFT = 3;  // Caesar cipher shift for password encryption

// ============================================================
//  UTILITY: Screen Management
// ============================================================
void clear_screen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause_screen()
{
    cout << "\n\tPress Enter to continue...";
    cin.ignore();
    cin.get();
}

// ============================================================
//  UTILITY: Formatted Output Helpers
// ============================================================
void print_header(const char* title)
{
    cout << "\n";
    cout << "\t+=====================================================+\n";
    cout << "\t|";
    // Center the title inside 53-char-wide box
    int len = strlen(title);
    int padding = (53 - len) / 2;
    for (int i = 0; i < padding; i++) cout << " ";
    cout << title;
    for (int i = 0; i < 53 - len - padding; i++) cout << " ";
    cout << "|\n";
    cout << "\t+=====================================================+\n";
}

void print_separator()
{
    cout << "\t+-----------------------------------------------------+\n";
}

void print_menu_item(int number, const char* text)
{
    cout << "\t|  " << number << ". ";
    cout << left << setw(48) << text;
    cout << "|\n";
}

// ============================================================
//  UTILITY: Input Validation
// ============================================================
bool get_valid_int(int &value, const char* prompt)
{
    cout << "\t" << prompt;
    cin >> value;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\t[!] Invalid input. Please enter a number.\n";
        return false;
    }
    return true;
}

bool get_valid_double(double &value, const char* prompt)
{
    cout << "\t" << prompt;
    cin >> value;
    if (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "\t[!] Invalid input. Please enter a number.\n";
        return false;
    }
    return true;
}

#ifdef _WIN32
#include <conio.h>
#endif

void get_valid_string(char* buffer, int maxLen, const char* prompt)
{
    cout << "\t" << prompt;
    char temp[256];
    cin >> temp;
    strncpy(buffer, temp, maxLen - 1);
    buffer[maxLen - 1] = '\0';
}

// ============================================================
//  UTILITY: Password Masking (shows * on screen)
// ============================================================
void mask_password(char* buffer, int maxLen)
{
    // Simple approach: read normally since true masking requires OS-specific APIs
    // On Windows, we can use _getch() for character-by-character input
    int i = 0;
    char ch;
    while (i < maxLen - 1) {
#ifdef _WIN32
        ch = _getch();
#else
        cin.get(ch);
#endif
        if (ch == '\r' || ch == '\n') break;
        if (ch == '\b' && i > 0) {   // Backspace handling
            i--;
            cout << "\b \b";
            continue;
        }
        if (ch == '\b') continue;
        buffer[i] = ch;
        cout << '*';
        i++;
    }
    buffer[i] = '\0';
    cout << endl;
}

// ============================================================
//  UTILITY: Password Strength Validation
// ============================================================
bool validate_password_strength(const char* password)
{
    int len = strlen(password);
    if (len < 6) {
        cout << "\t[!] Password must be at least 6 characters long.\n";
        return false;
    }

    bool hasDigit = false, hasLetter = false;
    for (int i = 0; i < len; i++) {
        if (password[i] >= '0' && password[i] <= '9') hasDigit = true;
        if ((password[i] >= 'a' && password[i] <= 'z') ||
            (password[i] >= 'A' && password[i] <= 'Z')) hasLetter = true;
    }

    if (!hasDigit || !hasLetter) {
        cout << "\t[!] Password must contain at least one letter and one digit.\n";
        return false;
    }
    return true;
}

// ============================================================
//  UTILITY: Simple Caesar Cipher (PF-level encryption)
// ============================================================
void simple_encrypt(char* text, int shift)
{
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'a' && text[i] <= 'z')
            text[i] = 'a' + (text[i] - 'a' + shift) % 26;
        else if (text[i] >= 'A' && text[i] <= 'Z')
            text[i] = 'A' + (text[i] - 'A' + shift) % 26;
        else if (text[i] >= '0' && text[i] <= '9')
            text[i] = '0' + (text[i] - '0' + shift) % 10;
    }
}

void simple_decrypt(char* text, int shift)
{
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'a' && text[i] <= 'z')
            text[i] = 'a' + (text[i] - 'a' - shift + 26) % 26;
        else if (text[i] >= 'A' && text[i] <= 'Z')
            text[i] = 'A' + (text[i] - 'A' - shift + 26) % 26;
        else if (text[i] >= '0' && text[i] <= '9')
            text[i] = '0' + (text[i] - '0' - shift + 10) % 10;
    }
}

// ============================================================
//  UTILITY: Activity Logging with Timestamp
// ============================================================
void log_activity(const char* username, const char* action)
{
    ofstream logFile("ActivityLogs.txt", ios::app);
    if (!logFile) return;

    time_t now = time(0);
    char* dt = ctime(&now);
    // Remove newline from ctime
    int len = strlen(dt);
    if (len > 0 && dt[len - 1] == '\n') dt[len - 1] = '\0';

    logFile << "[" << dt << "] User: " << username << " | Action: " << action << endl;
    logFile.close();
}

// ============================================================
//  UTILITY: OTP Generation & Verification (shared by all modules)
// ============================================================
void generate_otp()
{
    srand(time(0));
    int otp = 100000 + rand() % 900000;  // Always 6-digit OTP

    ofstream otpFile("otp.txt");
    if (!otpFile) {
        cout << "\t[!] Error: Could not save OTP.\n";
        return;
    }
    otpFile << otp;
    otpFile.close();
    cout << "\t[*] A 6-digit OTP has been generated and stored.\n";
    cout << "\t    (Check otp.txt for the code)\n";
}

bool verify_otp()
{
    int enteredOtp, storedOtp;
    cout << "\tEnter the OTP: ";
    cin >> enteredOtp;

    ifstream otpFile("otp.txt");
    if (!otpFile) {
        cout << "\t[!] Error: Could not read OTP file.\n";
        return false;
    }
    otpFile >> storedOtp;
    otpFile.close();

    if (enteredOtp == storedOtp) {
        return true;
    }
    return false;
}

// ============================================================
//  UTILITY: Display Products from File (shared by all modules)
// ============================================================
void display_products_from_file()
{
    ifstream inFile("product.txt");
    if (!inFile) {
        cout << "\t[!] Error: Unable to open product file!\n";
        return;
    }

    // Count lines for dynamic allocation
    int product_count = 0;
    char temp_line[300];
    while (inFile.getline(temp_line, 300)) {
        if (strlen(temp_line) > 0) product_count++;
    }
    inFile.clear();
    inFile.seekg(0);

    if (product_count == 0) {
        cout << "\t[!] No products found in inventory.\n";
        inFile.close();
        return;
    }

    // Dynamic memory allocation for product data
    int*    fileIds    = new int[product_count];
    double* filePrices = new double[product_count];
    int*    fileStocks = new int[product_count];
    char**  fileNames  = new char*[product_count];
    char**  fileCats   = new char*[product_count];

    for (int i = 0; i < product_count; i++) {
        fileNames[i] = new char[50];
        fileCats[i]  = new char[50];
    }

    // Read data
    int index = 0;
    char tempNameStr[50];
    char tempCatStr[50];
    while (index < product_count &&
           inFile >> fileIds[index] >> tempNameStr >> filePrices[index]
                  >> fileStocks[index] >> tempCatStr) {
        strcpy(fileNames[index], tempNameStr);
        strcpy(fileCats[index], tempCatStr);
        index++;
    }
    inFile.close();

    // Display formatted table
    cout << "\n\t+------+----------------------+------------+--------+---------------+\n";
    cout << "\t| ID   | Name                 | Price      | Stock  | Category      |\n";
    cout << "\t+------+----------------------+------------+--------+---------------+\n";

    for (int i = 0; i < index; i++) {
        cout << "\t| " << setw(4) << fileIds[i]
             << " | " << setw(20) << left << fileNames[i]
             << " | " << setw(10) << right << fixed << setprecision(2) << filePrices[i]
             << " | " << setw(6)  << fileStocks[i]
             << " | " << setw(13) << left << fileCats[i]
             << " |" << endl;
    }
    cout << "\t+------+----------------------+------------+--------+---------------+\n";
    cout << "\t  Total Products: " << index << endl;

    // Free memory
    for (int i = 0; i < product_count; i++) {
        delete[] fileNames[i];
        delete[] fileCats[i];
    }
    delete[] fileIds;
    delete[] filePrices;
    delete[] fileStocks;
    delete[] fileNames;
    delete[] fileCats;
}

// ============================================================
//  UTILITY: Bubble Sort for Products (PF-level sorting)
// ============================================================
void sort_products_by_price(int ids[], char names[][50], double prices[],
                            int stocks[], char categories[][50], int count, bool ascending)
{
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            bool shouldSwap = ascending ? (prices[j] > prices[j+1]) : (prices[j] < prices[j+1]);
            if (shouldSwap) {
                // Swap all parallel arrays
                int tempId = ids[j]; ids[j] = ids[j+1]; ids[j+1] = tempId;
                double tempP = prices[j]; prices[j] = prices[j+1]; prices[j+1] = tempP;
                int tempS = stocks[j]; stocks[j] = stocks[j+1]; stocks[j+1] = tempS;

                char tempN[50], tempC[50];
                strcpy(tempN, names[j]); strcpy(names[j], names[j+1]); strcpy(names[j+1], tempN);
                strcpy(tempC, categories[j]); strcpy(categories[j], categories[j+1]); strcpy(categories[j+1], tempC);
            }
        }
    }
}

void sort_products_by_name(int ids[], char names[][50], double prices[],
                           int stocks[], char categories[][50], int count)
{
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (strcmp(names[j], names[j+1]) > 0) {
                int tempId = ids[j]; ids[j] = ids[j+1]; ids[j+1] = tempId;
                double tempP = prices[j]; prices[j] = prices[j+1]; prices[j+1] = tempP;
                int tempS = stocks[j]; stocks[j] = stocks[j+1]; stocks[j+1] = tempS;

                char tempN[50], tempC[50];
                strcpy(tempN, names[j]); strcpy(names[j], names[j+1]); strcpy(names[j+1], tempN);
                strcpy(tempC, categories[j]); strcpy(categories[j], categories[j+1]); strcpy(categories[j+1], tempC);
            }
        }
    }
}

// ============================================================
//  MAIN PROGRAM — Application Banner & Navigation
// ============================================================
int main()
{
    // Print application banner
    cout << "\n";
    cout << "\t ######  ######  #####  #    #  #####   ######\n";
    cout << "\t #       #       #      #    #  #    #  #     \n";
    cout << "\t ######  ####    #      #    #  #####   ####  \n";
    cout << "\t      #  #       #      #    #  #  #    #     \n";
    cout << "\t ######  ######  #####  ######  #    #  ######\n";
    cout << "\n";
    cout << "\t  ######  #    #   ####   #####\n";
    cout << "\t  #       #    #  #    #  #    #\n";
    cout << "\t  ######  ######  #    #  #####\n";
    cout << "\t       #  #    #  #    #  #\n";
    cout << "\t  ######  #    #   ####   #\n";
    cout << "\n";

    log_activity("SYSTEM", "Application started");

    char choice;
    do {
        print_header("SECURESHOP - E-COMMERCE SYSTEM");
        print_separator();
        print_menu_item(1, "Home Page");
        print_menu_item(2, "Login Portal");
        print_menu_item(3, "About Us");
        print_menu_item(4, "Contact Us");
        print_menu_item(5, "Exit");
        print_separator();
        cout << "\t  Select an option: ";
        cin >> choice;

        switch (choice) {
            case '1': {
                clear_screen();
                print_header("HOME PAGE");
                cout << "\n\tSecureShop is a simulated e-commerce platform developed to\n"
                     << "\tprovide a hands-on learning experience for cybersecurity\n"
                     << "\tstudents of the Programming Fundamentals course.\n\n"
                     << "\tThe platform offers a variety of features that mirror a\n"
                     << "\treal-world shopping experience, with a specific focus on\n"
                     << "\tdata security, access control, and secure transaction\n"
                     << "\tprocessing.\n\n"
                     << "\tThis platform supports three main user roles:\n"
                     << "\t  * Customers  — Browse, purchase, and manage products\n"
                     << "\t  * Employees  — Manage inventory and support requests\n"
                     << "\t  * Admins     — Full system control and monitoring\n\n"
                     << "\tEach role is equipped with specific functionalities tailored\n"
                     << "\tto their responsibilities, enabling a comprehensive simulation\n"
                     << "\tof an online shopping environment with cybersecurity focus.\n";
                print_separator();
                break;
            }
            case '2': {
                char loginChoice;
                do {
                    clear_screen();
                    print_header("LOGIN PORTAL");
                    print_separator();
                    print_menu_item(1, "Admin Login");
                    print_menu_item(2, "Employee Login");
                    print_menu_item(3, "Customer Login");
                    print_menu_item(4, "Back to Main Menu");
                    print_separator();
                    cout << "\t  Select an option: ";
                    cin >> loginChoice;

                    switch (loginChoice) {
                        case '1': adminlogin();    break;
                        case '2': employeelogin(); break;
                        case '3': customerlogin(); break;
                        case '4': cout << "\t  Returning to main menu...\n"; break;
                        default:  cout << "\t  [!] Invalid choice. Try again.\n"; break;
                    }
                } while (loginChoice != '4');
                break;   // FIX: Added missing break (was Bug #1)
            }
            case '3': {
                clear_screen();
                print_header("ABOUT US");
                cout << "\n\tThe goal of SecureShop is to simulate an e-commerce system\n"
                     << "\tthat integrates strong cybersecurity measures using core\n"
                     << "\tprogramming concepts including:\n\n"
                     << "\t  * Operators & Selection Structures\n"
                     << "\t  * Repetition Structures (loops)\n"
                     << "\t  * Functions & Modular Design\n"
                     << "\t  * Arrays & File Handling\n"
                     << "\t  * Pointers & Dynamic Memory Allocation\n\n"
                     << "\tSecureShop is an offline shopping platform designed for\n"
                     << "\tcybersecurity students. Users can browse, purchase, and\n"
                     << "\tmanage products, while access controls ensure data\n"
                     << "\tconfidentiality and integrity.\n\n"
                     << "\tThe system integrates file handling, role-based access\n"
                     << "\tcontrol, inventory management, and customer support\n"
                     << "\tin a modular design.\n";
                print_separator();
                break;
            }
            case '4': {
                clear_screen();
                print_header("CONTACT US");
                cout << "\n\t  Email:   secureshop@support.com\n"
                     << "\t  Phone:   +92-XXX-XXXXXXX\n"
                     << "\t  GitHub:  github.com/alishba-1805\n"
                     << "\t  Hours:   Mon-Fri, 9:00 AM - 5:00 PM\n\n"
                     << "\t  For technical support, please submit a\n"
                     << "\t  support request through the Customer portal.\n";
                print_separator();
                break;
            }
            case '5': {
                log_activity("SYSTEM", "Application exited");
                cout << "\n\t  Thank you for using SecureShop!\n";
                cout << "\t  Goodbye.\n\n";
                break;
            }
            default:
                cout << "\t  [!] Invalid choice. Please try again.\n";
                break;
        }
    } while (choice != '5');

    return 0;
}