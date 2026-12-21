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
//follow SRP->having sepearte class for each method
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
     //Violating Single responsibility principle.
     double calculateTotal(){
          double total=0;
          for(auto p : products){
               total+=p->price;
          }
          return total;
     }
};
//follow SRP->having Seperate class for each method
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
          cout<<"Total : "<<cart->calculateTotal()<<endl;
         }
};
// follow OCP  , this is Abstract class
class persistance{
     private:
          ShoppingCart*cart;
     public:
          virtual void save(ShoppingCart*cart)=0;//pure virtual function.
};

//inheritaded class, using polymorphism by implamenting same method 'save' .
class SQLPersistance:public persistance{
     public:
          virtual void save(ShoppingCart*cart)override{
               cout<<"saving shoping cart to SQL.. "<<endl;
          }
};

// inheritaded class, using polymorphism by implamenting same method 'save' .
class MongoPersistance:public persistance{
     public:
          virtual void save(ShoppingCart*cart)override{
          cout<<"saving shoping cart to Mongo..."<<endl;
     }
};
// inheritaded class, using polymorphism by implamenting same method 'save' .
class FilePersistance : public persistance{
     public:
          virtual void save(ShoppingCart*cart)override{
               cout<<"saving shoping cart to File..."<<endl;
          }
};

int main(){
     
     ShoppingCart*cart=new ShoppingCart();
     cart->addProduct(new Product("Laptop",1500));
     cart->addProduct(new Product("Mouse",50));

     ShopingCartPrinter *Printer= new ShopingCartPrinter(cart);
     Printer->printInvoice();
     // saving shoping cart detailes in different storage.
     persistance*db=new MongoPersistance();
     persistance*SQL=new SQLPersistance();
     persistance*file=new FilePersistance();

     db->save(cart);
     SQL->save(cart);
     file->save(cart);
     
     return 0;
}