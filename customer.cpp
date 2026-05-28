// SecureShop — Customer Module (All bugs fixed + upgraded)
#include "main.h"
#include "customer.h"
using namespace std;

const int C_MAX_PROD=50, C_MAX_CUST=50, C_MAX_CART=50;
const int C_MAX_WISH=50, C_MAX_HIST=60, C_MAX_REQ=50, C_MAX_LEN=100, C_MAX_NOTIF=10;

// FIX Bug #5 & #6: Changed from 1D to 2D arrays
char c_prod_names[C_MAX_PROD][50];
int c_ids[C_MAX_PROD];
double c_prices[C_MAX_PROD];
int c_stock[C_MAX_PROD];
char c_cats[C_MAX_PROD][50];
int c_sold[C_MAX_PROD]={0};
char c_usernames[C_MAX_CUST][50];  // FIX Bug #6: was char[50] (1D)
char c_passwords[C_MAX_CUST][50];  // FIX Bug #6: was char[50] (1D)
int c_cart_ids[C_MAX_CUST][C_MAX_CART];
int c_cart_qty[C_MAX_CUST][C_MAX_CART];
double c_cart_totals[C_MAX_CUST]={0};
int c_cart_size[C_MAX_CUST]={0};
int c_catalog_size=0, c_cust_count=0;
char c_feedback[C_MAX_CUST][C_MAX_HIST][100];
char c_responses[C_MAX_CUST][C_MAX_HIST][100];
int c_wish_ids[C_MAX_CUST][C_MAX_WISH];
int c_wish_size[C_MAX_CUST]={0};
char c_ord_names[C_MAX_CUST][C_MAX_HIST][50];
int c_ord_ids[C_MAX_CUST][C_MAX_HIST];
double c_ord_prices[C_MAX_CUST][C_MAX_HIST];
char c_ord_dates[C_MAX_CUST][C_MAX_HIST][20];
int c_ord_count[C_MAX_CUST]={0};
char c_support[C_MAX_REQ][200];
int c_req_count=0;

void customerlogin() {
    customer_save_customers();
    customer_load_catalog();
    customer_load_wishlist();
    customer_load_support();
    char ch;
    do {
        print_header("CUSTOMER PORTAL");
        print_separator();
        print_menu_item(1,"Login");
        print_menu_item(2,"Register");
        print_menu_item(3,"Forgot Password");
        print_menu_item(4,"Back");
        print_separator();
        cout<<"\t  Select: "; cin>>ch;
        switch(ch){
            case '1': customer_login_handler(); break;
            case '2': customer_registration(); break;
            case '3': customer_forgot_password(); break;
            case '4': cout<<"\t  Goodbye!\n"; break;
            default: cout<<"\t  [!] Invalid.\n";
        }
    } while(ch!='4');
}

void customer_registration() {
    char u[50],p[50];
    print_header("CUSTOMER REGISTRATION");
    cout<<"\tUsername: "; cin>>u;
    cout<<"\tPassword: "; cin>>p;
    if(!validate_password_strength(p)) return;
    ofstream f("records.txt",ios::app);
    if(!f){cout<<"\t[!] Error.\n";return;}
    f<<u<<" "<<p<<endl; f.close();
    log_activity(u,"Customer registered");
    cout<<"\t[+] Registration successful!\n";
}

// FIX Bug #13: Customer now reads from records.txt (not data.txt)
void customer_forgot_password() {
    char opt;
    do {
        print_header("FORGOT PASSWORD");
        print_menu_item(1,"Search by Username");
        print_menu_item(2,"Back");
        print_separator();
        cout<<"\t  Select: "; cin>>opt;
        if(opt=='1'){
            char su[50],fi[50],fp[50];
            cout<<"\tUsername: "; cin>>su;
            bool found=false;
            ifstream f("records.txt");
            if(!f){cout<<"\t[!] File error.\n";continue;}
            while(f>>fi>>fp){
                if(strcmp(fi,su)==0){found=true;break;}
            }
            f.close();
            if(found) cout<<"\t[+] Password: "<<fp<<endl;
            else cout<<"\t[!] Not found.\n";
        }
    } while(opt!='2');
}

