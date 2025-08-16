void Hospital::SignIn(){
    cout<<"1.User   2.Admin     3.Doctor\nEnter your selection:";
    switch(cinInt()){
    case 1:
        {cout<<"Enter username:";String un(1);
        if(users.find(un)!=users.end()){
            cout<<"Enter password:";String pw;
            if(users.at(un).password==pw){
                currentName=un;
                level=usr;
        }}
        }break;
    case 2:
        {cout<<"Enter admin password:";String pw;
        if(pw==admin_password){
            currentName="Admin";
            level=admn;
        }
        }break;
    case 3:
        {cout<<"Enter doctorname:";String dn(1);
        if(doctors.find(dn)!=doctors.end()){
            cout<<"Enter password:";String pw;
            if(doctors.at(dn).password==pw){
                currentName=dn;
                level=dctr;
        }}
        }break;
   }if(level==guest)
        cout<<"Login failed!\n";
    else
        cout<<"Login successful!\n";
}


void Hospital::SignUp(){
    while(1){
        cout<<"Enter name(empty=cancel):";String un(1);
        if(!un)
            break;

        if(users.find(un)!=users.end() || doctors.find(un)!=doctors.end()){
            cout<<"This name is already in use\n";
            continue;}

        cout<<"Enter age(under18=restart):";Int age;

        if(age<18){
            cout<<"You can't create account\n";
            continue;}

        cout<<"Enter password(empty=restart):";String pwd;

        if(!pwd)
            continue;

        user &u=users[un];
        u.name=un;
        u.password=pwd;
        u.age=age;
        fstream File("files/users.txt",ios::app);
        File<<endl
            <<un<<endl
            <<pwd<<endl
            <<endl
            <<endl
            <<age<<endl;
        File.close();
        currentName=un;
        level=usr;
        break;
    }
}


void Hospital::SignOut(){
    currentName.clear();
    level=guest;
}


void Hospital::ChangeAdminPassword(){
    cout<<"Enter new password(empty=cancel):";String pwd;
    if(pwd && admin_password!=pwd){
        admin_password=pwd;
        fstream File("files/adminPwd.txt",ios::out);
        File<<pwd;
        File.close();
        cout<<"Password changed\n";
    }
}




void Hospital::ShowEquipments(){
    char f;
    for(auto &i:services){
        if(!i.second.equipments.empty()){
            if(f!=i.first[0]){
                f=i.first[0];
                cout<<f<<endl;
            }
            cout<<'\t'<<i.first<<endl;
            for(auto &j:i.second.equipments)
                cout<<"\t\t"<<j<<'('<<equipments.at(j).name<<')'<<endl;
        }
    }
}


void Hospital::ShowSpecificEquipment(){
    cout<<"Enter serial number(empty=cancel):";Int serial;
    if(serial && !serial.wrong() && equipments.find(serial)!=equipments.end()){
        equipment &e=equipments.at(serial);
        cout<<"Name:"<<e.name<<endl
            <<"Company:"<<e.company<<endl
            <<"Barcode:"<<e.barcode<<endl
            <<"Services:";for(auto &i:e.services)cout<<i<<';';cout<<endl;
    }
}


void Hospital::AddEquipment(){
    while(1){
        cout<<"Enter serial number(empty=cancel):";Int serial;

        if(!serial)
            break;
        if(serial.wrong())
            continue;

        cout<<"Enter name(empty=restart):";String name(1);

        if(!name)
            continue;
        if(equipments.find(name)!=equipments.end()){
            cout<<"This equipment is already exist\n";
            continue;
        }

        cout<<"Enter company name(empty=restart):";String company(1);

        if(!company)
            continue;

        cout<<"Enter barcode(empty=restart):";String barcode;

        if(!company)
            continue;


        equipment e;    e.name=name;    e.company=company;  e.barcode=barcode;
        string spc;cout<<"Enter services line by line:";
        do{
            cinGetline(spc,1);
            if(spc.empty())
                break;
            e.services.insert(spc);
        }while(1);

        if(e.services.empty())
            continue;

        fstream File("files/equipments.txt",ios::app);
        File<<endl
            <<serial<<endl
            <<e.name<<endl;
        for(auto &i:e.services){
            File<<i<<'|';
            services[i].equipments.insert(serial);
        }
        File<<'|'<<endl
            <<e.company<<endl
            <<e.barcode<<endl;
        File.close();
        equipments.insert({serial,e});
        cout<<"Successful\n";
        break;
    }
}


