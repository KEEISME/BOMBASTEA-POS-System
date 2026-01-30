#include <iostream>
#include <iomanip>
#include <string>
#include <cmath>
using namespace std;

//Sales report global variable
const int MONTHS = 12;
string month_name[MONTHS] =
{
    "January", "February", "March", "April",
    "May", "June", "July", "August",
    "September", "October", "November", "December"
};

// Fake sales for Jan–Nov, REAL for December
double monthly_sales[MONTHS] =
{
    2003.00,   // January (fake)
    1780.50,   // February (fake)
    2250.00,   // March (fake)
    1980.75,   // April (fake)
    3100.20,   // May (fake)
    2875.90,   // June (fake)
    3300.00,   // July (fake)
    2999.99,   // August (fake)
    2600.40,   // September (fake)
    3450.00,   // October (fake)
    3890.60,   // November (fake)
    2500.00    // December (fake)
};
// Current date (set in main after user input)
int current_DD = 1;
int current_MM = 1;
int current_YY = 0;

// Weekly sales: 5 weeks per month (index 0..4)
double weekly_sales[MONTHS][5] = {
    // Jan (fake weeks)
    { 500.00, 450.00, 400.00, 300.00, 353.00 },
    // Feb
    { 420.00, 380.50, 450.00, 260.00, 270.00 },
    // Mar
    { 600.00, 550.00, 500.00, 400.00, 200.00 },
    // Apr
    { 480.00, 520.00, 450.75, 400.00, 129.00 },
    // May
    { 700.00, 800.00, 600.20, 500.00, 500.00 },
    // Jun
    { 650.00, 700.90, 600.00, 500.00, 325.00 },
    // Jul
    { 800.00, 700.00, 600.00, 500.00, 400.00 },
    // Aug
    { 750.00, 700.00, 600.00, 499.99, 450.00 },
    // Sep
    { 600.00, 550.40, 500.00, 450.00, 500.00 },
    // Oct
    { 900.00, 800.00, 700.00, 650.00, 400.00 },
    // Nov
    { 1000.00, 900.00, 800.00, 700.00, 490.60 },
    // Dec 
    { 300.00, 400.00, 500.00, 600.00, 700.00 }
};



//Extra functionality
void rating();
void showPrevious();
void viewPaymentHistory();

//Rating starts here
const int MAX_RATING = 20;

int prev_service[MAX_RATING];
int prev_drinks[MAX_RATING];
int prev_clean[MAX_RATING];
string prev_feedback[MAX_RATING];
int rating_count = 0;
//Rating ends here

bool voucher_used = false;
double week4_sales = 0.0;

//User management starts here

void showMonthlyWeekBreakdown();


void run_customer_menu_loop();

void report(int DD, int MM, int YY);

void apply_voucher_mod(int& member_count, int member_ID, int arr_member_ID[], char arr_voucher[]);

void join_member_menu(string arr_member[], int& member_count, int arr_member_ID[], char arr_voucher[], int& next_member_ID, string arr_email[], string arr_phone_num[], string arr_member_pass[]);

void view_user_mod(int& user_count, int arr_user_id[], string arr_staff_name[], string arr_role_assign[], string arr_pass[]);

void add_user_mod(int arr_user_id[], int& user_count, int& next_user_id, string arr_staff_name[], string arr_role_assign[], string arr_pass[]);

void remove_user_mod(int& user_count, int arr_user_id[], string arr_staff_name[], string arr_role_assign[], string arr_pass[]);

void update_user_mod(int& user_count, string arr_staff_name[], string arr_role_assign[], string arr_pass[], int arr_user_id[]);

void staff_registeration_mod(string arr_staff_name[], int& user_count, int arr_user_id[], int& next_user_id, string arr_role_assign[]);

void member_view_mod(int& member_count, int arr_member_ID[], string arr_member[], string arr_email[], char arr_voucher[], string arr_member_pass[], string arr_phone_num[]);

void add_member_mod(int& member_count, int arr_member_ID[], string arr_member[], string arr_email[], char arr_voucher[], string arr_member_pass[], string arr_phone_num[], int& next_member_ID);

void remove_member_mod(int& member_count, int arr_member_ID[], string arr_member[], string arr_email[], char arr_voucher[], string arr_member_pass[], string arr_phone_num[], int& next_member_ID);

void update_member_mod(int& member_count, int arr_member_ID[], string arr_member[], string arr_email[], char arr_voucher[], string arr_member_pass[], string arr_phone_num[], int& next_member_ID);
//User management ends here

//Logo function
void logo()
{
    cout << "  .----------------.    .----------------.    .----------------. \n";
    cout << " | .--------------. |  | .--------------. |  | '--------------' |\n";
    cout << " | |   ______     | |  | |   ______     | |  | |  _________   | |\n";
    cout << " | |  |_   _ \\    | |  | |  |_   _ \\    | |  | | |  _   _  |  | |\n";
    cout << " | |    | |_) |   | |  | |    | |_) |   | |  | | |_/ | | \\_|  | |\n";
    cout << " | |    |  __'.   | |  | |    |  __'.   | |  | |     | |      | |\n";
    cout << " | |   _| |__) |  | |  | |   _| |__) |  | |  | |    _| |_     | |\n";
    cout << " | |  |_______/   | |  | |  |_______/   | |  | |   |_____|    | |\n";
    cout << " | |              | |  | |              | |  | |              | |\n";
    cout << " | '--------------' |  | '--------------' |  | '--------------' |\n";
    cout << "  '----------------'    '----------------'    '----------------'\n\n\n";
}

// Inventory starts here
const int MAX_PRODUCTS = 100;

// Inventory arrays
string productID[MAX_PRODUCTS] =
{
    "100", "101", "102", "103", "104",
    "105", "106", "107", "108", "109",
    "110", "111", "112", "113", "114",
    "115", "116", "117", "118"
};

string productName[MAX_PRODUCTS] = {
    "Oolong Time No see",    "Classic"      , "Brown Sugar Boba", "BoMbASTea"	,
    "J - Milk Tea"      , "Will U Berry Me?", "Honey, I Dew"    , "Peach PLEASE ",
    "T.G.I.F"			, "JasPeach"		, "Heaven Matcha"	, "Green and Red",
    "Winter Matcha"		,"Boba Matcha ?!?"	, "Matcha Latte Pro", "Say Cheese"	 ,
    "Cloud 9"			,"MyJasmine"		, "Monday"
};

int productQty[MAX_PRODUCTS] =
{
    1,2,3,4,5,
    6,7,8,9,10,
    11,12,13,14,15,
    16,17,18,19
};

double productPrice[MAX_PRODUCTS] =
{
        14.90	,	13.90	,	16.50	,
        17.90	,	14.90	,	15.00	,	14.90	,
        15.20	,	17.50	,	14.90	,	15.90	,
        16.90	,	16.50	,	17.50	,	16.50	,
        15.50	,	16.00	,	10.50	,	10.50	,
};

string productDescribe[MAX_PRODUCTS] = {
    "Oolong Tea, Milk, Brown Sugar",
    "Black Tea, Milk, Sugar",
    "Black Tea, Milk, Brown Sugar",
    "Black Tea, Milk, Brown Sugar, Vanilla Syrup, Pudding",
    "Jasmine Tea, Milk, Sugar",
    "Strawberry, Strawberry Puree, Jasmine Tea",
    "Honeydew, Jasmine Green Tea, Sugar",
    "Peach Fruit, Peach Syrup, Oolong Tea",
    "Jasmine Green Tea, Honeydew, Strawberry, Peach, Honey",
    "Jasmine Green Tea, Fresh Peach, Peach Syrup, Sugar",
    "Matcha, Milk, Sweet Red Beans",
    "Matcha, Milk, Sugar",
    "Matcha, Milk, Whipped Cream, Sugar",
    "Matcha, Milk, Brown Sugar Syrup, Pearls",
    "Matcha, Milk, Vanilla Syrup",
    "Jasmine Tea, Sugar, Cheese Cream Cap",
    "Oolong Tea, Sweet Cream Foam",
    "Jasmine Tea, Honey",
    "Ceylon Black Tea, Honey",
};
int productCount = 19;

//Function to search for product index by ID
int findProductIndex(string id) {
    for (int i = 0; i < productCount; i++) {
        if (productID[i] == id)
            return i;
    }
    return -1;
}
//Function to search for product index by Name
int findProductIndexByName(string name) {
    for (int i = 0; i < productCount; i++) {
        if (productName[i] == name)
            return i;
    }
    return -1;
}

// Validation functions for quantity and price
int validateQTY(int qty) {
    while (qty < 0) {
        system("cls");
        cout << "Quantity cannot be negative! Please enter again: ";
        cin >> qty;
    }
    return qty;
}

double validatePrice(double price) {
    while (price < 0) {
        system("cls");
        cout << "Price cannot be negative! Please enter again: ";
        cin >> price;
    }
    return price;
}

//Validation functions for integer and double inputs
int inputInt(string prompt) {
    int num;
    cout << prompt;
    cin >> num;
    while (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Invalid input! Please enter a number.\n";
        cout << prompt;
        cin >> num;
    }
    cin.ignore(1000, '\n');
    return num;
}

double inputDouble(string prompt) {
    double num;
    cout << prompt;
    cin >> num;
    while (cin.fail()) {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Invalid input! Please enter a number.\n";
        cout << prompt;
        cin >> num;
    }
    cin.ignore(1000, '\n');
    return num;
}
//Inventory ends here

//Sales starts here
#define MAX_DRINKS 19
#define MAX_EXTRA 4
#define OFF_SET 100
#define MAX_LEVEL 5
#define MAX_ORDER 10

string ordered_drinks[MAX_ORDER];
double ordered_price[MAX_ORDER];
int ordered_drinks_code[MAX_ORDER];
int ordered_quantity[MAX_ORDER];
string ordered_comment[MAX_ORDER];
int drinks_count = 0;
double grand_total = 0.0;

//Drinks Code 
#define M_drinks_name productName
#define M_drinks_price productPrice

//Size that can be chosen
string M_size_name[MAX_EXTRA] =
{
        " ","Small","Medium(+2.00)","Large(+5.00)"
};

//Ice level that can be chosen
string M_ice_lvl[MAX_LEVEL] =
{
        "HOT", "No Ice", "Less Ice", "Normal Ice",
        "Extra Ice"

};


//Sugar Level of the drinks
string M_sugar_lvl[MAX_LEVEL] =
{
    "NO SUGAR","25% Light Sugar","50% Half Sugar","75% Less Sugar"
    ,"100% Normal Sugar"
};

//Name of the extra topping
string M_extra_name[MAX_EXTRA] =
{
        "Pudding", "Extra Boba","Cheese Foam","Extra Milk"
};

//Price of the extra topping
double M_price_extra[MAX_EXTRA] =
{
        1.50, 1.80, 3.50, 1.00
};

#define Availability productQty

int Sales_Record[MAX_PRODUCTS] = { 0 };
//declare modules
void M_drinks();//This is for displaying big drinks menu
void order(string M_drinks_name[], double M_drinks_price[], string M_ice_lvl[], string M_sugar_lvl[], string M_extra_name[], double M_price_extra[], int Availability[]);//This is for order
void learn_more();//This is for displaying the description of the drinks
void cart();//This is for displaying  the order that has been added
void remove_drinks();//This is for removing the drinks in the cart

void sales_record();//This is to display sales record
void LearnDrink(int i);//This is to display the brief description of the drinks
int no_infinite_loopInt(int min, int max, string what_u_want_to_say);//This is to let if the user type alphabet and the function will keep looping 
double Calculate_total();// calculate total
//Sales ends here



//Payment starts here
struct PaymentRecord {
    int payment_id;
    int sales_id;
    string payment_method;
    string payment_status;
    double total_amount = 0.00;
    double balance = 0.00;
    double paid_amount = 0.00;
};

PaymentRecord paymentDB[100];
int paymentCount = 0;

