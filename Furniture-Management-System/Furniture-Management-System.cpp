#include <iostream>
#include <string>
#include <algorithm>
#include <fstream>
#include <sstream>
#include<ctime>

using namespace std;

string currentId;

const int MAX_SIZE = 1000;

struct furniture {
    string id;
    string name;
    string category;
    string material;
    string condition;
    double price = 0;
    int quantity = 0;
};

struct customer {
    string id;
    string name;
    string phone;
    string location;
};

struct order {
    string customId;
    string status;
    string list[MAX_SIZE];
    int itemCount = 0;
    double totalPrice = 0;
    time_t ord_time;
};

furniture furn_arr[MAX_SIZE];
customer cust_arr[MAX_SIZE];
order ord_arr[MAX_SIZE * 3];

int furn_siz = 0;
int cust_siz = 0;
int ord_siz = 0;

void login();
void logout();
void add_Furniture();
void update_furniture();
void delete_furniture();
void view_list_of_furniture();
void select_order();
void edit_order();
void delet_order();
void view_order_info_of_customer(string);
void see_orders();
void see_user_list();
void see_customer_list();

void restore_furniture_quantities(const order& o) {
    for (int i = 0; i < o.itemCount; i++) {
        string id = o.list[i];
        auto id_it = find_if(furn_arr, furn_arr + furn_siz, [&](const furniture& f) { return f.id == id; });

        if (id_it != furn_arr + furn_siz) {
            id_it->quantity++;
        }
    }
}

void valid_of_input(double& n) {
    while (cin.fail()) {

        cout << "sorry input a valid value : ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin >> n;

    }
}

void valid_of_input(int& n) {
    while (cin.fail()) {

        cout << "sorry input a valid value : ";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin >> n;

    }
}
//============ security function

bool check_id(const string& id) {

    if (id.empty()) {
        cout << "Please Login First " << endl;
        return false;
    }
    return true;

}
bool is_can(const string& id) {

    if (id == "111" || id == "222" || id == "333" || id == "444" || id == "555" || id == "666" || id == "777" || id == "888" || id == "999")
        return true;
    else {
        cout << "Enter The PASSWORD :  ";
        string pas;
        cin >> pas;
        if (pas == "111" || pas == "222") {
            cout << "OK :)" << endl;
            return true;
        }

    }
    return false;

}
double check_time(time_t t) {

    time_t now = time(nullptr);

    double diff_time = difftime(now, t);

    cout << "current time = " << now << endl;
    cout << "ord time = " << t << endl;
    cout << "diff time = " << diff_time << endl;

    return diff_time;
}

//============ save and load data
void savedata();
void loaddata();
void savecustomer();
void saveorders();
void loadcustomer();
void loadorders();
void saveId();
void loadId();
void save_sizs();
void load_sizs();

// menue function 

int menue() {
    int choise;
    cout << endl;
    cout << "         WHAT YOU WANT :)             " << endl;
    cout << "---------------------------------------------------" << endl;
    cout << " 0 =>\t login\t ";
    if (currentId.empty()) cout << " *NEW USER* " << endl;
    else cout << " * ID : " << currentId << " * " << endl;
    cout << "---------------------------------------------------" << endl;
    cout << " 1 =>\t edit/delete information of furniture " << endl;
    cout << "---------------------------------------------------" << endl;
    cout << " 2 =>\t view list of furnitures " << endl;
    cout << "---------------------------------------------------" << endl;
    cout << " 3 =>\t selct order " << endl;
    cout << "---------------------------------------------------" << endl;
    cout << " 4 =>\t view the order and info of current customer " << endl;
    cout << "---------------------------------------------------" << endl;
    cout << " 5 =>\t see orders (for admin only) " << endl;
    cout << "---------------------------------------------------" << endl;
    cout << " 6 =>\t edit order " << endl;
    cout << "---------------------------------------------------" << endl;
    cout << " 7=>\t Delete Order " << endl;
    cout << "---------------------------------------------------" << endl;
    cout << " 8 =>\t see users list (for admin only) " << endl;
    cout << "---------------------------------------------------" << endl;
    cout << " 9 =>\t see Customers List (for admin only) " << endl;
    cout << "---------------------------------------------------" << endl;
    cout << " 10 =>\t logout " << endl;
    cout << "---------------------------------------------------" << endl;
    cout << " 11 =>\t exit the system" << endl;
    cout << "---------------------------------------------------" << endl;
    cout << "enter the choice : ";
    cin >> choise;
    valid_of_input(choise);

    return choise;
}

