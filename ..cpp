#include <bits/stdc++.h>
using namespace std;
                        //class//
class Profile{
public:
    Profile(string const name,string const address,string const sdt,string const email){
        this->name=name;
        this->address=address;

        if(!setSdt(sdt)) this->sdt="0";
        if(!setEmail(email))this->email="0";
    }

    string getName()const{return name;}
    string getAddress()const{return address;}
    string getSdt()const{return sdt;}
    string getEmail()const{return email;}

    void setName(string const name){this->name=name;}
    void setAddress(string const address){this->address=address;}
    bool setSdt(string const sdt){
        if(sdt.length() !=10) return 0;
        for (char i : sdt)
            if (!isdigit(i)) return 0;
        this->sdt=sdt;
        return 1;
     }
    bool setEmail(string const email){
        string mail = "@gmail.com";
        if (email.length() == mail.length()) return 0;
        for (int i = email.size() - mail.size(); i <= email.size(); i++) {
            if (email[i] != mail[i + mail.size() - email.size()]) return 0;
        }
        this->email=email;
        return 1;
    }

private:
    string name,address,sdt,email;

};

class User : public Profile{
public:
    User(string const &name,string const &address,string const &sdt,string const &email, string const &UserName,string const &PIN)
    : Profile(name,address,sdt,email) {
        this->UserName=UserName;
        this->PIN=PIN;
    }

    string getUser()const{return UserName;}
    string getPIN()const{return PIN;}

    void setPIN(string const PIN){this->PIN=PIN;}


private:
    string UserName,PIN;
};


    //setup//

void Border(){
    cout<<string(40,' ');
    cout<<string(24,'*');
    cout<<endl;
}

void reset(){
    cout << "\033[2J\033[H";   // xóa màn hình + đưa con trỏ về đầu
}



void pauseScreen(){
    cout << "Nhan Enter de tiep tuc...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');  // bỏ phần thừa trong bộ đệm
    cin.get();                                            // chờ Enter
}


    //ham //
vector<User> Admin;
vector<User> Employees;

void EmployLogin();
void EmployMenu(string  user);
void AdminLogin();
void AdminMenu();

template<typename T>     int CheckUser(vector<T> stor,string User);
template<typename T>     bool CheckLogin(vector<T> stor,string User,string PIN);




        //Menu Chon Dn Admin/Employ//
void Admin_Or_Employ(){
    while(true){
        reset();
        cout<<string(40,' ')<<endl;
        cout<<endl<<"1. Admin";
        cout<<endl<<"2. Employ"<<endl;
        cout<<"Chon : ";
        string a;
        cin>>a;

        if(a=="1"){
            AdminLogin();
        }
        else if(a=="2"){
            EmployLogin();
        }
        else break;
    }
    return;
}


        //Dang nhap//
void AdminLogin(){
        reset();
        Border();
        cout<<string(40,' ')<<"*    DANG NHAP ADMIN   *"<<endl;
        Border();
        cout<<endl;
            //Tren in thong bao  , duoi in login//
        string user,PIN;
        cout<<string(40,' ')<<"User :  ";cin>>user;
        cout<<string(40,' ')<<"Pin  :  ";cin>>PIN;

        cout<<"\n\n";
        if(CheckLogin(Admin,user,PIN)) AdminMenu();
        else {
            cout<<"\n"<<string(37,' ')<<"Tai khoan sai hoac khong ton tai - ";
            pauseScreen();
        }
}

void EmployLogin(){
        reset();
        Border();
        cout<<string(40,' ')<<"*   DANG NHAP EMPLOY   *"<<endl;
        Border();
        cout<<endl;
            //Tren in thong bao  , duoi in login//
        string user,PIN;
        cout<<string(40,' ')<<"User :  ";cin>>user;
        cout<<string(40,' ')<<"Pin  :  ";cin>>PIN;
        cout<<"\n\n";

        if(CheckLogin(Employees,user,PIN)) EmployMenu(user);
        else {
            cout<<"\n"<<string(37,' ')<<"Tai khoan sai hoac khong ton tai - ";
            pauseScreen();
        }
}



                        // phan code cua admin