void customer_login_handler() {
    char uid[50],pw[50],fi[50],fp[50];
    print_header("CUSTOMER LOGIN");
    cout<<"\tUsername: "; cin>>uid;
    cout<<"\tPassword: "; cin>>pw;
    bool found=false;
    ifstream f("records.txt");
    if(!f){cout<<"\t[!] File error.\n";return;}
    while(f>>fi>>fp){
        if(strcmp(uid,fi)==0 && strcmp(pw,fp)==0){found=true;break;}
    }
    f.close();
    if(!found){
        cout<<"\t[!] Invalid credentials.\n";
        log_activity(uid,"Failed customer login");
        return;
    }
    generate_otp();
    if(!verify_otp()){cout<<"\t[!] OTP failed.\n";return;}
    cout<<"\t[+] Welcome, "<<uid<<"!\n";
    log_activity(uid,"Customer logged in");
    customer_view_notifications();

    int index=-1;
    for(int i=0;i<c_cust_count;i++){
        if(strcmp(uid,c_usernames[i])==0){index=i;break;}
    }
    if(index<0 && c_cust_count<C_MAX_CUST){
        strcpy(c_usernames[c_cust_count],uid);
        index=c_cust_count; c_cust_count++;
    }

    char ch;
    do {
        print_header("CUSTOMER DASHBOARD");
        print_separator();
        print_menu_item(1,"Browse & Search Products");
        print_menu_item(2,"Cart Management");
        print_menu_item(3,"Wishlist");
        print_menu_item(4,"Order History & Feedback");
        print_menu_item(5,"Support Request");
        print_menu_item(6,"Logout");
        print_separator();
        cout<<"\t  Select: "; cin>>ch;
        switch(ch){
            case '1': customer_browsing_menu(); break;
            case '2': customer_cart_menu(); break;
            case '3': {
                char wc;
                do {
                    print_header("WISHLIST");
                    print_separator();
                    print_menu_item(1,"View Wishlist");
                    print_menu_item(2,"Add to Wishlist");
                    print_menu_item(3,"Remove from Wishlist");
                    print_menu_item(4,"Back");
                    print_separator();
                    cout<<"\t  Select: "; cin>>wc;
                    switch(wc){
                        case '1': customer_view_wishlist(index); break;
                        case '2': customer_add_to_wishlist(index); break;
                        case '3': customer_remove_from_wishlist(index); break;
                        case '4': break;
                        default: cout<<"\t  [!] Invalid.\n";
                    }
                } while(wc!='4');
                break;  // FIX Bug #3: Added missing break
            }
            case '4': customer_order_feedback_menu(); break;
            case '5': customer_submit_support(index); break;
            case '6': cout<<"\t  Goodbye!\n"; break;
            default: cout<<"\t  [!] Invalid.\n";
        }
    } while(ch!='6');
}

void customer_view_notifications() {
    ifstream f("notification.txt");
    if(!f){cout<<"\t  No announcements.\n";return;}
    char line[C_MAX_LEN];
    cout<<"\n\t--- Announcements ---\n";
    while(f.getline(line,C_MAX_LEN)) cout<<"\t  - "<<line<<"\n";
    f.close();
}

void customer_browsing_menu() {
    char ch;
    print_header("PRODUCT SEARCH");
    print_separator();
    print_menu_item(1,"Display All Products");
    print_menu_item(2,"Search by Name");
    print_menu_item(3,"Search by ID");
    print_menu_item(4,"Filter by Price/Stock");
    print_menu_item(5,"Back");
    print_separator();
    cout<<"\t  Select: "; cin>>ch;
    switch(ch){
        case '1': display_products_from_file(); break;
        case '2': customer_search_by_name(); break;
        case '3': customer_search_by_id(); break;
        case '4': customer_search_by_price_stock(); break;
        case '5': return;
        default: cout<<"\t  [!] Invalid.\n";
    }
}

void customer_search_by_name() {
    char sn[50]; int id,price,stock; char nm[50],cat[30];
    cout<<"\tProduct name: "; cin>>sn;
    ifstream f("product.txt");
    if(!f){cout<<"\t[!] File error.\n";return;}
    bool found=false;
    while(f>>id>>nm>>price>>stock>>cat){
        if(strcmp(sn,nm)==0){
            cout<<"\t[+] Found: ID="<<id<<" Name="<<nm<<" Price="<<price
                <<" Stock="<<stock<<" Cat="<<cat<<"\n";
            found=true;
        }
    }
    f.close();
    if(!found) cout<<"\t[!] Not found.\n";
}

