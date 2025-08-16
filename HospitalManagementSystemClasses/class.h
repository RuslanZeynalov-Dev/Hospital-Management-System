class user{
public:
	string 	name,
            password,
			e_mail,
			adress;
	int age;
	vector<string>  notifications;
	set<int>        reservations;
	set<string>     busy_times;
};

class doctor:public user{
public:
    set<string> specialities;
};

class equipment{
public:
	set<string> services;
	string 	    name,
                company,
                barcode;
};

class service{
public:
	set<string>	doctors;
	set<int>    equipments;
};

class reservation{
public:
    string  patient,
            doctor,
            service;
    pair<int,int>time;
    int length;
};

class Hospital{
private:
	map<string, user>		users;
	map<string, doctor>		doctors;
	map<int, equipment>		equipments;
	map<string, service>	services;
	map<int,reservation>    schedule;
	string  currentName="*",
            admin_password;
	int reservationNo;

	enum{
	    guest,
        usr,
        dctr,
        admn
    }level=guest;
public:
    void    Menu(),
            SignIn(),
            SignUp(),
            SignOut(),

            ChangeAdminPassword(),

            ModifyUserProfile(String name=""),
            ShowUsers(),
            ShowSpecificUser(String name=""),
            RemoveUser(),

            AddDoctor(),
            ShowDoctors(),
            ShowSpecificDoctor(String name=""),
            RemoveDoctor(String name="", bool write=1, string svc=""),

            AddEquipment(),
            ShowEquipments(),
            ShowSpecificEquipment(),
            RemoveEquipment(Int serial=-2, bool write=1, String svc=""),

            WriteUsers(),
            WriteDoctors(),
            WriteReservationNumber(),
            WriteNotifications(),
            WriteSchedule(),
            WriteEquipments(),

            RemoveService(),
            ShowMyNotifications(bool write=1),
            ModifyDoctorProfile(String name=""),

            ShowMySchedule(),
            SetReservation(),
            CancelReservation(Int rno=-2,bool write=1);

	Hospital(){

        /*currentName="Admin";
	    level=admn;*/

	    /*currentName="RzaAliyev";
	    level=usr;*/
	    /*currentName="Natasha Romanoff";
	    level=dctr;*/

        string  name,
                temp;
        int no;

        fstream File{"files/adminPwd.txt",ios::in};
        File>>admin_password;
        File.close();

        //cout<<endl<<"Users:"<<endl;
		File.open("files/users.txt",ios::in);
		while(!File.eof()){
            getline(File,name);
            if(name.empty())
                continue;
            //cout<<name<<'-';
            user &u=users[name];
            u.name=name;
            getline(File, u.password);
            //cout<<u.password<<endl;
            getline(File, u.e_mail);
            getline(File, u.adress);
            File>>u.age;    File.get();
        }File.close();

        //cout<<endl<<"Doctors:"<<endl;
		File.open("files/doctors.txt",ios::in);
		while(!File.eof()){
            getline(File, name);
            if(name.empty())
                continue;
            //cout<<name<<'-';
            doctor &d=doctors[name];
            d.name=name;
            getline(File, d.password);
            //cout<<d.password<<endl;
            do{
                getline(File, temp,'|');
                if(temp.empty()){
                    getline(File, temp);
                    break;
                }
                d.specialities.insert(temp);
                services[temp].doctors.insert(name);
            }while(true);
            getline(File,d.e_mail);
            getline(File,d.adress);
            File>>d.age;    File.get();
        }File.close();

        File.open("files/equipments.txt",ios::in);
        while(!File.eof()){
            getline(File, temp);
            if(temp.empty())
                continue;
            no=toi(temp);
            equipment &e=equipments[no];
            getline(File, e.name);
            do{
                getline(File, temp,'|');
                if(temp.empty()){
                    getline(File, temp);
                    break;
                }
                e.services.insert(temp);
                services[temp].equipments.insert(no);
            }while(true);
            getline(File,e.company);
            getline(File,e.barcode);
        }File.close();

        File.open("files/rNo.txt");
        File>>reservationNo;
        File.close();

        user *account;
        File.open("files/notifications.txt",ios::in);
        while(!File.eof()){
            getline(File, temp);
            if(temp.empty())
                continue;
            getline(File,name);
            if(temp=="User")
                account=&users.at(name);
            else if(temp=="Doctor")
                account=&doctors.at(name);
            account->name=name;
            do{
                getline(File, name, '|');
                if(name.empty())
                    break;
                account->notifications.push_back(name);
            }while(true);
            //cout<<account->notifications.size()<<endl;
        }File.close();

        string svc;
        File.open("files/schedule.txt");
        while(!File.eof()){
            getline(File,name);
            if(name.empty())
                continue;
            getline(File,svc);
            getline(File,temp);
            File>>no;
            reservation &r=schedule[no];
            r.doctor=name;    r.service=svc;    r.patient=temp;
            File>>r.time.first>>r.time.second>>r.length;
            File.get();

            push_duration(r.time,r.length,doctors.at(name).busy_times, users.at(temp).busy_times);

            doctors.at(name).reservations.insert(no);
            users.at(temp).reservations.insert(no);
        }File.close();

		Menu();
	}

};

