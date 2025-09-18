#include <iostream>
#include <cstring>
using namespace std;

// CLASSES 
class Product{
private:    
    int ID;
public: 
    string name;
    float price;
    int stock;
    
    // DEFAULT CONSTRUCTOR
    Product(){
        name = "";
        ID = -1;
        stock = 0;
        price = 0.0;
    }
    // DEFINED CONSTRUCTOR
    Product(string name, float price, int ID, int stock){
        this->name = name;
        this->price = price;
        this->stock = stock;
        this->ID = ID;
    }
    
    // MEMBERS 
    void printDetails(){
        cout << "Name : " << name << endl;
        cout << "Price " << price << endl;
        cout << "ID : : " << ID << endl;
        cout << "Stock : " << stock << endl;
        cout << "-------------------------\n";
    }
    
    // GETTER FUCNTION
    int getID(){
        return ID;
    }
    
};

// BASE OR ABSTRACT CLASS
class User{
public:
    //Virtual Function
    virtual void applyDiscount() = 0;
    // Properties
    int userID;
    string name;
    string email;
};

class Customer : public User{
public:
    //  Attributes
    Product cart[10];
    int quantities[10];
    int cartSize;
    
    
    // CONSTRUCTOR
    Customer(string name, int userID, string email){
        this->name = name;
        this->userID = userID;
        this->email = email;
        cartSize = 0;
    }
    
    // Member Function
    void addToCart(Product product, int quantity){
        if(cartSize >= 10)    {
            cout << "Cart is full\n";
            return;
        }
        
        if(quantity <= product.stock){
            cart[cartSize] = product;
            quantities[cartSize] = quantity;
            cartSize++;    
        }
        
        
        cout << "Added to Cart : " << product.name << " x" <<  quantity << endl;
    }
    
    void viewCart(Product products[], int productCount){
        if(cartSize == 0){
            cout << "Your Cart is Empty :( \n";
            return;
        }
        
        float total = 0;
        cout << "Cart Content : \n\n";
        for(int i = 0; i < cartSize; i++){
            cout << "Product : " << cart[i].name << endl;
            cout << "Price : " << cart[i].price << endl;
            cout << "Quantities : " << quantities[i] << endl;
            float subTotal = cart[i].price * quantities[i] ;
            cout << "SubTotal : " << subTotal << endl;
            total = total + subTotal;
        }
        cout << "Total Payable Amount : "<< total << endl;
        for (int i = 0; i < cartSize; i++) {
            int cartProductID = cart[i].getID(); // ID of product in cart
            int quantityPurchased = quantities[i];
        
            // Find the original product in the products[] list
            for (int j = 0; j < productCount; j++) {
                if (products[j].getID() == cartProductID) {
                    // Reduce stock from the original product
                    products[j].stock -= quantityPurchased;
                    break; 
                }
            }
        }; 
    }
    
    void applyDiscount() override {
        cout << "A discount of 5% will Be Applied During Checkout :) \n";
    }
    void checkout(){
        if(cartSize == 0){
                cout << "Your Cart is Empty :( \n";
                return;
        }
        
        float total = 0;
        for(int i = 0; i < cartSize; i++){
            total = total + cart[i].price * quantities[i];
        }
        
        cout << "Check Out \n";
        cout << "Original Total : " << total << endl;
        
        cout << "Discount of 5" << "%" << " is Applied \n";
        cout << "After Discount Total Payable amount is " << total *0.95 << endl;
        cartSize = 0; 
        cout << "CheckOut Complete Thank You for Shopping :)\n";
    }
};

class Admin : public User{
public:

// CONSTRUCTOR
    Admin(string name, int userID, string email){
        this->name = name;
        this->userID = userID;
        this->email = email;
    }
    // MEMBERS
    // ADD PRODUCT
    void addProduct(Product products[], int &productCount){
        int numberOfProducts;
        cout << "Enter Number of Products You want To Add \n";
            cin >> numberOfProducts;
        int i = 0;
        
        string productName;
        double productPrice;
        int productID;
        int productStock;
        
        do{ 
            cout << "\nEnter Product " << i+1 <<  " Name\n" ;
                cin.ignore();
                getline(cin, productName);
            cout << "Enter Product Price : \n";
                cin >> productPrice;
            cout << "Enter Product ID : \n";
                cin >> productID;
            cout << "Enter Product Stock Availability : \n";
                cin >> productStock;
        
           products[productCount] = Product(productName, productPrice, productID, productStock);
           productCount++;
           i++;
        }while (i < numberOfProducts);
    }
    