void Hospital::RemoveEquipment(Int serial, bool write, String svc){//burda qaldiq
    if(serial.dflt()){
        cout<<"Enter serial number(empty=cancel):";serial=cinInt();
    }
    if(serial && !serial.wrong()){
        //cout<<serial<<endl;
        if(equipments.find(serial)==equipments.end())
            cout<<"Equipment doesn't exist\n";
        else{
            if(svc && equipments.at(serial).services.size()>1){
                services.at(svc).equipments.erase(serial);
                equipments.at(serial).services.erase(svc);
            }else{
                for(auto &i:equipments.at(serial).services)
                    services.at(i).equipments.erase(serial);
                equipments.erase(serial);
            }if(write)
                WriteEquipments();
            cout<<"Equipment remove Successful\n";
        }
    }
}


void Hospital::WriteEquipments(){
    fstream File("files/equipments.txt", ios::out);
    for(auto &i:equipments){
        equipment &j=i.second;
        File<<endl
            <<i.first<<endl
            <<j.name<<endl;
        for(auto &k:j.services)
            File<<k<<'|';
        File<<'|'<<endl
            <<j.company<<endl
            <<j.barcode<<endl;
    }File.close();
    cout<<"Equipments updated\n";
}




void Hospital::ShowDoctors(){
    char f;
    for(auto &i:services){
        if(!i.second.doctors.empty()){
            if(f!=i.first[0]){
                f=i.first[0];
                cout<<f<<endl;
            }
            cout<<'\t'<<i.first<<endl;
            for(auto &j:i.second.doctors)
                cout<<"\t\t"<<j<<endl;
        }
    }
}



void Hospital::AddDoctor(){
    while(1){
        cout<<"Set doctor age(empty or wrong=cancel;under18=restart):";Int age;

        if(!age || age.wrong())
            break;

        if(age<18)
            continue;

        cout<<"Set doctor name(empty=restart):";String dname(1);

        if(!dname)
            continue;

        if(doctors.find(dname)!=doctors.end()){
            cout<<"This doctor is already exist\n";
            continue;
        }

        cout<<"Set password(empty=restart):";String pwd;

        if(!pwd)
            continue;

        doctor d;
        d.name=dname;
        d.password=pwd;
        d.age=age;
        string spc;cout<<"Enter specalities line by line:";
        do{
            cinGetline(spc,1);
            if(spc.empty())
                break;
            d.specialities.insert(spc);
        }while(true);

        if(d.specialities.empty())
            continue;

        fstream File("files/doctors.txt", ios::app);
        File<<endl
            <<dname<<endl
            <<pwd<<endl;
        for(auto &i:d.specialities){
            File<<i<<'|';
            services[i].doctors.insert(dname);
        }
        File<<'|'<<endl
            <<endl
            <<endl
            <<age<<endl;
        File.close();
        doctors.insert({dname, d});
        cout<<"Successful\n";
        break;
    }
}


void Hospital::RemoveDoctor(String name, bool write, string svc){
    if(!name){
        cout<<"Enter name(empty=cancel):";cinGetline(name);
    }
    if(name){
        //cout<<name<<endl;
        if(doctors.find(name)==doctors.end())
            cout<<"This doctor doesn't exist\n";
        else{
            doctor &d=doctors.at(name);
            if(!svc.empty() && d.specialities.size()>1){

                for(auto &rno:d.reservations){
                    if(schedule.at(rno).service==svc)
                        CancelReservation(rno,0);//dont write
                }
                d.specialities.erase(svc);


            }else{
                for(auto &i:d.specialities)
                    services.at(i).doctors.erase(name);
                for(auto &rno:d.reservations){
                    CancelReservation(rno,0);//dont write
                }
                d.notifications.clear();
                doctors.erase(name);
            }
            if(write){
                WriteDoctors();
                WriteNotifications();
                WriteSchedule();
            }
            cout<<"Doctor remove Successful\n";
            /*for(auto i: services.at(svc).doctors)
                    cout<<"\t|"<<i<<"|"<<endl;*/
        }
    }
}


void Hospital::ShowSpecificDoctor(String name){
    if(!name){
        cout<<"Enter name(empty=cancel):";cinGetline(name);
    }
    if(name && doctors.find(name)!=doctors.end()){
        //title(name);
        doctor &d=doctors.at(name);
        cout<<"1.Name:"<<d.name<<endl
            <<"2.E-mail:"<<d.e_mail<<endl
            <<"Specialities:";for(auto &i:d.specialities)cout<<i<<';';cout<<endl;
        cout<<"3.Age:"<<d.age<<endl;

    }
}


