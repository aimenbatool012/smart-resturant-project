#include<iostream>
#include<fstream>
#include<iomanip>
#include<string>
using namespace std;
 
 const int Tables=4;
 const int Max_Items = 10;
 const int Menu_Size = 5;
 
 //food menu
 string menuNames[Menu_Size] = {
  "Burger","Pizza","Fries","Cold Drink","Sandwich"};
  
  double menuPrices[Menu_Size] = {500,800,200,100,400};
   
  // order information
  int orderItem[Tables][Max_Items];
  int orderQty[Tables][Max_Items];
  int itemCount[Tables] = {0,0,0,0};

   string orderStatus[Tables] ={"No order","No order","No order", "No order"};
   string servicesNotes[Tables] = {"No note","No note","No note","No note"};
   
   //convert table number into array index
   int getTableIndex(int tableNo)
   {
   	if(tableNo>=101 && tableNo<=104)
   	{
   		return tableNo -101;
	   }
	   return -1;
   }
   //=============================
  //CALCULATE BILL
  //===============================
  double calculateBill(int index)
  {
  	double total =0;
  	
  	for(int i=0; i< itemCount[index]; i++)
  	{
  		int food= orderItem[index][i];
  		total= total+(menuPrices[food]* orderQty[index][i]);
  		
  		
	  }
	  return total;
  }
  //Add a new customer order
  void addOrder()
  {
  	int tableNo,index;
  	int choice,quantity,number;
  	cout<<"Enter table number(101-104):";
  	cin>>tableNo;
  	
  	index = getTableIndex(tableNo);
  	if(index ==-1)
  	{
  		cout<<"Invalid choice:";
  		return ;
  		
	  }
	  cout<<"Food menu:";
	  for(int i=0;i<Menu_Size;i++)
	  {
	  	cout<<i+1<<"." <<menuNames[i]<<"-Rs."<<menuPrices[i]<<endl;
	  }
	  cout<<"How many food entries do you want to add?";
	  cin>>number;
	  if(number<=0 || number > Max_Items-itemCount[index])
	  {
	  	cout<<"Invalid number of items:";
	  	return ;
	  }
	  for(int i=0;i<number;i++)
	  {
	  	cout<<"Enter food number:";
	  	cin>>choice;
	  	if(choice<1 || choice>Menu_Size)
	  	{
	  		cout<<"Invalid food choice:";
	  		i--;
	  		continue;
		  }
		  cout<<"Enter quantity:";
		  cin>>quantity;
		  if(quantity<=0)
		  {
		  	cout<<"Invalid quantity:";
		  	i--;
		  	continue;
		  }
		int position = itemCount[index];
		orderItem[index][position] = choice-1;
		orderQty[index][position]= quantity;
		itemCount[index]++;
	  }
	  cout<<"Enter service note:";
	  cin>>servicesNotes[index];
	  cout<<"Enter orderStatus[index]="<<"preparaing in kitchen:";
	  cout<<"Order added successfully:";
}
//============================
// GENERATE BILL AND CHECKOUT
//============================
	  void generateBillAndCheckout()
	  {
	  	int tableNo,index;
	  	int guests;
	  	
	  	double subtotal,discount=0;
	  	double taxableAmount,GST,grandTotal;
	  	string promo;
	  	cout<<"Enter table number(101-104)";
	  	cin>>tableNo;
	  	index=getTableIndex(tableNo);
	  	if(index==-1)
	  	{
	  		cout<<"Invalid table number:";
	  		return ;
		  }
		  //calculte subtotal
		  subtotal = calculateBill(index);
		  cout<<"Customer Bill:";
		  for(int i=0;i<itemCount[index];i++)
		  {
		  	int food=orderItem[index][i];
		  	cout<<menuNames[food]<<"x"<<orderQty[index][i]<<"=Rs."
			  <<menuPrices[food]* orderQty[index][i]<<endl;
		  }
		  cout<<"Subtotal Rs."<<subtotal<<endl;
		   cout<<"Enter a promo code(welcome10 or none)";
		   cin>>promo;
		  if(promo =="welcome10")
		  {
		  	discount=subtotal*0.10;
		  }
		  taxableAmount = subtotal-discount;
		  //calculate 16% GST
		  GST = taxableAmount*0.16;
		  
		  grandTotal = taxableAmount + GST;
		  
		  cout<<"Discount : Rs."<<discount;
		  cout<<"GST (16%): Rs."<<GST;
		  cout<<"grand total:Rs."<<grandTotal;
		  
		  //split bill
		  cout<<"Enter number of guests:";
		  cin>>guests;
		  if(guests<=0)
		  {
		  	cout<<"Invalid number of guests:";
		  	return ;
		  }
		  cout<<"Each guest will pay:Rs."<<grandTotal/guests<<endl;
		  
		  //save receipt in file
		  ofstream file("sales.txt",ios::app);
		  
		  if(!file)
		  {
		  	cout<<"Receipt could not be saved : ";
		  	return;
		  }
		  file<<fixed<<setprecision(2);
		  file<<"\n    RECEIPT      \n:";
		  file<<"Table number:"<<tableNo<<endl;
		  
		  for(int i=0;i<itemCount[index];i++)
		  {
		  	int food = orderItem[index][i];
		  	file<<menuNames[food]<<"x"<<orderQty[index][i]<<endl;
		  }
		file<<"Subtotal:"<<subtotal<<endl;
		file<<"Discount:"<<discount<<endl;
		file<<"GST:"<<GST<<endl;
		file<<"Guests:"<<guests<<endl;
		file<<"Revenue:"<<grandTotal<<endl;
		file<<"============\n:";
		file.close();
		cout<<"Receipt saved successfully:";
		
		//Reset table after checkout
		itemCount[index] =0;
		orderStatus[index] ="No order";
		servicesNotes[index] ="No Note";
		cout<<"Table "<<tableNo <<"Has been reset.\n:";
}
//==========================
  //staff login