void customer_search_by_id() {
    int sid,id,price,stock; char nm[50],cat[30];
    cout<<"\tProduct ID: "; cin>>sid;
    ifstream f("product.txt");
    if(!f){cout<<"\t[!] File error.\n";return;}
    bool found=false;
    while(f>>id>>nm>>price>>stock>>cat){
        if(id==sid){
            cout<<"\t[+] Found: ID="<<id<<" Name="<<nm<<" Price="<<price
                <<" Stock="<<stock<<" Cat="<<cat<<"\n";
            found=true;
        }
    }
    f.close();
    if(!found) cout<<"\t[!] Not found.\n";
}

void customer_search_by_price_stock() {
    int minP=0,maxP=0; char catF[30]=""; char avail;
    cin.ignore();
    cout<<"\tCategory filter (or Enter to skip): ";
    cin.getline(catF,30);
    cout<<"\tMin price (0=none): "; cin>>minP;
    cout<<"\tMax price (0=none): "; cin>>maxP;
    cout<<"\tIn-stock only? (y/n): "; cin>>avail;
    bool checkAvail=(avail=='y'||avail=='Y');
    ifstream f("product.txt");
    if(!f){cout<<"\t[!] File error.\n";return;}
    int id,price,stock; char nm[50],cat[30]; bool any=false;
    cout<<"\n\tFiltered Results:\n";
    print_separator();
    while(f>>id>>nm>>price>>stock>>cat){
        bool ok=true;
        if(catF[0]!='\0' && strcmp(cat,catF)!=0) ok=false;
        if(minP>0 && price<minP) ok=false;
        if(maxP>0 && price>maxP) ok=false;
        if(checkAvail && stock<=0) ok=false;
        if(ok){
            cout<<"\t  "<<id<<" | "<<nm<<" | $"<<price<<" | Qty:"<<stock<<" | "<<cat<<"\n";
            any=true;
        }
    }
    f.close();
    if(!any) cout<<"\t[!] No matches.\n";
}

// Cart Management
void customer_cart_menu() {
    char ch;
    do {
        print_header("CART MANAGEMENT");
        print_separator();
        print_menu_item(1,"View Products");
        print_menu_item(2,"Add to Cart");
        print_menu_item(3,"Remove from Cart");
        print_menu_item(4,"Update Cart Item");
        print_menu_item(5,"View Cart");
        print_menu_item(6,"Checkout");
        print_menu_item(7,"Back");
        print_separator();
        cout<<"\t  Select: "; cin>>ch;
        switch(ch){
            case '1': display_products_from_file(); break;
            case '2': customer_add_to_cart(); break;
            case '3': customer_remove_from_cart(); break;
            case '4': customer_update_cart(); break;
            case '5': customer_view_cart(); break;
            case '6': customer_checkout(); break;
            case '7': return;
            default: cout<<"\t  [!] Invalid.\n";
        }
    } while(ch!='7');
}

void customer_add_to_cart() {
    float price; int qty; char nm[50],id[10],cat[30];
    print_header("ADD TO CART");
    cout<<"\tItem ID: "; cin>>id;
    cout<<"\tItem name: "; cin>>nm;
    cout<<"\tPrice: "; cin>>price;
    cout<<"\tQuantity: "; cin>>qty;
    cout<<"\tCategory: "; cin>>cat;
    float total=price*qty;
    ofstream f("cart.txt",ios::app);
    if(!f){cout<<"\t[!] Error.\n";return;}
    f<<id<<" "<<nm<<" "<<price<<" "<<qty<<" "<<total<<endl;
    f.close();
    log_activity("customer","Added item to cart");
    cout<<"\t[+] Item added! Subtotal: $"<<fixed<<setprecision(2)<<total<<"\n";
}

void customer_remove_from_cart() {
    char itemName[50];
    cout<<"\tItem name to remove: "; cin>>itemName;
    ifstream cf("cart.txt"); ofstream tf("temp.txt");
    if(!cf||!tf){cout<<"\t[!] File error.\n";return;}
    char nm[50]; float pr,tc; int qty,id; bool found=false;
    while(cf>>id>>nm>>pr>>qty>>tc){
        if(strcmp(nm,itemName)!=0) tf<<id<<" "<<nm<<" "<<pr<<" "<<qty<<" "<<tc<<endl;
        else found=true;
    }
    cf.close(); tf.close();
    remove("cart.txt"); rename("temp.txt","cart.txt");
    cout<<(found?"\t[+] Removed!\n":"\t[!] Not found.\n");
}

