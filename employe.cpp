// ============================================================
//  SecureShop — Employee Module (All bugs fixed + upgraded)
// ============================================================
#include "main.h"
#include "employe.h"
using namespace std;

const int EMP_MAX_PROD = 50;
const int EMP_MAX_EMP = 80;
const int EMP_MAX_NAME = 50;
const int EMP_MAX_REQ = 100;
const int EMP_MAX_REQ_LEN = 200;
const int EMP_LOW_STOCK = 10;
const int EMP_MAX_FB = 100;

char emp_products[EMP_MAX_PROD][EMP_MAX_NAME];
char emp_categories[EMP_MAX_PROD][EMP_MAX_NAME];
int emp_prod_count = 0;
int emp_prod_qty[EMP_MAX_PROD];
double emp_price[EMP_MAX_PROD];
int emp_id[EMP_MAX_PROD];
int emp_req_id[EMP_MAX_REQ];
char emp_desc[EMP_MAX_REQ][EMP_MAX_REQ_LEN];
char emp_status[EMP_MAX_REQ][20];
char emp_note[EMP_MAX_REQ][EMP_MAX_REQ_LEN];
int emp_req_count = 0;
char emp_names[EMP_MAX_EMP][EMP_MAX_NAME];
double emp_sale_rev[EMP_MAX_EMP] = {0};
int emp_sales_cnt[EMP_MAX_EMP] = {0};
char emp_fb[EMP_MAX_FB][EMP_MAX_REQ_LEN];
char emp_fb_resp[EMP_MAX_FB][EMP_MAX_REQ_LEN];
int emp_fb_count = 0;
int emp_count = 0;

// ============================================================
void employeelogin()
{
    employee_load_feedbacks();
    employee_load_support();
    employee_load_inventory();
    char choice;
    do {
        print_header("EMPLOYEE PORTAL");
        print_separator();
        print_menu_item(1, "Login");
        print_menu_item(2, "Register");
        print_menu_item(3, "Forgot Password");
        print_menu_item(4, "Back");
        print_separator();
        cout << "\t  Select an option: ";
        cin >> choice;
        switch (choice) {
            case '1': employee_login_handler(); break;
            case '2': employee_registration(); break;
            case '3': employee_forgot_password(); break;
            case '4': cout << "\t  Goodbye!\n"; break;
            default: cout << "\t  [!] Invalid choice.\n"; break;
        }
    } while (choice != '4');
}

void employee_registration()
{
    char userId[50], password[50];
    print_header("EMPLOYEE REGISTRATION");
    cout << "\tEnter username: ";
    cin >> userId;
    cout << "\tEnter password: ";
    cin >> password;
    if (!validate_password_strength(password)) return;
    ofstream f1("data.txt", ios::app);
    if (!f1) { cout << "\t[!] Error saving.\n"; return; }
    f1 << userId << " " << password << endl;
    f1.close();
    log_activity(userId, "Employee registered");
    cout << "\t[+] Registration successful!\n";
}

void employee_forgot_password()
{
    char option;
    do {
        print_header("FORGOT PASSWORD");
        print_menu_item(1, "Search by Username");
        print_menu_item(2, "Back");
        print_separator();
        cout << "\t  Select: ";
        cin >> option;
        if (option == '1') {
            char searchUser[50], fid[50], fpass[50];
            cout << "\tEnter username: ";
            cin >> searchUser;
            bool found = false;
            ifstream f2("data.txt");
            if (!f2) { cout << "\t[!] File error.\n"; continue; }
            while (f2 >> fid >> fpass) {
                if (strcmp(fid, searchUser) == 0) { found = true; break; }
            }
            f2.close();
            if (found) {
                cout << "\t[+] Account found! Password: " << fpass << endl;
            } else {
                cout << "\t[!] Account not found.\n";
            }
        }
    } while (option != '2');
}

