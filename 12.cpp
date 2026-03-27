#include<iostream>
#include<algorithm>
#include<limits>
using namespace std;
int main(){
   int n, p1, p2;
   float a, b, c;
   string repeat;
   cout<<"==============================="<<endl;
   cout<<" Program survei minuman energi"<<endl;
   cout<<"==============================="<<endl;
   do{
   while(true) {	
   cout<<"Masukkan banyak orang yang disurvei: ";
   cin>>n;
   if(cin.fail()||n<=0){
   	cin.clear();
   	cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
   	cout<<"\033[31mInput tidak valid! Input harus berupa angka positif\033[0m"<<endl;
		   } else break;
	}
	while(true) {
   cout<<"Persentase orang yang membeli minuman energi setidaknya 1 botol seminggu: ";
   cin>>p1;
   if(cin.fail()||p1<0||p1>100){
   	cin.clear();
   	cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
   	cout<<"\033[31mInput tidak valid! Input harus berupa angka positif (0-100)\033[0m"<<endl;
		   } else break;
	}
	while(true) {
   cout<<"Persentase orang yang menyukai rasa lemon dari minuman energi: ";
   cin>>p2;
   if(cin.fail()||p2<0||p2>100){
   	cin.clear();
   	cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
   	cout<<"\033[31mInput tidak valid! Input harus berupa angka positif (0-100)\033[0m"<<endl;
		   } else break;
   }
   a = (p1/100.0) * n;
   b = (p2/100.0) * a;
   c = a-b;
   cout<<"\033[32mBanyaknya orang yang membeli minuman energi setidaknya 1 botol seminggu adalah: "<<a<<"\033[0m"<<endl;
   cout<<"\033[32mBanyaknya orang yang menyukai rasa lemon dari minuman energi adalah: "<<b<<"\033[0m"<<endl;
   cout<<"\033[32mBanyaknya orang yang menyukai rasa jeruk dari minuman energi adalah: "<<c<<"\033[0m"<<endl;
   cout<<"\033[33mMau input lagi? Ketik Yes\033[0m"<<endl;
   cin>>repeat;
   } while (repeat == "y" || repeat == "Y" || repeat == "yes" || repeat == "Yes" || repeat == "YES");
   cout<<"Yaudah kalau gak mau! PROGRAM SELESAI";
   return 0;
}