//HELPER FUNCTIONS
bool isDigits(const string& s) {
    if (s.empty()) return false;
    for (size_t i = 0; i < s.size(); ++i) {
        char c = s[i];
        if (c < '0' || c > '9') return false;
    }
    return true;
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

//SEARCH FUNCTIONS
PaymentRecord* searchPayment(int payment_id) {
    for (int i = 0; i < paymentCount; ++i) {
        if (paymentDB[i].payment_id == payment_id) return &paymentDB[i];
    }
    return nullptr;
}

bool paymentForCurrentOrder() {
    system("CLS");


    double subtotal = Calculate_total();
    const double tax_rate = 0.06;
    double voucher_discount = 0.0;
    double discount_amount;
    double discounted_subtotal;
    double tax_amount;
    double final_total;

    int delivery = 0;
    double total = 0;
    double purchase = 10.0;
    double delivery_fee = 5.0;

    do {
        logo();
        cout << "Do you want to dine in or delivery?" << endl;
        cout << "1. Dine in" << endl;
        cout << "2. Delivery" << endl;
        cout << "Enter your choice: ";
        cin >> delivery;
        cin.ignore(1000, '\n');
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            system("cls");
            cout << "Invalid input! Please try again.\n" << endl;
            continue;
        }

        switch (delivery) {
        case 1: {
            delivery_fee = 0.0;
            break;
        }
        case 2: {
            string del_name, del_address;
            int del_phone;

            cout << "Enter your name: ";
            getline(cin, del_name);

            while (del_name.empty()) {
                system("cls");
                cout << "Name cannot be empty. Enter your name: ";
                getline(cin, del_name);
            }

            cout << "Enter your contact number: ";
            cin >> del_phone;
            cin.ignore(1000, '\n');
            while (cin.fail()) {
                cin.clear();
                cin.ignore(1000, '\n');
                system("cls");
                cout << "Invalid input! Enter your contact number: ";
                cin >> del_phone;
                cin.ignore(1000, '\n');
            }
            cout << "Enter your address: ";
            getline(cin, del_address);
            while (del_address.empty()) {
                system("cls");
                cout << "Address cannot be empty. Enter your address: ";
                getline(cin, del_address);
            }
            delivery_fee = 5.0;
            system("cls");
            cout << "\n=======================================================================\n";
            cout << "                       Delivery Details:\n";
            cout << "\n=======================================================================\n";
            cout << "Name: " << del_name << endl;
            cout << "Contact Number: " << del_phone << endl;
            cout << "Delivery address: " << del_address << endl;
            cout << "Delivery fee of RM 5 is applied.\n";

            break;
        }
        default: {
            system("cls");
            cout << "Invalid input. Please try again.\n" << endl;
        }
        }
    } while (delivery != 1 && delivery != 2);


    if (voucher_used == true) {
        cout << "Voucher Applied: 10% discount\n";
        voucher_discount = 0.1;
    }


    discount_amount = subtotal * voucher_discount;
    discounted_subtotal = subtotal - discount_amount;
    tax_amount = discounted_subtotal * tax_rate;
    final_total = discounted_subtotal + tax_amount + delivery_fee;

    cout << "=======================================\n" << endl;
    cout << "\n         Invoice\n" << endl;
    cout << "=======================================\n" << endl;
    cout << fixed << setprecision(2);

    int total_items = 0;
    for (int i = 0; i < drinks_count; i++) {
        double unit_price = ordered_price[i] / ordered_quantity[i];
        cout << left << setw(2) << (i + 1) << ". " << setw(30) << ordered_drinks[i]
            << right << setw(3) << ordered_quantity[i] << " x RM " << fixed << setprecision(2) << unit_price
            << " = RM " << ordered_price[i] << endl;
        total_items += ordered_quantity[i];
        if (ordered_comment[i] != "") {
            cout << "   " << "Note: " << ordered_comment[i] << endl;
        }
    }
    cout << left << setw(35) << setfill('-') << '-' << endl;
    cout << setfill(' ');
    cout << "\nTotal Items : " << total_items << endl;
    cout << "Subtotal  : RM " << subtotal << "\n";
    cout << "Discount    : RM " << discount_amount << "\n";
    cout << "Tax (6%)    : RM " << tax_amount << "\n";
    cout << "Delivery Fee: RM " << delivery_fee << "\n";
    cout << "Final Total : RM " << final_total << "\n";
    cout << "\nSelect Payment Method:\n";
    cout << "[1] Cash\n[2] Credit Card\n[3] e-Wallet\n[0] Cancel\n";

    int method;

    if (!(cin >> method)) {
        clearInput();
        cout << "Invalid input.\n";
        return false;

    }
    string payment_method;
    string status = "Failed";
    double balance = 0.0;
    double paid_amount = 0.0;
    if (method == 0) {
        cout << "Payment cancelled. Returning to main menu.\n";
        return false;
    }
    else if (method == 1) {
        payment_method = "Cash";
        double cash;
        bool insufficient;

        do {
            insufficient = false;
            cout << "Enter Amount Paid (or 0 to cancel): RM ";
        
            if (!(cin >> cash)) {
                clearInput();
                cout << "Invalid input.\n";
                insufficient = true;
                continue;
            }

            cash = round(cash * 100) / 100;
            final_total = round(final_total * 100) / 100;

            if (cash == 0) {
                cout << "Payment cancelled. Returning to main menu.\n";
                return false;
            }
            else if (cash < final_total) {
                cout << "Insufficient cash. Need RM " << fixed << setprecision(2) << final_total << ".\n";
                insufficient = true;
                continue;
			}

            status = "Successful";
            paid_amount = cash;
            balance = cash - final_total;
            break;
        } while (insufficient);
    }
    else if (method == 2) {
        payment_method = "Credit Card";
        int attempts = 0;
        const int MAX_ATTEMPTS = 3;
        string card_number, cvv;
        bool ok = false;
        while (attempts < MAX_ATTEMPTS) {
            attempts++;
            cout << "Enter Card Number (16 digits) or type CANCEL to go back: ";
            cin >> card_number;
            if (card_number == "CANCEL" || card_number == "cancel")
            {
                cout << "Payment cancelled. Returning to main menu.\n";
                return false;
            }
            if (!isDigits(card_number) || card_number.length() != 16)
            {
                cout << "Invalid card number. Must be 16 digits. Try again.\n";
                continue;
            }
            cout << "Enter CVV (3 digits) or type CANCEL to go back: ";
            cin >> cvv;
            if (cvv == "CANCEL" || cvv == "cancel")
            {
                cout << "Payment cancelled. Returning to main menu.\n";
                return false;
            }
            if (!isDigits(cvv) || cvv.length() != 3)
            {
                cout << "Invalid CVV.\n";
                continue;
            }
            ok = true;
            break;
        }
        if (!ok)
        {
            cout << "Card payment aborted.\n";
            return false;
        }
        status = "Successful";
        paid_amount = final_total;
        balance = 0.0;
    }
    else if (method == 3) {
        payment_method = "e-Wallet";
        double amt;
        bool insufficient;

        do {
            insufficient = false;
            cout << "\n--- e-Wallet Payment ---\n";
            cout << "Scan to Pay :\n";
            cout << "########################################\n";
            cout << "########################################\n";
            cout << "########################################\n";
            cout << "#####           ###  ## #   ###   ######\n";
            cout << "#####  #######    ##   ##   ######    ##\n";
            cout << "#####  ##   ##   ####  ###  ##  ##  ####\n";
            cout << "#####  ##   ##   ###  ## #  ##  ##  ####\n";
            cout << "#####  #######   ###  ## #  ######  ####\n";
            cout << "#####             ###  ##          #####\n";
            cout << "#####  ##  ####   ###  ## #   ###  #####\n";
            cout << "#####  ##  ####   ###  ## #   ###  #####\n";
            cout << "#####  ##  ####   ###  ## #   ###  #####\n";
            cout << "#####  ##  ####   ###  ## #   ###  #####\n";
            cout << "#####             ###  ## #   ###  #####\n";
            cout << "#####  #######    ##   ##   ##     #####\n";
            cout << "#####  ##   ##   ####  ###  ## #   #####\n";
            cout << "#####  ##   ##   ###  ## #   ###  ######\n";
            cout << "#####  #######   ###  ## #   ###   #####\n";
            cout << "########################################\n";
            cout << "########################################\n";
            cout << "########################################\n";
            cout << "Enter e-Wallet Amount (or 0 to cancel): RM ";
            
            if (!(cin >> amt))
            {
                clearInput();
                cout << "Invalid input.\n";
                insufficient = true;
                continue;
            }

            amt = round(amt * 100) / 100;
            final_total = round(final_total * 100) / 100;

            if (amt == 0)
            {
                cout << "Payment cancelled. Returning to main menu.\n";
                return false;
            }
            else if (amt < final_total)
            {
                cout << "Insufficient amount. Need RM " << fixed << setprecision(2) << final_total << ".\n";
                insufficient = true;
                continue;
            }
            status = "Successful";
            paid_amount = amt;
            balance = amt - final_total;
            break;
		}while (insufficient);
    }
    else {
        cout << "Invalid method.\n";
        return false;
    }
    system("CLS");
    cout << "\n========================================\n";
    cout << "          PAYMENT RECEIPT\n";
    cout << "========================================\n";
    cout << left << setw(35) << setfill('-') << '-' << endl;
    cout << setfill(' ');
    total_items = 0;
    for (int i = 0; i < drinks_count; i++) {
        double unit_price = ordered_price[i] / ordered_quantity[i];
        cout << left << setw(2) << (i + 1) << ". " << setw(30) << ordered_drinks[i]
            << right << setw(3) << ordered_quantity[i] << " x RM " << fixed << setprecision(2) << unit_price
            << " = RM " << ordered_price[i] << endl;
        total_items += ordered_quantity[i];
        if (ordered_comment[i] != "") {
            cout << "   " << "Note: " << ordered_comment[i] << endl;
        }
    }
    cout << left << setw(35) << setfill('-') << '-' << endl;
    cout << setfill(' ');
    cout << "Total Items : " << total_items << endl;
    cout << "Subtotal    : RM " << fixed << setprecision(2) << subtotal << endl;
    cout << "Discount    : RM " << discount_amount << "\n";
    cout << "Tax (6%)    : RM " << tax_amount << endl;
    cout << "Final Total : RM " << final_total << endl;
    cout << "Method      : " << payment_method << endl;
    cout << "Paid Amount : RM " << paid_amount << endl;
    if (balance > 0)
        cout << "Change      : RM " << balance << endl;
    cout << "\n Payment Successful! Thank you!\n\n";
    for (int i = 0; i < drinks_count; i++) {
        int drinks_code = ordered_drinks_code[i];
        int idxSR = findProductIndex(to_string(drinks_code));
        if (idxSR != -1) {
            Sales_Record[idxSR] += ordered_quantity[i];
        }
        system("PAUSE");
    }
    paymentDB[paymentCount].payment_id = paymentCount + 1;
    paymentDB[paymentCount].sales_id = paymentCount + 1;
    paymentDB[paymentCount].payment_method = payment_method;
    paymentDB[paymentCount].payment_status = status;
    paymentDB[paymentCount].total_amount = final_total;
    paymentDB[paymentCount].paid_amount = paid_amount;
    paymentDB[paymentCount].balance = balance;

    paymentCount++;

    // Add real sale to December only when successful
    if (status == "Successful") {
        // ensure current_MM/current_DD are valid
        int m = (current_MM >= 1 && current_MM <= 12) ? (current_MM - 1) : 11; // default to Dec if invalid
        int w = (current_DD >= 1 && current_DD <= 31) ? ((current_DD - 1) / 7) : 4;
        if (w < 0) w = 0; if (w > 4) w = 4;


        monthly_sales[m] += final_total;
        weekly_sales[m][w] += final_total;
    }

    week4_sales += final_total;
    drinks_count = 0;
    voucher_used = false;



    rating();


    return true;
}
//Payment ends here