void employee_login_handler()
{
    char userId[30], pass[30], fid[30], fpass[30];
    print_header("EMPLOYEE LOGIN");
    cout << "\tUsername: "; cin >> userId;
    cout << "\tPassword: "; cin >> pass;
    bool found = false;
    ifstream f1("data.txt");
    if (!f1) { cout << "\t[!] File error.\n"; return; }
    while (f1 >> fid >> fpass) {
        if (strcmp(userId, fid) == 0 && strcmp(pass, fpass) == 0) {
            found = true; break;
        }
    }
    f1.close();
    if (!found) {
        cout << "\t[!] Invalid credentials.\n";
        log_activity(userId, "Failed employee login");
        return;
    }
    generate_otp();
    if (!verify_otp()) {
        cout << "\t[!] OTP verification failed.\n";
        return;
    }
    cout << "\t[+] Welcome, " << userId << "!\n";
    log_activity(userId, "Employee logged in");

    char choice;
    do {
        print_header("EMPLOYEE DASHBOARD");
        print_separator();
        print_menu_item(1, "Inventory Management");
        print_menu_item(2, "Support Requests");
        print_menu_item(3, "Stock Alerts");
        print_menu_item(4, "Sales & Revenue");
        print_menu_item(5, "Feedback Management");
        print_menu_item(6, "Send Notification");
        print_menu_item(7, "Back");
        print_separator();
        cout << "\t  Select: ";
        cin >> choice;
        switch (choice) {
            case '1': employee_inventory_menu(); break;
            case '2': employee_support_menu(); break;
            case '3': employee_stock_menu(); break;
            case '4': employee_sales_menu(); break;
            case '5': employee_feedback_menu(); break;
            case '6': employee_add_notification(); break;
            case '7': cout << "\t  Goodbye!\n"; return;
            default: cout << "\t  [!] Invalid.\n"; break;
        }
    } while (choice != '7');
}

void employee_add_notification()
{
    ofstream outFile("notification.txt", ios::app);
    if (!outFile) { cout << "\t[!] File error.\n"; return; }
    char msg[200];
    cin.ignore();
    cout << "\tEnter announcement: ";
    cin.getline(msg, 200);
    outFile << msg << "\n";
    outFile.close();
    cout << "\t[+] Announcement sent!\n";
}

// ============================================================
//  Inventory Management
// ============================================================
void employee_inventory_menu()
{
    char choice;
    do {
        print_header("INVENTORY MANAGEMENT");
        print_separator();
        print_menu_item(1, "Add Product");
        print_menu_item(2, "View Products");
        print_menu_item(3, "Update Product");
        print_menu_item(4, "Delete Product");
        print_menu_item(5, "Back");
        print_separator();
        cout << "\t  Select: ";
        cin >> choice;
        switch (choice) {
            case '1': employee_add_product(); break;
            case '2': display_products_from_file(); break;
            case '3': employee_update_product(); break;
            case '4': employee_delete_product(); break;
            case '5': employee_save_inventory(); return;
            default: cout << "\t  [!] Invalid.\n";
        }
    } while (choice != '5');
}

void employee_add_product()
{
    if (emp_prod_count >= EMP_MAX_PROD) {
        cout << "\t[!] Inventory full.\n"; return;
    }
    char name[EMP_MAX_NAME], cat[EMP_MAX_NAME];
    int qty, sid; double cost;
    print_header("ADD PRODUCT");
    if (!get_valid_int(sid, "Product ID: ")) return;
    get_valid_string(name, EMP_MAX_NAME, "Product name: ");
    if (!get_valid_double(cost, "Price: ")) return;
    if (!get_valid_int(qty, "Quantity: ")) return;
    get_valid_string(cat, EMP_MAX_NAME, "Category: ");

    strcpy(emp_products[emp_prod_count], name);
    strcpy(emp_categories[emp_prod_count], cat);
    emp_prod_qty[emp_prod_count] = qty;
    emp_price[emp_prod_count] = cost;
    emp_id[emp_prod_count] = sid;
    emp_prod_count++;
    ofstream file("product.txt", ios::app);
    if (!file) { cout << "\t[!] Error.\n"; return; }
    file << sid << " " << name << " " << cost << " " << qty << " " << cat << endl;
    file.close();
    cout << "\t[+] Product added!\n";
}