// FIX Bug #4: strcmp logic was inverted
void customer_update_cart() {
    char itemName[50]; int searchid;
    float np; int nq;
    cout<<"\tItem name: "; cin>>itemName;
    cout<<"\tItem ID: "; cin>>searchid;
    ifstream cf("cart.txt"); ofstream tf("temp.txt");
    if(!cf||!tf){cout<<"\t[!] File error.\n";return;}
    char nm[50]; float pr,tp; int qty,id; bool found=false;
    while(cf>>id>>nm>>pr>>qty>>tp){
        if(strcmp(nm,itemName)==0 && id==searchid){  // FIX: was strcmp()!=0
            cout<<"\tNew price: "; cin>>np;
            cout<<"\tNew quantity: "; cin>>nq;
            float ntp=np*nq;
            tf<<id<<" "<<nm<<" "<<np<<" "<<nq<<" "<<ntp<<endl;
            found=true;
        } else {
            tf<<id<<" "<<nm<<" "<<pr<<" "<<qty<<" "<<tp<<endl;
        }
    }
    cf.close(); tf.close();
    remove("cart.txt"); rename("temp.txt","cart.txt");
    cout<<(found?"\t[+] Updated!\n":"\t[!] Not found.\n");
}

void customer_apply_discount(float cart_total) {
    float discount=0;
    if(cart_total>=500) { discount=cart_total*0.15; cout<<"\t  15% Discount: -$"<<discount<<"\n"; }
    else if(cart_total>=100) { discount=cart_total*0.10; cout<<"\t  10% Discount: -$"<<discount<<"\n"; }
    cout<<"\t  Final Total: $"<<fixed<<setprecision(2)<<(cart_total-discount)<<"\n";
}

void customer_view_cart() {
    char nm[50]; float pr,tc; int qty,id;
    print_header("YOUR CART");
    cout<<"\t"<<left<<setw(6)<<"ID"<<setw(16)<<"Name"<<setw(10)<<"Price"
        <<setw(8)<<"Qty"<<"Total\n";
    print_separator();
    float total=0;
    ifstream cf("cart.txt");
    if(!cf){cout<<"\t[!] Cart empty or error.\n";return;}
    while(cf>>id>>nm>>pr>>qty>>tc){
        cout<<"\t"<<left<<setw(6)<<id<<setw(16)<<nm<<setw(10)<<fixed<<setprecision(2)<<pr
            <<setw(8)<<qty<<tc<<"\n";
        total+=tc;
    }
    cf.close();
    print_separator();
    cout<<"\t  Cart Total: $"<<total<<"\n";
    customer_apply_discount(total);
}

void customer_checkout() {
    print_header("CHECKOUT");
    customer_view_cart();
    cout<<"\n\t  Processing payment...\n";
    cout<<"\t  [+] Payment successful! Thank you!\n";
    // Generate receipt
    ofstream receipt("receipt.txt");
    if(receipt){
        time_t now=time(0);
        receipt<<"========== SECURESHOP RECEIPT ==========\n";
        receipt<<"Date: "<<ctime(&now);
        receipt<<"Items purchased - see cart history\n";
        receipt<<"Thank you for shopping with SecureShop!\n";
        receipt<<"========================================\n";
        receipt.close();
        cout<<"\t  Receipt saved to receipt.txt\n";
    }
    // Clear cart
    ofstream clear("cart.txt",ios::trunc);
    clear.close();
    log_activity("customer","Checkout completed");
}

// Wishlist
void customer_save_wishlist() {
    ofstream f("wishlist.txt");
    if(!f) return;
    f<<c_cust_count<<'\n';
    for(int c=0;c<c_cust_count;c++){
        f<<c_wish_size[c]<<'\n';
        for(int i=0;i<c_wish_size[c];i++) f<<c_wish_ids[c][i]<<' ';
        f<<'\n';
    }
    f.close();
}

void customer_load_wishlist() {
    ifstream f("wishlist.txt");
    if(!f) return;
    int tc; f>>tc;
    if(tc>c_cust_count) tc=c_cust_count;
    for(int c=0;c<tc;c++){
        int sz; f>>sz;
        if(sz>C_MAX_WISH) sz=C_MAX_WISH;
        c_wish_size[c]=0;
        for(int i=0;i<sz;i++) f>>c_wish_ids[c][i];
        c_wish_size[c]=sz;
    }
    f.close();
}