void Hospital::ModifyDoctorProfile(String name){
    if(!name)
        name=currentName;
    if(name && doctors.find(name)!=doctors.end()){
        //title(name);
        ShowSpecificDoctor(name);
        doctor &d=doctors.at(name);
        cout<<"4.Adress:"<<d.adress<<endl;
        cout<<"Enter serial number of element to modify(temp=cancel):";
        switch(cinInt()){
            case 1:{
                cout<<"Enter new name(temp=cancel):";String new_name(1);
                if(new_name && name!=new_name){
                    for(auto &i:d.specialities){
                        services.at(i).doctors.insert(new_name);
                        services.at(i).doctors.erase(name);
                    }
                    d.name=new_name;
                    doctors.insert({new_name,d});
                    doctors.erase(name);
                    if(currentName==name)
                        currentName=new_name;
                    name=new_name;
                    WriteUsers();
                }
               }break;
            case 2:{
                cout<<"Enter new e-mail(temp=cancel):";String new_e_mail;;
                if(new_e_mail)
                    d.e_mail=new_e_mail;}   break;
            case 3:{
                cout<<"Enter new age(under18=cancel):";Int new_age;
                if(new_age>=18)
                    d.age=new_age;}         break;
            case 4:{
                cout<<"Enter new adress(temp=cancel):";String new_adress(1);
                if(new_adress)
                    d.adress=new_adress;}   break;
        }WriteDoctors();
    }
}


void Hospital::WriteDoctors(){
    fstream File("files/doctors.txt",ios::out);
    for(auto &i:doctors){
        doctor &d=i.second;
        File<<endl
            <<d.name<<endl
            <<d.password<<endl;
        for(auto &j:d.specialities)
            File<<j<<'|';
        File<<'|'<<endl
            <<d.e_mail<<endl
            <<d.adress<<endl
            <<d.age<<endl;
    }File.close();
    cout<<"Doctors updated\n";
}





void Hospital::RemoveService(){
    cout<<"Enter service name(empty=cancel):";string name;cinGetline(name,1);//("Orthopedics");
    cout<<"n:"<<name<<endl;
    if(!name.empty() && services.find(name)!=services.end()){
        service &srvc=services.at(name);

        /*for(auto &d:srvc.doctors){
            cout<<d<<", ";
        }cout<<';'<<endl;
        for(auto &e:srvc.equipments){
            cout<<e<<", ";
        }cout<<';'<<endl;*/

        if(!srvc.doctors.empty()){
            for(string d:srvc.doctors){
                cout<<"Doctor:|"<<d<<'|'<<endl;
                RemoveDoctor(d,0,name);
                cout<<"deleted from service\n";
            }WriteDoctors();//cout<<d<<endl;
            WriteSchedule();
        }if(!srvc.equipments.empty()){
            for(int e:srvc.equipments){
                cout<<"Equipment:|"<<e<<'|'<<endl;
                RemoveEquipment(e,0,name);
                cout<<"deleted from service\n";
            }WriteEquipments();
        }
        services.erase(name);

        cout<<"Successful\n";
        //cout<<"Men isimi bitirdim\n";

    }
}




void Hospital::ShowUsers(){
    for(auto i:users){
        cout<<i.first<<':'<<i.second.password<<endl;
    }
}

void Hospital::ShowSpecificUser(String name){
    if(!name){
        cout<<"Enter name(empty=cancel):";cinGetline(name);
    }
    if(name && users.find(name)!=users.end()){
        user &u=users.at(name);
        cout<<"1.Name:"   <<u.name    <<endl
            <<"2.E-mail:" <<u.e_mail  <<endl
            <<"3.Age:"    <<u.age     <<endl;
    }

}


void Hospital::ModifyUserProfile(String name){
    //cout<<"ok";
    if(!name){
        //cout<<"ok";
        name=currentName;}
    if(name && users.find(name)!=users.end()){
        //cout<<"ok";
        ShowSpecificUser(name);
        user &u=users.at(name);
        cout<<"4.Adress:" <<u.adress<<endl;
        cout<<"Enter serial number of element to modify(temp=cancel):";
        switch(cinInt()){
            case 1:{
                cout<<"Enter new name(temp=cancel):";String new_name(1);
                if(new_name && name!=new_name){
                    u.name=new_name;
                    users.insert({new_name,u});
                    users.erase(name);
                    if(currentName==name)
                        currentName=new_name;//change reservations patient name
                    name=new_name;
                    WriteUsers();
                }
               }break;
            case 2:{
                cout<<"Enter new e-mail(temp=cancel):";String new_e_mail;
                if(new_e_mail)
                    u.e_mail=new_e_mail;
               }break;
            case 3:{
                cout<<"Enter new age(under18=cancel):";Int new_age;
                if(new_age>=18)
                    u.age=new_age;
               }break;
            case 4:{
                cout<<"Enter new adress(temp=cancel):";String new_adress(1);
                if(new_adress)
                    u.adress=new_adress;
               }break;
        }WriteUsers();
    }
}