void employee_view_products() { display_products_from_file(); }

void employee_update_product()
{
    char search[50]; double np; int nq;
    print_header("UPDATE PRODUCT");
    cout << "\tProduct name to update: "; cin >> search;
    ifstream iF("product.txt");
    if (!iF) { cout << "\t[!] File error.\n"; return; }
    ofstream oF("product_temp.txt");
    char fid[20], fn[50], fp[20], fq[20], fc[50];
    bool found = false;
    while (iF >> fid >> fn >> fp >> fq >> fc) {
        if (strcmp(fn, search) == 0) {
            found = true;
            cout << "\tFound: " << fid << " " << fn << " $" << fp << " Qty:" << fq << "\n";
            get_valid_double(np, "New price: ");
            get_valid_int(nq, "New quantity: ");
            oF << fid << " " << fn << " " << np << " " << nq << " " << fc << "\n";
        } else {
            oF << fid << " " << fn << " " << fp << " " << fq << " " << fc << "\n";
        }
    }
    iF.close(); oF.close();
    if (!found) { cout << "\t[!] Not found.\n"; remove("product_temp.txt"); return; }
    remove("product.txt"); rename("product_temp.txt", "product.txt");
    cout << "\t[+] Updated!\n";
}

void employee_delete_product()
{
    char search[50];
    print_header("DELETE PRODUCT");
    cout << "\tProduct name to delete: "; cin >> search;
    ifstream iF("product.txt");
    if (!iF) { cout << "\t[!] File error.\n"; return; }
    ofstream oF("product_temp.txt");
    char fid[20], fn[50], fp[20], fq[20], fc[50];
    bool found = false;
    while (iF >> fid >> fn >> fp >> fq >> fc) {
        if (strcmp(fn, search) == 0) { found = true; continue; }
        oF << fid << " " << fn << " " << fp << " " << fq << " " << fc << "\n";
    }
    iF.close(); oF.close();
    if (!found) { cout << "\t[!] Not found.\n"; remove("product_temp.txt"); return; }
    remove("product.txt"); rename("product_temp.txt", "product.txt");
    cout << "\t[+] Deleted!\n";
}

void employee_save_inventory()
{
    ofstream file("product.txt");
    if (!file) { cout << "\t[!] Error.\n"; return; }
    for (int i = 0; i < emp_prod_count; i++) {
        file << emp_id[i] << " " << emp_products[i] << " " << emp_price[i]
             << " " << emp_prod_qty[i] << " " << emp_categories[i] << endl;
    }
    file.close();
}

void employee_load_inventory()
{
    ifstream file("product.txt");
    if (!file) return;
    emp_prod_count = 0;
    while (emp_prod_count < EMP_MAX_PROD &&
           file >> emp_id[emp_prod_count] >> emp_products[emp_prod_count]
                >> emp_price[emp_prod_count] >> emp_prod_qty[emp_prod_count]
                >> emp_categories[emp_prod_count]) {
        emp_prod_count++;
    }
    file.close();
}

// ============================================================
//  Support Requests
// ============================================================
void employee_support_menu()
{
    char choice;
    do {
        print_header("SUPPORT REQUEST MANAGEMENT");
        print_separator();
        print_menu_item(1, "View Support Requests");
        print_menu_item(2, "Add Support Request");
        print_menu_item(3, "Update Support Request");
        print_menu_item(4, "Back");
        print_separator();
        cout << "\t  Select: "; cin >> choice;
        switch (choice) {
            case '1': employee_view_support(); break;
            case '2': employee_add_support(); break;
            case '3': employee_update_support(); break;
            case '4': return;
            default: cout << "\t  [!] Invalid.\n";
        }
    } while (choice != '4');
}