bool addEmploy();       //1 Them nhan vien
void deleteEmploy();    //2 Xóa nhân viên
void findEmploy();      //3 Tìm và in thông tin nhân viên
void updateEmploy();    //4 Cập nhật dữ liệu cá nhân
void allEmploy();       //5 In tất cả thông tin nhân viên

void AdminMenu(){
    while(true){
        reset();
        cout<<string(34,' ')<<string(18,'*')<<"MENU"<<string(18,'*')<<endl;
        cout<<string(37,' ')<<"1.Them Employ"<<endl;
        cout<<string(37,' ')<<"2.Xoa Employ"<<endl;
        cout<<string(37,' ')<<"3.Tim Employ"<<endl;
        cout<<string(37,' ')<<"4.Cap nhat Employ"<<endl;
        cout<<string(37,' ')<<"5.Hien thi thong tin Employ"<<endl;
        cout<<string(37,' ')<<"6.Thoat"<<endl;
        cout<<string(34,' ')<<string(40,'*')<<endl;

        cout<<string(34,' ')<<"Moi nhap:";
        string n;
        cin>>n;


        if(n=="1") {
            bool s=false;
            do {
                s = addEmploy();
            } while(!s);
        }
        else if(n=="2")deleteEmploy();
        else if(n=="3")findEmploy();
        else if(n=="4")updateEmploy();
        else if(n=="5")allEmploy();
        else if(n=="6")break;
    }
}
                                                    //1 THEM NHAN VIEN
bool addEmploy(){
    string name,address,sdt,email,user,PIN;
    cout<<string(37,' ')<<"Ten: ";cin.ignore(1);getline(cin,name);
    cout<<string(37,' ')<<"Dia chi nha: ";getline(cin,address);
    cout<<string(37,' ')<<"Sdt: ";cin>>sdt;
    cout<<string(37,' ')<<"Mail: ";cin>>email;
    cout<<string(37,' ')<<"Ten tai khoan: ";cin>>user;
    cout<<string(37,' ')<<"PIN: ";cin>>PIN;

    if(CheckUser(Employees,user)!=-1){
        cout<<"\n"<<string(37,' ')<<"Tai khoan da ton tai - ";

        return 0;
    }

    User NhanVienMoi(name,address,sdt,email,user,PIN);
    if(NhanVienMoi.getEmail()=="0" || NhanVienMoi.getSdt()=="0") {
        cout<<"Email hoac so dien thoai khong dung quy chuan\nVui long nhap lai\n";
        return 0;
    }

    ofstream f(user+".txt");
        f<<name<<endl<<address<<endl<<sdt<<endl<<email;
        f.close();
    ofstream f2("Employees.txt",ios::app);
        f2<<user<<' '<<PIN<<endl;
        f2.close();

    cout<<"\n"<<string(37,' ')<<"Da nhap thanh cong - ";
    Employees.push_back(NhanVienMoi);
    reset();
    return 1;
}


                                                    //2 XOA NHAN VIEN
void deleteEmploy(){
    string user;
    cout<<string(37,' ')<<"Tai khoan: ";cin>>user;
    int slot=CheckUser(Employees,user);
    if(slot==-1){
        cout<<"\n"<<string(37,' ')<<"Tai khoan khong ton tai - ";
        pauseScreen();
        return;
    }
    remove((user + ".txt").c_str());
    Employees.erase(Employees.begin()+slot);

    ofstream f("Employees.txt");
    for(int i=0;i<Employees.size();i++){
        f<<Employees[i].getUser()<<" "<<Employees[i].getPIN()<<endl;
    }
    f.close();
    cout<<"\n"<<string(37,' ')<<"Tai khoan da duoc xoa - ";
    pauseScreen();
    return;
}


                                //3 TIM VA IN RA THONG TIN NHAN VIEN