//============ main function

int main() {
    load_sizs();
    loadId();
    loaddata();
    loadcustomer();
    loadorders();
    cout << "\t\t\t\t\t\t WELCOME IN FURNITURE SHOP " << endl;

    if (currentId.empty())
        cout << "\t\t\t\t\t\t HELLO , login so you can do what you want !! " << endl;
    else {
        auto it = find_if(cust_arr, cust_arr + cust_siz,
            [&](const customer& ele) { return ele.id == currentId; });
        if (it != cust_arr + cust_siz) {
            cout << "\t\t\t\t\t\t HELLO *" << it->name << "* => your ID = " << currentId << endl;
            if (currentId != "111" || currentId != "222" || currentId != "333" || currentId != "444" || currentId != "555" || currentId != "666" || currentId != "777" || currentId != "888" || currentId != "999")
                cout << "  * you are special cutomer :)" << endl;

        }
    }
    int choise;
    do {

        choise = menue();

        switch (choise) {
        case 0:
            login();
            savecustomer();
            save_sizs();
            break;
        case 1:
            cout << endl;
            cout << " What You Want ? \n  1=>\t Add \n  2=>\t Delete \n  3=>\t Update \n  4=>\t Exit " << endl << endl;
            int c;
            cout << " ENTER THE CHOISE :\t ";
            cin >> c;
            while (c != 1 && c != 2 && c != 3 && c != 4) {
                cout << " SORRY , Enter a Valid Value :  ";
                cin >> c;
            }
            if (c == 1) {
                add_Furniture();
                savedata();
                save_sizs();
            }
            else if (c == 2) {
                delete_furniture();
                savedata();
                save_sizs();
            }
            else if (c == 3) {
                update_furniture();
                savedata();
                save_sizs();
            }
            else if (c == 4) cout << "OK" << endl;
            else
                cout << "SORRY , Enter a valid value " << endl;
            break;
        case 2:
            view_list_of_furniture();
            break;
        case 3:
            select_order();
            saveorders();
            savedata();
            save_sizs();
            break;
        case 4:
            view_order_info_of_customer(currentId);
            break;
        case 5:
            see_orders();
            saveorders();
            savedata();
            save_sizs();
            break;
        case 6:
            edit_order();
            saveorders();
            savedata();
            save_sizs();
            break;
        case 7:
            delet_order();
            saveorders();
            savedata();
            save_sizs();
            break;
        case 8:
            see_user_list();
            break;
        case 9: see_customer_list();
            break;
        case 10:
            logout();
            break;
        case 11:
            cout << "exiting the system :)";
            savedata();
            savecustomer();
            saveorders();
            saveId();
            save_sizs();
            break;
        default:
            cout << "SORRY, Enter a Valid Value " << endl;
        }
    } while (choise != 11);

    return 0;
}

//============ functions

//============ login and logout

void login() {
    bool ok = false;
    if (!currentId.empty()) {
        cout << "DO You Want To Login With Another User \n 1=> Yes \n 2=> No " << endl;
        cout << "Enter The Choise :  ";
        int n;
        cin >> n;
        valid_of_input(n);
        while (n != 1 && n != 2) {

            cout << "SORRY , Enter a Valid Value :  ";
            cin >> n;
            valid_of_input(n);
        }

        if (n == 1) {
            logout();
            ok = true;
        }
        else if (n == 2) {
            cout << " OK " << endl;
        }
    }
    else {
        ok = true;
    }

    if (ok) {
        customer c;
        cout << "Enter your ID ";
        cin >> currentId;
        c.id = currentId;

        auto it = find_if(cust_arr, cust_arr + cust_siz, [&](const customer& element) { return currentId == element.id; });

        if (it != cust_arr + cust_siz) {
            cout << "Welcome Back " << it->name << endl;
        }
        else {
            cout << "Enter your NAME ";
            cin >> c.name;
            cout << "Enter your PHONE NUMBER ";
            cin >> c.phone;
            cout << "Enter your LOCATION ";
            cin >> c.location;
            if (cust_siz < MAX_SIZE) {
                cust_arr[cust_siz] = c;
                cust_siz++;
                cout << "Registration Successful " << endl;
            }
            else
                cout << "SORRY , The List Of Customer Is Full!" << endl;
        }
        savedata();
        savecustomer();
        saveorders();
        saveId();
        save_sizs();
    }
}

