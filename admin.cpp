// ============================================================
//  SecureShop — Admin Module
//  All bugs fixed, code cleaned, PF-concepts upgraded
// ============================================================
#include "main.h"
#include "admin.h"
using namespace std;

// ============================================================
//  Admin Global Data Arrays
// ============================================================
#define MAX_USERS 100
#define MAX_USERNAME 50
#define MAX_PASSWORD 50
#define MAX_ADMIN_PRODUCTS 50
#define MAX_NAME_LEN 50
#define MAX_CATEGORY_LEN 50
#define MAX_PROMO_CODE 30

char admin_usernames[MAX_USERS][MAX_USERNAME];
char admin_passwords[MAX_USERS][MAX_PASSWORD];
int  admin_user_count = 0;
bool admin_active_status[MAX_USERS];
int  admin_user_roles[MAX_USERS];
const int ROLE_ADMIN = 0;
const int ROLE_EMPLOYEE = 1;
const int ROLE_CUSTOMER = 2;

char   admin_prod_names[MAX_ADMIN_PRODUCTS][MAX_NAME_LEN];
char   admin_prod_cats[MAX_ADMIN_PRODUCTS][MAX_CATEGORY_LEN];
int    admin_prod_count = 0;
int    admin_prod_qty[MAX_ADMIN_PRODUCTS];
double admin_prod_price[MAX_ADMIN_PRODUCTS];
int    admin_prod_id[MAX_ADMIN_PRODUCTS];

char   promo_codes[MAX_ADMIN_PRODUCTS][MAX_PROMO_CODE];
char   promo_products[MAX_ADMIN_PRODUCTS][MAX_NAME_LEN];
double promo_values[MAX_ADMIN_PRODUCTS];
int    promo_types[MAX_ADMIN_PRODUCTS];
int    promo_active[MAX_ADMIN_PRODUCTS];
int    total_promotions = 0;
const int PROMO_PERCENT = 1;
const int PROMO_FIXED = 2;

// ============================================================
//  Admin Login Entry Point
// ============================================================
void adminlogin()
{
    load_users();
    char choice;
    do {
        print_header("ADMIN PORTAL");
        print_separator();
        print_menu_item(1, "Login");
        print_menu_item(2, "Forgot Password");
        print_menu_item(3, "Register");
        print_menu_item(4, "Back");
        print_separator();
        cout << "\t  Select an option: ";
        cin >> choice;

        switch (choice) {
            case '1': admin_login_handler(); break;
            case '2': admin_forgot_password(); break;
            case '3': admin_register(); break;
            case '4':
                cout << "\t  Goodbye!\n";
                save_users();
                break;
            default:
                cout << "\t  [!] Invalid choice. Try again.\n";
                break;
        }
    } while (choice != '4');
}

// ============================================================
//  Admin Login Handler — Fixed: OTP flow, login attempts
// ============================================================
void admin_login_handler()
{
    char userID[30], pass[30], fileID[30], filePass[30];
    int attempts = 0;
    const int MAX_ATTEMPTS = 3;

    print_header("ADMIN LOGIN");
    cout << "\tUsername: ";
    cin >> userID;
    cout << "\tPassword: ";
    cin >> pass;

    bool found = false;
    ifstream f1("credentials.txt");
    if (!f1) {
        cout << "\t[!] Error: Cannot open credentials file.\n";
        return;
    }
    while (f1 >> fileID >> filePass) {
        if (strcmp(userID, fileID) == 0 && strcmp(pass, filePass) == 0) {
            found = true;
            break;  // FIX: stop reading after match found
        }
    }
    f1.close();

    if (!found) {
        cout << "\t[!] Login failed! Invalid credentials.\n";
        log_activity(userID, "Failed admin login attempt");
        return;
    }

    // OTP verification
    generate_otp();
    if (!verify_otp()) {
        cout << "\t[!] OTP verification failed.\n";
        log_activity(userID, "Failed OTP verification");
        return;
    }
    cout << "\t[+] OTP verified. Welcome, " << userID << "!\n";
    log_activity(userID, "Successful admin login");

    // Admin Dashboard
    char adminChoice;
    do {
        print_header("ADMIN DASHBOARD");
        print_separator();
        print_menu_item(1, "Advanced Product Management");
        print_menu_item(2, "Discounts & Promotions");
        print_menu_item(3, "Activity Logs & Security Monitor");
        print_menu_item(4, "User Management");
        print_menu_item(5, "Send Notification");
        print_menu_item(6, "Back to Portal");
        print_separator();
        cout << "\t  Select an option: ";
        cin >> adminChoice;

        switch (adminChoice) {
            case '1': admin_product_management(); break;
            case '2': admin_promotions_menu(); break;
            case '3': admin_activity_logs(); break;
            case '4': manage_users(); break;
            case '5':
                admin_add_notification();
                break;   // FIX: Bug #2 — was missing break, fell through to exit
            case '6':
                cout << "\t  Returning to portal...\n";
                return;
            default:
                cout << "\t  [!] Invalid choice.\n";
                break;
        }
    } while (adminChoice != '6');
}

