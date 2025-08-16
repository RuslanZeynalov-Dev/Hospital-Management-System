void Hospital::Menu(){
	while(1){
        if(level==guest){

            cout<<"1.Sign in	2.Sign up\n:";
            switch(cinInt(1)){
                case 1:
                    SignIn();   break;
                case 2:
                    SignUp();   break;
            }
        }else{
                cout<<'<'<<P<<left<<currentName+">"<<'-'<<P<<'-'<<right<<endl
                    <<" 1.Sign out";
            if(level==admn){
                cout<<           "          2.Change admin password\n"
                    <<" 3.Remove service    4.Add doctor                5.Add equipment\n"
                    <<" 6.Show equipments   7.Show specific equipment   8.Remove equipment\n"
                    <<" 9.Show doctors      10.Show specific doctor     11.Remove doctor \n"
                    <<" 12.Show users       13.Show specific user       14.Remove user \n"
                    <<setw(78)<<setfill('-')<<":";
                switch(cinInt(1)){
                    case 1: SignOut();                  break;
                    case 2: ChangeAdminPassword();      break;
                    case 3: RemoveService();            break;
                    case 4: AddDoctor();                break;
                    case 5: AddEquipment();             break;
                    case 6: ShowEquipments();           break;
                    case 7: ShowSpecificEquipment() ;   break;
                    case 8: RemoveEquipment();          break;
                    case 9: ShowDoctors();              break;
                    case 10:ShowSpecificDoctor();       break;
                    case 11:RemoveDoctor();             break;
                    case 12:ShowUsers();                break;
                    case 13:ShowSpecificUser();         break;
                    case 14:RemoveUser();               break;
                }

            }else if(level==usr){
                cout<<           "             2.Show and modify profile 3.Notifications("<<users.at(currentName).notifications.size()<<")\n"
                    <<" 4.Show doctors         5.Show specific doctor    6.Show my schedule\n"
                    <<" 7.Set reservation      8.Cancel reservation\n"
                    <<setw(78)<<setfill('-')<<":";
                switch(cinInt(1)){
                    case 1: SignOut();                  break;
                    case 2: ModifyUserProfile();        break;//yarim qalib
                    case 3: ShowMyNotifications();      break;
                    case 4: ShowDoctors();              break;
                    case 5: ShowSpecificDoctor();       break;
                    case 6: ShowMySchedule();           break;
                    case 7: SetReservation();           break;
                    case 8: CancelReservation();        break;
                }
            }else if(level==dctr){
                cout<<           "                3.Show and modify profile\n"
                    <<" 4.Show my schedule       5.Cancel Reservation      2.Notifications("<<doctors.at(currentName).notifications.size()<<")\n"
                    <<setw(78)<<setfill('-')<<":";
                switch(cinInt(1)){
                    case 1: SignOut();                      break;
                    case 2:ShowMyNotifications();           break;
                    case 3: ModifyDoctorProfile();          break;//bos qalib
                    case 4: ShowMySchedule();               break;
                    case 5: CancelReservation();            break;
                }
            }
            system("pause");
            system("cls");

        }
    }
}