void logout() {
    if (currentId.empty()) {
        cout << " !! No user is logged in !!" << endl;
    }
    else {
        auto it = find_if(cust_arr, cust_arr + cust_siz, [&](const customer& element) { return currentId == element.id; });
        if (it != cust_arr + cust_siz)
            cout << "user " << it->name << " logged out successfully " << endl;
        currentId.clear();
        savedata();
        savecustomer();
        saveorders();
        saveId();
        save_sizs();
    }
}


//============ furniture functions

void add_Furniture() {
    bool ok = false;
    if (!check_id(currentId)) return;

    if (is_can(currentId)) ok = true;

    if (ok) {
        furniture f;

        cout << "Enter The NAME of futniture ";
        cin >> f.name;
        cout << "Enter The ID of furniture ";
        string id;
        cin >> id;

        auto id_it = find_if(furn_arr, furn_arr + furn_siz, [&](const furniture& f) {return f.id == id && f.quantity > 0;});

        while (id_it != furn_arr + furn_siz) {

            cout << "SORRY , The ID Already Exist !!" << endl;
            cout << "The current Furnitures ID :  ";
            for (int i = 0; i < furn_siz; i++) cout << furn_arr[i].id << " ";
            cout << endl;
            cout << "Enter Another ID :  ";
            cin >> id;
            id_it = find_if(furn_arr, furn_arr + furn_siz, [&](const furniture& f) {return f.id == id && f.quantity > 0;});

        }

        f.id = id;

        cout << "Enter The CATEGOTY of furniture ";
        cin >> f.category;
        cout << "Enter The MATERIAL of furniture ";
        cin >> f.material;
        cout << "Enter The CONDITION of furniture ";
        cin >> f.condition;
        cout << "Enter The PRICE of furniture ";
        double p;
        cin >> p;
        valid_of_input(p);
        while (p < 0) {
            cout << "SORRY !! , Please Enter a valid Price " << endl;
            cin >> p;
            valid_of_input(p);
        }
        f.price = p;
        cout << "Enter The QUANTITY of furniture ";
        int c;
        cin >> c;
        valid_of_input(c);
        while (c <= 0) {
            cout << "SORRY !! , Please Enter a Valid QUANTITY " << endl;
            cin >> c;
            valid_of_input(c);
        }
        f.quantity = c;
        if (furn_siz < MAX_SIZE) {
            furn_arr[furn_siz] = f;
            furn_siz++;
            cout << "Furniture Added Successfully " << endl;
        }
        else
            cout << "Sorry , List of furniture is full !" << endl;
    }
    else
        cout << "You Cannot Add Furniture !!" << endl;
}

void delete_furniture() {
    bool ok = false;
    if (!check_id(currentId)) return;

    if (is_can(currentId)) ok = true;

    if (ok) {
        string id_to_delete;
        cout << "Enter The ID of Furniture You Want To Delete: ";
        cin >> id_to_delete;

        bool found = false;
        for (int i = 0; i < furn_siz; i++) {
            if (furn_arr[i].id == id_to_delete) {
                found = true;
                // إزاحة العناصر لتغطية العنصر المراد حذفه
                for (int j = i; j < furn_siz - 1; j++) {
                    furn_arr[j] = furn_arr[j + 1];
                }
                furn_siz--; // تقليل حجم المصفوفة
                cout << "Furniture with ID " << id_to_delete << " deleted successfully." << endl;
                break; // الخروج من الحلقة بعد الحذف
            }
        }

        if (!found) {
            cout << "Furniture with ID " << id_to_delete << " does not exist." << endl;
        }
    }
    else {
        cout << "You cannot Delete Furniture !!" << endl;
    }
}