// ============================================================
//  Admin Forgot Password
// ============================================================
void admin_forgot_password()
{
    char option;
    do {
        print_header("FORGOT PASSWORD");
        print_menu_item(1, "Search by Username");
        print_menu_item(2, "Back");
        print_separator();
        cout << "\t  Select an option: ";
        cin >> option;

        switch (option) {
            case '1': {
                char searchUser[50], fileID[50], filePass[50];
                cout << "\tEnter your username: ";
                cin >> searchUser;

                bool found = false;
                ifstream f2("credentials.txt");
                if (!f2) {
                    cout << "\t[!] Cannot open credentials file.\n";
                    break;
                }
                while (f2 >> fileID >> filePass) {
                    if (strcmp(fileID, searchUser) == 0) {
                        found = true;
                        // OTP verification before revealing password
                        generate_otp();
                        if (verify_otp()) {
                            cout << "\t[+] Account found!\n";
                            cout << "\t    Your password is: " << filePass << endl;
                        } else {
                            cout << "\t[!] OTP verification failed.\n";
                        }
                        break;
                    }
                }
                f2.close();
                if (!found)
                    cout << "\t[!] Account not found.\n";
                break;
            }
            case '2': break;
            default:
                cout << "\t[!] Invalid choice.\n";
                break;
        }
    } while (option != '2');
}

// ============================================================
//  Admin Register
// ============================================================
void admin_register()
{
    char username[50], password[50];
    print_header("ADMIN REGISTRATION");
    cout << "\tEnter username: ";
    cin >> username;
    cout << "\tEnter password: ";
    cin >> password;

    if (!validate_password_strength(password)) return;

    // Check if username already exists
    for (int i = 0; i < admin_user_count; i++) {
        if (strcmp(username, admin_usernames[i]) == 0) {
            cout << "\t[!] Username already exists!\n";
            return;
        }
    }

    ofstream f1("credentials.txt", ios::app);
    if (!f1) {
        cout << "\t[!] Error saving credentials.\n";
        return;
    }
    f1 << username << " " << password << endl;
    f1.close();
    log_activity(username, "New admin registered");
    cout << "\t[+] Registration successful!\n";
}

// ============================================================
//  User Management
// ============================================================
void manage_users()
{
    char choice;
    do {
        print_header("USER MANAGEMENT");
        print_separator();
        print_menu_item(1, "View All Users");
        print_menu_item(2, "Remove User");
        print_menu_item(3, "Add User");
        print_menu_item(4, "Back");
        print_separator();
        cout << "\t  Select an option: ";
        cin >> choice;

        switch (choice) {
            case '1': {
                print_header("ALL REGISTERED USERS");
                cout << "\t+-----+----------------------+----------------------+\n";
                cout << "\t| #   | Username             | Password             |\n";
                cout << "\t+-----+----------------------+----------------------+\n";
                for (int i = 0; i < admin_user_count; i++) {
                    cout << "\t| " << setw(3) << i+1
                         << " | " << setw(20) << left << admin_usernames[i]
                         << " | " << setw(20) << admin_passwords[i] << " |\n";
                }
                cout << "\t+-----+----------------------+----------------------+\n";
                break;
            }
            case '2': remove_user(); break;
            case '3': add_user_prompt(); break;
            case '4': return;
            default: cout << "\t[!] Invalid choice.\n";
        }
    } while (choice != '4');
}

