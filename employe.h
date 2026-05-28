#ifndef EMPLOYE_H
#define EMPLOYE_H

// ============================================================
//  Employee Module — Function Declarations
// ============================================================

// Authentication
void employeelogin();
void employee_login_handler();
void employee_registration();
void employee_forgot_password();

// Inventory Management
void employee_inventory_menu();
void employee_add_product();
void employee_view_products();
void employee_update_product();
void employee_delete_product();
void employee_save_inventory();
void employee_load_inventory();

// Notifications
void employee_add_notification();

// Support Request Management
void employee_support_menu();
void employee_view_support();
void employee_add_support();
void employee_update_support();
void employee_save_support();
void employee_load_support();

// Stock Management
void employee_stock_menu();
void employee_update_stock();
void employee_low_stock_alert();

// Sales & Revenue
void employee_sales_menu();
void employee_record_sale(const char* userId, double sale_money);
void employee_generate_report();

// Feedback
void employee_feedback_menu();
void employee_add_feedback(const char* message);
void employee_respond_feedback(int feedback_id, const char* response);
void employee_view_feedback();
void employee_load_feedbacks();
void employee_save_feedbacks();

#endif // EMPLOYE_H