void update_furniture() {

    view_list_of_furniture();

    int count = 0;
    for (int i = 0; i < furn_siz; i++) {

        if (furn_arr[i].quantity > 0) count++;

    }
    if (count == 0) {

        cout << "The Furniture List is Empty :( " << endl;
        return;
    }

    cout << "Enter The ID Of Furniture You Want To Update :  ";
    string id;
    cin >> id;

    auto id_it = find_if(furn_arr, furn_arr + furn_siz, [&](const furniture& f) {return f.id == id && f.quantity > 0;});

    while (id_it == furn_arr + furn_siz) {

        cout << "SORRY , The ID Not Exist !!" << endl;
        cout << "The current Furnitures ID :  ";
        for (int i = 0; i < furn_siz; i++) {

            if (furn_arr[i].quantity > 0) {

                cout << furn_arr[i].id << " ";
            }

        }
        cout << endl;
        cout << "Enter The ID of Furniture You Want To Delete ";
        cin >> id;
        id_it = find_if(furn_arr, furn_arr + furn_siz, [&](const furniture& f) {return f.id == id && f.quantity > 0;});

    }


    if (id_it != furn_arr + furn_siz) {
        int choise;
        do {

            cout << "\t===== " << id_it->name << " ========= " << endl;
            cout << "   Furniture ID :  " << id_it->id << endl;
            cout << "   Furniture NAME :  * " << id_it->name << " * " << endl;
            cout << "   Furniture CATEGORY :  " << id_it->category << endl;
            cout << "   Furniture MATERIAL :  " << id_it->material << endl;
            cout << "   Furniture CONDITION :  " << id_it->condition << endl;
            cout << "   Furniture PRICE :  " << id_it->price << endl;
            cout << "   Furniture QUANTITY :  " << id_it->quantity << endl;
            cout << "\t==============" << endl;

            cout << "What You Want To Update ? :  " << endl;
            cout << " 1=>  ID " << endl;
            cout << " 2=> NAME " << endl;
            cout << " 3=> CATEGORY " << endl;
            cout << " 4=> MATERIAL " << endl;
            cout << " 5=> CONDITION " << endl;
            cout << " 6=> PRICE " << endl;
            cout << " 7=> QUANTITY " << endl;
            cout << " 8=> Cancel " << endl;
            cout << "Enter The Choise :  ";
            cin >> choise;
            valid_of_input(choise);

            switch (choise) {

            case 1:
            {
                cout << "Enter The New ID :  ";
                cin >> id;

                auto id_found = find_if(furn_arr, furn_arr + furn_siz, [&](const furniture& f) {return f.id == id && f.quantity > 0;});

                while (id_found != furn_arr + furn_siz) {

                    cout << "SORRY , The ID Already Exist !!" << endl;
                    cout << "The current Furnitures ID :  ";
                    for (int i = 0; i < furn_siz; i++) cout << furn_arr[i].id << " ";
                    cout << endl;
                    cout << "Enter Another ID :  ";
                    cin >> id;
                    id_found = find_if(furn_arr, furn_arr + furn_siz, [&](const furniture& f) {return f.id == id && f.quantity > 0;});

                }

                id_it->id = id;
                cout << "Successful Update :)" << endl;
                break;
            }
            case 2: {
                cout << "Enter The New NAME :  ";
                cin >> id_it->name;
                cout << "Successful Update :)" << endl;
                break;
            }
            case 3: {
                cout << "Enter The New CATEGORY :  ";
                cin >> id_it->category;
                cout << "Successful Update :)" << endl;
                break;
            }
            case 4: {
                cout << "Enter The New MATERIAL :  ";
                cin >> id_it->material;
                cout << "Successful Update :)" << endl;
                break;
            }
            case 5: {
                cout << "Enter The New CONDITION :  ";
                cin >> id_it->condition;
                cout << "Successful Update :)" << endl;
                break;
            }
            case 6: {
                cout << "Enter The New PRICE :  ";
                cin >> id_it->price;
                valid_of_input(id_it->price);
                cout << "Successful Update :)" << endl;
                break;
            }
            case 7: {
                cout << "Enter The New QUANTITY :  ";
                cin >> id_it->quantity;
                valid_of_input(id_it->quantity);
                cout << "Successful Update :)" << endl;
                break;
            }
            case 8: { cout << "OK" << endl; break; }
            default: cout << "SORRY , Enter a Valid Value :) " << endl;

            }

        } while (choise != 8);


    }


}

void view_list_of_furniture() {
    int j = 1;
    bool furn_found = false;
    for (int i = 0; i < furn_siz; i++) {
        if (furn_arr[i].quantity > 0) {
            furn_found = true;

            cout << "\t===== " << j << " ========= " << endl;
            cout << "   Furniture ID :  " << furn_arr[i].id << endl;
            cout << "   Furniture NAME :  * " << furn_arr[i].name << " * " << endl;
            cout << "   Furniture CATEGORY :  " << furn_arr[i].category << endl;
            cout << "   Furniture MATERIAL :  " << furn_arr[i].material << endl;
            cout << "   Furniture CONDITION :  " << furn_arr[i].condition << endl;
            cout << "   Furniture PRICE :  " << furn_arr[i].price << endl;
            cout << "   Furniture QUANTITY :  " << furn_arr[i].quantity << endl;
            cout << "\t==============" << endl;
            j++;
        }
    }

    if (!furn_found) cout << "List Of Furnitures Is Empty :( " << endl;

}

