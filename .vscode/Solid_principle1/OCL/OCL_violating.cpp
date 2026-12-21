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
     
     double calculateTotal(){
          double total=0;
          for(auto p : products){
               total+=p->price;
          }
          return total;
     }
};
//follow SRP->having seperate class for each method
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

// violating open close principle : A class can be extended but can not be bring modification it but soppose we want to save our data to any other place using any other concept . then our existing class ShopingCartStorage has to be modify this is where our open close princplie violated. tp solve this problem we are using concpet of inheritace ,abstraction and polymorphism.
class ShopingCartStorage{
     private:
          ShoppingCart*cart;
     public:
            ShopingCartStorage(ShoppingCart*cart){
               this->cart=cart;
          }
          void saveToSQLDatabase(){
               cout<<"saving Shopping cart to SQLDatabase.."<<endl;
          }
          void saveToMongoDBDatabase(){
               cout<<"saving Shopping cart to MOngoDBdatabase.."<<endl;
          }
          void saveToFileDatabase(){
               cout<<"saving Shopping cart to FileDatabase.."<<endl;
          }
};

int main(){
     
     ShoppingCart*cart=new ShoppingCart();
     cart->addProduct(new Product("Laptop",1500));
     cart->addProduct(new Product("Mouse",50));

     ShopingCartPrinter *Printer= new ShopingCartPrinter(cart);
     ShopingCartStorage*db=new ShopingCartStorage(cart);

     Printer->printInvoice();
     db->saveToSQLDatabase();
     

     return 0;
}