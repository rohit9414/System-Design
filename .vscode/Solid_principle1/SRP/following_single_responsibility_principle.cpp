#include<iostream>
#include<vector>

using namespace std;

class Product{
public:
     string name;
     double price;

     Product(string name,double price){
          this->name=name;
          this->price=price;
     }
};
//follow SRP->having seperate class for each method
class ShoppingCart{
    private:
     vector<Product*> products;

public:
     void addProduct(Product*p){
          products.push_back(p);
     }
     
     const vector<Product*>& getProducts(){
          return products;
     }
     //follow SRP->having seperate class for each method//Violating Single responsibility principle.
     double calculateTotal(){
          double total=0;
          for(auto p : products){
               total+=p->price;
          }
          return total;
     }
};
//follow SRP->having seperate class for each method responsibility.
class ShopingCartPrinter{
     private:
          ShoppingCart*cart;

     public:     
          ShopingCartPrinter(ShoppingCart*cart){
               this->cart=cart;
          }
         void printInvoice(){
          for(auto p:cart->getProducts()){
              cout<<p->name<<" : "<<p->price<<endl;
          }
          cout<<cart->calculateTotal()<<endl;
         }
};
//follow SRP->having seperate class for each method
class ShopingCartStorage{
     private:
          ShoppingCart*cart;
     public:
            ShopingCartStorage(ShoppingCart*cart){
               this->cart=cart;
          }
          void printStorage(){
               cout<<"saving Shopping cart to database.."<<endl;
          }
};

int main(){
     
     ShoppingCart*cart=new ShoppingCart();
     cart->addProduct(new Product("Laptop",1500));
     cart->addProduct(new Product("Mouse",50));

     ShopingCartPrinter *Printer= new ShopingCartPrinter(cart);
     ShopingCartStorage *db=new ShopingCartStorage(cart);

     Printer->printInvoice();
     db->printStorage();
     

     return 0;
}