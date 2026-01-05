#include <iostream>
#include <iomanip>

void addCart(std::string pFragnance[], int& size, int TOTAL_PRODUCT, std::string productName[]);
void viewItem(std::string pFragnance[], int& size, int TOTAL_PRODUCT, std::string productName[], double prices[]);
void removeItem(std::string pFragnance[], int& size, int TOTAL_PRODUCT, std::string productName[], double prices[]);
void bankBalance(double& balance);
void deposit(double& balance);
void pay(std::string pFragnance[], int& size, int TOTAL_PRODUCT, std::string productName[], double prices[], double& balance);

int main(){
    const int MAX_ITEM = 50;
    const int TOTAL_PRODUCT = 7;

    std::string pFragnance[MAX_ITEM];
    std::string productName[TOTAL_PRODUCT] = {"AQUA MAX", "SUPERSTAR", "AVEN", "SELVYN", "PEONY", "AQUA FRESH", "MOST WANTED"};
    double prices[TOTAL_PRODUCT] = {65.50, 65.50, 35.00, 35.00, 37.50, 35.00, 44.50};
    
    int choice;
    int size = 0;
    double balance = 0;

    do{
        std::cout<<"==================================\n";
        std::cout<<std::setw(29)<<"Fragnance Online Store\n";
        std::cout<<"==================================\n";
        std::cout<<"AQUA MAX"<<std::setw(26)<<"RM65.50\n";
        std::cout<<"SUPERSTAR"<<std::setw(25)<<"RM65.50\n";
        std::cout<<"AVEN"<<std::setw(30)<<"RM35.00\n";
        std::cout<<"SELVYN"<<std::setw(28)<<"RM35.00\n";;
        std::cout<<"PEONY"<<std::setw(29)<<"RM37.50\n";
        std::cout<<"AQUA FRESH"<<std::setw(24)<<"RM35.00\n";
        std::cout<<"MOST WANTED"<<std::setw(23)<<"RM44.50\n";
        std::cout<<"==================================\n";
        std::cout<<"\n";
        std::cout<<"1.Cart item\n";
        std::cout<<"2.View item\n";
        std::cout<<"3.Remove item\n";
        std::cout<<"4.Bank Balance\n";
        std::cout<<"5.Pay\n";
        std::cout<<"6.Exit\n";
        std::cout<<"Enter your choices: ";
        std::cin>>choice;
        
        switch(choice){
            case 1: addCart(pFragnance, size, TOTAL_PRODUCT, productName);
                break;
            case 2: viewItem(pFragnance, size, TOTAL_PRODUCT, productName, prices);
                break;
            case 3: removeItem(pFragnance, size, TOTAL_PRODUCT, productName, prices);
                break;
            case 4: bankBalance(balance);
                break;
            case 5: pay(pFragnance, size, TOTAL_PRODUCT, productName, prices, balance);
                break;
            case 6:
                std::cout<<"Thank you, please come back again!";
                break;
            default:
                std::cout<<"Invalid choice, choose the correct choice!\n";
        }

    }while(choice!=6);

    return 0;
}

void addCart(std::string pFragnance[], int& size, int TOTAL_PRODUCT, std::string productName[]){
    int amount;
    
    std::cout<<"Enter amount item you want to be added to cart: ";
    std::cin>>amount;

    if(amount<=0){
        std::cout<<"Invalid amount\n";
        return;
    }
    else if(amount>50){
        std::cout<<"The amount exceed the cart limit!\n";
        return;
    }

    for(int i=0; i<amount; i++){
        std::cout<<"Item "<<size+1<<". ";
        std::getline(std::cin>>std::ws, pFragnance[size]);

        for(char& c: pFragnance[size]){
            c =std::toupper(c);

        }
        
        bool found = false;

        for(int j=0; j<TOTAL_PRODUCT; j++){
            if(pFragnance[size]==productName[j]){
                found = true;
                break;
            }
        }

        if(!found){
            std::cout<<"Invalid item\n";
            i--;
            continue;
        }
            size++;
    }
    std::cout<<"Item successfully added to cart!\n";

}

void removeItem(std::string pFragnance[], int& size, int TOTAL_PRODUCT, std::string productName[], double prices[]){
    int item;

    if(size==0){
        std::cout<<"Empty Cart!\n";
        return;
    }

    viewItem(pFragnance, size, TOTAL_PRODUCT, productName, prices);
    std::cout<<"Enter item you want to be remove from cart: ";
    std::cin>>item;

    if(item<=0||item>size){
        std::cout<<"Empty Cart!\n";
    }

    item--;
    for(int i=item; i<size-1;i++){
        pFragnance[i] = pFragnance[i+1];
    }
    size--;
    std::cout<<"Item successfully remove!\n";
}

void viewItem(std::string pFragnance[], int& size, int TOTAL_PRODUCT, std::string productName[], double prices[]){
    bool found;
    double price;
    double total = 0;

    for(int i=0; i<size; i++){
        price = 0;
        found = false;

        for(int j=0; j<TOTAL_PRODUCT; j++){
            if(pFragnance[i]==productName[j]){
                price = prices[j];
                found = true;
                break;
            }
        }
        
        std::cout<<i+1<<"."<<pFragnance[i]<<' ';
        if(found){
            std::cout<<std::fixed<<std::setprecision(2)<<price<<'\n';
            total+=price;
        }
    }
            std::cout<<"RM"<<total<<'\n';
            if(total==0){
                std::cout<<"Empty cart!\n";
            }
}

void bankBalance(double& balance){
    std::cout<<"RM"<<std::fixed<<std::setprecision(2)<<balance<<'\n';
}

void deposit(double& balance){
    double amount;

    std::cout<<"Enter amount you want to deposit: ";
    std::cin>>amount;

    if(amount>0){
        balance+=amount;
    }
    else{
        std::cout<<"Invalid amount";
        return;
    }
}

void pay(std::string pFragnance[], int& size, int TOTAL_PRODUCT, std::string productName[], double prices[], double& balance){

    viewItem(pFragnance, size, TOTAL_PRODUCT, productName, prices);

    double total = 0;
    char choice;
    if(size==0||size<0){
        std::cout<<"Invalid amount\n";
        return;
    }

    for(int i=0; i<size; i++){
        for(int j=0; j<TOTAL_PRODUCT; j++){
            if (pFragnance[i]==productName[j]){
                total+=prices[j];
                break;
            }
        }
    }
    
    std::cout<<"Would you like to purchase these items (Y/N): ";
    std::cin>>choice;
    if(choice=='y'||choice=='Y'){
        if(balance<total){
            std::cout<<"Insufficient money amount\n";
            std::cout<<"Would you like to deposit money?: ";
            std::cin>>choice;
            if(choice=='y'||choice=='Y'){
                deposit(balance);
            }
        }
        else{
            balance-=total;
            std::cout<<"Payment success, thank you choose our store!\n";
            std::cout<<"Bank Balance: ";
            bankBalance(balance);
            size = 0;
        }
    }
}