void employee_view_support()
{
    if (emp_req_count == 0) { cout << "\t[!] No requests.\n"; return; }
    print_header("SUPPORT REQUESTS");
    for (int i = 0; i < emp_req_count; i++) {
        cout << "\t  ID: " << emp_req_id[i] << "\n";
        cout << "\t  Description: " << emp_desc[i] << "\n";
        cout << "\t  Status: " << emp_status[i] << "\n";
        cout << "\t  Notes: " << emp_note[i] << "\n";
        print_separator();
    }
}

void employee_update_support()
{
    int sid; cout << "\tRequest ID to update: "; cin >> sid;
    bool found = false;
    for (int i = 0; i < emp_req_count; i++) {
        if (emp_req_id[i] == sid) {
            found = true;
            cout << "\tCurrent status: " << emp_status[i] << "\n";
            cout << "\tNew status (Pending/Resolved): ";
            cin.ignore(); cin.getline(emp_status[i], 20);
            cout << "\tAdd notes: ";
            cin.getline(emp_note[i], EMP_MAX_REQ_LEN);
            employee_save_support();
            cout << "\t[+] Updated!\n"; break;
        }
    }
    if (!found) cout << "\t[!] Not found.\n";
}

void employee_load_support()
{
    ifstream file("support.txt");
    if (!file) return;
    emp_req_count = 0;  // Reset
    while (file >> emp_req_id[emp_req_count]) {  // FIX Bug #12: now increments
        file.ignore();
        file.getline(emp_desc[emp_req_count], EMP_MAX_REQ_LEN);
        file.getline(emp_status[emp_req_count], 20);
        file.getline(emp_note[emp_req_count], EMP_MAX_REQ_LEN);
        emp_req_count++;
        if (emp_req_count >= EMP_MAX_REQ) break;
    }
    file.close();
}

void employee_save_support()
{
    ofstream file("support.txt");
    if (!file) { cout << "\t[!] Error.\n"; return; }
    for (int i = 0; i < emp_req_count; i++) {
        file << emp_req_id[i] << "\n" << emp_desc[i] << "\n"
             << emp_status[i] << "\n" << emp_note[i] << endl;
    }
    file.close();
}

void employee_add_support()
{
    if (emp_req_count >= EMP_MAX_REQ) { cout << "\t[!] Limit reached.\n"; return; }
    int newId = emp_req_count == 0 ? 1 : emp_req_id[emp_req_count - 1] + 1;
    cout << "\tDescribe the issue: ";
    cin.ignore();
    cin.getline(emp_desc[emp_req_count], EMP_MAX_REQ_LEN);
    emp_req_id[emp_req_count] = newId;
    strcpy(emp_status[emp_req_count], "Pending");
    strcpy(emp_note[emp_req_count], "None");
    emp_req_count++;
    employee_save_support();
    cout << "\t[+] Request #" << newId << " added!\n";
}

// ============================================================
//  Stock Alerts
// ============================================================
void employee_stock_menu()
{
    char choice;
    do {
        print_header("STOCK MANAGEMENT");
        print_separator();
        print_menu_item(1, "Update Stock");
        print_menu_item(2, "Low Stock Alert");
        print_menu_item(3, "Back");
        print_separator();
        cout << "\t  Select: "; cin >> choice;
        switch (choice) {
            case '1': employee_update_stock(); break;
            case '2': employee_low_stock_alert(); break;
            case '3': return;
            default: cout << "\t  [!] Invalid.\n";
        }
    } while (choice != '3');
}