//===========================
  bool stafflogin()
  {
  	string password;
  	cout<<"\n Enter staff password:";
  	cin>>password;
  	if(password=="staff123")
  	{
  		cout<<"Login Successful!\n";
  		return true;
	  }
	  else
	  {
	  	cout<<"Incorrect password! Access denied:\n";
	  	return false;
	  }
  }
  //==========================
  //kitchen order tracking
  //===========================
   void managekitchenAndAlerts() {
   int choice;
   cout<<"\n  kitchen dashboard  \n:";
   for(int i=0;i<Tables;i++)
   {
     cout<<"\n Table number:"<<101<<endl;
     cout<<"\n Status:"<<orderStatus[i];
     cout<<"\n Service Note:"<<servicesNotes[i];
     
     if(itemCount[i]>0)
     {
     	cout<<"\n order Items:\n";
     	
     	for(int j=0;j<itemCount[i];j++)
     	{
     		int food= orderItem[i][j];
     		cout<<menuNames[food]<<"x"<<orderQty[i][j]<<endl;
		 }
	 }
	 cout<<endl;
	 if(orderStatus[i]=="Preparing in kitchen")
	 {
	 	cout<<"Marks this order as served?(1=yes,0=No):";
	 	cin>>choice;
	 	if(choice==1)
	 	{
	 		orderStatus[i]="Served";
	 		cout<<"Order marked as served!\n";
	 		
		 }
	 }
   }
  }
  //========================
  //VIEW DAILY SALES 
  //========================
  void viewDailySales()
  {
  	ifstream file("Sales.txt");
  	
  	if(!file)
  	{
  		cout<<"\n No sales record found!\n";
  		return;
	  }
	  string line;
	  double totalRevenue = 0;
	  cout<<"\n======Saved Sales Records====\n";
	  while(getline(file,line))
	  {
	  	cout<<line<<endl;
	  	if(line.find("Revenue:")==0)
	  	{
	  		totalRevenue+=stod(line.substr(9));
		  }
	  }
	  cout<<"\n Total Revenue :Rs."<<fixed<<setprecision(2)
	  <<totalRevenue<<endl;
	  file.close();
  }
  //===========================
  //main function 
  //===========================
  int main()
  {
  	int choice;
  	
  	do
  	{
  		cout<<"\n==================";
  		cout<<"\n RESTURANT MANAGEMENT SYSTEM";
  		cout<<"\n==================";
  		cout<<"\n1.Add new customer order:";
  		cout<<"\n2.Waiter BILLING & checkout";
  		cout<<"\n3.Kitchen & Manager Panel:";
  		cout<<"\n4.Exit";
  		cout<<"\n Enter your choice:";
  		cin>>choice;
  		switch(choice)
  		{
  			case 1:
  			addOrder();
  			break;
  			case 2:
  			generateBillAndCheckout();
  			break;
  			case 3:
  			if(stafflogin())
  			{
  			  managekitchenAndAlerts();
  			  viewDailySales();
			  }
			  break;
			case 4:
			cout<<"\n Thank you for using our system!\n:";
			break;
			
			default:
			cout<<"Invalid choice!\n";
	}
	
	  }while(choice!=4);
	  
	  return 0;
  }