void customer_add_to_wishlist(int idx) {
    if(idx<0) {cout<<"\t[!] Not logged in.\n";return;}
    if(c_wish_size[idx]>=C_MAX_WISH){cout<<"\t[!] Wishlist full.\n";return;}
    int id; cout<<"\tProduct ID to add: "; cin>>id;
    bool pf=false;
    for(int i=0;i<c_catalog_size;i++){
        if(c_ids[i]==id){
            pf=true;
            for(int j=0;j<c_wish_size[idx];j++){
                if(c_wish_ids[idx][j]==id){cout<<"\t[!] Already in wishlist.\n";return;}
            }
            c_wish_ids[idx][c_wish_size[idx]]=id;
            c_wish_size[idx]++;
            customer_save_wishlist();
            cout<<"\t[+] Added to wishlist!\n";
            return;
        }
    }
    if(!pf) cout<<"\t[!] Product not found.\n";
}

void customer_view_wishlist(int idx) {
    if(idx<0) {cout<<"\t[!] Not logged in.\n";return;}
    if(c_wish_size[idx]==0){cout<<"\t  Wishlist is empty.\n";return;}
    print_header("YOUR WISHLIST");
    for(int i=0;i<c_wish_size[idx];i++){
        int id=c_wish_ids[idx][i];
        for(int j=0;j<c_catalog_size;j++){
            if(c_ids[j]==id){
                cout<<"\t  "<<c_ids[j]<<" | "<<c_prod_names[j]<<" | $"
                    <<c_prices[j]<<" | Qty:"<<c_stock[j]<<"\n";
                break;
            }
        }
    }
    print_separator();
}

void customer_remove_from_wishlist(int idx) {
    if(idx<0) return;
    if(c_wish_size[idx]==0){cout<<"\t[!] Wishlist empty.\n";return;}
    int id; cout<<"\tProduct ID to remove: "; cin>>id;
    for(int i=0;i<c_wish_size[idx];i++){
        if(c_wish_ids[idx][i]==id){
            for(int j=i;j<c_wish_size[idx]-1;j++)
                c_wish_ids[idx][j]=c_wish_ids[idx][j+1];
            c_wish_size[idx]--;
            customer_save_wishlist();
            cout<<"\t[+] Removed from wishlist.\n";
            return;
        }
    }
    cout<<"\t[!] Not found in wishlist.\n";
}

// Support
void customer_submit_support(int idx) {
    customer_load_support();
    if(c_req_count>=C_MAX_REQ){cout<<"\t[!] Limit reached.\n";return;}
    char msg[200];
    print_header("SUBMIT SUPPORT REQUEST");
    cin.ignore();
    cout<<"\tDescribe your issue: ";
    cin.getline(msg,200);
    if(strlen(msg)==0){cout<<"\t  Cancelled.\n";return;}
    strcpy(c_support[c_req_count],msg);
    c_req_count++;
    customer_save_support();
    log_activity("customer","Support request submitted");
    cout<<"\t[+] Request submitted!\n";
}

void customer_load_support() {
    ifstream f("support.txt");
    if(!f) return;
    f>>c_req_count; f.ignore();
    for(int i=0;i<c_req_count;i++) f.getline(c_support[i],200);
    f.close();
}

void customer_save_support() {
    ofstream f("support.txt");
    f<<c_req_count<<'\n';
    for(int i=0;i<c_req_count;i++) f<<c_support[i]<<'\n';
    f.close();
}

// Orders & Feedback — FIX Bug #9: char vs int comparison
void customer_order_feedback_menu() {
    int idx=0;
    char ch;
    do {
        print_header("ORDERS & FEEDBACK");
        print_separator();
        print_menu_item(1,"View Order History");
        print_menu_item(2,"Save Order History");
        print_menu_item(3,"Submit Feedback");
        print_menu_item(4,"Back");
        print_separator();
        cout<<"\t  Select: "; cin>>ch;
        switch(ch){
            case '1': customer_view_order_history(); break;
            case '2': customer_save_order_history(); break;
            case '3': customer_submit_feedback(idx); break;
            case '4': return;
            default: cout<<"\t  [!] Invalid.\n";
        }
    } while(ch!='4');  // FIX Bug #9: was != 4 (int)
}