void employee_update_stock()
{
    char search[50]; int nq;
    print_header("UPDATE STOCK");
    cout << "\tProduct name: "; cin >> search;
    ifstream iF("product.txt");
    if (!iF) { cout << "\t[!] File error.\n"; return; }
    ofstream oF("product_temp.txt");
    char fid[20], fn[50], fp[20], fq[20], fc[50];
    bool found = false;
    while (iF >> fid >> fn >> fp >> fq >> fc) {
        if (strcmp(fn, search) == 0) {
            found = true;
            cout << "\tCurrent stock: " << fq << "\n";
            get_valid_int(nq, "New stock quantity: ");
            oF << fid << " " << fn << " " << fp << " " << nq << " " << fc << "\n";
            if (nq <= EMP_LOW_STOCK) {
                cout << "\t[!!] LOW STOCK ALERT for " << fn << " (Qty: " << nq << ")\n";
                cout << "\t     Recommended: Restock immediately!\n";
            }
        } else {
            oF << fid << " " << fn << " " << fp << " " << fq << " " << fc << "\n";
        }
    }
    iF.close(); oF.close();
    if (!found) { cout << "\t[!] Not found.\n"; remove("product_temp.txt"); return; }
    remove("product.txt"); rename("product_temp.txt", "product.txt");
    employee_load_inventory();
    cout << "\t[+] Stock updated!\n";
}

void employee_low_stock_alert()
{
    print_header("LOW STOCK ALERT");
    bool any = false;
    cout << "\t" << left << setw(10) << "ID" << setw(25) << "Product" << "Quantity\n";
    print_separator();
    for (int i = 0; i < emp_prod_count; i++) {
        if (emp_prod_qty[i] <= EMP_LOW_STOCK) {
            any = true;
            cout << "\t" << left << setw(10) << emp_id[i] << setw(25)
                 << emp_products[i] << emp_prod_qty[i] << endl;
        }
    }
    if (!any) cout << "\t[OK] All products sufficiently stocked.\n";
}

// ============================================================
//  Sales & Revenue — FIX Bug #7 & #11: char/int mismatch + array print
// ============================================================
void employee_sales_menu()
{
    char choice;   // Using char consistently now
    do {
        print_header("SALES & REVENUE");
        print_separator();
        print_menu_item(1, "Record a Sale");
        print_menu_item(2, "Generate Sales Report");
        print_menu_item(3, "Back");
        print_separator();
        cout << "\t  Select: "; cin >> choice;
        switch (choice) {
            case '1': {  // FIX Bug #7: was `case 1:` (int), now `case '1':` (char)
                char uid[50]; double amt;
                cout << "\tEmployee ID: "; cin >> uid;
                cout << "\tSale Amount: "; cin >> amt;
                employee_record_sale(uid, amt);
                cout << "\t[+] Sale recorded.\n";
                break;
            }
            case '2': employee_generate_report(); break;  // FIX: was `case 2:`
            case '3': break;  // FIX: was `case 3:`
            default: cout << "\t[!] Invalid.\n";
        }
    } while (choice != '3');  // FIX: was `choice != 3` (int)
}

void employee_record_sale(const char* userId, double amount)
{
    for (int i = 0; i < emp_count; i++) {
        if (strcmp(emp_names[i], userId) == 0) {
            emp_sales_cnt[i]++;
            emp_sale_rev[i] += amount;
            return;
        }
    }
    // Add new employee entry if not found
    if (emp_count < EMP_MAX_EMP) {
        strcpy(emp_names[emp_count], userId);
        emp_sales_cnt[emp_count] = 1;
        emp_sale_rev[emp_count] = amount;
        emp_count++;
    }
}

void employee_generate_report()
{
    ofstream file("SalesReport.txt");
    if (!file) { cout << "\t[!] Error creating report.\n"; return; }
    double total = 0.0;
    for (int i = 0; i < emp_count; i++) total += emp_sale_rev[i];

    file << "===== Sales Contribution Report =====\n\n";
    for (int i = 0; i < emp_count; i++) {
        if (emp_sales_cnt[i] > 0) {
            double pct = total > 0 ? emp_sale_rev[i] / total * 100 : 0.0;
            int whole = (int)pct;
            int frac = (int)((pct - whole) * 100);
            file << "Employee: " << emp_names[i] << "\n";
            file << "Total Sales: " << emp_sales_cnt[i] << "\n";
            file << "Total Revenue: $" << emp_sale_rev[i] << "\n";  // FIX Bug #11
            file << "Contribution: " << whole << ".";
            if (frac < 10) file << "0";
            file << frac << "%\n";
            file << "------------------------------------\n";
        }
    }
    file << "Total Company Sales: $" << total << endl;
    file.close();
    cout << "\t[+] Report saved to SalesReport.txt\n";
}