    // REMOVE PRODUCT 
    void removeProduct(Product products[], int &productCount) {
        if(productCount == 0){
            cout << "No Avilable Products To Remove\n";
            return;
        }
        int productID;
        cout << "Enter Product ID Which You Want to Remove:\n";
        cin >> productID;

        // Search for the product
        for (int i = 0; i < productCount; i++) {
            if (products[i].getID() == productID) {
                // Shift all products after i one step to the left
                for (int j = i; j < productCount - 1; j++) {
                    products[j] = products[j + 1];
                }
                productCount--; // Reduce product count
                cout << "Product Removed Successfully.\n";
                return;
            }
        }

        // If not found
        cout << "Product Not Found. Try Again Later.\n";
    }
    
    void applyDiscount() override {
    // Admin does not use discount
    cout << "Admins do not get discounts.\n";
}

};

class Order {
public:
    int orderID;
    Product orderProducts[10];
    int quantities[10];
    int itemCount;
    float totalAmount;
};

// Utility Functions Declaration
void showProductDetails(Product products[], int productCount);

// MAIN
int main()
{
    int AdminAccessID = 369;
    int productCount = 3;
    Product products[50];
    products[0] = Product("Dell Laptop", 75000, 101, 10);
    products[1] = Product("Iphone 16 ", 50000, 201, 10);
    products[2] = Product("BMW Ronin", 150000, 301, 4); 
    
    //  Starting InterFace Menu
    int identity;
    cout << "****** WELCOME TO OUR SHOP *******\n\n";
    string name;
    int userID;
    string email;
    do{
        cout << "Enter Your Identity : \n";
        cout << "1. Admin \n";
        cout << "2. Customer \n";
        cout << "3. Exit\n" ;
        cin >> identity;
        switch(identity){
            // Menu Bar For Admin
            case 1: cout << "Enter Your Name : \n";
                        cin.ignore();
                        getline(cin, name);
                    cout << "Enter Your UserID : \n";
                        cin >> userID;
                    cout << "Enter Your Email : \n";
                        cin >> email;
                    if(userID == AdminAccessID){
                        int adminChoice;
                        Admin admin1(name, userID, email);
                        cout << "\nWelcome Admin :) \n";
                        do{
                            cout << "Choose Your Operation (You want to Perform)\n";
                            cout << "1. Add a Product \n2. Remove a Product\n";
                            cout << "3. View Product Details\n";
                            cout << "4. Exit\n";
                            cin >> adminChoice;
                                // Buffer Cleaning for Fail Input
                                if(cin.fail()){
                                        cin.clear();
                                        cin.ignore(1000, '\n');
                                }
                            switch(adminChoice) {
                                case 1: admin1.addProduct(products, productCount);
                                        break;
                                case 2: admin1.removeProduct(products, productCount);
                                        break;
                                case 3: showProductDetails(products, productCount);
                                        break;
                                case 4: cout << "Thank You Sir :) \n";
                                        break;
                            }
                        } while (adminChoice != 4);
                    } else {
                        cout << "Wrong UserID Access Denied \n";
                    }
                        break;
            
            // Menu Bar For Customer
            case 2: {
                    cout << "Hi There \n"  ;
                    cout << "Enter Your Name :\n";
                        cin.ignore();
                        getline(cin, name);
                    cout << "Enter Your UserID : \n";
                        cin >> userID;
                    cout << "Enter Your Email : \n";
                        cin >> email;
                    Customer customer1(name, userID, email);
                     int userChoice;
                do{
                    cout << "******************************\n";
                    cout << "Choose Your Operation: \n";
                    cout << "1. View Products\n";
                    cout << "2. Add To Cart\n";
                    cout << "3. View Cart\n";
                    cout << "4. Check Out \n";
                    cout << "5. Exit\n";
                    cin >> userChoice;
                    //Nested Switch
                    switch(userChoice) {
                        case 1: showProductDetails(products, productCount);
                                 break;
                        case 2: int enteredID;
                                int quantity;
                                cout << "Enter Product ID : \n";
                                    cin >> enteredID;
                                cout << "Enter Quantity : \n";
                                    cin >> quantity;
                                for(int i = 0; i < productCount; i++){
                                    if(cin.fail()){
                                        cin.clear();
                                        cin.ignore(1000, '\n');
                                    }
                                    if(products[i].getID() == enteredID){
                                        if(quantity <= products[i].stock){
                                            customer1.addToCart(products[i], quantity);    
                                        } else {
                                            cout << "NOT enough Stock Avilable :(\n";
                                        }
                                    }
                                } break;
                
                        case 3: customer1.viewCart(products, productCount);
                                break;
                        case 4: customer1.checkout();
                                break;
                        case 5: // case 5;
                                break;
                    }
                } while(userChoice != 5);
            break;
            }
            
             case 3:  cout << "Thanks For Visiting \n";
            
        }    
        
} while(identity != 3);
    
    return 0;
}

// Utility Fucntions Defined
void showProductDetails(Product products[], int productCount){
    if(productCount == 0){
        cout << "No Products Listed Yet \n";
        return;
    }
    
    for(int i = 0; i < productCount; i++){
        cout << "\n\n";
        products[i].printDetails();
    }
};