//================== customer functions

void see_user_list() {
    bool ok = false;
    if (!check_id(currentId)) return;

    if (is_can(currentId)) ok = true;

    if (ok) {
        for (int i = 0; i < cust_siz; i++) {
            cout << " \t========== " << i + 1 << " ===========" << endl;
            cout << " User ID :  " << cust_arr[i].id;
            if (cust_arr[i].id == "111" || cust_arr[i].id == "222" || cust_arr[i].id == "333" || cust_arr[i].id == "444" || cust_arr[i].id == "555" || cust_arr[i].id == "666" || cust_arr[i].id == "777" || cust_arr[i].id == "888" || cust_arr[i].id == "999")
                cout << "   ( ADMIN ) " << endl;
            else cout << endl;
            cout << " User NAME :  " << cust_arr[i].name << endl;
            cout << " User PHONE NUMBER :  " << cust_arr[i].phone << endl;
            cout << " User LOCATION :  " << cust_arr[i].location << endl;
            cout << " \t======================================" << endl;
        }
    }
    else
        cout << "You Cannot See The List of Customer " << endl;
}

void see_customer_list() {

    bool ok = false;
    if (!check_id(currentId)) return;

    if (is_can(currentId)) ok = true;

    if (!ok) {
        cout << "You Cannot See The List of Customer " << endl;
        return;
    }

    int j = 1;
    bool cust_found = false;
    for (int i = 0; i < cust_siz; i++) {

        string id = cust_arr[i].id;

        auto id_it = find_if(ord_arr, ord_arr + ord_siz, [&](const order& o) {return o.customId == id && o.status != "canceled";});

        if (id_it != ord_arr + ord_siz) {
            cust_found = true;
            auto cust_it = find_if(cust_arr, cust_arr + cust_siz, [&](const customer& c) {return c.id == id;});

            cout << " \t========== " << j << " ===========" << endl;
            cout << " Customer ID :  " << cust_it->id;
            if (cust_it->id == "111" || cust_it->id == "222" || cust_it->id == "333" || cust_it->id == "444" || cust_it->id == "555" || cust_it->id == "666" || cust_it->id == "777" || cust_it->id == "888" || cust_it->id == "999")
                cout << "   ( ADMIN ) " << endl;
            else cout << endl;
            cout << " Customer NAME :  " << cust_it->name << endl;
            cout << " Customer PHONE NUMBER :  " << cust_it->phone << endl;
            cout << " Customer LOCATION :  " << cust_it->location << endl;
            cout << " \t======================================" << endl;
            j++;
        }

    }
    if (!cust_found) cout << "No Customers Found :( " << endl;

}

//============ order functions

void select_order() {
    if (!check_id(currentId)) return;

    view_list_of_furniture();
    int count = 0;
    for (int i = 0; i < furn_siz; i++) {

        if (furn_arr[i].quantity > 0) count++;

    }
    if (count <= 0) {
        cout << " SORRY :( " << endl;
        return;

    }

    order o;
    o.customId = currentId;
    cout << "Enter The Number of Furniture You Want To Buy :  ";
    int n;
    cin >> n;
    valid_of_input(n);

    if (MAX_SIZE - o.itemCount <= 0) {

        cout << " Order List Is Full !!" << endl;
        cout << "Try Later :) " << endl;
        return;
    }

    while (n <= 0) {

        cout << "Invalid Number of Items " << endl;
        cout << "Enter The Number of Furniture You Want To Buy :  ";
        cin >> n;
        valid_of_input(n);
    }

    while (o.itemCount + n > MAX_SIZE) {
        cout << " Order List Is Full !!" << endl;
        cout << "You Can Buy a " << MAX_SIZE - o.itemCount << "Items " << endl;
        cout << "Enter The Number of Furniture You Want To Buy :  ";
        cin >> n;
        valid_of_input(n);
    }


    bool ord = false;
    for (int i = 0; i < n; i++) {
        cout << "ENTER THE ID of Furniture You Want : ";
        string id;
        cin >> id;
        auto it = find_if(furn_arr, furn_arr + furn_siz, [&](const furniture& element) { return element.id == id; });

        if (it != furn_arr + furn_siz && it->quantity > 0) {
            it->quantity--;
            o.list[o.itemCount++] = id;
            o.totalPrice += it->price;
            ord = true;
        }
        else
            cout << "The Furniture With ID " << id << " Is Not Available !!" << endl;
    }

    if (ord) {
        if (ord_siz < MAX_SIZE * 3) {
            o.status = "pending";
            o.ord_time = time(nullptr);
            ord_arr[ord_siz] = o;
            ord_siz++;
            cout << "The STATUS of your order is " << o.status << endl;
            cout << "The TOTAL PRICE of your order is " << o.totalPrice << endl;
            cout << "The ORDER is Selected Successfully :)" << endl;
        }
        else
            cout << "SORRY , The List of Orders is Full !" << endl;
    }
    else
        cout << "Hard Luck , chossing Something else :(" << endl;
}

