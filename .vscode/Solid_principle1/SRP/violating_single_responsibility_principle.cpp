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
     //Violating Single responsibility principle.
     void printInvoice(){
          cout<<"shoppingCart invoice:\n";
          for(auto p:products){
               cout<<p->name<<"-  $"<<p->price<<endl;
          }
          cout<<"Total: $"<<calculateTotal()<<endl;
     }
     //Violating Single responsibility principle.
     void saveToDatabase(){
          cout<<"Saving shopingCart to database..."<<endl;
     }
};
int main()
{ 
     ShoppingCart *cart= new ShoppingCart();
     cart->addProduct(new Product("Laptop",1500));
     cart->addProduct(new Product("Mouse",50));

     cart->printInvoice();
     cart->saveToDatabase();

     return 0;
}
//Violating Single responsibility principle means : A class having only on responsibility which can do only ony task but here we are calculating Total price ,prntInvoice and saving data to database so it violating the single responsibility principle .so get ride of this problem we have to create seperate class for each of the responsibilty.