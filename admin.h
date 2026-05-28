#ifndef ADMIN_H
#define ADMIN_H

// ============================================================
//  Admin Module — Function Declarations
// ============================================================

// Authentication
void adminlogin();
void admin_login_handler();
void admin_forgot_password();
void admin_register();

// User Management
void manage_users();
void add_user_prompt();
bool add_user_record(const char* username, const char* password, int role);
void load_users();
void save_users();
void remove_user();

// Product Management
void admin_product_management();
void admin_add_product();
void admin_view_products();
void admin_update_product();
void admin_delete_product();
void admin_search_product();
void admin_save_inventory();
void admin_load_inventory();
void admin_bulk_import();
void admin_bulk_export();

// Promotions
void admin_promotions_menu();
void admin_add_promo();
void admin_apply_promo();

// Activity Logs
void admin_activity_logs();

// Notifications
void admin_add_notification();

#endif // ADMIN_H