void view_order_info_of_customer(string id) {
    if (!check_id(currentId)) return;

    auto cust_it = find_if(cust_arr, cust_arr + cust_siz, [&](const customer& element) { return id == element.id; });

    if (cust_it != cust_arr + cust_siz) {
        cout << "---------- Customer Info ---------------" << endl;
        cout << " customer ID " << cust_it->id << endl;
        cout << " customer NAME " << cust_it->name << endl;
        cout << " customer PHONE NUMBER " << cust_it->phone << endl;
        cout << " customer LOCATION " << cust_it->location << endl;
        cout << "-------------------------" << endl;

        bool orderFound = false;
        int j = 1;
        for (int i = 0; i < ord_siz; i++) {
            if (ord_arr[i].customId == id && ord_arr[i].status != "canceled") {
                cout << "========== Order " << j << " ==========" << endl;
                cout << " Customer ID : " << ord_arr[i].customId << endl;
                cout << " Status : " << ord_arr[i].status << endl;
                cout << " Total Price : " << ord_arr[i].totalPrice << endl;
                cout << " Furniture IDs : ";
                for (int j = 0; j < ord_arr[i].itemCount; j++) {
                    cout << ord_arr[i].list[j] << " ";
                }
                cout << endl << "==========================" << endl;
                orderFound = true;
                j++;
            }
        }
        if (!orderFound) {
            cout << "No orders found for this customer." << endl;
        }
    }
    else
        cout << "Customer not found " << endl;
}

void see_orders() {
    bool ok = false;

    if (!check_id(currentId)) return;
    if (is_can(currentId)) ok = true;

    bool ord_found = false;

    if (ok) {
        int j = 1;
        for (int i = 0; i < ord_siz; i++) {

            if (ord_arr[i].status == "canceled") continue;
            ord_found = true;
            cout << "========= " << j << " ========== = " << endl;
            cout << "The ID of Custom is : " << ord_arr[i].customId << endl;
            cout << "The ID of Furniture is : ";
            for (int j = 0; j < ord_arr[i].itemCount; j++) {
                cout << ord_arr[i].list[j] << " ";
            }
            cout << endl;
            cout << "the STATUS of order is : " << ord_arr[i].status << endl;
            cout << "the TOTAL PRICE is : " << ord_arr[i].totalPrice << endl;
            cout << "====================" << endl;
            j++;
        }

        if (!ord_found) {
            cout << "The List Of Orders is Empty :( " << endl;
            return;

        }

        cout << "do you want to update the status of orders " << endl;
        int a;
        cout << " 1 => yes \n 2 => No " << endl;
        cout << "Enter Choise :  ";
        cin >> a;
        valid_of_input(a);
        while (a != 1 && a != 2) {
            cout << "SORRY , Enter a Valid Value : ";
            cin >> a;
            valid_of_input(a);
        }
        if (a == 1) {
            cout << "Enter The ID of Customer You Want To Update The status Of His Order :  ";
            string id;
            cin >> id;

            auto id_it = find_if(ord_arr, ord_arr + ord_siz, [&](const order& o) {return o.customId == id && o.status != "canceled";});



            while (id_it == ord_arr + ord_siz || id_it->status == "canceled") {

                cout << "SORRY , The ID Not Exist !!" << endl;
                cout << "The current Orders ID :  ";
                for (int i = 0; i < cust_siz; i++) {

                    string id = cust_arr[i].id;

                    auto id_it = find_if(ord_arr, ord_arr + ord_siz, [&](const order& o) {return o.customId == id && o.status != "canceled";});

                    if (id_it != ord_arr + ord_siz) {
                        cout << cust_arr[i].id << " ";
                    }
                }
                cout << endl;

                cout << "Enter The ID of Customer You Want To Update The status Of His Order :  ";
                cin >> id;
                id_it = find_if(ord_arr, ord_arr + ord_siz, [&](const order& o) {return o.customId == id && o.status != "canceled";});

            }

            view_order_info_of_customer(id);
            int j = 1;
            for (int i = 0; i < ord_siz; i++) {

                if (ord_arr[i].customId == id && ord_arr[i].status != "canceled") {

                    cout << " The Order " << j << " => Do You Want Update The Status Of This Order ? " << endl;
                    cout << " 1=> Yes \n 2=> No " << endl;
                    cout << "Enter The Choise :  ";
                    int choise;
                    cin >> choise;
                    valid_of_input(choise);

                    while (choise != 1 && choise != 2) {

                        cout << "SORRY , Enter a Valid Value :  ";
                        cin >> choise;
                        valid_of_input(choise);

                    }
                    j++;

                    if (choise == 1) {

                        cout << "Enter The New Status :  ";
                        cin >> ord_arr[i].status;
                        if (ord_arr[i].status == "canceled") {
                            restore_furniture_quantities(ord_arr[i]);
                            /* for (int j = 0; j < ord_arr[i].itemCount; i++) {

                                 string id = ord_arr[i].list[j];

                                 auto id_it = find_if(furn_arr, furn_arr + furn_siz, [&](const furniture& f) {return f.id == id;});

                                 id_it->quantity++;

                             }*/
                            cout << "This Order Is Deleted Successfully :) " << endl;

                        }
                        cout << "Successfully Update :) " << endl;
                        cout << "------------------------" << endl;
                    }
                    else if (choise == 2) continue;
                    else cout << "Enter a Valid Value :) " << endl;
                }

            }

        }
        cout << "OK :)  " << endl;
    }
    else
        cout << "You Cannot See Orders !" << endl;
}