void customer_view_order_history() {
    print_header("ORDER HISTORY");
    cout<<"\t"<<left<<setw(6)<<"ID"<<setw(22)<<"Name"<<setw(12)<<"Price"<<"Date\n";
    print_separator();
    for(int c=0;c<c_cust_count;c++){
        for(int i=0;i<c_ord_count[c];i++){
            cout<<"\t"<<setw(6)<<c_ord_ids[c][i]<<setw(22)<<left
                <<c_ord_names[c][i]<<setw(12)<<right<<c_ord_prices[c][i]
                <<" "<<c_ord_dates[c][i]<<"\n";
        }
    }
}

void customer_save_order_history() {
    ofstream f("orderhistory.txt");
    if(!f){cout<<"\t[!] Error.\n";return;}
    for(int c=0;c<c_cust_count;c++){
        f<<c_ord_count[c]<<'\n';
        for(int i=0;i<c_ord_count[c];i++){
            f<<c_ord_ids[c][i]<<'\n'<<c_ord_names[c][i]<<'\n'
             <<c_ord_prices[c][i]<<'\n'<<c_ord_dates[c][i]<<'\n';
        }
    }
    f.close();
    cout<<"\t[+] Order history saved!\n";
}

void customer_submit_feedback(int ci) {
    if(c_ord_count[ci]==0){cout<<"\t[!] No orders found.\n";return;}
    cout<<"\n\tYour orders:\n";
    for(int i=0;i<c_ord_count[ci];i++)
        cout<<"\t  "<<i+1<<". "<<c_ord_names[ci][i]<<" (ID:"<<c_ord_ids[ci][i]<<")\n";
    int pc; cout<<"\tSelect product (0=cancel): "; cin>>pc;
    if(pc<1||pc>c_ord_count[ci]) return;
    int si=pc-1;
    cout<<"\tFeedback for "<<c_ord_names[ci][si]<<": ";
    cin.ignore(); cin.getline(c_feedback[ci][si],100);
    customer_save_feedback();
    cout<<"\t[+] Feedback submitted!\n";
}

void customer_save_feedback() {
    ofstream f("feedback.txt");
    if(!f) return;
    for(int c=0;c<C_MAX_CUST;c++){
        for(int i=0;i<c_ord_count[c];i++){
            if(strlen(c_feedback[c][i])>0)
                f<<c<<" "<<c_ord_ids[c][i]<<" "<<c_feedback[c][i]<<" "<<c_responses[c][i]<<"\n";
        }
    }
    f.close();
}

void customer_save_customers() {
    ofstream f("customers.txt");
    for(int i=0;i<c_cust_count;i++)
        f<<c_usernames[i]<<' '<<c_passwords[i]<<'\n';
    f.close();
}

void customer_load_order_data() {
    ifstream f("orders.txt");
    if(!f) return;
    int ci,oid,qty; char nm[50],dt[20]; double pr;
    while(f>>ci>>oid>>nm>>pr>>qty>>dt){
        int cur=c_ord_count[ci];
        c_ord_ids[ci][cur]=oid;
        strcpy(c_ord_names[ci][cur],nm);
        c_ord_prices[ci][cur]=pr;
        strcpy(c_ord_dates[ci][cur],dt);
        c_ord_count[ci]++;
    }
    f.close();
}

void customer_load_feedback_data() {
    ifstream f("feedback.txt");
    if(!f) return;
    int ci,oid; char fb[100],resp[100];
    while(f>>ci>>oid>>fb>>resp){
        for(int i=0;i<c_ord_count[ci];i++){
            if(c_ord_ids[ci][i]==oid){
                strcpy(c_feedback[ci][i],fb);
                strcpy(c_responses[ci][i],resp);
                break;
            }
        }
    }
    f.close();
}

void customer_load_catalog() {
    ifstream f("catalog.txt");
    if(!f) return;
    while(c_catalog_size<C_MAX_PROD &&
          f>>c_ids[c_catalog_size]>>c_prices[c_catalog_size]
           >>c_stock[c_catalog_size]>>c_sold[c_catalog_size]){
        f.ignore();
        f>>c_prod_names[c_catalog_size];
        f.getline(c_cats[c_catalog_size],50);
        c_catalog_size++;
    }
    f.close();
}