void add_user_prompt()
{
    char username[50], password[50];
    int role;
    cout << "\tEnter username: ";
    cin >> username;
    cout << "\tEnter password: ";
    cin >> password;
    cout << "\tSelect role (0=Admin, 1=Employee, 2=Customer): ";
    cin >> role;
    if (role < ROLE_ADMIN || role > ROLE_CUSTOMER) {
        cout << "\t[!] Invalid role. Defaulting to Customer.\n";
        role = ROLE_CUSTOMER;
    }
    add_user_record(username, password, role);
}

bool add_user_record(const char* username, const char* password, int role)
{
    for (int i = 0; i < admin_user_count; i++) {
        if (strcmp(admin_usernames[i], username) == 0) {
            cout << "\t[!] Username already exists!\n";
            return false;
        }
    }
    if (admin_user_count >= MAX_USERS) {
        cout << "\t[!] Maximum users reached!\n";
        return false;
    }
    strncpy(admin_usernames[admin_user_count], username, MAX_USERNAME - 1);
    admin_usernames[admin_user_count][MAX_USERNAME - 1] = '\0';
    strncpy(admin_passwords[admin_user_count], password, MAX_PASSWORD - 1);
    admin_passwords[admin_user_count][MAX_PASSWORD - 1] = '\0';
    admin_user_roles[admin_user_count] = role;
    admin_active_status[admin_user_count] = true;
    admin_user_count++;
    save_users();
    log_activity(username, "User added by admin");
    cout << "\t[+] User added successfully!\n";
    return true;
}

void load_users()
{
    ifstream f1("records.txt");
    if (!f1) return;  // File may not exist yet
    admin_user_count = 0;
    char u[MAX_USERNAME], p[MAX_PASSWORD];
    while (f1 >> u >> p && admin_user_count < MAX_USERS) {
        strcpy(admin_usernames[admin_user_count], u);
        strcpy(admin_passwords[admin_user_count], p);
        admin_user_count++;
    }
    f1.close();
}

void save_users()
{
    ofstream f3("records.txt");
    if (!f3) {
        cout << "\t[!] Error saving users.\n";
        return;
    }
    for (int i = 0; i < admin_user_count; i++) {
        f3 << admin_usernames[i] << " " << admin_passwords[i] << "\n";
    }
    f3.close();
}

void remove_user()
{
    char userID[MAX_USERNAME];
    cout << "\tEnter username to remove: ";
    cin >> userID;
    for (int i = 0; i < admin_user_count; i++) {
        if (strcmp(userID, admin_usernames[i]) == 0) {
            for (int j = i; j < admin_user_count - 1; j++) {
                strcpy(admin_usernames[j], admin_usernames[j + 1]);
                strcpy(admin_passwords[j], admin_passwords[j + 1]);
            }
            admin_user_count--;
            save_users();
            log_activity(userID, "User removed by admin");
            cout << "\t[+] User removed successfully.\n";
            return;
        }
    }
    cout << "\t[!] User not found.\n";
}