void edit_order() {
    if (!check_id(currentId)) return;

    view_order_info_of_customer(currentId);

    bool orderFound = false;
    int j = 1;
    for (int i = 0; i < ord_siz; i++) {
        if (ord_arr[i].customId == currentId && ord_arr[i].status != "canceled") {
            orderFound = true;
            cout << " Odrder " << j << " => ";
            cout << " Do you want to edit this order? \n 1=> Yes \n 2=> No " << endl;
            cout << "Enter The Choise :  ";
            int c;
            cin >> c;
            valid_of_input(c);
            while (c != 1 && c != 2) {
                cout << "SORRY , Enter a Valid Value : ";
                cin >> c;
                valid_of_input(c);
            }

            if (c == 1) {

                if (check_time(ord_arr[i].ord_time) > 259200) { // 
                    cout << "SORRY , Time Exceeded :( " << endl;
                    return;
                }
                cout << "OK :) " << endl;

                restore_furniture_quantities(ord_arr[i]);

                ord_arr[i].itemCount = 0;
                ord_arr[i].totalPrice = 0;

                view_list_of_furniture();

                cout << "Enter the Number Of Furniture You Want To Buy: ";
                int n;
                cin >> n;
                valid_of_input(n);
                if (n <= 0 || n > MAX_SIZE) {
                    cout << "Invalid number of items." << endl;
                    return;
                }
                for (int k = 0; k < n; k++) {
                    cout << "Enter the IDs of the furniture you want :  ";
                    string item;
                    cin >> item;
                    auto f_it = find_if(furn_arr, furn_arr + furn_siz, [&](const furniture& element) { return element.id == item; });
                    if (f_it != furn_arr + furn_siz && f_it->quantity > 0 && ord_arr[i].itemCount < MAX_SIZE) {

                        f_it->quantity--;
                        ord_arr[i].list[ord_arr[i].itemCount++] = item;
                        ord_arr[i].totalPrice += f_it->price;
                    }
                    else {
                        cout << "The furniture with id " << item << " is not available." << endl;
                    }
                }
                ord_arr[i].status = "pending";
                cout << "The status of your order is: " << ord_arr[i].status << endl;
                cout << "The new total price is: " << ord_arr[i].totalPrice << endl;
                cout << "Order updated successfully." << endl;
            }
            else cout << "OK :) " << endl;
            j++;
        }
    }
    //cout << "OK :) " << endl; 
}

