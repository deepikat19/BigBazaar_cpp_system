#include<iostream>
#include<fstream>
#include<iomanip>
#include<string>
using namespace std;

class Product
{
public:
    int id;
    string name, category;
    double price;
    int stock;
};

void saveProducts(Product products[], int count)
{
    ofstream file("products.txt");
    for(int i=0;i<count;i++)
    {
        file<<products[i].id<<" "
            <<products[i].name<<" "
            <<products[i].category<<" "
            <<products[i].price<<" "
            <<products[i].stock<<"\n";
    }
}

void adminPanel(Product products[], int &count)
{
    int choice;

    do
    {
        cout<<"\n===== ADMIN PANEL =====\n";
        cout<<"1. View Stock (Category Wise)\n";
        cout<<"2. Add Product\n";
        cout<<"3. Remove Product\n";
        cout<<"4. Exit\n";
        cout<<"Enter choice: ";
        cin>>choice;

        if(choice==1)
        {
            string lastCategory="";
            for(int i=0;i<count;i++)
            {
                if(products[i].category!=lastCategory)
                {
                    cout<<"\n==== "<<products[i].category<<" ====\n";
                    cout<<"ID   Name        Stock\n";
                    lastCategory=products[i].category;
                }

                cout.width(5); cout<<products[i].id;
                cout.width(15); cout<<products[i].name;
                cout.width(10); cout<<products[i].stock<<endl;
            }
        }

        else if(choice==2)
        {
            Product p;
            cout<<"Enter ID Name Category Price Stock:\n";
            cin>>p.id>>p.name>>p.category>>p.price>>p.stock;

            products[count++] = p;
            saveProducts(products, count);

            cout<<"Product Added \n";
        }

        else if(choice==3)
        {
            int id;
            cout<<"Enter Product ID to remove: ";
            cin>>id;

            for(int i=0;i<count;i++)
            {
                if(products[i].id==id)
                {
                    for(int j=i;j<count-1;j++)
                    {
                        products[j]=products[j+1];
                    }

                    count--;
                    saveProducts(products, count);

                    cout<<"Product Removed \n";
                    break;
                }
            }
        }

    }while(choice!=4);
}

int main()
{
    Product products[200];
    int productCount=0;

    ifstream file("products.txt");

    while(file>>products[productCount].id
              >>products[productCount].name
              >>products[productCount].category
              >>products[productCount].price
              >>products[productCount].stock)
    {
        productCount++;
    }
    file.close();

    int loginType;
    cout<<"1. User Login\n2. Admin Login\nChoose: ";
    cin>>loginType;

    if(loginType==2)
    {
        string pass;
        cout<<"Enter password: ";
        cin>>pass;

        if(pass=="admin19")
            adminPanel(products, productCount);
        else
            cout<<"Wrong password \n";

        return 0;
    }

    double totalBill=0;
    int cartIds[100], cartQty[100];
    int cartCount=0;
    char cont;

    do
    {
        string lastCategory="";

        for(int i=0;i<productCount;i++)
        {
            if(products[i].category!=lastCategory)
            {
                cout<<"\n==== "<<products[i].category<<" ====\n";
                cout<<"ID        Name          Price\n";
                lastCategory=products[i].category;
            }

            cout.width(5); cout<<products[i].id;
            cout.width(15); cout<<products[i].name;
            cout.width(10); cout<<products[i].price<<endl;
        }

        int id, qty;
        bool found;

        do
        {
            found = false;

            cout<<"\nEnter Product ID: ";
            cin>>id;

            for(int i=0;i<productCount;i++)
            {
                if(products[i].id==id)
                {
                    found = true;

                    cout<<"Enter Quantity: ";
                    cin>>qty;

                    if(qty<=products[i].stock)
                    {
                        products[i].stock -= qty;
                        totalBill += qty * products[i].price;

                        cartIds[cartCount]=id;
                        cartQty[cartCount]=qty;
                        cartCount++;
                    }
                    else
                    {
                        cout<<"Out of stock \n";
                    }

                    break;
                }
            }

            if(!found)
            {
                cout<<"Product Not Available! Please enter valid ID.\n";
            }

        } while(!found);

        cout<<"Continue shopping? (y/n): ";
        cin>>cont;

    }while(cont=='y'||cont=='Y');

    int deliveryChoice, time;
    string address;

    cout<<"\n1. Home Delivery\n2. Store Pickup\nChoose: ";
    cin>>deliveryChoice;

    do
    {
        cout<<"Enter Time (hour, 9 to 21 only): ";
        cin>>time;

        if(time < 9 || time > 21)
        {
            cout<<"Invalid time! Delivery/Pickup available only between 9 AM and 9 PM.\n";
        }

    } while(time < 9 || time > 21);

    string name, phone;
    int payment;

    cin.ignore();

    cout<<"\nEnter Name: ";
    getline(cin, name);

    cout<<"Enter Phone: ";
    getline(cin, phone);

    if(deliveryChoice==1)
    {
        cout<<"Enter Address: ";
        getline(cin, address);
    }

    cout<<"\n1. COD\n2. UPI/BHIM\nChoose: ";
    cin>>payment;

    // BILL PRINT
    cout<<"\n\n========== BIG BAZAAR ==========\n";
    cout<<"Customer: "<<name<<endl;
    cout<<"Phone: "<<phone<<endl;

    if(deliveryChoice==1)
    {
        cout<<"Delivery: Home Delivery\n";
        cout<<"Address: "<<address<<endl;
        cout<<"Time: "<<time<<":00\n";
    }
    else
    {
        cout<<"Delivery: Store Pickup\n";
        cout<<"Pickup Time: "<<time<<":00\n";
    }

    if(payment==1)
        cout<<"Payment: COD\n";
    else
        cout<<"Payment: UPI/BHIM\n";

    cout<<"\n----------------------------------------\n";
    cout<<"SNo    ID      Name        Qty\n";
    cout<<"----------------------------------------\n";

    for(int i=0;i<cartCount;i++)
    {
        for(int j=0;j<productCount;j++)
        {
            if(products[j].id == cartIds[i])
            {
                cout.width(3); cout<<i+1;
                cout.width(6); cout<<products[j].id;
                cout.width(12); cout<<products[j].name;
                cout.width(6); cout<<cartQty[i];
                cout<<endl;
            }
        }
    }

    cout<<"----------------------------------------\n";
    cout<<"Total Amount: "<<fixed<<setprecision(2)<<totalBill<<endl;

cout<<"\nYour order will be ready on time\n";
    cout<<"\nThank you for shopping \n";
    cout<<"Kindly visit again \n";
    saveProducts(products, productCount);
    return 0;
}