//Main function
int main()
{
    const int SIZE = 100;
    char  name[30], member, manage_member, check_voucher, exit_or_not, arr_voucher[SIZE] = { 'N', 'N','Y' };
    string password, member_pass, user_name, number_of_sign, full_name, staff_name, bank_name, address, arr_staff_name[SIZE] = { "adam","john","henry" }, role_assign, arr_role_assign[SIZE] = { "boss","bartenter","waiter" }, arr_pass[SIZE] = { "12345" ,"11111", "12222" }, arr_member[SIZE] = { "ali", "abu", "mei mei" }, arr_email[SIZE] = { "ali@gmail.com", "abu@gmail.com", "meimei@yahoo.com" }, arr_member_pass[SIZE] = { "12345", "00000","11111" }, arr_phone_num[SIZE] = { "016-233-5555","014-222-1234","011-2314-998" };
    int DD, MM, try_count, user_identiti, function_management, user_management, assign_user, number, arr_staff[SIZE] = { 1,2,3 }/*count*/, user_count, arr_user_id[SIZE] = { 1,2,3 }, next_user_id = 4, member_count, member_ID, arr_member_ID[SIZE] = { 1,2,3 }, next_member_ID = 4;

    const int YY = 25;


    member_count = 3;
    user_count = 3;

    exit_or_not = 'n';
    number = 0;



    logo();
    cout << setw(64) << setfill('-') << "\n";
    cout << "\n     HI, WELCOME TO BOMBASTEA POS SYSTEM\n\n";
    cout << setw(64) << setfill('-') << "\n";
    cout << "What date is today (DD/MM)\n";
    do
    {
        cout << "DD : ";
        cin >> DD;
        if (cin.fail() || DD > 31 || DD < 1)
        {
            cout << "Invalid input. Please try with valid day number\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }
    } while (cin.fail() || DD > 31 || DD < 1);
    do
    {
        cout << "MM : ";
        cin >> MM;
        if (cin.fail() || MM > 12 || MM < 1)
        {
            cout << "Invalid input. Please try with valid month number\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }
    } while (cin.fail() || MM > 12 || MM < 1);

    cin.ignore();
    cout << "How should I call you, my dear customer? \n";
    cout << "Enter your name : ";
    cin.get(name, 30);
    system("CLS");


    current_DD = DD;
    current_MM = MM;
    current_YY = YY;

    do
    {

        logo();
        cout << setw(64) << setfill('-') << "\n";
        cout << "\n     HI, " << name << "  WELCOME TO BOMBASTEA POS SYSTEM\n\n";
        cout << setw(64) << setfill('-') << "\n";

        cout << "\n[1] Guest" << endl;
        cout << "[2] Admin" << endl;
        cout << "[0] Exit" << endl;
        cout << setfill('-') << setw(64) << "" << endl;

        cout << DD << "/" << MM << "/" << YY << "\n\n";

        user_identiti = inputInt("Enter your choice : ");

        cout << setfill('-') << setw(64) << "" << endl;
        system("CLS");

        switch (user_identiti)
        {
        case 1:
        {
            system("CLS");
            do
            {
                logo();
                cout << setfill('-') << setw(64) << "\n" << endl;
                cout << "Hi, " << name << " are you our member ? (Y / N) : ";
                cin >> member;
                cin.ignore(1000, '\n');


                if (member == 'Y' || member == 'y')
                {
                    try_count = 0;
                    bool find = false;


                    do
                    {

                        cout << "Enter member ID : ";
                        cin >> member_ID;
                        cin.ignore(1000, '\n');
                        cout << "Enter password : ";
                        cin >> member_pass;
                        cin.ignore(1000, '\n');
                        for (int i = 0; i < member_count; i++)
                        {
                            if (arr_member_pass[i] == member_pass && arr_member_ID[i] == member_ID)
                            {
                                find = true;

                            }
                        }
                        if (find == true)
                        {
                            system("CLS");
                            do
                            {

                                cout << "Hi, " << name << " Do you want to check your voucher availability? (Y/N): ";
                                cin >> check_voucher;
                                cin.ignore(1000, '\n');
                                if (check_voucher == 'Y' || check_voucher == 'y')
                                {
                                    apply_voucher_mod(member_count, member_ID, arr_member_ID, arr_voucher);


                                }
                                else if (check_voucher == 'N' || check_voucher == 'n')
                                {
                                    run_customer_menu_loop();
                                    break;

                                }
                                else
                                {
                                    cout << "Invalid input, please try with Y or N";
                                }
                                break;

                            } while (member != 'Y' && member != 'y' && member != 'N' && member != 'n');

                        }
                        else
                        {
                            system("CLS");
                            cout << "Wrong member id or password. Please try again\n";
                            try_count++;
                        }
                        if (try_count > 3)
                        {
                            cout << "Exceed maximum attempt. Please try again later\n\n";
                            break;
                        }
                    } while (find != true);
                }

                else if (member == 'N' || member == 'n')
                {

                    join_member_menu(arr_member, member_count, arr_member_ID, arr_voucher, next_member_ID, arr_email, arr_phone_num, arr_member_pass);
                    break;
                }
                else
                {
                    system("CLS");
                    cout << "\n" << "Invalid input. Please try again" << endl << endl;


                }
            } while (member != 'y' && member != 'Y' && member != 'n' && member != 'N');



        }
        break;
        case 2:
        {

            try_count = 0;
            bool login = false;
            do
            {
                logo();
                cout << setfill('-') << setw(64) << "\n" << endl;
                cout << "\n     HI, " << name << "  WELCOME TO BOMBASTEA ADMIN SYSTEM\n" << endl;
                cout << setfill('-') << setw(64) << "\n" << endl;

                cout << "ENTER USER ID or enter 0 to exit: ";
                cin >> user_name;
                cin.ignore(1000, '\n');

                if (user_name == "0")
                {
                    system("CLS");
                    break;
                }

                cout << "ENTER PASSWORD or enter 0 to exit: ";
                cin >> password;
                cin.ignore(1000, '\n');

                system("CLS");

                if (password == "0")
                {
                    break;
                }

                cout << setfill('-') << setw(64) << "" << endl;

                for (int i = 0; i < user_count; i++)
                {
                    if (arr_staff_name[i] == user_name && arr_pass[i] == password)
                    {
                        login = true;
                    }
                }

                if (login == true)
                {
                    do
                    {
                        logo();
                        cout << setw(64) << setfill('-') << "\n";
                        cout << "\n     WELCOME " << user_name << ".\n\n";
                        cout << setw(64) << setfill('-') << "\n";

                        cout << "\n[1] Inventory\n";
                        cout << "[2] Sale report\n";
                        cout << "[3] User management\n";
                        cout << "[4] Show ratings\n";
                        cout << "[5] Payment Records\n";
                        cout << "[0] Exit\n";
                        cout << setfill('-') << setw(64) << "\n" << endl;
                        cout << "Enter your choice : ";
                        function_management = inputInt("");
                        system("CLS");
                        switch (function_management) {
                        case 1: {
                            int choice;
                            //First loop for inventory menu
                            do {
                                cout << "\n==== BoomBasTea Shop Inventory ====\n";
                                cout << "[1] Add Product\n";
                                cout << "[2] Update Product\n";
                                cout << "[3] Remove Product\n";
                                cout << "[4] Search Product\n";
                                cout << "[5] List All Products\n";
                                cout << "[0] Exit\n";

                                choice = inputInt("Enter choice: ");
                                cin.ignore(1000, '\n');
                                //Check the input is valid integer
                                if (cin.fail()) {
                                    cin.clear();
                                    cin.ignore(1000, '\n');
                                    system("cls");
                                    cout << "Invalid input! Enter a number.\n";
                                    continue;
                                }

                                switch (choice) {

                                    //Add product
                                case 1: {
                                    if (productCount >= MAX_PRODUCTS) {
                                        system("cls");
                                        cout << "Inventory Full! Cannot add more products.\n";
                                        break;
                                    }

                                    string invenid, invenname, invendescribe;
                                    int invenqty;
                                    double invenprice;

                                    cout << "Enter Product ID: ";
                                    getline(cin, invenid);
                                    while (invenid.empty()) {//Validate empty ID
                                        system("cls");
                                        cout << "ID cannot be empty. Enter Product ID: ";
                                        getline(cin, invenid);
                                    }

                                    if (findProductIndex(invenid) != -1) {
                                        system("cls");
                                        cout << "Error: Product ID already exists!\n";
                                        break;
                                    }
                                    //Input product details
                                    cout << "Enter Product Name: ";
                                    getline(cin, invenname);
                                    while (invenname.empty()) {
                                        system("cls");
                                        cout << "Name cannot be empty. Enter Product Name: ";
                                        getline(cin, invenname);
                                    }

                                    if (findProductIndexByName(invenname) != -1) {
                                        system("cls");
                                        cout << "Error: Product Name already exists!\n";
                                        break;
                                    }

                                    invenqty = inputInt("Enter Quantity: ");
                                    invenqty = validateQTY(invenqty);

                                    invenprice = inputDouble("Enter Price (RM): ");
                                    invenprice = validatePrice(invenprice);

                                    cout << "Enter the description: ";
                                    getline(cin, invendescribe);
                                    //Store product details in arrays
                                    productID[productCount] = invenid;
                                    productName[productCount] = invenname;
                                    productQty[productCount] = invenqty;
                                    productPrice[productCount] = invenprice;
                                    productDescribe[productCount] = invendescribe;
                                    productCount++;

                                    system("cls");
                                    cout << "Product Added Successfully!\n";
                                    break;
                                }

                                      //Update product
                                case 2: {
                                    string invenid;

                                    cout << "Enter Product ID to Update: ";
                                    getline(cin, invenid);
                                    while (invenid.empty()) {
                                        system("cls");
                                        cout << "ID cannot be empty. Enter Product ID: ";
                                        getline(cin, invenid);
                                    }


                                    int idx = findProductIndex(invenid);
                                    if (idx == -1) {
                                        system("cls");
                                        cout << "Product not found!\n";
                                        break;
                                    }
                                    else {// Display product details before update
                                        system("cls");
                                        cout << "\n--- Product Found ---\n";
                                        cout << "ID: " << productID[idx] << "\n";
                                        cout << "Name: " << productName[idx] << "\n";
                                        cout << "Quantity: " << productQty[idx] << "\n";
                                        cout << "Price: RM" << fixed << setprecision(2) << productPrice[idx] << "\n";
                                        cout << "Description: " << productDescribe[idx] << "\n";
                                    }
                                    //New loop for updating fields
                                    int updateoption;
                                    do {
                                        int newQty;
                                        double newPrice;

                                        cout << "\n==== BoomBasTea Shop Inventory ====\n";
                                        cout << "Select field to update:\n";
                                        cout << "[1] ID\n";
                                        cout << "[2] Name\n";
                                        cout << "[3] Quantity\n";
                                        cout << "[4] Price\n";
                                        cout << "[5] Description\n";
                                        cout << "[6] Show current details\n";
                                        cout << "[0] Exit\n";
                                        updateoption = inputInt("Enter option: ");

                                        switch (updateoption) {
                                        case 1://Update ID
                                        {
                                            string newID;
                                            cout << "Enter new Product ID: ";
                                            getline(cin, newID);
                                            while (newID.empty()) {
                                                system("cls");
                                                cout << "ID cannot be empty. Enter Product ID: ";
                                                getline(cin, newID);
                                            }
                                            if (findProductIndex(newID) != -1) {
                                                system("cls");
                                                cout << "Error: Product ID already exists!\n";
                                                break;
                                            }
                                            productID[idx] = newID;
                                            system("cls");
                                            cout << "Product ID Updated Successfully!\n";
                                            break;
                                        }
                                        case 2://Update Name
                                        {
                                            string newName;
                                            cout << "Enter new Product Name: ";
                                            getline(cin, newName);
                                            while (newName.empty()) {
                                                system("cls");
                                                cout << "Name cannot be empty. Enter Product Name: ";
                                                getline(cin, newName);
                                            }
                                            if (findProductIndexByName(newName) != -1) {
                                                system("cls");
                                                cout << "Error: Product Name already exists!\n";
                                                break;
                                            }
                                            productName[idx] = newName;
                                            system("cls");
                                            cout << "Product Name Updated Successfully!\n";
                                            break;
                                        }
                                        case 3://Update Quantity
                                        {
                                            newQty = inputInt("Enter Quantity: ");
                                            newQty = validateQTY(newQty);
                                            productQty[idx] = newQty;
                                            system("cls");
                                            cout << "Quantity Updated Successfully!\n";
                                            break;
                                        }
                                        case 4: {//Update Price
                                            newPrice = inputDouble("Enter Price (RM): ");
                                            newPrice = validatePrice(newPrice);
                                            productPrice[idx] = newPrice;
                                            system("cls");
                                            cout << "Price Updated Successfully!\n";
                                            break;
                                        }
                                        case 5://Update Description
                                        {
                                            string newDescribe;
                                            cout << "Enter new description: ";
                                            getline(cin, newDescribe);
                                            productDescribe[idx] = newDescribe;
                                            system("cls");
                                            cout << "Description Updated Successfully!\n";
                                            break;
                                        }
                                        case 6: {//Show current details
                                            system("cls");
                                            cout << "\n--- Current details ---\n";
                                            cout << "ID: " << productID[idx] << "\n";
                                            cout << "Name: " << productName[idx] << "\n";
                                            cout << "Quantity: " << productQty[idx] << "\n";
                                            cout << "Price: RM" << fixed << setprecision(2) << productPrice[idx] << "\n";
                                            cout << "Description: " << productDescribe[idx] << "\n";
                                            break;
                                        }
                                        case 0: {//Exit update loop
                                            system("cls");
                                            cout << "Update completed.\n";
                                            goto exit_update;
                                        }
                                        default: {//Invalid option
                                            system("cls");
                                            cout << "Invalid option! Please try again!\n";
                                            break;
                                        }
                                        }
                                    } while (updateoption != 0);
                                exit_update:
                                    break;
                                }

                                      //Delete product
                                case 3: {
                                    string invenid;

                                    cout << "Enter Product ID to Delete: ";
                                    getline(cin, invenid);
                                    while (invenid.empty()) {
                                        system("cls");
                                        cout << "ID cannot be empty. Enter Product ID: ";
                                        getline(cin, invenid);
                                    }

                                    int idx = findProductIndex(invenid);
                                    if (idx == -1) {
                                        system("cls");
                                        cout << "Product Not Found!\n";
                                        break;
                                    }
                                    else {
                                        system("cls");
                                        cout << "\n--- Product Found ---\n";
                                        cout << "ID: " << productID[idx] << "\n";
                                        cout << "Name: " << productName[idx] << "\n";
                                        cout << "Quantity: " << productQty[idx] << "\n";
                                        cout << "Price: RM" << fixed << setprecision(2) << productPrice[idx] << "\n";
                                        cout << "Description: " << productDescribe[idx] << "\n";
                                    }
                                    //Confirm deletion
                                    char confirm;
                                    cout << "Are you sure you want to delete " << productName[idx] << "? (Y/N): ";
                                    cin >> confirm;
                                    cin.ignore(1000, '\n');

                                    if (confirm == 'Y' || confirm == 'y') {
                                        for (int i = idx; i < productCount - 1; i++) {//Shift products to fill deleted spot
                                            productID[i] = productID[i + 1];
                                            productName[i] = productName[i + 1];
                                            productQty[i] = productQty[i + 1];
                                            productPrice[i] = productPrice[i + 1];
                                        }
                                        productCount--;
                                        system("cls");
                                        cout << "Product Deleted Successfully!\n";
                                    }
                                    else {
                                        system("cls");
                                        cout << "Deletion Cancelled.\n";
                                    }

                                    break;
                                }

                                      //Search product
                                case 4: {
                                    int invenqty;
                                    double invenprice;
                                    int searchOption;

                                    system("cls");
                                    do {//New loop for search options


                                        cout << "\n==== BoomBasTea Shop Inventory ====\n";
                                        cout << "Search product by:\n";
                                        cout << "[1] ID\n";
                                        cout << "[2] Name\n";
                                        cout << "[3] Quantity\n";
                                        cout << "[4] Price\n";
                                        cout << "[0] Exit\n";
                                        searchOption = inputInt("Enter option: ");

                                        switch (searchOption) {
                                        case 1: {//Search by ID
                                            string invenid;

                                            cout << "Enter Product ID to Search: ";
                                            getline(cin, invenid);
                                            while (invenid.empty()) {
                                                system("cls");
                                                cout << "ID cannot be empty. Enter Product ID: ";
                                                getline(cin, invenid);
                                            }

                                            int idx = findProductIndex(invenid);
                                            if (idx == -1) {
                                                system("cls");
                                                cout << "Product Not Found!\n";
                                            }
                                            else {
                                                system("cls");
                                                cout << "\n--- Search Results ---\n";
                                                cout << "ID: " << productID[idx] << "\n";
                                                cout << "Name: " << productName[idx] << "\n";
                                                cout << "Quantity: " << productQty[idx] << "\n";
                                                cout << "Price: RM" << fixed << setprecision(2) << productPrice[idx] << "\n";
                                                cout << "Description: " << productDescribe[idx] << "\n";
                                            }
                                            break;
                                        }
                                        case 2: {//Search by Name
                                            string invenname;

                                            cout << "Enter Product Name to Search: ";
                                            getline(cin, invenname);
                                            while (invenname.empty()) {
                                                system("cls");
                                                cout << "Name cannot be empty. Enter Product Name: ";
                                                getline(cin, invenname);
                                            }
                                            int idx = findProductIndexByName(invenname);
                                            if (idx == -1) {
                                                system("cls");
                                                cout << "Product Not Found!\n";
                                            }
                                            else {
                                                system("cls");
                                                cout << "\n--- Search Results ---\n";
                                                cout << "ID: " << productID[idx] << "\n";
                                                cout << "Name: " << productName[idx] << "\n";
                                                cout << "Quantity: " << productQty[idx] << "\n";
                                                cout << "Price: RM" << fixed << setprecision(2) << productPrice[idx] << "\n";
                                                cout << "Description: " << productDescribe[idx] << "\n";
                                            }
                                            break;
                                        }
                                        case 3: {//Search by Quantity
                                            bool found = false;
                                            invenqty = inputInt("Enter Quantity: ");
                                            invenqty = validateQTY(invenqty);

                                            system("cls");
                                            //Check if any product matches the quantity
                                            for (int i = 0; i < productCount; i++) {
                                                if (productQty[i] == invenqty) {
                                                    found = true;
                                                    break;
                                                }
                                            }

                                            if (!found) {
                                                cout << "No products found with quantity: " << invenqty << "!\n";
                                            }
                                            else {
                                                cout << "\n==== Search Results ====\n";
                                                cout << left << setfill(' ')
                                                    << setw(5) << "No."
                                                    << setw(12) << "ID"
                                                    << setw(20) << "Name"
                                                    << setw(12) << "Quantity"
                                                    << setw(14) << "Price (RM)"
                                                    << setw(20) << "Description"
                                                    << endl
                                                    << string(80, '-') << endl;
                                                //Display all products matching the quantity
                                                for (int i = 0; i < productCount; i++) {
                                                    if (productQty[i] == invenqty) {
                                                        cout << left
                                                            << setw(5) << (i + 1)
                                                            << setw(12) << productID[i]
                                                            << setw(20) << productName[i]
                                                            << setw(12) << productQty[i]
                                                            << "RM" << setw(12) << fixed << setprecision(2) << productPrice[i]
                                                            << setw(20) << productDescribe[i]
                                                            << endl;
                                                    }
                                                }
                                            }
                                            break;
                                        }
                                        case 4: {//Search by Price
                                            bool found = false;
                                            invenprice = inputDouble("Enter Price: ");
                                            invenprice = validatePrice(invenprice);

                                            system("cls");

                                            for (int i = 0; i < productCount; i++) {
                                                if (productPrice[i] == invenprice) {
                                                    found = true;
                                                    break;
                                                }
                                            }

                                            if (!found) {
                                                cout << "No products found with Price(RM): " << invenprice << "!\n";
                                            }
                                            else {
                                                cout << "\n==== Search Results ====\n";
                                                cout << left << setfill(' ')
                                                    << setw(5) << "No."
                                                    << setw(12) << "ID"
                                                    << setw(20) << "Name"
                                                    << setw(12) << "Quantity"
                                                    << setw(14) << "Price (RM)"
                                                    << setw(20) << "Description"
                                                    << endl
                                                    << string(80, '-') << endl;

                                                for (int i = 0; i < productCount; i++) {
                                                    if (productPrice[i] == invenprice) {
                                                        cout << left << setfill(' ')
                                                            << setw(5) << (i + 1)
                                                            << setw(12) << productID[i]
                                                            << setw(20) << productName[i]
                                                            << setw(12) << productQty[i]
                                                            << "RM" << setw(12) << fixed << setprecision(2) << productPrice[i]
                                                            << setw(20) << productDescribe[i]
                                                            << endl;
                                                    }
                                                }
                                            }
                                            break;
                                        }


                                        case 0: {//Exit search loop
                                            system("cls");
                                            cout << "Search completed.\n";
                                            goto exit_search;
                                        }
                                        default: {//Invalid option
                                            system("cls");
                                            cout << "Invalid option! Please try again!\n";
                                            break;
                                        }
                                        }
                                    } while (searchOption != 0);
                                exit_search:
                                    break;
                                }

                                      //List all products
                                case 5: {
                                    if (productCount == 0) {
                                        system("cls");
                                        cout << "No Products in Inventory.\n";
                                        break;
                                    }
                                    else {
                                        system("cls");
                                        cout << "\n==== PRODUCT LIST ====\n";
                                        cout << left << setfill(' ')
                                            << setw(5) << "No."
                                            << setw(12) << "ID"
                                            << setw(20) << "Name"
                                            << setw(12) << "Quantity"
                                            << setw(14) << "Price (RM)"
                                            << setw(20) << "Description"
                                            << endl
                                            << string(80, '-') << endl;
                                    }
                                    for (int i = 0; i < productCount; i++) {
                                        cout << left << setfill(' ')
                                            << setw(5) << (i + 1)
                                            << setw(12) << productID[i]
                                            << setw(20) << productName[i]
                                            << setw(12) << productQty[i]
                                            << "RM" << setw(12) << fixed << setprecision(2) << productPrice[i]
                                            << setw(20) << productDescribe[i]
                                            << endl;
                                    }
                                    cout << "\nTotal Products: " << productCount << "\n";
                                    break;
                                }

                                      //Exit program
                                case 0:
                                    system("cls");
                                    cout << "Exiting Inventory...\n";
                                    break;

                                default: {//Invalid main menu option	
                                    system("cls");
                                    cout << "Invalid option! Please try again.\n";
                                }
                                }

                            } while (choice != 0);
                            break;
                        }



                        case 2:
                        {

                            report(DD, MM, YY);

                            break;
                        }
                        case 3:
                        {

                            do
                            {

                                cout << endl << string(30, '-') << "USER MANAGEMENT" << string(30, '-') << "\n";


                                cout << endl << endl << "[1] Manage user\n";
                                cout << "[2] Manage member\n";
                                cout << "[3] Staff registeration\n";
                                cout << "[0] Exit\n";
                                cout << "\nEnter your choice : ";
                                user_management = inputInt("");


                                system("CLS");

                                if (user_management == 1)
                                {
                                    do
                                    {


                                        cout << endl << string(30, '-') << "MANAGE USERS" << string(30, '-') << "\n";

                                        view_user_mod(user_count, arr_user_id, arr_staff_name, arr_role_assign, arr_pass);

                                        cout << "\n[1] Add user\n";
                                        cout << "[2] Remove user\n";
                                        cout << "[3] Update user\n";
                                        cout << "[0] Exit\n";
                                        cout << setfill('-') << setw(72) << '-';
                                        cout << "\n\nEnter your choice : ";
                                        assign_user = inputInt("");


                                        if (assign_user == 1)
                                        {
                                            add_user_mod(arr_user_id, user_count, next_user_id, arr_staff_name, arr_role_assign, arr_pass);
                                        }

                                        else if (assign_user == 2)
                                        {
                                            remove_user_mod(user_count, arr_user_id, arr_staff_name, arr_role_assign, arr_pass);
                                        }

                                        else if (assign_user == 3)
                                        {
                                            system("CLS");
                                            update_user_mod(user_count, arr_staff_name, arr_role_assign, arr_pass, arr_user_id);
                                        }
                                        else if (assign_user == 0)
                                        {
                                            system("CLS");
                                            break;

                                        }
                                        else
                                        {
                                            system("CLS");
                                            cout << "Wrong input value. Please try again";
                                        }

                                    } while (assign_user != 0);


                                }



                                else if (user_management == 2)
                                {
                                    int manage_member;
                                    do
                                    {
                                        cout << endl << string(41, '-') << "MANAGE MEMBER" << string(41, '-') << "\n";


                                        member_view_mod(member_count, arr_member_ID, arr_member, arr_email, arr_voucher, arr_member_pass, arr_phone_num);

                                        cout << "\n\n[1] Add member\n";
                                        cout << "[2] Remove member\n";
                                        cout << "[3] Update member\n";
                                        cout << "[0] Exit\n";
                                        cout << "Enter you choice : ";
                                        manage_member = inputInt("");

                                        switch (manage_member) {
                                        case 1: {
                                            add_member_mod(member_count, arr_member_ID, arr_member, arr_email, arr_voucher, arr_member_pass, arr_phone_num, next_member_ID);
                                            break;
                                        }

                                        case 2:
                                        {
                                            remove_member_mod(member_count, arr_member_ID, arr_member, arr_email, arr_voucher, arr_member_pass, arr_phone_num, next_member_ID);
                                            break;
                                        }

                                        case 3:
                                        {
                                            update_member_mod(member_count, arr_member_ID, arr_member, arr_email, arr_voucher, arr_member_pass, arr_phone_num, next_member_ID);
                                            break;
                                        }

                                        case 0:
                                        {
                                            system("CLS");
                                            break;
                                        }
                                        default:
                                        {
                                            system("CLS");
                                            cout << "Invalid input. Please try again" << endl;
                                        }
                                        }

                                    } while (manage_member != 0);

                                }

                                else if (user_management == 3)
                                {
                                    system("CLS");
                                    staff_registeration_mod(arr_staff_name, user_count, arr_user_id, next_user_id, arr_role_assign);
                                }

                                else if (user_management == 0)
                                {
                                    system("CLS");
                                    break;
                                }


                                else
                                {
                                    cout << endl << "Invalid input. Please try again" << endl << endl;
                                }

                            } while (user_management != 0);

                            break;
                        }
                        case 4: {
                            showPrevious();
                            break;
                        }
                        case 5: {
                            viewPaymentHistory();
                            break;
                        }
                        case 0:
                        {
                            system("CLS");
                            break;

                        }

                        default:
                        {
                            system("CLS");
                            cout << setfill(' ') << setw(30) << "Invalid input. Please try again" << endl;
                            cout << setfill('-') << setw(64) << "" << endl;

                        }

                        }

                    } while (function_management != 0);


                    system("CLS");

                    break;


                }
                else
                {
                    system("CLS");
                    cout << setfill(' ') << setw(30) << "Either the password or username are wrong.Please try again" << endl;
                    cout << setfill('-') << setw(64) << "" << endl;
                    try_count++;

                }
                if (try_count > 3)
                {
                    cout << "exceed maximum attempt. Please try again later\n\n";
                    break;
                }

            } while (login != true);
        }
        case 0:
        {
            cout << "Thanks For Using Bombastea POS System~\n";
            break;
        }


        default:
        {
            system("CLS");
            cout << "Invalid input. Please try again" << endl << endl;

        }
        }

    } while (user_identiti != 0);

    return 0;
}



//MANY SMALL FUNCTION MODULES BELOW


void run_customer_menu_loop()
{
    int order_or_what;
    do {
        M_drinks();
        order_or_what = no_infinite_loopInt(0, 5, "\nWhat do you want to proceed?\n[1] Order\n[2] Learn More About The Drinks\n[3] Cart\n[4] Remove Drinks\n[5] Payment\n[0] Exit\nEnter:");

        switch (order_or_what) {
        case 1: // Order
            M_drinks(); // Show menu first
            order(M_drinks_name, M_drinks_price, M_ice_lvl,
                M_sugar_lvl, M_extra_name, M_price_extra, Availability);
            break;

        case 2: // Learn More About The Drinks
            learn_more();
            break;

        case 3: // View Cart
            cart();
            break;

        case 4: // Remove Drinks
            cart(); // Show cart first
            break;

        case 5: // Payment
            cart();
            break;


        case 0: // Exit
            cout << "\n========================================\n";
            cout << "   Thank you for your order!\n";
            cout << "   Visit us again soon!\n";
            cout << "========================================\n";
            cout << "\nPress Enter to return to main menu...";
            cin.ignore(1000, '\n');
            cin.get();
            system("CLS");
            break;

        default:
            cout << "Invalid choice!\n";
            break;
        }
        if (order_or_what != 0) {
            cout << "\nPress Enter to return to main menu...";
            cin.ignore();
            cin.get();
            system("CLS");
        }
    } while (order_or_what != 0);
}

void apply_voucher_mod(int& member_count, int member_ID, int arr_member_ID[], char arr_voucher[])
{
    char voucher, exit_or_not = 'n';
    bool found = false;
    int member_num = -1;

    do
    {

        found = false;

        for (int i = 0; i < member_count; i++)
        {
            if (arr_member_ID[i] == member_ID)
            {
                found = true;
                member_num = i;
                break;

            }
        }
        if (member_num == -1)
        {
            cout << "User ID not found.\n";
            break;
        }


        if (found == true)
        {
            if (arr_voucher[member_num] == 'Y')
            {
                do
                {
                    cout << "Congrat u have 10% voucher discount\n";
                    cout << "Apply voucher? (Y/N) : ";
                    cin >> voucher;

                    if (voucher == 'Y' || voucher == 'y')
                    {
                        arr_voucher[member_num] = 'N';
                        voucher_used = true;
                        cout << "Voucher applied!! \n";



                    }
                    else if (voucher == 'N' || voucher == 'n')
                    {
                        cout << " Voucher will save for next time.\n ";
                    }
                    else
                    {
                        cout << "Invalid input. Please try again\n";
                    }
                } while (voucher != 'Y' && voucher != 'y' && voucher != 'N' && voucher != 'n');
                cout << "\nProceed to order menu (Y/N): ";
                cin >> exit_or_not;
                if (exit_or_not == 'N' || exit_or_not == 'n')
                {
                    break;
                }
                else if (exit_or_not == 'Y' || exit_or_not == 'y')
                {
                    run_customer_menu_loop();
                    break;
                }
                else
                {
                    cout << "Invalid input , Please try with Y or N";
                }
            }
            else
            {
                cout << "Sorry , vouhcer already used. \n";

            }
            cout << "\nProceed to order menu (Y/N): ";
            cin >> exit_or_not;
            if (exit_or_not == 'N' || exit_or_not == 'n')
            {
                break;
            }
            else if (exit_or_not == 'Y' || exit_or_not == 'y')
            {
                run_customer_menu_loop();
                break;
            }
            else
            {
                cout << "Invalid input , Please try with Y or N";
            }
        }


    } while (exit_or_not != 'y' && exit_or_not != 'Y');







}




void join_member_menu(string arr_member[], int& member_count, int arr_member_ID[], char arr_voucher[], int& next_member_ID, string arr_email[], string arr_phone_num[], string arr_member_pass[])
{
    char join_member;
    bool find = false;



    do
    {
        cout << "Would u like to become a new member? (its free) (Y/N): ";
        cin >> join_member;
        cin.ignore(1000, '\n');
        cout << setfill('-') << setw(64) << "" << endl;

        if (join_member == 'Y' || join_member == 'y')
        {
            system("CLS");
            do
            {
                logo();
                cout << "Please fill in the information for register" << endl << endl << endl;


                cout << "Full name : ";

                getline(cin, arr_member[member_count]);

                arr_member_ID[member_count] = next_member_ID;

                cout << "Password : ";
                getline(cin, arr_member_pass[member_count]);

                cout << "Phone number : ";
                getline(cin, arr_phone_num[member_count]);


                cout << "Email :";
                getline(cin, arr_email[member_count]);


                if (arr_email[member_count].find('@') != string::npos)
                {
                    system("CLS");
                    find = true;
                }

                else
                {
                    system("CLS");
                    cout << "Invalid input. Email must consist @" << endl;

                }
            } while (find != true);


            cout << string(30, '-') << "Register information" << string(30, '-') << endl << endl;

            cout << "Your name : " << arr_member[member_count] << endl;
            cout << "Member ID : " << next_member_ID << endl;
            cout << "Password : " << arr_member_pass[member_count] << endl;
            cout << "Phone number : " << arr_phone_num[member_count] << endl;
            cout << "Email : " << arr_email[member_count] << endl;

            arr_voucher[member_count] = 'Y';


            next_member_ID++;
            member_count++;


            cout << "Congrat now u are one of our member enjoy!!!" << endl;
            cout << "Don't forget your 10% discount on your next purchase" << endl;
            cout << setfill('-') << setw(64) << "\n" << endl;
            cout << "\nPress Enter to proceed to order menu...";
            cin.ignore(1000, '\n');
            cin.get();
            run_customer_menu_loop();

        }
        else if (join_member == 'n' || join_member == 'N')
        {
            cout << "\nPress Enter to proceed to order menu...";
            cin.ignore(1000, '\n');
            cin.get();
            run_customer_menu_loop();
        }




        else
        {
            system("CLS");
            cout << "Invalid input. Please try again" << endl << endl;

        }
    } while (join_member != 'y' && join_member != 'Y' && join_member != 'n' && join_member != 'N');


}


void view_user_mod(int& user_count, int arr_user_id[], string arr_staff_name[], string arr_role_assign[], string arr_pass[])
{
    if (user_count == 0)
    {
        cout << "The data is empty" << endl;
    }
    else
    {
        cout << left << setfill(' ') << setw(14) << "User id" << left << setw(15) << "User name" << left << setw(15) << "Role" << left << setw(15) << "Password" << endl;
        cout << setfill('-') << setw(72) << '-' << endl;
        for (int i = 0; i < user_count; i++)
        {
            cout << left << setfill(' ') << setw(14) << arr_user_id[i] << setw(15) << arr_staff_name[i] << left << setw(15) << arr_role_assign[i] << left << setw(15) << arr_pass[i] << endl;
        }
        cout << "\n\n\nTotal user : " << user_count << endl << endl;

        cout << setfill('=') << setw(72) << '=';
    }
}



void add_user_mod(int arr_user_id[], int& user_count, int& next_user_id, string arr_staff_name[], string arr_role_assign[], string arr_pass[])
{
    string staff_name, role_assign;
    string password;
    char exit_or_not = 'n';

    do
    {
        system("CLS");

        arr_user_id[user_count] = next_user_id;

        cout << "Enter user name : ";
        cin >> staff_name;
        arr_staff_name[user_count] = staff_name;

        cout << "Enter role assigned : ";
        cin >> role_assign;
        arr_role_assign[user_count] = role_assign;

        cout << "Enter passowrd : ";
        cin >> password;
        arr_pass[user_count] = password;



        system("CLS");
        cout << "----------------COMPLETED------------------" << endl;
        cout << "User id : " << next_user_id << "\nUser name : " << staff_name << "\nRole : " << role_assign << "\nPassword : " << password << endl;
        cout << endl << endl << "Back to menu(Y/N): ";
        cin >> exit_or_not;

        system("CLS");
        next_user_id++;
        user_count++;

    } while (exit_or_not != 'y' && exit_or_not != 'Y');
}

void remove_user_mod(int& user_count, int arr_user_id[], string arr_staff_name[], string arr_role_assign[], string arr_pass[])
{
    int user_id;
    char exit_or_not = 'n';
    do
    {
        system("CLS");
        view_user_mod(user_count, arr_user_id, arr_staff_name, arr_role_assign, arr_pass);
        cout << "\n\nEnter user id to remove : ";
        cin >> user_id;
        int idx = -1;
        for (int i = 0; i < user_count; i++) {
            if (arr_user_id[i] == user_id) {
                idx = i;
                break;
            }
        }
        if (idx == -1)
            cout << "Invalid user id \n";
        else
        {
            cout << endl << "Are you sure to remove user id " << user_id << " ? (Y/N) : ";
            char confirm_remove;
            cin >> confirm_remove;
            if (confirm_remove == 'Y' || confirm_remove == 'y') {
                for (int i = idx; i < user_count - 1; i++)
                {
                    arr_user_id[i] = arr_user_id[i + 1];
                    arr_staff_name[i] = arr_staff_name[i + 1];
                    arr_role_assign[i] = arr_role_assign[i + 1];
                    arr_pass[i] = arr_pass[i + 1];
                }

                user_count--;
                system("CLS");
                cout << "User remove sucessed" << endl << endl;
            }
            else {
                system("CLS");
                cout << "User removal cancelled." << endl << endl;
            }

            cout << endl << string(30, '-') << "MANAGE USERS" << string(30, '-') << "\n";

            view_user_mod(user_count, arr_user_id, arr_staff_name, arr_role_assign, arr_pass);

        }


        cout << endl << endl << "Back to menu(Y/N): ";
        cin >> exit_or_not;
        system("CLS");



    } while (exit_or_not != 'y' && exit_or_not != 'Y');

}

void update_user_mod(int& user_count, string arr_staff_name[], string arr_role_assign[], string arr_pass[], int arr_user_id[])
{
    int updateID_user, update_option;;
    char exit_or_not = 'n';
    bool found = false;
    do
    {
        view_user_mod(user_count, arr_user_id, arr_staff_name, arr_role_assign, arr_pass);

        cout << "\nEnter User id to update : ";
        cin >> updateID_user;





        for (int i = 0; i < user_count; i++)
        {
            if (arr_user_id[i] == updateID_user)
            {
                found = true;
                system("CLS");
                cout << right << setfill(' ') << setw(13) << "User id found" << endl << endl;
                do
                {

                    cout << left << setfill(' ') << setw(14) << "user id" << left << setw(15) << "user name" << left << setw(15) << "role" << left << setw(15) << "password" << endl;
                    cout << setfill('-') << setw(72) << '-' << endl;

                    cout << left << setfill(' ') << setw(14) << arr_user_id[i] << setw(15) << arr_staff_name[i] << left << setw(15) << arr_role_assign[i] << left << setw(15) << arr_pass[i] << endl;


                    cout << setfill('=') << setw(72) << '=';

                    cout << "\n\n[1] Update user name \n";
                    cout << "[2] Update role \n";
                    cout << "[3] Update password \n";
                    cout << "[4] Update all \n";
                    cout << "[0] Exit\n";
                    cout << "\n\nEnter to choice : ";
                    cin >> update_option;
                    cin.ignore();


                    switch (update_option)
                    {
                    case 1:
                        cout << "\n\nEnter the user name to update : ";
                        cin >> arr_staff_name[i];
                        break;


                    case 2:
                        cout << "Enter role to assign : ";
                        cin >> arr_role_assign[i];
                        break;


                    case 3:
                        cout << "Enter password : ";
                        cin >> arr_pass[i];
                        break;


                    case 4:
                        cout << "\n\n Enter the user name to update : ";
                        cin >> arr_staff_name[i];
                        cout << "Enter role to assign : ";
                        cin >> arr_role_assign[i];
                        cout << "Enter password : ";
                        cin >> arr_pass[i];
                        break;


                    case 0:
                        system("CLS");
                        break;

                    default:
                        system("CLS");
                        cout << "Invalid value .Please try agian ";

                    }
                    system("CLS");
                } while (update_option != 0);



            }
        }

        if (!found)
        {
            system("CLS");
            cout << "No result found with that user ID" << endl << endl;
            break;

        }



    } while (found == false);
}

void staff_registeration_mod(string arr_staff_name[], int& user_count, int arr_user_id[], int& next_user_id, string arr_role_assign[])
{
    string staff_name, role_assign, address, bank_name;
    int IC_num, bank_num;
    char exit_or_not = 'n';
    char confirmation;

    do 
    { 
        cout << "Continue to move to staff registeration? (Y/N) : ";
        cin >> confirmation;
        if (confirmation =='Y' || confirmation == 'y')
        { 
            do
            {
                cout << endl << string(30, '-') << "STAFF REGISTERATION" << string(30, '-') << "\n";
                cout << endl << endl << "Staff name : ";
                cin.ignore(1000, '\n');
                getline(cin, staff_name);
                arr_staff_name[user_count] = staff_name;
                arr_user_id[user_count] = next_user_id;

                cout << "\nposition : ";
                cin >> role_assign;
                arr_role_assign[user_count] = role_assign;

                cout << endl << "IC number (without -) : ";
                cin >> IC_num;
                while (cin.fail())
                {
                    cin.clear();
                    cin.ignore(1000, '\n');
                    cout << endl << endl << string(30, '-') << "Only number are allow in IC number. Please try again" << string(20, '-') << endl << endl;
                    cout << "IC number (without -) : ";
                    cin >> IC_num;

                }
                cin.ignore(1000, '\n');



                cout << endl << "Address : ";
                getline(cin, address);

                cout << endl << "Bank name : ";
                cin.ignore();
                getline(cin, bank_name);

                cout << endl << "Bank number : ";
                cin.ignore();
                cin >> bank_num;


                while (cin.fail())
                {
                    cin.clear();
                    cin.ignore();
                    cout << endl << endl << string(30, '-') << "Only number are allow in Bank number. Please try again" << string(20, '-') << endl << endl;
                    cout << "Bank number : ";
                    cin >> bank_num;

                }
                cin.ignore();
                system("CLS");
                cout << endl << string(30, '-') << "REGISTERATION COMPLETED" << string(30, '-') << "\n";
                cout << endl << endl << "Staff Name : " << staff_name << endl;
                cout << "Staff ID : " << next_user_id << endl;
                cout << "Position : " << role_assign << endl;
                cout << "IC number : " << IC_num << endl;
                cout << "Address : " << address << endl;
                cout << "Bank name : " << bank_name << endl;
                cout << "Bank number : " << bank_num << endl;

                cout << endl << endl << "Back to menu(Y/N): ";
                cin >> exit_or_not;
                system("CLS");

                next_user_id++;
                user_count++;




            } while (exit_or_not != 'y' && exit_or_not != 'Y');
            break;
        }
        else if (confirmation == 'n' || confirmation == 'N')
        {
            system("CLS");
            break;
        }
        else
        {
            system("CLS");
            cout << "Invalid input. Please try with Y/N \n";
        }
    }while(confirmation != 'n' && confirmation != 'N');
}

void member_view_mod(int& member_count, int arr_member_ID[], string arr_member[], string arr_email[], char arr_voucher[], string arr_member_pass[], string arr_phone_num[])
{

    if (member_count == 0)
    {
        cout << "the data is empty" << endl;
    }
    else
    {
        cout << left << setfill(' ') << setw(14) << "User id" << left << setw(15) << "Member name" << left << setw(23) << "Email" << left << setw(20) << "Phone number" << left << setw(15) << "Voucher" << left << setw(20) << "Password" << endl;
        cout << setfill('-') << setw(96) << '-' << endl;
        for (int i = 0; i < member_count; i++)
        {
            cout << left << setfill(' ') << setw(14) << arr_member_ID[i] << setw(15) << arr_member[i] << left << setw(23) << arr_email[i] << left << setw(20) << arr_phone_num[i] << left << setw(15) << arr_voucher[i] << left << setw(20) << arr_member_pass[i] << endl;
        }
        cout << "\n\n\nTotal user : " << member_count << endl << endl;

        cout << setfill('=') << setw(96) << '=';
    }
}

void add_member_mod(int& member_count, int arr_member_ID[], string arr_member[], string arr_email[], char arr_voucher[], string arr_member_pass[], string arr_phone_num[], int& next_member_ID)
{
    string member, email, phone_num;
    string member_password;
    char exit_or_not = 'n';

    do
    {
        system("CLS");

        arr_member_ID[member_count] = next_member_ID;

        cout << "Enter member name : ";
        cin >> member;
        arr_member[member_count] = member;

        cout << "Enter member phone number : ";
        cin >> phone_num;
        arr_phone_num[member_count] = phone_num;

        cout << "Enter member email : ";
        cin >> email;
        arr_email[member_count] = email;

        cout << "Enter passowrd : ";
        cin >> member_password;
        arr_member_pass[member_count] = member_password;

        arr_voucher[member_count] = 'Y';


        system("CLS");
        cout << "----------------COMPLETED------------------" << endl;
        cout << "User id : " << next_member_ID << "\nMember name : " << member << "\nPhone number : " << phone_num << "\nEmail : " << email << "\nPassword : " << member_password << endl;
        cout << endl << endl << "Back to menu(Y/N): ";
        cin >> exit_or_not;

        system("CLS");
        next_member_ID++;
        member_count++;

    } while (exit_or_not != 'y' && exit_or_not != 'Y');
}

void remove_member_mod(int& member_count, int arr_member_ID[], string arr_member[], string arr_email[], char arr_voucher[], string arr_member_pass[], string arr_phone_num[], int& next_member_ID)
{
    int member_ID;
    char exit_or_not = 'n';
    do
    {
        system("CLS");
        member_view_mod(member_count, arr_member_ID, arr_member, arr_email, arr_voucher, arr_member_pass, arr_phone_num);
        cout << "\nEnter member id to remove : ";
        cin >> member_ID;
        int idx = -1;
        for (int i = 0; i < member_count; i++) {
            if (arr_member_ID[i] == member_ID) {
                idx = i;
                break;
            }
        }
        if (idx == -1)
            cout << "Invalid user id \n";
        else
        {
            cout << endl << "Are you sure to remove member id " << member_ID << " ? (Y/N) : ";
            char confirm_remove;
            cin >> confirm_remove;
            if (confirm_remove == 'Y' || confirm_remove == 'y')
            {
                for (int i = idx; i < member_count - 1; i++)
                {
                    arr_member_ID[i] = arr_member_ID[i + 1];
                    arr_member[i] = arr_member[i + 1];
                    arr_member_pass[i] = arr_member_pass[i + 1];
                    arr_email[i] = arr_email[i + 1];
                    arr_voucher[i] = arr_voucher[i + 1];
                    arr_phone_num[i] = arr_phone_num[i + 1];
                }

                member_count--;
                system("CLS");
                cout << "Member remove sucessed" << endl << endl;
            }
            else {
                system("CLS");
                cout << "Member removal cancelled." << endl << endl;
            }

            member_view_mod(member_count, arr_member_ID, arr_member, arr_email, arr_voucher, arr_member_pass, arr_phone_num);


        }


        cout << endl << endl << "Back to menu(Y/N): ";
        cin >> exit_or_not;
        system("CLS");



    } while (exit_or_not != 'y' && exit_or_not != 'Y');

}

void update_member_mod(int& member_count, int arr_member_ID[], string arr_member[], string arr_email[], char arr_voucher[], string arr_member_pass[], string arr_phone_num[], int& next_member_ID)
{
    int updateID_member, update_option;
    char exit_or_not = 'n';
    bool found = false;


    system("CLS");

    do
    {
        found = false;

        system("CLS");
        member_view_mod(member_count, arr_member_ID, arr_member, arr_email, arr_voucher, arr_member_pass, arr_phone_num);

        cout << "\nEnter User id to update : ";
        cin >> updateID_member;



        for (int i = 0; i < member_count; i++)
        {
            if (arr_member_ID[i] == updateID_member)
            {
                system("CLS");
                found = true;
                cout << right << setfill(' ') << setw(13) << "Member id found" << endl << endl;
                do
                {

                    if (member_count == 0)
                    {
                        cout << "The data is empty" << endl;
                    }
                    else
                    {
                        cout << left << setfill(' ') << setw(14) << "Member id" << left << setw(15) << "Member name" << left << setw(23) << "Email" << left << setw(20) << "Phone number" << left << setw(15) << "Voucher" << left << setw(20) << "Password" << endl;
                        cout << setfill('-') << setw(96) << '-' << endl;

                        cout << left << setfill(' ') << setw(14) << arr_member_ID[i] << setw(15) << arr_member[i] << left << setw(23) << arr_email[i] << left << setw(20) << arr_phone_num[i] << left << setw(15) << arr_voucher[i] << left << setw(20) << arr_member_pass[i] << endl;

                        cout << setfill('=') << setw(96) << '=';
                    }

                    cout << "\n\n[1] Update member name \n";
                    cout << "[2] Update email \n";
                    cout << "[3] Update phone number\n";
                    cout << "[4] Update voucher availability\n";
                    cout << "[5] Update member password\n";
                    cout << "[6] Update all \n";
                    cout << "[0] Exit\n";
                    cout << "\n\nEnter to choice : ";
                    cin >> update_option;


                    switch (update_option)
                    {
                    case 1:
                        cout << "\n\nEnter the member name to update : ";
                        cin >> arr_member[i];
                        break;


                    case 2:
                        cout << "Enter member email to update : ";
                        cin >> arr_email[i];
                        break;

                    case 3:
                        cout << "Enter member phone nunber to update : ";
                        cin >> arr_phone_num[i];
                        break;

                    case 4:
                        cout << "Enter voucher availability (Y/N) : ";
                        cin >> arr_voucher[i];
                        break;

                    case 5:
                        cout << "Enter member password to update : ";
                        cin >> arr_member_pass[i];
                        break;

                    case 6:
                        cout << "Enter the member name to update : ";
                        cin >> arr_member[i];
                        cout << "Enter member email to update : ";
                        cin >> arr_email[i];
                        cout << "Enter member phone nunber to update : ";
                        cin >> arr_phone_num[i];
                        cout << "Enter voucher availability (Y/N) : ";
                        cin >> arr_voucher[i];
                        cout << "Enter member password to update : ";
                        cin >> arr_member_pass[i];
                        break;



                    case 0:
                        system("CLS");
                        break;

                    default:
                        system("CLS");
                        cout << "Invalid value .Please try agian ";

                    }
                    system("CLS");
                } while (update_option != 0);
                system("CLS");

            }


        }
        if (!found)
        {
            system("CLS");
            cout << "No result found with that member ID" << endl << endl;
            break;

        }


    } while (found != true);
}
void showMonthlyWeekBreakdown() {
    system("CLS");
    cout << "=== Weekly Sales Report ===\n";
    cout << "Choose a month to view weekly breakdown (1-12) or 0 to cancel\n";
    int choice = inputInt("Enter month number: ");
    if (choice == 0) {
        cout << "Cancelled. Press Enter to continue...";
        cin.ignore(1000, '\n'); cin.get();
        return;
    }
    if (choice < 1 || choice > 12) {
        cout << "Invalid month. Press Enter to continue...";
        cin.ignore(1000, '\n'); cin.get();
        return;
    }

    int m = choice - 1; // 0-based index
    system("CLS");
    cout << "Weekly breakdown for " << month_name[m] << ":\n";
    cout << string(40, '-') << "\n";

    double sumWeeks = 0.0;
    for (int w = 0; w < 5; ++w) {
        double week = weekly_sales[m][w];
        cout << " Week " << (w + 1) << " (days ";
        switch (w) {
        case 0: cout << "1-7"; break;
        case 1: cout << "8-14"; break;
        case 2: cout << "15-21"; break;
        case 3: cout << "22-28"; break;
        default: cout << "29-31"; break;
        }
        cout << ") : RM " << fixed << setprecision(2) << week << "\n";
        sumWeeks += week;
    }

    cout << string(40, '-') << "\n";
    cout << month_name[m] << " total : RM " << fixed << setprecision(2) << sumWeeks << "\n";
    cout << "\nPress Enter to continue...";
    cin.ignore(1000, '\n');
    cin.get();
    system("CLS");
}

void report(int DD, int MM, int YY)
{
    int option;
    system("CLS");

    double total_year_sales = 0.0;



    do
    {
        cout << "======SALES REPORT=======\n\n\n";
        cout << "[1]Monthly Sales Report\n";
        cout << "[2]Weekly Sales Report\n";
        cout << "[3]Daily Sales Record\n";
        cout << "[0]Exit\n";
        cout << "\n\nEnter your choice : ";
        option = inputInt("");
        system("CLS");

        if (option == 1)
        {
            cout << endl << string(30, '-') << "MONTHLY SALES REPORT" << string(30, '-') << "\n\n";
            cout << "Date Generated : " << DD << "/" << MM << "/" << YY << "\n\n";
            cout << left << setfill(' ') << setw(5) << "No." << setw(15) << "Month" << setw(20) << "Sales (RM)" << endl;
            cout << string(45, '-') << endl;


            for (int i = 0; i < MONTHS; i++)
            {
                cout << left << setw(5) << (i + 1) << setw(15) << month_name[i]
                    << "RM " << fixed << setprecision(2) << monthly_sales[i] << endl;
                total_year_sales += monthly_sales[i];
            }

            cout << string(45, '-') << endl;

            cout << "Total Year Sales : RM " << fixed << setprecision(2) << total_year_sales << endl;

            cout << "\nPress Enter to continue...";
            cin.ignore(1000, '\n');
            cin.get();
            system("CLS");
        }
        else if (option == 2)
        {
            showMonthlyWeekBreakdown();

        }
        else if (option == 3)
        {
            sales_record();
            cout << "\nPress Enter to continue...";
            cin.ignore(1000, '\n');
            cin.get();
            system("CLS");
        }
        else if (option == 0)
        {
            cout << "\nPress Enter to continue...";
            cin.ignore(1000, '\n');
            cin.get();
            system("CLS");
        }
        else
        {
            system("CLS");
            cout << "Invalid choice!\n";
        }

    } while (option != 0);


}

//Order the Drinks
void order(string M_drinks_name[], double M_drinks_price[], string M_ice_lvl[], string M_sugar_lvl[], string M_extra_name[], double M_price_extra[], int Availability[]) {
    int drinks_code;
    int drinks_size, ice_lvl, sugar_lvl, confirmation, extra_topping;
    int topping_count = 0;
    double price_extra = 0.0;
    string N_drinks_size, N_ice_lvl, N_sugar_lvl, N_extra_topping;
    string Words_Comment;

    do {

        drinks_code = no_infinite_loopInt(0, 118, "Please Enter the drinks code to order or enter 0 to exit:");

        if (drinks_code == 0) {
            cout << "\nOrder cancelled. Returning to main menu...\n";
            return;
        }

        if (drinks_code < 100) {
            cout << "\nInvalid drink code!\n";

        }
    } while (drinks_code < 100);
    int idx = findProductIndex(to_string(drinks_code));
    if (idx == -1) {
        cout << "\nInvalid drink code!\n";
        return;
    }
    if (productQty[idx] <= 0) {
        cout << "\n Sorry! " << productName[idx] << " is currently out of stock!\n";
        return;
    }
    string drinks_name = productName[idx];
    double drinks_price = productPrice[idx];

    cout << "\nGreat! You have ordered " << "\" " << productName[idx] << " \"" << '.' << endl;
    //Order Size of the drinks

    drinks_size = no_infinite_loopInt(0, 3, "What size of the drinks do you want?\n[1] Small\n[2] Medium +2.00\n[3] Large +5.00\n[0] Exit\n");
    if (drinks_size == 1) {
        N_drinks_size = "Small";
    }
    else if (drinks_size == 2) {
        N_drinks_size = "Medium";
        drinks_price += 2.00;
    }
    else if (drinks_size == 3)
    {
        N_drinks_size = "Large";
        drinks_price += 5.00;
    }
    else if (drinks_size == 0) {
        cout << "\nOrder canncelled. Returning to main menu...\n";
        return;
    }

    //Choose Ice level
    {
        if (drinks_code == 112) {//112=Winter Matcha code. Winter Matcha is frapuccino . Cannot adjust Ice level!!!.
            cout << "Sorry. Winter Matcha cannot adjust Ice Level.\n";
            N_ice_lvl = "cannot adjust";
        }
        else {
            ice_lvl = no_infinite_loopInt(0, 5, "\nWhat's the ice level you want? \n[1] Hot\n[2] No Ice\n[3] Less Ice\n[4] Normal Ice\n[5] Extra Ice\n[0] Exit\n");
            if (ice_lvl == 0) {
                cout << "\nOrder cancelled. Returning to main menu...\n";
                return;
            }
            N_ice_lvl = M_ice_lvl[ice_lvl - 1];
        }


    }

    //Choose Sugar Level
    {
        sugar_lvl = no_infinite_loopInt(0, 5, "\nWhat's the sugar level?	 \n[1] No Sugar	\n[2] 25% Light sugar \n[3] 50% Half sugar \n[4] 75% Less Sugar	\n[5] 100% Normal Sugar\n[0] Exit\n");
        if (sugar_lvl == 0) {
            cout << "\nOrder canncelled. Returning to main menu...\n";
            return;
        }
        N_sugar_lvl = M_sugar_lvl[sugar_lvl - 1];
    }

    //Choose Extra Topping
    {
        confirmation = no_infinite_loopInt(0, 2, "\nDo you want to add extra topping?\n[1] Yes\n[2] No\n[0] Exit\n");
        if (confirmation == 1)
        {
            N_extra_topping = "";
            do {
                extra_topping = no_infinite_loopInt(0, 5, "\nWhat Extra Topping do you want to add? [ Maximum 2]	\n[1] Pudding (+1.50) \n[2] Boba (+1.80) \n[3] Cheese Foam (+3.50) \n[4] Extra Milk (+1.00) \n[5] Done\n[0] Exit\n");
                if (extra_topping == 0) {
                    cout << "\nOrder canncelled. Returning to main menu...\n";
                    return;
                }
                else if (extra_topping == 5) {
                    price_extra += 0.00;
                    break;
                }
                else if (extra_topping >= 1 && extra_topping <= 4)
                    if (N_extra_topping != "") {
                        N_extra_topping += ", ";
                    }
                N_extra_topping += M_extra_name[extra_topping - 1];

                price_extra += M_price_extra[extra_topping - 1];

                topping_count++;
            } while (topping_count < 2);
            if (topping_count == 0) {
                N_extra_topping = "None";
            }
        }
        else if (confirmation == 2) {
            N_extra_topping = "None";
        }

        else if (confirmation == 0) {
            cout << "\nOrder canncelled. Returning to main menu...\n";
            return;
        }
    }

    int quantity;
    {
        do {
            quantity = no_infinite_loopInt(0, 10, "\nHow many would you like to order? \n(Max 10)\n[0] Exit\nPlease enter quantity:");

            if (quantity == 0) {
                cout << "\nOrder cancelled. Returning to main menu...\n";
                return;
            }

            if (productQty[idx] < quantity)
                cout << "Sorry. You ordered too many!! We only have " << productQty[idx] << " left for " << productName[idx] << endl;
            if (quantity < 0)
                cout << "Sorry. Quantity cannot be negative.";
        } while (productQty[idx] < quantity || quantity < 0);
    }

    int comment = no_infinite_loopInt(0, 2, "Anything to comment?\n[1] Yes\n[2] No\n[0] Exit\n");
    if (comment == 0) {
        cout << "\nOrder cancelled.Returning to main menu...\n";
        return;
    }
    else if (comment == 1) {
        cin.ignore();
        cout << "Comment :";
        getline(cin, Words_Comment);
    }


    double unit_price = drinks_price + price_extra;
    // Create order summary
    string drinks_summary = drinks_name + "\n"
        + N_drinks_size + ", " + N_ice_lvl + ", " + N_sugar_lvl + ", "
        + N_extra_topping;


    // Store in array if space available
    if (drinks_count < MAX_ORDER) {
        ordered_drinks[drinks_count] = drinks_summary;

        ordered_drinks_code[drinks_count] = drinks_code;
        ordered_quantity[drinks_count] = quantity;
        ordered_price[drinks_count] = unit_price * quantity;
        ordered_comment[drinks_count] = Words_Comment;
        productQty[idx] -= quantity;

        cout << "\n======Order Added Successfully======";
        drinks_count++;

    }
    else {
        cout << "\nSorry, maximum order limit reached!\n";
    }
}


void learn_more() {
    int continue_learning = 1;
    do {
        M_drinks(); // Show menu
        string id;
        cout << "\nEnter Drink ID to learn more or enter 0 to return to main menu: ";
        cin >> id;
        if (id == "0") {
            cout << "\nReturning to main menu...\n";
            return;
        }

        {
            int idxLearn = findProductIndex(id);
            if (idxLearn == -1) {
                cout << "\nInvalid product ID!\n";
                continue;
            }
            LearnDrink(idxLearn);
        }
        continue_learning = no_infinite_loopInt(1, 2, "\nWould you like to learn about another drink?\n[1] Yes\n[2] No (Return to main menu)\n");

        if (continue_learning == 2) {
            cout << "\nReturning to main menu...\n";
            return;
        }
    } while (continue_learning == 1);

}
void cart() {
    system("CLS");
    int BackOrWhat;
    cout << "\n===============================\n";
    cout << "             YOUR CART             ";
    cout << "\n===============================\n";

    if (drinks_count == 0) {
        cout << "Your cart is empty!\n";

        return;
    }

    grand_total = 0.00;
    int total_quantity = 0;

    for (int i = 0; i < drinks_count; i++) {
        cout << "\nDrink #" << (i + 1) << ": " << ordered_drinks[i] << "\n";
        cout << "Quantity: " << ordered_quantity[i] << "\n";
        cout << "Unit Price: RM " << fixed << setprecision(2)
            << (ordered_price[i] / ordered_quantity[i]) << "\n";
        cout << "Price: RM " << fixed << setprecision(2) << ordered_price[i] << "\n";
        cout << "-------------------------------\n";
        cout << "Comment :" << ordered_comment[i] << endl;
        grand_total += ordered_price[i];
        total_quantity += ordered_quantity[i];
    }

    cout << "\nTotal Items: " << total_quantity << "\n";
    cout << "Grand Total(before tax): RM " << fixed << setprecision(2) << grand_total << "\n";
    cout << "===============================\n\n" << endl;

    cout << "What do you want to proceed then?\n[1] Make payment\n[2] Remove product\n[0] Back\n";
    BackOrWhat = no_infinite_loopInt(0, 2, "Enter your choice: ");
    if (BackOrWhat == 1) {
        paymentForCurrentOrder();
    }
    else if (BackOrWhat == 2) {
        remove_drinks();

    }
    else if (BackOrWhat == 0) {
        cout << "Returning back to main menu...";
        return;
    }


}

void remove_drinks() {
    int confirmation;
    if (drinks_count > 0) {



        cout << "\nWhich drink do you want to remove?\n";

        for (int i = 0; i < drinks_count; i++) {
            cout << "[" << i + 1 << "] Drink #" << (i + 1) << ":"
                << ordered_drinks[i] << " (RM "
                << fixed << setprecision(2) << ordered_price[i] << ")\n"
                << "Comment :" << ordered_comment[i] << endl;
        }
        int remove_index;
        remove_index = no_infinite_loopInt(0, 20, "Enter number to remove or Enter 0 to exit: ");

        if (remove_index == 0) {
            cout << "\nRemove cancelled. Returning to main menu....";
            return;
        }
        else
            cout << "Are You sure You want to remove the " << ordered_drinks[remove_index - 1] << " ? \n[1]Yes\n[2]No\n";
        cin >> confirmation;
        if (confirmation != 1) {
            return;
        }
        else if (confirmation == 1) {
            if (remove_index >= 1 && remove_index <= drinks_count) {

                int drink_code = ordered_drinks_code[remove_index - 1];
                int current_quantity = ordered_quantity[remove_index - 1];
                int quantity_to_remove;

                if (current_quantity > 1) {
                    cout << "\nCurrent quantity: " << current_quantity << "\n";
                    quantity_to_remove = no_infinite_loopInt(1, current_quantity,
                        "How many do you want to remove? (Enter 1-" + to_string(current_quantity) + "): ");
                }
                else {
                    quantity_to_remove = 1;
                }
                cout << "\nAre you sure you want to remove " << quantity_to_remove
                    << " of " << ordered_drinks[remove_index - 1] << "?\n[1] Yes\n[2] No\n";
                cin >> confirmation;
                if (confirmation == 1) {
                    // Restore stock
                    {
                        int idxRestore = findProductIndex(to_string(drink_code));
                        if (idxRestore != -1) {
                            productQty[idxRestore] += quantity_to_remove;
                        }
                    }

                    if (quantity_to_remove == current_quantity) {
                        for (int i = remove_index - 1; i < drinks_count - 1; i++) {
                            ordered_drinks[i] = ordered_drinks[i + 1];
                            ordered_price[i] = ordered_price[i + 1];
                            ordered_drinks_code[i] = ordered_drinks_code[i + 1];
                            ordered_quantity[i] = ordered_quantity[i + 1];
                        }
                        drinks_count--;
                        cout << "\nAll items removed successfully!\n";
                    }
                    else {
                        double unit_price = ordered_price[remove_index - 1] / current_quantity;
                        ordered_quantity[remove_index - 1] -= quantity_to_remove;
                        ordered_price[remove_index - 1] = unit_price * ordered_quantity[remove_index - 1];
                        cout << "\n" << quantity_to_remove << " item(s) removed successfully!\n";
                        cout << "Remaining quantity: " << ordered_quantity[remove_index - 1] << "\n";
                    }
                }
            }
        }
        else {
            cout << "Invalid number. No drink removed.\n";
        }

    }



}







void sales_record() {
    system("CLS");
    cout << "====================================" << endl;
    cout << "            SALES RECORD            " << endl;
    cout << "====================================" << endl;


    cout << left << setw(5) << "CODE" << "|"
        << setw(20) << "DRINKS"
        << setw(2) << '|' << setw(7) << "SALES"
        << setw(1) << '|' << endl;

    cout << setw(35) << setfill('-') << '-' << endl;
    cout << setfill(' ');

    for (int i = 0; i < productCount; i++)
    {
        cout << left
            << setw(5) << productID[i] << "|"
            << setw(20) << productName[i]
            << setw(2) << "|"
            << setw(5) << setfill(' ')
            << right
            << setw(4) << Sales_Record[i]
            << setw(4) << '|' << endl;

    }
    cout << setw(35) << setfill('-') << '-' << endl;
    cout << setfill(' ');

}








void M_drinks() {// Big Drinks product menu
    system("CLS");


    cout << " ____  ____  __  __ _  __ _  ____ " << "       " << " __  __ ___ _  _ _   _ " << endl;
    cout << "(    \\(  _ \\(  )(  ( \\(  / )/ ___)" << "       " << "|  \\/  | __| \\| | | | |" << endl;
    cout << " ) D ( )   / )( /    / )  ( \\___ \\" << "       " << "| |\\/| | _|| .` | |_| |" << endl;
    cout << "(____/(__\\_)(__)\\_)__)(__\\_)(____/" << "       " << "|_|  |_|___|_|\\_|\\___/ " << endl << endl;

    cout << left << setfill(' ') << setw(5) << "NO." << "|"
        << setw(5) << "ID" << "|"
        << setw(20) << "DRINKS"
        << setw(3) << '|' << setw(10) << "PRICE(RM)"
        << setw(2) << '|'
        << setw(20) << "STOCK AVAILABILITY"
        << setw(1) << '|' << '\n';
    cout << setw(68) << setfill('-') << '-' << endl;
    cout << setfill(' ');
    for (int i = 0; i < productCount; i++)
    {
        cout
            << left
            << setw(5) << i + 1 << "|"
            << setw(5) << productID[i] << "|"
            << setw(20) << productName[i]
            << setw(3) << "|"
            << fixed << setprecision(2)
            << setw(10) << productPrice[i]
            << setw(2) << '|'
            << setw(20) << productQty[i]
            << setw(1) << '|' << endl;


    }

    cout << setw(68) << setfill('-') << '-' << endl;
    cout << setfill(' ');
    cout << setw(32) << "*Extra Topping"
        << setw(3) << '|' << setw(10) << "PRICE(RM)"
        << setw(2) << '|' << setw(6) << ' ' << setw(14) << "SIZE" << '|' << endl;
    cout << setw(68) << setfill('-') << '-' << endl;
    cout << setfill(' ');
    for (int i = 0; i < MAX_EXTRA; i++)
    {
        cout << setw(32) << M_extra_name[i] << setw(3) << '|'
            << setw(10) << M_price_extra[i] << setw(2) << '|'
            << setw(3) << ' ' << setw(17) << M_size_name[i]
            << setw(10) << '|' << endl;
    }
    cout << setw(68) << setfill('-') << '-' << endl;
    cout << setw(10) << setfill(' ') << ' ' << setw(22) << "ICE LEVEL" << '|'
        << setw(10) << setfill(' ') << ' '
        << setw(24) << "SUGAR LEVEL" << '|' << endl;
    cout << setw(68) << setfill('-') << '-' << endl;
    cout << setfill(' ');
    for (int i = 0; i < MAX_LEVEL; i++)
    {
        cout << setw(32) << M_ice_lvl[i] << "|" << setw(34) << M_sugar_lvl[i] << '|' << endl;

    }
    cout << setw(68) << setfill('-') << '-' << endl;
    cout << setfill(' ');


}

double Calculate_total() {
    double total = 0.0;
    for (int i = 0; i < drinks_count; i++) {
        total += ordered_price[i];
    }
    return total;
}
void LearnDrink(int i) {
    system("CLS");



    cout << "Drinks: " << productName[i] << endl << endl;
    cout << "Description: " << productDescribe[i] << "\n\n";
    cout << "Price: RM " << fixed << setprecision(2) << productPrice[i] << endl;
    cout << "Availability: " << productQty[i] << endl << endl;


}

int no_infinite_loopInt(int min, int max, string what_u_want_to_say) {
    int value;
    do {
        cout << what_u_want_to_say;
        cin >> value;

        // Check if input failed
        if (cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input! Please enter numbers only.\n\n";
            value = min - 1;
        }
        else if (value < min || value > max) {
            cout << "Invalid input! Please enter a value between "
                << min << " and " << max << ".\n\n";
        }

    } while (value < min || value > max);

    return value;
}
void rating() {
    system("CLS");
    if (rating_count >= MAX_RATING) {
        cout << "Maximum of 20 ratings reached. Cannot store more.\n";
        return;
    }

    int rating_service, rating_drinks, rating_clean;
    string feedback;

    cout << "\nHello~ Thank you for having drinks in our store!\n";

    // Service rating
    do {
        cout << "Please rate our service.\n"
            "[1] Very Bad\n[2] Bad\n[3] Good\n[4] Very Good\n[5] The Best\n";
        cin >> rating_service;

        if (rating_service < 1 || rating_service > 5)
            cout << "Invalid input. Please enter 1-5.\n";
    } while (rating_service < 1 || rating_service > 5);

    system("CLS");

    // Drinks rating
    do {
        cout << "Please rate our drinks.\n"
            "[1] Very Bad\n[2] Bad\n[3] Good\n[4] Very Good\n[5] The Best\n";
        cin >> rating_drinks;

        if (rating_drinks < 1 || rating_drinks > 5)
            cout << "Invalid input. Please enter 1-5.\n";
    } while (rating_drinks < 1 || rating_drinks > 5);

    system("CLS");

    // Cleanliness rating
    do {
        cout << "Please rate our cleanliness.\n"
            "[1] Very Bad\n[2] Bad\n[3] Good\n[4] Very Good\n[5] The Best\n";
        cin >> rating_clean;

        if (rating_clean < 1 || rating_clean > 5)
            cout << "Invalid input. Please enter 1-5.\n";
    } while (rating_clean < 1 || rating_clean > 5);

    cout << "Any feedback to our store?\n";
    cin.ignore();
    getline(cin, feedback);

    // Save to arrays
    prev_service[rating_count] = rating_service;
    prev_drinks[rating_count] = rating_drinks;
    prev_clean[rating_count] = rating_clean;
    prev_feedback[rating_count] = feedback;

    rating_count++;

    system("CLS");
}
void showPrevious() {
    if (rating_count == 0) {
        cout << "No previous ratings recorded yet.\n";
        return;
    }

    cout << "===================================\n";
    cout << "          PREVIOUS RATINGS         \n";
    cout << "===================================\n";

    for (int i = 0; i < rating_count; i++) {
        cout << "\nRating #" << i + 1 << "\n";

        cout << "Service\t\t: ";
        for (int s = 0; s < prev_service[i]; s++) cout << "*";
        cout << "\n";

        cout << "Drinks\t\t:";
        for (int d = 0; d < prev_drinks[i]; d++) cout << "*";
        cout << "\n";

        cout << "Cleanliness\t:";
        for (int c = 0; c < prev_clean[i]; c++) cout << "*";
        cout << "\n";

        cout << "Feedback\t: " << prev_feedback[i] << "\n";
        system("PAUSE");
    }
}
void viewPaymentHistory() {
    if (paymentCount == 0) {
        cout << "No payment history available.\n";
        return;
    }
    cout << "\n===== PAYMENT HISTORY =====\n";
    for (int i = 0; i < paymentCount; i++) {
        cout << "Payment ID : " << paymentDB[i].payment_id << endl;
        cout << "Method     : " << paymentDB[i].payment_method << endl;
        cout << "Status     : " << paymentDB[i].payment_status << endl;
        cout << "Total      : RM " << fixed << setprecision(2) << paymentDB[i].total_amount << endl;
        cout << "Paid       : RM " << fixed << setprecision(2) << paymentDB[i].paid_amount << endl;
        cout << "Balance    : RM " << paymentDB[i].balance << endl;
        cout << "---------------------------\n";
    }
    system("PAUSE");
}
