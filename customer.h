#ifndef CUSTOMER_H
#define CUSTOMER_H

// ============================================================
//  Customer Module — Function Declarations
// ============================================================

// Authentication
void customerlogin();
void customer_login_handler();
void customer_registration();
void customer_forgot_password();

// Notifications
void customer_view_notifications();

// Browsing & Search
void customer_browsing_menu();
void customer_search_by_name();
void customer_search_by_id();
void customer_search_by_price_stock();

// Cart Management
void customer_cart_menu();
void customer_add_to_cart();
void customer_remove_from_cart();
void customer_update_cart();
void customer_view_cart();
void customer_checkout();
void customer_apply_discount(float cart_total);

// Wishlist
void customer_save_wishlist();
void customer_load_wishlist();
void customer_view_wishlist(int index);
void customer_add_to_wishlist(int index);
void customer_remove_from_wishlist(int index);

// Support
void customer_submit_support(int index);
void customer_load_support();
void customer_save_support();

// Orders & Feedback
void customer_order_feedback_menu();
void customer_view_order_history();
void customer_save_order_history();
void customer_submit_feedback(int index);
void customer_save_feedback();
void customer_load_order_data();
void customer_load_feedback_data();
void customer_save_customers();
void customer_load_catalog();

#endif // CUSTOMER_H