void findEmploy(){
        string user;
    cout<<string(37,' ')<<"Tai khoan: ";cin>>user;
    int slot=CheckUser(Employees,user);
    if(slot==-1){
        cout<<"\n"<<string(37,' ')<<"Tai khoan khong ton tai - ";
        pauseScreen();
        return;
    }
    cout<<endl;
    Border();
    cout<<endl<<string(37,' ')<<"Ten: "<<   Employees[slot].getName()<<endl;
    cout<<string(37,' ')<<"Dia chi: "<<     Employees[slot].getAddress()<<endl;
    cout<<string(37,' ')<<"Sdt: "<<         Employees[slot].getSdt()<<endl;
    cout<<string(37,' ')<<"Mail: "<<        Employees[slot].getEmail()<<endl;
    cout<<string(37,' ')<<"Tai khoan: "<<   Employees[slot].getUser()<<endl;
    cout<<string(37,' ')<<"PIN: "<<         Employees[slot].getPIN()<<endl;
    cout<<"\n"<<string(37,' ');
    pauseScreen();
    return;
}
                        //4 CAP NHAT THONG TIN NHAN VIEN

void update(const User &a){
    ofstream f(a.getUser()+".txt");
    f<<a.getName()<<endl<<
    a.getAddress()<<endl<<
    a.getSdt()<<endl<<
    a.getEmail()<<endl;
    f.close();
}

void updateEmploy(){
    string user;
    cout<<string(37,' ')<<"Tai khoan: ";cin>>user;
    int slot=CheckUser(Employees,user);
    if(slot==-1){
        cout<<"\n"<<string(37,' ')<<"Tai khoan khong ton tai - ";
        pauseScreen();
        return;
    }

    int a=3;
    while(a>0 && a<5){
        reset();
        cout<<string(34,' ')<<string(15,'*')<<"MENU UPDATE"<<string(16,'*')<<endl;
        cout<<string(37,' ')<<"1.Ho ten"<<endl;
        cout<<string(37,' ')<<"2.Dia chi"<<endl;
        cout<<string(37,' ')<<"3.So dien thoai"<<endl;
        cout<<string(37,' ')<<"4.Email "<<endl;
        cout<<string(37,' ')<<"5.Thoat"<<endl;
        cout<<string(34,' ')<<string(40,'*')<<endl;
        cout<<string(37,' ')<<"Lua chon: ";cin>>a;
        cout<<endl;

         if(a==1){
            cout<<string(40,' ')<<"Ten moi: ";
             cin.ignore();
            string tmp;
            getline(cin,tmp);
            Employees[slot].setName(tmp);
            cout << "\n" << string(34,' ') << "Thay doi thanh cong - Nhan Enter de tiep tuc";
            cin.get();
            update(Employees[slot]);
        }
        if(a==2){
            cout<<string(40,' ')<<"Dia chi moi: ";
             cin.ignore();
            string tmp;
            getline(cin,tmp);
            Employees[slot].setAddress(tmp);
            cout << "\n" << string(34,' ') << "Thay doi thanh cong - Nhan Enter de tiep tuc";
            cin.get();
            update(Employees[slot]);
        }
        if(a==3){
            cout<<string(40,' ')<<"So dien thoai moi: ";
            string tmp;cin>>tmp;
            if(Employees[slot].setSdt(tmp)){
                cout <<string(34,' ')<<"Thay doi thanh cong ";
                update(Employees[slot]);
                pauseScreen();
            }
            else{
                cout <<string(34,' ')<<"So dien thoai khong hop le ";
                pauseScreen();
            }

        }
        if(a==4){
            cout<<string(40,' ')<<"Email moi: ";
            string tmp;cin>>tmp;
            if(Employees[slot].setEmail(tmp)){
                cout <<string(34,' ')<<"Thay doi thanh cong ";
                update(Employees[slot]);
                pauseScreen();
            }
            else{
                cout<<string(34,' ')<<"Email khong hop le  ";
                pauseScreen();
            }
        }

    }
    return;
}

                        //5 HIEN THI THONG TIN TOAN BO NHAN VIEN
void allEmploy(){
    reset();
    for(int i=0;i<Employees.size();i++){
        Border();
        cout<<endl<<string(37,' ')<<"Ten: "<<   Employees[i].getName()<<endl;
        cout<<string(37,' ')<<"Dia chi: "<<     Employees[i].getAddress()<<endl;
        cout<<string(37,' ')<<"Sdt: "<<         Employees[i].getSdt()<<endl;
        cout<<string(37,' ')<<"Mail: "<<         Employees[i].getEmail()<<endl;
        cout<<string(37,' ')<<"Tai khoan: "<<   Employees[i].getUser()<<endl;
        cout<<string(37,' ')<<"PIN: "<<         Employees[i].getPIN()<<endl<<endl;

    }
    cout<<"\n"<<string(37,' ');
    pauseScreen();
    return;
}