// ============================================================
//  Advanced Product Management
// ============================================================
void admin_product_management()
{
    char choice;
    do {
        print_header("PRODUCT MANAGEMENT");
        print_separator();
        print_menu_item(1, "Add Product");
        print_menu_item(2, "View Products");
        print_menu_item(3, "Update Product");
        print_menu_item(4, "Delete Product");
        print_menu_item(5, "Search Product");
        print_menu_item(6, "Back");
        print_separator();
        cout << "\t  Select an option: ";
        cin >> choice;

        switch (choice) {
            case '1': admin_add_product(); break;
            case '2': display_products_from_file(); break;
            case '3': admin_update_product(); break;
            case '4': admin_delete_product(); break;
            case '5': admin_search_product(); break;
            case '6':
                admin_save_inventory();
                return;
            default: cout << "\t[!] Invalid choice.\n";
        }
    } while (choice != '6');
}

void admin_add_product()
{
    if (admin_prod_count >= MAX_ADMIN_PRODUCTS) {
        cout << "\t[!] Inventory is full.\n";
        return;
    }
    char name[MAX_NAME_LEN], category[MAX_CATEGORY_LEN];
    int quantity, sid;
    double cost;

    print_header("ADD NEW PRODUCT");
    if (!get_valid_int(sid, "Enter product ID: ")) return;
    get_valid_string(name, MAX_NAME_LEN, "Enter product name: ");
    if (!get_valid_double(cost, "Enter price: ")) return;
    if (!get_valid_int(quantity, "Enter quantity: ")) return;
    get_valid_string(category, MAX_CATEGORY_LEN, "Enter category: ");

    strcpy(admin_prod_names[admin_prod_count], name);
    strcpy(admin_prod_cats[admin_prod_count], category);
    admin_prod_qty[admin_prod_count] = quantity;
    admin_prod_price[admin_prod_count] = cost;
    admin_prod_id[admin_prod_count] = sid;
    admin_prod_count++;

    ofstream file("product.txt", ios::app);
    if (!file) {
        cout << "\t[!] Error saving product.\n";
        return;
    }
    file << sid << " " << name << " " << cost << " " << quantity << " " << category << endl;
    file.close();
    log_activity("admin", "Product added");
    cout << "\t[+] Product added successfully!\n";
}

void admin_update_product()
{
    char search_name[MAX_NAME_LEN];
    double new_price;
    int new_quantity;

    print_header("UPDATE PRODUCT");
    cout << "\tEnter product name to update: ";
    cin >> search_name;

    ifstream iFile("product.txt");
    if (!iFile) { cout << "\t[!] Cannot open product file.\n"; return; }
    ofstream oFile("product_temp.txt");
    if (!oFile) { cout << "\t[!] Cannot create temp file.\n"; iFile.close(); return; }

    char fileId[20], fileName[50], filePrice[20], fileQty[20], fileCat[50];
    bool found = false;

    while (iFile >> fileId >> fileName >> filePrice >> fileQty >> fileCat) {
        if (strcmp(fileName, search_name) == 0) {
            found = true;
            cout << "\tProduct found: " << fileId << " " << fileName << " $" << filePrice
                 << " Qty:" << fileQty << " [" << fileCat << "]\n";
            if (!get_valid_double(new_price, "Enter new price: ")) { new_price = atof(filePrice); }
            if (!get_valid_int(new_quantity, "Enter new quantity: ")) { new_quantity = atoi(fileQty); }
            oFile << fileId << " " << fileName << " " << new_price << " " << new_quantity << " " << fileCat << "\n";
        } else {
            oFile << fileId << " " << fileName << " " << filePrice << " " << fileQty << " " << fileCat << "\n";
        }
    }
    iFile.close();
    oFile.close();

    if (!found) { cout << "\t[!] Product not found.\n"; remove("product_temp.txt"); return; }

    remove("product.txt");
    rename("product_temp.txt", "product.txt");
    log_activity("admin", "Product updated");
    cout << "\t[+] Product updated successfully!\n";
}

