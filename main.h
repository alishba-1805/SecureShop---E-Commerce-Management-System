#ifndef MAIN_H
#define MAIN_H

#include <iostream>
#include <fstream>
#include <cstring>
#include <iomanip>
#include <cstdlib>
#include <ctime>

// ============================================================
//  Shared Utility Function Declarations
// ============================================================
void clear_screen();
void pause_screen();
void print_header(const char* title);
void print_separator();
void print_menu_item(int number, const char* text);
bool get_valid_int(int &value, const char* prompt);
bool get_valid_double(double &value, const char* prompt);
void get_valid_string(char* buffer, int maxLen, const char* prompt);
void mask_password(char* buffer, int maxLen);
bool validate_password_strength(const char* password);
void simple_encrypt(char* text, int shift);
void simple_decrypt(char* text, int shift);
void log_activity(const char* username, const char* action);
void generate_otp();
bool verify_otp();
void display_products_from_file();
void sort_products_by_price(int ids[], char names[][50], double prices[],
                            int stocks[], char categories[][50], int count, bool ascending);
void sort_products_by_name(int ids[], char names[][50], double prices[],
                           int stocks[], char categories[][50], int count);

// ============================================================
//  Module Entry Points
// ============================================================
void adminlogin();
void employeelogin();
void customerlogin();

#endif // MAIN_H