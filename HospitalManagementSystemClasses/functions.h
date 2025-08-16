void title(string &x){
	bool c=1;
	for(char &i:x){
		if(c){
			i=toupper(i);
			c=0;
		}if(i==' ')
			c=1;
	}
}

int toi(string i){
    int result=0;
    if(i.empty())           return -1;
    for(char j:i){
        if(!isdigit(j))     return -3;//error
        result=result*10+(j-'0');
    }return result;
}

template<typename T>
void cinGetline(T &a, bool t=0,char _end='\n'){
    cin.sync();
    getline(cin,a,_end);
    if(t)
        title(a);
}

int cinInt(bool cls=0){
    string i;cinGetline(i);
    if(cls)
        system("cls");
    return toi(i);
}
void cinInt(int &x){
    string i;cinGetline(i);
    x=toi(i);
}

void push_duration(pair<int,int> &time, int &length, set<string> &set1, set<string> &set2){
    for(int i=0;i<length;i++){
        string t = to_string(time.first+(time.second+i)/60)+":"+to_string((time.second+i)%60);
        set1.insert(t);set2.insert(t);
    }
}

set<string> duration(pair<int,int> &time, int &length){
    set<string> vec;
    for(int i=0;i<length;i++)
        vec.insert( to_string(time.first+(time.second+i)/60)+":"+to_string((time.second+i)%60) );
    return vec;
}

void erase_duration(pair<int,int> &time, int &length, set<string> &set1, set<string> &set2){
    for(int i=0;i<length;i++){
        string t = to_string(time.first+(time.second+i)/60)+":"+to_string((time.second+i)%60);
        set1.erase(t);  set2.erase(t);
    }
}

bool not_problem(set<string> &a, set<string> &b, pair<int,int> &time, int &length){

    for(int i=0;i<length;i++){
        int _m=time.first+(time.second+i)/60;
        string t=to_string(_m)+":"+to_string((time.second+i)%60);
        if( a.find( t ) != a.end() || b.find( t ) != b.end() || _m<8 || _m>=18 )
            return 0;
    }
    return 1;
}



class String : public string {
public:
    String(bool t=0, char _end='\n'){
        cin.sync();
        getline(cin, *this, _end);
        if(t)
            title(*this);
    }
    String(const string &s):string(s){}
    String(const char s[]):string(s){}
    operator bool(){
        return !(this->empty());
    }
};

class Int{
public:
    int value;
public:
    Int(const int v):value(v){}
    Int(){cinInt(value);}
    void operator=(const int v){
        value=v;
    }operator==(const int v){
        return value==v;
    }operator!=(const int v){
        return value!=v;
    }operator<(const int v){
        return value<v;
    }operator>(const int v){
        return value>v;
    }operator<=(const int v){
        return value>=v;
    }friend ostream & operator<<(ostream& os, const Int& i){
        os << i.value;
        return os;
    }friend istream & operator>>(istream& is, Int& i){
        is >> i.value;
        return is;
    }operator int(){
        return value;
    }operator bool(){
        return value!=-1;//bos
    }bool dflt(){
        return value==-2;//default value
    }bool wrong(){
        return value==-3;//yanlis yazilib
    }int operator()(){
        return value;
    }
};