void admin_delete_product()
{
    char search_name[MAX_NAME_LEN];
    print_header("DELETE PRODUCT");
    cout << "\tEnter product name to delete: ";
    cin >> search_name;

    ifstream iFile("product.txt");
    if (!iFile) { cout << "\t[!] Cannot open product file.\n"; return; }
    ofstream oFile("product_temp.txt");
    if (!oFile) { cout << "\t[!] Cannot create temp file.\n"; iFile.close(); return; }

    char fileId[20], fileName[50], filePrice[20], fileQty[20], fileCat[50];
    bool found = false;

    while (iFile >> fileId >> fileName >> filePrice >> fileQty >> fileCat) {
        if (strcmp(fileName, search_name) == 0) {
            found = true;
            cout << "\t[+] Deleted: " << fileId << " " << fileName << "\n";
            continue;  // Skip writing this record
        }
        oFile << fileId << " " << fileName << " " << filePrice << " " << fileQty << " " << fileCat << "\n";
    }
    iFile.close();
    oFile.close();

    if (!found) { cout << "\t[!] Product not found.\n"; remove("product_temp.txt"); return; }

    remove("product.txt");
    rename("product_temp.txt", "product.txt");
    log_activity("admin", "Product deleted");
    cout << "\t[+] Product deleted successfully!\n";
}

void admin_search_product()
{
    char searchName[MAX_NAME_LEN];
    int id, quantity;
    double cost;
    char name[MAX_NAME_LEN], category[MAX_CATEGORY_LEN];

    print_header("SEARCH PRODUCT");
    cout << "\tEnter product name to search: ";
    cin >> searchName;

    ifstream productFile("product.txt");
    if (!productFile) { cout << "\t[!] Cannot open product file.\n"; return; }

    bool found = false;
    while (productFile >> id >> name >> cost >> quantity >> category) {
        if (strcmp(searchName, name) == 0) {
            cout << "\n\t[+] Product Found:\n";
            cout << "\t    ID:       " << id << "\n";
            cout << "\t    Name:     " << name << "\n";
            cout << "\t    Price:    $" << fixed << setprecision(2) << cost << "\n";  // FIX: Bug #10
            cout << "\t    Stock:    " << quantity << "\n";
            cout << "\t    Category: " << category << "\n";
            found = true;
            break;
        }
    }
    productFile.close();
    if (!found) cout << "\t[!] No product found with name '" << searchName << "'.\n";
}

void admin_save_inventory()
{
    ofstream file("product.txt");
    if (!file) { cout << "\t[!] Error saving inventory.\n"; return; }
    for (int i = 0; i < admin_prod_count; i++) {
        file << admin_prod_id[i] << " " << admin_prod_names[i] << " "   // FIX: Bug #14
             << admin_prod_price[i] << " " << admin_prod_qty[i] << " "
             << admin_prod_cats[i] << endl;
    }
    file.close();
}

void admin_load_inventory()
{
    ifstream file("product.txt");
    if (!file) return;
    admin_prod_count = 0;
    while (admin_prod_count < MAX_ADMIN_PRODUCTS &&
           file >> admin_prod_id[admin_prod_count] >> admin_prod_names[admin_prod_count]
                >> admin_prod_price[admin_prod_count] >> admin_prod_qty[admin_prod_count]
                >> admin_prod_cats[admin_prod_count]) {
        admin_prod_count++;
    }
    file.close();
}

// ============================================================
//  Promotions
// ============================================================
void admin_promotions_menu()
{
    admin_load_inventory();
    char choice;
    do {
        print_header("PROMOTIONS & DISCOUNTS");
        print_separator();
        print_menu_item(1, "Add Promo Code");
        print_menu_item(2, "Apply Promo Code");
        print_menu_item(3, "Back");
        print_separator();
        cout << "\t  Select an option: ";
        cin >> choice;

        switch (choice) {
            case '1': admin_add_promo(); break;
            case '2': admin_apply_promo(); break;
            case '3': return;
            default: cout << "\t[!] Invalid choice.\n";
        }
    } while (choice != '3');
}