void Hospital::WriteUsers(){
    fstream File("files/users.txt",ios::out);
    for(auto &i:users){
        user &j=i.second;
        File<<endl
            <<j.name<<endl
            <<j.password<<endl
            <<j.e_mail<<endl
            <<j.adress<<endl
            <<j.age<<endl;
    }File.close();
    cout<<"Users updated\n";
}


void Hospital::RemoveUser(){
    cout<<"Enter user name(empty or wrong name=cancel):";String name(1);
    if(name && users.find(name)!=users.end()){
        for(auto &rno:users.at(name).reservations){
            CancelReservation(rno,0);
        }users.at(name).notifications.clear();
        users.erase(name);
        WriteUsers();
        WriteSchedule();
        WriteNotifications();
    }
}




void Hospital::WriteReservationNumber(){
    fstream File("files/rNo.txt",ios::out);
    File<<reservationNo;
    File.close();
    cout<<"ReservationNumber Updated\n";
}




void Hospital::ShowMyNotifications(bool write){
    vector<string> *notifications;//clear etmek ucun
    if(level==usr){
        notifications=&users.at(currentName).notifications;
    }else if(level==dctr){
        notifications=&doctors.at(currentName).notifications;
    }
    //cout<<"ok:"<<endl;
    for(auto &i:*notifications){
        cout<<'\t'<<i<<endl;
    }cout<<"Enter * to clear notifications:";String ch;
    if(ch=="*"){
        notifications->clear();
        if(write)
            WriteNotifications();
    }
}


void Hospital::WriteNotifications(){
    fstream File("files/notifications.txt", ios::out);
    for(auto &i: users){
        user &u=i.second;
        if(!u.notifications.empty()){
            //cout<<u.name<<endl;
            File<<"\nUser\n"
                <<u.name<<endl;
            for(auto &j:u.notifications)
                File<<j<<'|';
            File<<'|'<<endl;
        }
    }for(auto &i: doctors){
        doctor &d=i.second;
        if(!d.notifications.empty()){
            //cout<<d.name<<endl;
            File<<"\nDoctor\n"
                <<d.name<<endl;
            for(auto &j:d.notifications)
                File<<j<<'|';
            File<<'|'<<endl;
        }
    }
    File.close();
}


void Hospital::ShowMySchedule(){
    cout<<"Schedule:\n";
    if(level==usr)
        for(auto &i:users.at(currentName).reservations){
            reservation &r=schedule.at(i);
            cout<<'\t'<<i<<". Doctor:"<<r.doctor<<", Service:"<<r.service<<" at "<<r.time.first<<':'<<r.time.second<<", "<<r.length<<" min.\n";
        }
    else if(level==dctr)
        for(auto &i:doctors.at(currentName).reservations){
            reservation &r=schedule.at(i);
            cout<<'\t'<<i<<". Patient:"<<r.patient<<", Service:"<<r.service<<" at "<<r.time.first<<':'<<r.time.second<<", "<<r.length<<" min.\n";
        }
}