void findEmploy_self(string user);
void changePIN(string user);
                                                    //Menu CHO NHAN VIEN
void EmployMenu(string user){
    while(true){
        reset();
        cout<<string(34,' ')<<string(13,'*')<<"MENU EMPLOYEE"<<string(14,'*')<<endl;
        cout<<string(37,' ')<<"1.Xem thong tin tai khoan"<<endl;
        cout<<string(37,' ')<<"2.Doi password"<<endl;
        cout<<string(37,' ')<<"3.Thoat"<<endl;
        cout<<string(34,' ')<<string(40,'*')<<endl;

        cout<<string(34,' ')<<"Moi nhap: ";
        int n;cin>>n;
        if(n==1)findEmploy_self(user);
        if(n==2)changePIN(user);
        if(n==3) return;
    }
}
                    //1.IN THONG TIN CA NHAN
void findEmploy_self(string user){
    int slot=CheckUser(Employees,user);
    cout<<endl<<string(37,' ')<<"Ten: "<<   Employees[slot].getName()<<endl;
    cout<<string(37,' ')<<"Dia chi: "<<     Employees[slot].getAddress()<<endl;
    cout<<string(37,' ')<<"Sdt: "<<         Employees[slot].getSdt()<<endl;
    cout<<string(37,' ')<<"Mail: "<<         Employees[slot].getEmail()<<endl;
    cout<<string(37,' ')<<"Tai khoan: "<<   Employees[slot].getUser()<<endl;
    cout<<string(37,' ')<<"PIN: "<<         Employees[slot].getPIN()<<endl;
    cout<<"\n"<<string(37,' ');
    pauseScreen();
}

            //2. DOI PASSWORD
void changePIN(string user){
    int slot=CheckUser(Employees,user);
    string pin1,pin2;
    cout<<endl<<string(37,' ')<<"Nhap ma PIN moi: "; cin>>pin1;
    cout<<endl<<string(37,' ')<<"Nhap lai ma PIN: "; cin>>pin2;
    if(pin1==pin2){
        cout<<string(37,' ')<<"Da thay doi thanh cong - ";

        Employees[slot].setPIN(pin1);
        ofstream f("Employees.txt");
        for(int i=0;i<Employees.size();i++){
            f<<Employees[i].getUser()<<" "<<Employees[i].getPIN()<<endl;
        }

        pauseScreen();
        return;
    }
    else{
        cout<<string(37,' ')<<"Da thay doi that bai - ";
        pauseScreen();
        return;
    }

}


        //Load File và kiểm tra
Profile docProfile(const string& username) {
    ifstream f(username + ".txt");

    string name, address, sdt, email;
    getline(f, name);
    getline(f, address);
    getline(f, sdt);
    getline(f, email);
    return Profile(name, address, sdt, email);
}

vector<User> loadUsers(const string& fileName) {
    vector<User> ds;
    ifstream f(fileName);

    string username,PIN;
    while (f>>username>>PIN) {
        Profile a=docProfile(username);
        ds.push_back(User( a.getName(),a.getAddress(),a.getSdt(),a.getEmail(),username,PIN) );
    }
    return ds;
}

        //Quy uoc ==-1 khong ton tai, !=-1 ton tai
template<typename T>
int CheckUser(vector<T> const stor,string User){
    for(int i=0;i<stor.size();i++){
        if(stor[i].getUser()==User) return i;
    }
    return -1;
}

template<typename T>
bool CheckLogin(vector<T> const stor,string User,string PIN){
    int slot=CheckUser(stor,User);
    if(slot==-1 || stor[slot].getPIN()!=PIN) return 0;
    return 1;
};




int main(){
    system("color 0B");
    Admin =loadUsers("Administrators.txt");
    Employees =loadUsers("Employees.txt");

    while(true) Admin_Or_Employ();


}