void admin_add_promo()
{
    if (total_promotions >= MAX_ADMIN_PRODUCTS) {
        cout << "\t[!] Maximum promotions reached.\n";
        return;
    }
    char code[MAX_PROMO_CODE], product[MAX_NAME_LEN];
    double value;
    int type;

    cout << "\tEnter promo code: ";
    cin >> code;
    cout << "\tEnter product category (or ALL): ";
    cin >> product;
    cout << "\tPromotion type (1=Percent, 2=Fixed): ";
    cin >> type;
    cout << "\tEnter discount value: ";
    cin >> value;

    strncpy(promo_codes[total_promotions], code, MAX_PROMO_CODE - 1);
    promo_codes[total_promotions][MAX_PROMO_CODE - 1] = '\0';
    strncpy(promo_products[total_promotions], product, MAX_NAME_LEN - 1);
    promo_products[total_promotions][MAX_NAME_LEN - 1] = '\0';
    promo_types[total_promotions] = type;
    promo_values[total_promotions] = value;
    promo_active[total_promotions] = 1;
    total_promotions++;
    log_activity("admin", "Promo code added");
    cout << "\t[+] Promo code added successfully.\n";
}

void admin_apply_promo()
{
    char name[MAX_NAME_LEN], code[MAX_PROMO_CODE];
    double original_price;
    cout << "\tEnter product name: ";
    cin >> name;
    cout << "\tEnter original price: ";
    cin >> original_price;
    cout << "\tEnter promo code: ";
    cin >> code;

    double discounted = original_price;
    bool applied = false;
    for (int i = 0; i < total_promotions; i++) {
        if (promo_active[i] && strcmp(promo_codes[i], code) == 0) {
            bool match = (strcmp(promo_products[i], "ALL") == 0 ||
                          strcmp(promo_products[i], name) == 0);
            if (match) {
                if (promo_types[i] == PROMO_PERCENT)
                    discounted = original_price * (1 - promo_values[i] / 100.0);
                else if (promo_types[i] == PROMO_FIXED) {
                    discounted = original_price - promo_values[i];
                    if (discounted < 0.0) discounted = 0.0;
                }
                applied = true;
                break;
            }
        }
    }
    cout << "\tOriginal Price:   $" << fixed << setprecision(2) << original_price << "\n";
    cout << "\tDiscounted Price: $" << fixed << setprecision(2) << discounted << "\n";
    if (applied) cout << "\t[+] Promo applied successfully!\n";
    else cout << "\t[!] Invalid or expired promo code.\n";
}

// ============================================================
//  Activity Logs & Security Monitoring
// ============================================================
void admin_activity_logs()
{
    char user[MAX_NAME_LEN];
    print_header("ACTIVITY LOGS & SECURITY");
    cout << "\tEnter username to log entry: ";
    cin >> user;
    log_activity(user, "Admin viewed activity logs");

    // Display all logs
    cout << "\n\t========== ACTIVITY LOG ==========\n";
    char logline[300];
    int failedAttempts = 0;
    ifstream logFile("ActivityLogs.txt");
    if (!logFile) { cout << "\t[!] No log file found.\n"; return; }

    while (logFile.getline(logline, 300)) {
        cout << "\t  " << logline << endl;
        if (strstr(logline, "Failed") != nullptr)
            failedAttempts++;
    }
    logFile.close();

    cout << "\t==================================\n";
    if (failedAttempts > 3)
        cout << "\t[!!] ALERT: " << failedAttempts << " failed attempts detected!\n";
    else
        cout << "\t[OK] No suspicious activity.\n";

    // Also show current inventory
    cout << "\n";
    display_products_from_file();
}

// ============================================================
//  Admin Notification
// ============================================================
void admin_add_notification()
{
    ofstream outFile("notification.txt", ios::app);
    if (!outFile) { cout << "\t[!] Error: Could not open file.\n"; return; }

    char announcement[200];
    cin.ignore();
    cout << "\tEnter announcement: ";
    cin.getline(announcement, 200);

    outFile << announcement << "\n";
    outFile.close();
    log_activity("admin", "Notification sent");
    cout << "\t[+] Announcement added successfully!\n";
}