void delet_order() {

    view_order_info_of_customer(currentId);



    bool ord_found = false;
    int j = 1;
    for (int i = 0; i < ord_siz; i++) {

        if (ord_arr[i].customId == currentId && ord_arr[i].status != "canceled") {
            ord_found = true;
            cout << " Odrder " << j << " => ";

            cout << " Do you Want to Delet this order? \n 1=> Yes \n 2=> No " << endl;
            cout << "Enter The Choise :  ";
            int c;
            cin >> c;
            valid_of_input(c);
            while (c != 1 && c != 2) {
                cout << "SORRY , Enter a Valid Value !";
                cin >> c;
                valid_of_input(c);
            }

            if (c == 1) {
                if (check_time(ord_arr[i].ord_time) > 259200) {
                    cout << "SORRY , Time Exceeded :( " << endl;
                    return;
                }
                cout << "OK :) " << endl;
                restore_furniture_quantities(ord_arr[i]);

                ord_arr[i].status = "canceled";
                for (int j = i; j < ord_siz - 1; j++) {
                    ord_arr[j] = ord_arr[j + 1];
                }
                ord_siz--;
                cout << "Order deleted successfully.\n";

            }
            else if (c == 2) cout << "OK :) " << endl;

            j++;
        }


    }

}


//============ save and load data

void savedata() {
    ofstream file("furniture_list.txt");
    for (int i = 0; i < furn_siz; i++) {
        file << furn_arr[i].id << ' ' << furn_arr[i].name << ' ' << furn_arr[i].category << ' ' << furn_arr[i].material << ' '
            << furn_arr[i].condition << ' ' << furn_arr[i].price << ' ' << furn_arr[i].quantity << '\n';
    }
    file.close();
}

void loaddata() {
    ifstream file("furniture_list.txt");
    if (!file) return;
    furniture f;
    furn_siz = 0;
    while (file >> f.id >> f.name >> f.category >> f.material >> f.condition >> f.price >> f.quantity && furn_siz < MAX_SIZE) {
        furn_arr[furn_siz++] = f;
    }
    file.close();
}

void savecustomer() {
    ofstream file("customer_list.txt");
    for (int i = 0; i < cust_siz; i++) {
        file << cust_arr[i].id << ' ' << cust_arr[i].name << ' ' << cust_arr[i].phone << ' ' << cust_arr[i].location << '\n';
    }
    file.close();
}

void loadcustomer() {
    ifstream file("customer_list.txt");
    if (!file) return;
    customer c;
    cust_siz = 0;
    while (file >> c.id >> c.name >> c.phone >> c.location && cust_siz < MAX_SIZE) {
        cust_arr[cust_siz++] = c;
    }
    file.close();
}

void saveorders() {
    ofstream file("order_list.txt");
    for (int i = 0; i < ord_siz; i++) {
        file << ord_arr[i].customId << ' ' << ord_arr[i].status << ' ' << ord_arr[i].totalPrice;
        if (ord_arr[i].itemCount > 0) {
            file << ' ';
            for (int j = 0; j < ord_arr[i].itemCount; j++) {
                file << ord_arr[i].list[j];
                if (j < ord_arr[i].itemCount - 1) file << ',';
            }
        }
        file << '\n';
    }
    file.close();
}

void loadorders() {
    ifstream file("order_list.txt");
    if (!file) return;
    order o;
    string line;
    ord_siz = 0;
    while (getline(file, line) && ord_siz < MAX_SIZE * 3) {
        stringstream ss(line);
        ss >> o.customId >> o.status >> o.totalPrice;
        o.itemCount = 0;
        string items;
        if (getline(ss >> ws, items)) {
            stringstream itemstream(items);
            string item;
            while (getline(itemstream, item, ',')) {
                if (o.itemCount < MAX_SIZE) {
                    o.list[o.itemCount++] = item;
                }
            }
        }
        ord_arr[ord_siz++] = o;
    }
    file.close();
}

//============ save and load id and sizes

void saveId() {
    ofstream file("id.txt");
    file << currentId;
    file.close();
}


void loadId() {
    ifstream file("id.txt");
    if (file.is_open()) {
        file >> currentId;
        file.close();
    }
    else {
        currentId = "";
    }
}

void save_sizs() {
    ofstream file("sizs.txt");
    file << furn_siz << ' ' << cust_siz << ' ' << ord_siz;
    file.close();
}

void load_sizs() {
    ifstream file("sizs.txt");
    if (file.is_open()) {
        file >> furn_siz >> cust_siz >> ord_siz;
        file.close();
    }
    else {
        furn_siz = 0;
        cust_siz = 0;
        ord_siz = 0;
    }
}

