#include<iostream>
#include<string>
#include<algorithm>
#include<limits>
#include<iomanip>
using namespace std;
int main(){
	string jenis_ladang;
    int luas_ladang, biaya_per_ha;
    float asuransi;
    string repeat;
    cout<<"==============================================================="<<endl;
    cout<<" Program menghitung besaran asuransi yang harus dibayar petani"<<endl;
    cout<<"==============================================================="<<endl;
    do{
    cout<<"Masukkan jenis ladang: ";
    getline(cin, jenis_ladang);
    while(true) {
    cout<<"Masukkan luas ladang (dalam hektar): ";
    cin>>luas_ladang;
    if(cin.fail()||luas_ladang<0){
   	cin.clear();
   	cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
   	cout<<"\033[31mInput tidak valid! Input harus berupa angka positif\033[0m"<<endl;
		   } else break;
	}
	while(true) {
    cout<<"Masukkan biaya yang ditanggung per hektar: ";
    cin>>biaya_per_ha;
    if(cin.fail()||biaya_per_ha<0){
   	cin.clear();
   	cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
   	cout<<"\033[31mInput tidak valid! Input harus berupa angka positif\033[0m"<<endl;
		   } else break;
	}
    asuransi = 0.035 * biaya_per_ha * luas_ladang;
    cout<<fixed<<setprecision(2);
    cout<<"\033[32mBiaya asuransi yang harus dibayar: "<<asuransi<<"\033[0m"<<endl;
    cout<<"\033[33mApakah ingin menghitung lagi? Ketik Yes\033[0m"<<endl;
    cin>>repeat;
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
    cout<<""<<endl;
	} while(repeat == "y" || repeat == "Y" || repeat == "Yes" || repeat == "yes" || repeat == "YES");
	return 0;
}