void Hospital::SetReservation(){
    while(1){

        for(auto &i: services){
            if(!i.second.doctors.empty())
                cout<<'\t'<<i.first<<endl;
        }
        cout<<"Enter service name(empty=cancel;wrong=restart):";String srvc(1);

        if(!srvc)
            break;

        if(services.find(srvc)==services.end() || services.at(srvc).doctors.empty())
            continue;

        set<string> &doctrs=services.at(srvc).doctors;
        for(auto &i: doctrs)
            cout<<"\t\t"<<i<<endl;

        cout<<"Enter doctor name(empty or wrong=restart):"; String dName(1);

        if(!dName)
            continue;

        if(doctrs.find(dName)==doctrs.end())
            continue;

        set<string> db=doctors.at(dName).busy_times,
                    ub=users.at(currentName).busy_times;
        cout<<"Empty times:";
        bool c=0;//0=; 1=-
        string show_time;
        for(int i=8;i<18;i++){
            for(int j=0;j<60;j++){
                show_time=to_string(i)+":"+to_string(j);
                if(db.find(show_time)==db.end() && ub.find(show_time )==ub.end()){//bosdurmu?
                    if(c==0){
                        cout<<setw(2)<<setfill('0')<<i<<':'<<setw(2)<<setfill('0')<<j<<" - ";
                        c=1;
                    }
                }else{
                    if(c==1){
                        cout<<setw(2)<<setfill('0')<<i<<':'<<setw(2)<<setfill('0')<<j<<"; ";
                        c=0;
                    }
                }
            }
        }if(c==1)
            cout<<"18:00;"<<endl;
        int l;pair<int,int>tm;
        time:cout<<"Enter minute, second and length(minutes)(minute second length): ";cin>>tm.first>>tm.second>>l;

        if(!(not_problem(ub, db, tm,l))){
                cout<<"You can't select this time!\n";
                goto time;
        }cout<<"OK! You have reservation with "<<"dr. "<<dName<<" at "<<tm.first<<':'<<tm.second<<"(rNo:"<<reservationNo<<')'<<endl;

        push_duration(tm,l, ub, db);

        reservation &r=schedule[reservationNo];
        r.patient=currentName;   r.service=srvc;   r.doctor=dName;   r.time=tm;   r.length=l;
        doctors.at(dName).reservations.insert(reservationNo);   users.at(currentName).reservations.insert(reservationNo);

        fstream MyFile("files/schedule.txt",ios::app);
        MyFile  <<endl<<r.doctor<<endl
                <<r.service<<endl
                <<r.patient<<endl
                <<reservationNo<<' '<<r.time.first<<' '<<r.time.second<<' '<<l<<endl;
        MyFile.close();
        cout<<"Reservation added to schedule\n"<<endl;

        doctors.at(r.doctor).notifications.push_back(r.patient+(string)" set reservation(No:"+to_string(reservationNo)+(string)")");
        reservationNo++;
        WriteNotifications();
        WriteReservationNumber();
        break;
    }
}


void Hospital::WriteSchedule(){
    fstream MyFile("files/schedule.txt",ios::out);
    for(auto &i:schedule){
        reservation &r=i.second;
        MyFile  <<endl<<r.doctor<<endl
                <<r.service<<endl
                <<r.patient<<endl
                <<i.first<<' '<<r.time.first<<' '<<r.time.second<<' '<<r.length<<endl;
    }MyFile.close();

}

void Hospital::CancelReservation(Int rNo,bool write){
    if(rNo.dflt()){
        cout<<"Enter reservation number to remove(empty or wrong=cancel):";rNo=cinInt();
        for(auto i:schedule)
            cout<<i.first<<endl;
    }

    if(rNo && !rNo.wrong() && schedule.find(rNo)!=schedule.end() ){//
        //cout<<"rno:"<<rNo<<endl;
        //cout<<boolalpha<< (schedule.find(rNo)!=schedule.end());

        cout<<"Started cancel...";
        set<int>*reservations;
        if(level==admn){
            goto admndel;
        }else if(level==usr)
            reservations=&users.at(currentName).reservations;
        else if(level==dctr)
            reservations=&doctors.at(currentName).reservations;
        //cout<<( (reservations->find(2))!=(reservations->end()) );

        if(reservations->find(rNo)!=reservations->end()){
            cout<<"Continuing...";
            admndel:
            reservation &r=schedule.at(rNo);
            doctor &d=doctors.at(r.doctor);
            user &u=users.at(r.patient);

            if(level==admn){
                d.notifications.push_back(r.patient+" cancelled reservation"+to_string((int)rNo));
                u.notifications.push_back(r.doctor+" cancelled reservation"+to_string((int)rNo));
            }else if(level==usr){
                d.notifications.push_back(r.patient+" cancelled reservation"+to_string((int)rNo));
            }else if(level==dctr){
                u.notifications.push_back(r.doctor+" cancelled reservation"+to_string((int)rNo));
            }
            erase_duration(r.time, r.length, d.busy_times, u.busy_times);
            d.reservations.erase(rNo);
            u.reservations.erase(rNo);
            schedule.erase(rNo);
            if(write){
                WriteNotifications();
                WriteSchedule();
            }
            cout<<"Cancelled successfully!";
        }else
            cout<<"You can cancel only your reservations\n";
    }
}