// ============================================================
//  Feedback — FIX Bug #8: char/int mismatch in switch
// ============================================================
void employee_feedback_menu()
{
    char fb[EMP_MAX_REQ_LEN], resp[EMP_MAX_REQ_LEN];
    int fbId;
    char choice;  // Consistent char type
    do {
        print_header("FEEDBACK MANAGEMENT");
        print_separator();
        print_menu_item(1, "Add Feedback");
        print_menu_item(2, "Respond to Feedback");
        print_menu_item(3, "View All Feedback");
        print_menu_item(4, "Back");
        print_separator();
        cout << "\t  Select: "; cin >> choice;
        switch (choice) {
            case '1':  // FIX Bug #8: was `case 1:`
                cout << "\tEnter feedback: ";
                cin.ignore(); cin.getline(fb, EMP_MAX_REQ_LEN);
                employee_add_feedback(fb);
                break;
            case '2':  // FIX: was `case 2:`
                cout << "\tFeedback ID: "; cin >> fbId;
                cout << "\tYour response: ";
                cin.ignore(); cin.getline(resp, EMP_MAX_REQ_LEN);
                employee_respond_feedback(fbId, resp);
                break;
            case '3': employee_view_feedback(); break;  // FIX: was `case 3:`
            case '4': return;  // FIX: was `case 4:`
            default: cout << "\t[!] Invalid.\n";
        }
    } while (choice != '4');  // FIX: was `choice != 4` (int)
}

void employee_load_feedbacks()
{
    ifstream iFile("feedback.txt");
    if (!iFile) return;
    emp_fb_count = 0;
    while (iFile.getline(emp_fb[emp_fb_count], EMP_MAX_REQ_LEN)) {
        if (iFile.getline(emp_fb_resp[emp_fb_count], EMP_MAX_REQ_LEN))
            emp_fb_count++;
        else break;
    }
    iFile.close();
}

void employee_save_feedbacks()
{
    ofstream oFile("feedback.txt");
    if (!oFile) { cout << "\t[!] Error.\n"; return; }
    for (int i = 0; i < emp_fb_count; i++) {
        oFile << emp_fb[i] << endl;
        oFile << emp_fb_resp[i] << endl;
    }
    oFile.close();
}

void employee_add_feedback(const char* message)
{
    if (emp_fb_count < EMP_MAX_FB) {
        strncpy(emp_fb[emp_fb_count], message, EMP_MAX_REQ_LEN - 1);
        emp_fb[emp_fb_count][EMP_MAX_REQ_LEN - 1] = '\0';
        emp_fb_resp[emp_fb_count][0] = '\0';
        emp_fb_count++;
        employee_save_feedbacks();
        cout << "\t[+] Feedback added.\n";
    } else {
        cout << "\t[!] Feedback storage full.\n";
    }
}

void employee_respond_feedback(int id, const char* response)
{
    if (id >= 0 && id < emp_fb_count) {
        strncpy(emp_fb_resp[id], response, EMP_MAX_REQ_LEN - 1);
        emp_fb_resp[id][EMP_MAX_REQ_LEN - 1] = '\0';
        employee_save_feedbacks();
        cout << "\t[+] Response logged.\n";
    } else {
        cout << "\t[!] Invalid feedback ID.\n";
    }
}

void employee_view_feedback()
{
    if (emp_fb_count == 0) { cout << "\t[!] No feedback.\n"; return; }
    print_header("ALL FEEDBACK");
    for (int i = 0; i < emp_fb_count; i++) {
        cout << "\tFeedback #" << i << ": " << emp_fb[i] << "\n";
        if (strlen(emp_fb_resp[i]) > 0)
            cout << "\tResponse: " << emp_fb_resp[i] << "\n";
        else
            cout << "\tResponse: [No response yet]\n";
        print_separator();
    }
}
